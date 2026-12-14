// ProfitConfig.h
// >>> ESTE ES EL UNICO ARCHIVO QUE TIENES QUE EDITAR <<<
// Aqui van los datos de conexion a Profit Plus 2k12 (SQL Server) y las opciones del envio.
#pragma once

// ============ 1) CONEXION A SQL SERVER (completar) ============
#define PROFIT_SERVIDOR     "serverprofit"   // ej: "PC-SERVER"  o  "PC-SERVER\\SQLEXPRESS"  o  "192.168.1.10"
#define PROFIT_BASE_DATOS   "Distrl_a"     // la base de datos de la empresa en Profit
#define PROFIT_USUARIO      "sa"               // pon "" (vacio) para usar la autenticacion de Windows
#define PROFIT_CLAVE        "CHANGE_ME"
#define PROFIT_DRIVER       "SQL Server"            // driver ODBC (el "SQL Server" viene en todo Windows)
#define PROFIT_OPCIONES_CONEXION "MultipleActiveResultSets=true;Trusted_Connection=False;Encrypt=True;TrustServerCertificate=True;"

// ============ 2) PRUEBA O ENVIO COMPLETO ============
// 5 = envia solo 5 articulos (prueba). 0 = envia TODOS.
// OJO: DownAllPLU REEMPLAZA los PLU que tenga la balanza por los que se envian.
#define PROFIT_MAX_ARTICULOS  5

// ============ 3) DATOS DE PRECIO ============
#define PROFIT_CO_PRECIO      "01"      // saArtPrecio.co_precio (01 = precio 1)
#define PROFIT_FACTOR_PRECIO  1.0       // precio x factor (pon la tasa si la balanza debe llevar Bs; 1.0 = tal cual)
#define PROFIT_FILTRO_EXTRA   ""        // condicion extra, ej: " AND RTRIM(a.campo1) = 'BAL' "

// ============ 4) CAMPOS DEL PLU (ver "Plu.txt Description" del manual) ============
#define PLU_PREFIJO_CODIGO    "21"      // PluCode = prefijo + PLU de 5 digitos (ej: 2100050)
#define PLU_PESO_UNITARIO     0
#define PLU_DIAS_VALIDEZ      0
#define PLU_TARA              0
#define PLU_TIPO_VENTA        0         // 0 pesar, 1 por precio, 2 precio fijo
#define PLU_TIPO_FECHA        0
#define PLU_PRECIO_MODIFICABLE 0        // 0 defecto, 1 prohibido, 2 permitido
#define PLU_UNIDAD_PESO       1         // 1 = kg, 2 = g, 4 = lb, 8 = 100g
#define PLU_TIPO_CODIGO_BARRAS 0
#define PLU_FORMATO_ETIQUETA  0
#define PLU_UNIDAD_CONTEO     0
#define PLU_NOMBRE_MAX        24        // maximo de caracteres del nombre
