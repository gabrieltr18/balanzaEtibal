// ProfitEnvio.cpp
// Lee TOP 10 articulos de Profit (saArticulo.art_des + saArtPrecio.monto),
// genera PLU secuencial (1..N), guarda log temporal y envia con FBx2.dll.

#include "stdafx.h"
#include "ProfitEnvio.h"
#include "ProfitConfig.h"
#include <sql.h>
#include <sqlext.h>
#include <string>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>

#pragma comment(lib, "odbc32.lib")

typedef int(__stdcall* PFN_DownAllPLU)(HANDLE handle, int machineNo, char* ipAddr, char* file,
    int com, char span, int bShowMessage, int scaleType);

static void Msg(CWnd* p, const std::string& text, UINT icon)
{
    ::MessageBoxA(p ? p->GetSafeHwnd() : NULL, text.c_str(), "Profit -> Balanza", MB_OK | icon);
}

static std::string ExeDir()
{
    char path[MAX_PATH];
    ::GetModuleFileNameA(NULL, path, MAX_PATH);
    std::string s(path);
    return s.substr(0, s.find_last_of("\\/") + 1);
}

struct Db {
    SQLHENV env; SQLHDBC dbc; SQLHSTMT st;
    Db() : env(NULL), dbc(NULL), st(NULL) {}
    ~Db() {
        if (st)  SQLFreeHandle(SQL_HANDLE_STMT, st);
        if (dbc) { SQLDisconnect(dbc); SQLFreeHandle(SQL_HANDLE_DBC, dbc); }
        if (env) SQLFreeHandle(SQL_HANDLE_ENV, env);
    }
};

static std::string Diag(SQLSMALLINT type, SQLHANDLE h)
{
    std::string r;
    SQLCHAR state[8], msg[1024];
    SQLINTEGER native;
    SQLSMALLINT len, i = 1;
    while (SQLGetDiagRec(type, h, i++, state, &native, msg, sizeof(msg), &len) == SQL_SUCCESS) {
        r += "[";
        r += (const char*)state;
        r += "] ";
        r += (const char*)msg;
        r += "\n";
    }
    return r;
}

static const char* MensajeError(int r)
{
    switch (r) {
    case -1: return "Error de conexion de red";
    case -2: return "Los datos enviados a la balanza son incorrectos";
    case -3: return "Fallo la comunicacion con la balanza";
    case -4: return "Comunicacion detenida por el usuario";
    case -5: return "No se encontro el archivo PLU";
    default: return "Error desconocido";
    }
}

