#pragma once

// addr: 0x013F1260
void __Asura_LogfileOutput(const char *szLogfilePath, const char *szFormat, ...);
// addr: 0x013F1640
void __Asura_OutputToDebugger(const char *szFormat, ...);
// addr: 0x013F17F0
void __Asura_Logfile_Retail_PreFormatted(const char *szLogfilePath, const char *szStr, unsigned int uLen);
