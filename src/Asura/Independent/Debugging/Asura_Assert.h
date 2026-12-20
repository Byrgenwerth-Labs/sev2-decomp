#pragma once

#include "Debugging/Asura_Platform_Assert.h"

// addr: 0x00D51180
void AsuraAssert_CheckForInitialise();
// addr: 0x01A2D235
extern unsigned char g_ucAssertIgnoreCounter;

// guess: macro spelling from the assertion calls and their per-site ignore byte.
// VC9 C4127: the animation table assertions pass literal false under -W4 -WX.
#define ASURA_ASSERT_MSG(condition, message) \
    { \
        static unsigned char ucIgnore; \
        AsuraAssert_CheckForInitialise(); \
        __pragma(warning(suppress: 4127)) \
        if (ucIgnore != g_ucAssertIgnoreCounter && !(condition) && \
            Asura_AssertFired(__FILE__, __LINE__, #condition, (message), &ucIgnore)) { \
            __debugbreak(); \
        } \
    }