int EnviarArticulosDesdeProfit(CWnd* pParent, const char* ip, int machineNo, int mostrarMsg)
{
    std::string dir = ExeDir();
    std::string archivo = dir + "PluProfit.txt";
    std::string archivoTmp = dir + "PluProfit_tmp.txt";

    // ---------- 1) Conexion a SQL Server (Profit) ----------
    std::string conn = std::string("Driver={") + PROFIT_DRIVER + "};Server=" + PROFIT_SERVIDOR +
        ";Database=" + PROFIT_BASE_DATOS + ";";
    if (strlen(PROFIT_USUARIO) > 0) {
        conn += std::string("UID=") + PROFIT_USUARIO + ";PWD=" + PROFIT_CLAVE + ";";
        conn += PROFIT_OPCIONES_CONEXION;
    }
    else {
        conn += "Trusted_Connection=Yes;";
        conn += "Encrypt=True;TrustServerCertificate=True;MultipleActiveResultSets=true;";
    }

    // ---------- 2) Consulta directa y simple: TOP 10 ----------
    char fbuf[64];
    _snprintf_s(fbuf, sizeof(fbuf), _TRUNCATE, "%.6f", (double)PROFIT_FACTOR_PRECIO);

    std::string sql =
        "SELECT TOP 10 "
        " RTRIM(a.co_art) AS co_art, "
        " REPLACE(REPLACE(RTRIM(a.art_des), ',', ' '), '\"', ' ') AS Nombre, "
        " (p.monto * " + std::string(fbuf) + ") AS Precio "
        "FROM saArticulo a "
        "INNER JOIN saArtPrecio p ON p.co_art = a.co_art "
        "WHERE p.monto > 0 "
        "ORDER BY a.co_art";

    FILE* ftmp = NULL;
    fopen_s(&ftmp, archivoTmp.c_str(), "wb");
    if (ftmp) {
        fprintf(ftmp, "=== CONEXION ===\r\nServer=%s | DB=%s | factor=%s\r\n\r\n",
            PROFIT_SERVIDOR, PROFIT_BASE_DATOS, fbuf);
        fprintf(ftmp, "=== SQL EJECUTADO ===\r\n%s\r\n\r\n=== RESULTADO ===\r\n", sql.c_str());
    }

    int total = 0;
    {
        Db db;
        SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &db.env);
        SQLSetEnvAttr(db.env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
        SQLAllocHandle(SQL_HANDLE_DBC, db.env, &db.dbc);
        SQLSetConnectAttr(db.dbc, SQL_LOGIN_TIMEOUT, (SQLPOINTER)10, 0);

        SQLCHAR outConn[1024]; SQLSMALLINT outLen = 0;
        SQLRETURN rc = SQLDriverConnect(db.dbc, NULL, (SQLCHAR*)conn.c_str(), SQL_NTS,
            outConn, sizeof(outConn), &outLen, SQL_DRIVER_NOPROMPT);
        if (!SQL_SUCCEEDED(rc)) {
            std::string err = Diag(SQL_HANDLE_DBC, db.dbc);
            if (ftmp) { fprintf(ftmp, "ERROR CONEXION:\r\n%s\r\n", err.c_str()); fclose(ftmp); }
            Msg(pParent, "No se pudo conectar a SQL Server (revisa ProfitConfig.h):\n\n" + err, MB_ICONERROR);
            return 0;
        }
        SQLAllocHandle(SQL_HANDLE_STMT, db.dbc, &db.st);
        rc = SQLExecDirect(db.st, (SQLCHAR*)sql.c_str(), SQL_NTS);
        if (!SQL_SUCCEEDED(rc)) {
            std::string err = Diag(SQL_HANDLE_STMT, db.st);
            if (ftmp) { fprintf(ftmp, "ERROR SQL:\r\n%s\r\n", err.c_str()); fclose(ftmp); }
            Msg(pParent, "Error al ejecutar la consulta en Profit:\n\n" + err, MB_ICONERROR);
            return 0;
        }

        // ---------- 3) Generar PluProfit.txt (16 campos, PLU automatico 1..N) ----------
        FILE* f = NULL;
        if (fopen_s(&f, archivo.c_str(), "wb") != 0 || !f) {
            if (ftmp) fclose(ftmp);
            Msg(pParent, "No se pudo crear el archivo:\n" + archivo, MB_ICONERROR);
            return 0;
        }

        int pluAuto = 0;
        while (SQL_SUCCEEDED(rc = SQLFetch(db.st))) {
            char coArt[64] = { 0 }; SQLLEN ind1 = 0;
            char nombre[256] = { 0 }; SQLLEN ind2 = 0;
            double precio = 0; SQLLEN ind3 = 0;

            SQLGetData(db.st, 1, SQL_C_CHAR, coArt, sizeof(coArt), &ind1);
            SQLGetData(db.st, 2, SQL_C_CHAR, nombre, sizeof(nombre), &ind2);
            SQLGetData(db.st, 3, SQL_C_DOUBLE, &precio, 0, &ind3);

            pluAuto++;

            std::string nom = (ind2 == SQL_NULL_DATA) ? "" : nombre;
            for (size_t i = 0; i < nom.size(); i++)
                if ((unsigned char)nom[i] < 32) nom[i] = ' ';
            if (nom.size() > (size_t)PLU_NOMBRE_MAX) nom.resize(PLU_NOMBRE_MAX);

            long precioCentavos = (long)floor(precio * 100.0 + 0.5);

            char linea[512];
            _snprintf_s(linea, sizeof(linea), _TRUNCATE,
                "%d,%s,%s%05d,%ld,%d,0,%d,%d,%d,%d,0,%d,0,%d,%d,%d\r\n",
                pluAuto, nom.c_str(), PLU_PREFIJO_CODIGO, pluAuto, precioCentavos,
                PLU_PESO_UNITARIO, PLU_DIAS_VALIDEZ, PLU_TARA, PLU_TIPO_VENTA, PLU_TIPO_FECHA,
                PLU_PRECIO_MODIFICABLE, PLU_UNIDAD_PESO, PLU_TIPO_CODIGO_BARRAS,
                PLU_FORMATO_ETIQUETA);

            fputs(linea, f);
            if (ftmp) fprintf(ftmp, "co_art=%s -> %s", coArt, linea);
            total++;
        }
        fclose(f);
    }

    if (ftmp) {
        fprintf(ftmp, "\r\nTotal articulos: %d\r\n", total);
        fclose(ftmp);
    }

    if (total == 0) {
        Msg(pParent, "La consulta no devolvio articulos.\n\nRevisa:\n" + archivoTmp, MB_ICONWARNING);
        return 0;
    }

    // ---------- 4) Enviar a la balanza con FBx2.dll ----------
    std::string dllPath = dir + "FBx2.dll";
    HMODULE hModule = ::LoadLibraryA(dllPath.c_str());
    if (!hModule) {
        Msg(pParent, "No se pudo cargar FBx2.dll desde:\n" + dllPath, MB_ICONERROR);
        return 0;
    }
    PFN_DownAllPLU fn = (PFN_DownAllPLU)::GetProcAddress(hModule, "DownAllPLU");
    if (!fn) {
        ::FreeLibrary(hModule);
        Msg(pParent, "No se encontro DownAllPLU en FBx2.dll", MB_ICONERROR);
        return 0;
    }

    char ipBuf[64], fileBuf[300];
    strncpy_s(ipBuf, sizeof(ipBuf), ip, _TRUNCATE);
    strncpy_s(fileBuf, sizeof(fileBuf), archivo.c_str(), _TRUNCATE);

    int r = fn(pParent ? pParent->GetSafeHwnd() : NULL, machineNo, ipBuf, fileBuf, 0, ',', mostrarMsg, 1);
    ::FreeLibrary(hModule);

    if (r > 0) {
        char ok[256];
        _snprintf_s(ok, sizeof(ok), _TRUNCATE, "Listo: %d articulos enviados a la balanza (%s).\n\nArchivo PLU:\n%s\n\nLog temporal:\n%s",
            r, ip, archivo.c_str(), archivoTmp.c_str());
        Msg(pParent, ok, MB_ICONINFORMATION);
    }
    else {
        Msg(pParent, std::string("No se pudo enviar (codigo ") + std::to_string((long long)r) + "): " + MensajeError(r) +
            "\n\nRevisa el log temporal en:\n" + archivoTmp, MB_ICONERROR);
    }
    return r;
}