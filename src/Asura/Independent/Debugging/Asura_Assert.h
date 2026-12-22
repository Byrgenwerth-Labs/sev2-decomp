#pragma once

#include "Debugging/Asura_Platform_Assert.h"

// addr: 0x01A2D235
extern unsigned char g_ucAssertIgnoreCounter;
// addr: 0x00D51180
void AsuraAssert_CheckForInitialise();
// addr: 0x00D507C0
void AsuraAssert_LogClearLog();
// addr: 0x00D50810
void AsuraAssert_SetIgnoreAll(bool bIgnore);
// addr: 0x00D50AA0
bool AsuraAssert_GetIgnoreAll();
// addr: 0x00D50AE0
void AsuraAssert_ReEnableAll();
// addr: 0x00D50B30
bool AsuraAssert_ConsoleCmd_EnableAsserts(bool bHelp);
// addr: 0x00D50BA0
void AsuraAssert_RecordAssertHitWhileIgnoringAll();
// addr: 0x00D50BE0
unsigned int AsuraAssert_RenderDebugTextAssert(const char *szTitleString, const char *szErrorString, const unsigned int uSelectedButton);

// guess: each assertion has its own ucIgnore and stringized condition.
#define ASURA_ASSERT(condition, desc) \
    { \
        static unsigned char ucIgnore = 0; \
        AsuraAssert_CheckForInitialise(); \
        if (ucIgnore != g_ucAssertIgnoreCounter) { \
            if (!(condition)) { \
                if (Asura_AssertFired(__FILE__, __LINE__, #condition, (desc), &ucIgnore)) { \
                    __debugbreak(); \
                } \
            } \
        } \
    }

// guess: formatted assertions test bSetupOK && the variadic call in one expression (a destructible temporary
// argument leaves a $T flag); scope count as ASURA_ASSERT.
#define ASURA_ASSERTF(condition, ...) \
    { \
        static unsigned char ucIgnore = 0; \
        AsuraAssert_CheckForInitialise(); \
        if (ucIgnore != g_ucAssertIgnoreCounter) { \
            if (!(condition)) { \
                const bool bSetupOK = Asura_AssertfSetup(__FILE__, __LINE__, #condition, &ucIgnore); \
                if (bSetupOK && Asura_AssertfFired(__VA_ARGS__)) { \
                    __debugbreak(); \
                } \
            } \
        } \
    }
