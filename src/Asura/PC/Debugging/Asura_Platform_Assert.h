#pragma once

// addr: 0x013F0100
bool Asura_AssertFired(const char *file, int line, const char *condition, const char *desc, unsigned char *pucIgnore);
// addr: 0x013F07D0
bool Asura_AssertfSetup(const char *szFile, int iLine, const char *szCondition, unsigned char *pucIgnore);
// addr: 0x013F0840
bool Asura_AssertfFired(const char *szFormat, ...);
// addr: 0x013F0920
const char *Asura_Platform_Assert_GetLogFileName();
// addr: 0x013F00A0
void AsuraAssert_PlatformInitialise();
