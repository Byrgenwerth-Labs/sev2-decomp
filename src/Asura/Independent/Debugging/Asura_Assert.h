#pragma once

#include "Debugging/Asura_Platform_Assert.h"

// addr: 0x01A2D235
extern unsigned char g_ucAssertIgnoreCounter;
// addr: 0x00D51180
void AsuraAssert_CheckForInitialise();
bool AsuraAssert_GetIgnoreAll();

// guess: each assertion has its own ucIgnore and stringized condition.
#define ASURA_ASSERT(condition, desc) \
    { \
        static unsigned char ucIgnore; \
        AsuraAssert_CheckForInitialise(); \
        if (ucIgnore != g_ucAssertIgnoreCounter) { \
            if (!(condition)) { \
                if (Asura_AssertFired(__FILE__, __LINE__, #condition, (desc), &ucIgnore)) { \
                    __debugbreak(); \
                } \
            } \
        } \
    }

// guess: formatted assertions have a nested bSetupOK and a separate variadic call.
#define ASURA_ASSERTF(condition, ...) \
    { \
        static unsigned char ucIgnore; \
        AsuraAssert_CheckForInitialise(); \
        if (ucIgnore != g_ucAssertIgnoreCounter && !(condition)) { \
            const bool bSetupOK = Asura_AssertfSetup(__FILE__, __LINE__, #condition, &ucIgnore); \
            if (bSetupOK) { \
                if (Asura_AssertfFired(__VA_ARGS__)) { \
                    __debugbreak(); \
                } \
            } \
        } \
    }
