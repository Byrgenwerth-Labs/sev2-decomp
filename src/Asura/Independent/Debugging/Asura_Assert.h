#pragma once

#include "Debugging/Asura_Platform_Assert.h"

// addr: 0x01A2D235
extern unsigned char g_ucAssertIgnoreCounter;
// addr: 0x00D51180
void AsuraAssert_CheckForInitialise();

// The target tests constant false assertions under -W4 -WX (C4127).
// guess: macro names from the assert handlers and their per-site ignore flags.
#define ASURA_ASSERT(condition, message) { \
    static unsigned char ucIgnore; \
    AsuraAssert_CheckForInitialise(); \
    if (ucIgnore != g_ucAssertIgnoreCounter) { \
        __pragma(warning(suppress: 4127)) \
        if (!(condition)) { \
            if (Asura_AssertFired(__FILE__, __LINE__, #condition, (message), &ucIgnore)) { \
                __debugbreak(); \
            } \
        } \
    } \
}

#define ASURA_ASSERTF(condition, ...) { \
    static unsigned char ucIgnore; \
    AsuraAssert_CheckForInitialise(); \
    if (ucIgnore != g_ucAssertIgnoreCounter) { \
        __pragma(warning(suppress: 4127)) \
        if (!(condition)) { \
            const bool bSetupOK = Asura_AssertfSetup(__FILE__, __LINE__, #condition, &ucIgnore); \
            if (bSetupOK && Asura_AssertfFired(__VA_ARGS__)) { \
                __debugbreak(); \
            } \
        } \
    } \
}
