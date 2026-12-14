// ProfitEnvio.h
#pragma once

// Lee los articulos de Profit (SQL Server), genera PluProfit.txt junto al .exe
// y lo envia a la balanza con FBx2.dll (DownAllPLU).
// Devuelve el resultado de DownAllPLU (>0 = registros enviados, <0 = error) o 0 si fallo antes de enviar.
int EnviarArticulosDesdeProfit(CWnd* pParent, const char* ip, int machineNo, int mostrarMsg);
