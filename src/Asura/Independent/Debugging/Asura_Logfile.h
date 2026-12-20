#pragma once

// addr: 0x013F0D70
bool __Asura_Logfile_OverrideDir(const char *szDir, bool bArchiveExisting);
// addr: 0x013F10F0
const char *__Asura_Logfile_GetDir();
// addr: 0x013F1140
const char *__Asura_Logfile_FixupFilename(const char *szLogfilePath, char *pcBuffer, unsigned int uBufferSize);
// addr: 0x013F1260
void __Asura_LogfileOutput(const char *szLogfilePath, const char *szFormat, ...);
// addr: 0x013F13C0
void __Asura_Logfile_Retail_Clear(const char *szLogfilePath);
// addr: 0x013F1640
void __Asura_OutputToDebugger(const char *szFormat, ...);

// guess: each log call adds a scope before the next ucIgnore (GI chunk and AsuraAssert_SetIgnoreAll).
#define ASURA_LOGFILE_OUTPUT(...) { __Asura_LogfileOutput(__VA_ARGS__); }
#define ASURA_OUTPUT_TO_DEBUGGER(...) { __Asura_OutputToDebugger(__VA_ARGS__); }

// addr: 0x013F1760
bool __Asura_Logfile_CanLogYet();
// addr: 0x013F17F0
void __Asura_Logfile_Retail_PreFormatted(const char *szLogfilePath, const char *szStr, unsigned int uLen);
