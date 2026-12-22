#pragma once

#include "Input/Asura_Platform_InputDefines.h"

class Asura_Controller;

// guess: the modifier flags accompany CheckKeyModifiers in the input API.
enum ASURA_KEY_MODIFIERS {
    ASURA_KEY_MOD_SHIFT = 1,
    ASURA_KEY_MOD_L_SHIFT = 2,
    ASURA_KEY_MOD_R_SHIFT = 4,
    ASURA_KEY_MOD_CTRL = 8,
    ASURA_KEY_MOD_L_CTRL = 16,
    ASURA_KEY_MOD_R_CTRL = 32,
    ASURA_KEY_MOD_ALT = 64,
    ASURA_KEY_MOD_L_ALT = 128,
    ASURA_KEY_MOD_R_ALT = 256,
    ASURA_KEY_MOD_LIMIT = 512
};

class Asura_Input {
public:
    static void DoDebugOverlay(void *const);
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    static void RegisterController(unsigned int, Asura_Controller *);
    static void UnregisterController(unsigned int);
    static Asura_Controller *GetController(unsigned int);
    static bool HasAnyKeyBeenPressed(bool);
    static bool DebouncedHasAnyKeyBeenPressed(bool);
    static bool IsKeyPressed(unsigned int, unsigned int);
    static bool IsDebouncedKeyPressed(unsigned int, unsigned int);
    static bool IsDebouncedKeyNotPressed(unsigned int, unsigned int);
    static float GetKeyValue(unsigned int, unsigned int);
    static float GetAxisValue(unsigned int, unsigned int, unsigned int);
    static float GetRelatedAxisValue(unsigned int, unsigned int);
    static float GetDeadZoneForKey(unsigned int, unsigned int);
    static unsigned int GetNumKeys(unsigned int);
    static unsigned int GetNumConnectedControllers();
    static void SetLastUsedDeviceType(unsigned int);
    static unsigned int GetLastUsedDeviceType();
    static void SetAllowRumble(bool);
    static bool GetAllowRumble();
    static void SetRemoveDpadDiagonals(bool);









































































































































































    // match: 0x00FF1B20
    static bool GetRemoveDpadDiagonals() { return s_bRemoveDpadDiagonals; }
    static bool CheckKeyStrike(wchar_t, unsigned int, unsigned int);
    static bool CheckKeyModifiers(unsigned int, unsigned int);
    static void UpdateInputBuffer(wchar_t *, unsigned int, unsigned int &, bool (__cdecl *)(wchar_t), const wchar_t * = s_wszInputBuffer, unsigned int = s_uInputBufferSize);
private:
    static void HandleKeyInput(wchar_t, wchar_t *, unsigned int, unsigned int &);
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static void Platform_EarlyUpdate();
    static void Platform_LateUpdate();
    static unsigned int Platform_GetNumConnectedControllers();
    static void Platform_UpdateInputBuffer(wchar_t *, unsigned int, unsigned int &, bool (__cdecl *)(wchar_t), const wchar_t *, unsigned int);
    static const wchar_t *Platform_GetKeyStrikeBuffer(unsigned int &);
    static Asura_Controller *s_apxControllers[1];
    static bool s_bAnyKeyPressedEvaluated;
    static bool s_bAnyKeyPressed;
    static bool s_bDebouncedAnyKeyPressedHasBeenEvaluated;
    static bool s_bDebouncedAnyKeyHasBeenPressed;
    static bool s_bAllowRumble;
    static bool s_bRemoveDpadDiagonals;
    static unsigned int s_uLastInputDeviceType;
    static unsigned int s_uInputBufferSize;
    static const wchar_t *s_wszInputBuffer;
    static unsigned int s_uKeyboardModifiers;
};
