#include "Input/Asura_Input.h"
#include "Input/Asura_Controller.h"
#include "Debugging/Asura_DebugOverlay.h"
#include "Debugging/Asura_DebugOverlay_Modes.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_String.h"





// data: 0x01BAD014
unsigned int Asura_Input::s_uKeyboardModifiers;
// data: 0x01BAD018
const wchar_t *Asura_Input::s_wszInputBuffer;
// data: 0x01BAD01C
unsigned int Asura_Input::s_uInputBufferSize;
// data: 0x01BAD020
Asura_Controller *Asura_Input::s_apxControllers[ASURA_INPUT_PLATFORM_MAX_CONTROLLERS];
// data: 0x01BAD024
bool Asura_Input::s_bAnyKeyPressedEvaluated;
// data: 0x01BAD025
bool Asura_Input::s_bAnyKeyPressed;
// data: 0x01BAD026
bool Asura_Input::s_bDebouncedAnyKeyPressedHasBeenEvaluated;
// data: 0x01BAD027
bool Asura_Input::s_bDebouncedAnyKeyHasBeenPressed;
// data: 0x01A2EE34
bool Asura_Input::s_bAllowRumble = true;
// data: 0x01A2EE35
bool Asura_Input::s_bRemoveDpadDiagonals = true;
// data: 0x01BAD028
unsigned int Asura_Input::s_uLastInputDeviceType;

// data: 0x01BAD02C
static bool g_bDOUseText;






// match: 0x00FFE960
void Asura_Input::DoDebugOverlay(void *const pxIgnore)
{
    unsigned int uLastPlatformType = 9999;
    float fColumn = 0.1f;
    for (unsigned int u = 0; u < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS; ++u) {

        if (!s_apxControllers[u]) {

            continue;
        }
        if (g_bDOUseText) {

            if (uLastPlatformType != s_apxControllers[u]->GetPlatformControllerType()) {

                uLastPlatformType = s_apxControllers[u]->GetPlatformControllerType();
                for (unsigned int v = 0; v < s_apxControllers[u]->GetNumKeys(); ++v) {

                    Asura_Vector_2 xNamePos(fColumn, 0.2f + v * 0.03f);
                    Asura_DebugOverlay::DrawTextScreen(ASURA_DO_INPUT, xNamePos, 0xFFFFFFFF, "%s", s_apxControllers[u]->GetDebugButtonName(v));
                }
                fColumn += 0.2f;
            }
            Asura_Vector_2 xHeadingPos(fColumn, 0.15f);
            Asura_DebugOverlay::DrawTextScreen(ASURA_DO_INPUT, xHeadingPos, 0xFFFFFFFF, "%u", u);
            for (unsigned int v = 0; v < s_apxControllers[u]->GetNumKeys(); ++v) {

                Asura_Vector_2 xValuePos(fColumn, 0.2f + v * 0.03f);
                unsigned int uColour = 0xFF7F7F7F;
                if (s_apxControllers[u]->GetKeyValue(v) > s_apxControllers[u]->GetDeadZoneForKey(v)) {

                    uColour = 0xFFFFFFFF;
                }
                if (!s_apxControllers[u]->IsActive()) {

                    uColour = 0xFF000000;
                }
                Asura_DebugOverlay::DrawTextScreen(ASURA_DO_INPUT, xValuePos, uColour, "%.3g", s_apxControllers[u]->GetKeyValue(v));
            }
            fColumn += 0.1f;
        } else {


            Asura_Vector_2 xControllerPos(0.5f, 0.4f);
            if (u & 1) {

                xControllerPos.y = 0.8f;
            }
            xControllerPos.x = ((u >> 1) + 0.5f) / ASURA_INPUT_PLATFORM_MAX_CONTROLLERS;
            for (unsigned int v = 0; v < s_apxControllers[u]->GetNumKeys(); ++v) {

                Asura_Vector_2 xKeyPos(0.0f, 0.0f);
                s_apxControllers[u]->GetDebugKeyPos(v, xKeyPos);
                float fValue = s_apxControllers[u]->GetKeyValue(v);
                unsigned int uColour = 0xFF7F7F7F;
                if (fValue > s_apxControllers[u]->GetDeadZoneForKey(v)) {

                    uColour = 0xFFFFFFFF;
                }
                if (!s_apxControllers[u]->IsActive()) {

                    uColour = 0xFF000000;
                }
                char cChar = Asura_Maths::ClampToRange(static_cast<char>(fValue * ('Z' - 'A') + 'A'), 'A', 'Z');
                Asura_DebugOverlay::DrawTextScreen(ASURA_DO_INPUT, xControllerPos + xKeyPos, uColour, "%c", cChar);
            }
        }
    }
}

// match: 0x00FFF070
void Asura_Input::Initialise()
{

    Asura_DebugOverlay::RegisterMode("Input", ASURA_DO_INPUT, DoDebugOverlay, NULL);
    if (!Asura_CommandConsole::VarExists(L"Input.DebugOverlay.UseText")) {

        Asura_CommandConsole::AddVar(L"Input.DebugOverlay.UseText", &g_bDOUseText);
    }

    Platform_Initialise();
}
// match: 0x00FFF100
void Asura_Input::Shutdown()
{
    Platform_Shutdown();
}
// match: 0x00FFF150
void Asura_Input::Reset()
{
    Platform_Reset();
}
// match: 0x00FFF1A0
void Asura_Input::Update()
{

    s_bAnyKeyPressedEvaluated = false;
    s_bDebouncedAnyKeyPressedHasBeenEvaluated = false;





    Platform_EarlyUpdate();


    for (unsigned int uController = 0; uController < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS; ++uController) {

        Asura_Controller *pxController = s_apxControllers[uController];
        if (pxController) {

            pxController->Update();
        }
    }


    Platform_LateUpdate();
}
// match: 0x00FFF240
void Asura_Input::RegisterController(unsigned int uControllerIndex, Asura_Controller *pxController)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    ASURA_ASSERT(!s_apxControllers[uControllerIndex], "There is already a controller registered in this port");
    s_apxControllers[uControllerIndex] = pxController;
}
// match: 0x00FFF350
void Asura_Input::UnregisterController(unsigned int uControllerIndex)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    ASURA_ASSERT(s_apxControllers[uControllerIndex], "There is no controller registered in this port");
    s_apxControllers[uControllerIndex] = NULL;
}
// match: 0x00FFF470
Asura_Controller *Asura_Input::GetController(unsigned int uControllerIndex)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    return uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS ? s_apxControllers[uControllerIndex] : NULL;
}
// match: 0x00FFF540
bool Asura_Input::HasAnyKeyBeenPressed(bool bShouldIncludeAxes)
{
    if (s_bAnyKeyPressedEvaluated) {

        return s_bAnyKeyPressed;
    }
    s_bAnyKeyPressedEvaluated = true;
    for (unsigned int uController = 0; uController < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS; ++uController) {


        if (s_apxControllers[uController] && s_apxControllers[uController]->HasAnyKeyBeenPressed(bShouldIncludeAxes)) {

            s_bAnyKeyPressed = true;
            return true;
        }
    }
    s_bAnyKeyPressed = false;
    return false;
}
// match: 0x00FFF630
bool Asura_Input::DebouncedHasAnyKeyBeenPressed(bool bShouldIncludeAxes)
{
    for (unsigned int uController = 0; uController < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS; ++uController) {


        if (s_apxControllers[uController] && s_apxControllers[uController]->DebouncedHasAnyKeyBeenPressed(bShouldIncludeAxes)) {

            return true;
        }
    }
    return false;
}
// match: 0x00FFF6F0
bool Asura_Input::IsKeyPressed(unsigned int uControllerIndex, unsigned int uKeyID)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    const Asura_Controller *pxController = s_apxControllers[uControllerIndex];
    return pxController ? pxController->IsKeyPressed(uKeyID) : false;
}
// match: 0x00FFF880
bool Asura_Input::IsDebouncedKeyPressed(unsigned int uControllerIndex, unsigned int uKeyID)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    const Asura_Controller *pxController = s_apxControllers[uControllerIndex];
    return pxController ? pxController->IsDebouncedKeyPressed(uKeyID) : false;
}
// match: 0x00FFFBA0
bool Asura_Input::IsDebouncedKeyNotPressed(unsigned int uControllerIndex, unsigned int uKeyID)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    const Asura_Controller *pxController = s_apxControllers[uControllerIndex];
    return pxController ? pxController->IsDebouncedKeyNotPressed(uKeyID) : false;
}
// match: 0x00FFFD20
float Asura_Input::GetKeyValue(unsigned int uControllerIndex, unsigned int uKeyID)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    const Asura_Controller *pxController = s_apxControllers[uControllerIndex];
    return pxController ? pxController->GetKeyValue(uKeyID) : 0.0f;
}
// match: 0x00FFFE10
float Asura_Input::GetAxisValue(unsigned int uControllerIndex, unsigned int uPositiveKeyID, unsigned int uNegativeKeyID)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    const Asura_Controller *pxController = s_apxControllers[uControllerIndex];
    return pxController ? pxController->GetAxisValue(uPositiveKeyID, uNegativeKeyID) : 0.0f;
}
// match: 0x00FFFF00
float Asura_Input::GetRelatedAxisValue(unsigned int uControllerIndex, unsigned int uBaseAxis)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    const Asura_Controller *pxController = s_apxControllers[uControllerIndex];
    return pxController ? pxController->GetRelatedAxisValue(uBaseAxis) : 0.0f;
}
// match: 0x00FFFFF0
float Asura_Input::GetDeadZoneForKey(unsigned int uControllerIndex, unsigned int uKeyID)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    const Asura_Controller *pxController = s_apxControllers[uControllerIndex];
    return pxController ? pxController->GetDeadZoneForKey(uKeyID) : 0.0f;
}
// match: 0x010000F0
unsigned int Asura_Input::GetNumKeys(unsigned int uControllerIndex)
{
    ASURA_ASSERT(uControllerIndex < ASURA_INPUT_PLATFORM_MAX_CONTROLLERS, "Controller index out of range");
    const Asura_Controller *pxController = s_apxControllers[uControllerIndex];
    return pxController ? pxController->GetNumKeys() : 0;
}


// match: 0x010001D0
bool Asura_Input::CheckKeyStrike(wchar_t wcKey, unsigned int uModifiers, unsigned int uModifiersMask)
{
    if (!CheckKeyModifiers(uModifiers, uModifiersMask)) {

        return false;
    }
    unsigned int uBufferSize = 0;
    const wchar_t *wszKeyStrikeBuffer = Platform_GetKeyStrikeBuffer(uBufferSize);

    if (wszKeyStrikeBuffer && uBufferSize) {

        if (wcKey >= L'A' && wcKey <= L'Z') {

            wcKey += L'a' - L'A';
        }
        for (unsigned int u = 0; u < uBufferSize; ++u) {

            wchar_t wcInputKey = wszKeyStrikeBuffer[u];
            if (wcInputKey >= L'A' && wcInputKey <= L'Z') {

                wcInputKey += L'a' - L'A';
            }
            if (wcInputKey == wcKey) {

                return true;
            }
        }
    }
    return false;
}
// match: 0x01000340
bool Asura_Input::CheckKeyModifiers(unsigned int uModifiers, unsigned int uModifiersMask)
{
    if (!uModifiersMask) {

        uModifiersMask = uModifiers;
    }

    if (uModifiers >= ASURA_KEY_MOD_LIMIT || uModifiersMask >= ASURA_KEY_MOD_LIMIT) {

        ASURA_ASSERT(0, "invalid keyboard modifier bitfields - possibly trying to use another enumeration?");
        return false;
    }
    if (uModifiers == (s_uKeyboardModifiers & uModifiersMask)) {

        return true;
    }
    return false;
}

// match: 0x01000430
void Asura_Input::UpdateInputBuffer(wchar_t *wszBuffer, unsigned int uMaxChars, unsigned int &uInputCursorPos,
                                    bool (__cdecl *pfnHandleInputOverride)(wchar_t),
                                    const wchar_t *wszInputBuffer, unsigned int uInputBufferSize)
{
    Platform_UpdateInputBuffer(wszBuffer, uMaxChars, uInputCursorPos, pfnHandleInputOverride, wszInputBuffer, uInputBufferSize);

    for (unsigned int u = 0; u < uInputBufferSize; ++u) {

        if (!pfnHandleInputOverride || !pfnHandleInputOverride(wszInputBuffer[u])) {

            HandleKeyInput(wszInputBuffer[u], wszBuffer, uMaxChars, uInputCursorPos);
        }
    }
}
// match: 0x01000520
void Asura_Input::HandleKeyInput(wchar_t wcKey, wchar_t *wszBuffer, unsigned int uMaxChars, unsigned int &uInputCursorPos)
{
    switch (wcKey) {

    case ASURA_KEYID_HOME:

        uInputCursorPos = 0;
        break;

    case ASURA_KEYID_END:

        uInputCursorPos = Asura_StringUtil::GetLength(wszBuffer);
        break;

    case ASURA_KEYID_LEFT:

        if (uInputCursorPos >= uMaxChars) {

            uInputCursorPos = Asura_StringUtil::GetLength(wszBuffer) - 1;
        }
        else if (uInputCursorPos) {

            --uInputCursorPos;
        }
        break;

    case ASURA_KEYID_RIGHT:

        if (uInputCursorPos < Asura_StringUtil::GetLength(wszBuffer)) {

            ++uInputCursorPos;
        }
        break;

    case ASURA_KEYID_DEL:

        if (uInputCursorPos >= uMaxChars) {


            uInputCursorPos = 0;
            wszBuffer[0] = L'\0';

        } else {


            unsigned int uLen = Asura_StringUtil::GetLength(wszBuffer);


            if (uLen && uInputCursorPos < uLen) {



                for (unsigned int u = uInputCursorPos + 1; u <= uLen; ++u) {

                    wszBuffer[u - 1] = wszBuffer[u];
                }
            }
        }
        break;

    case ASURA_KEYID_BACKSPACE:

        if (uInputCursorPos >= uMaxChars) {


            uInputCursorPos = 0;
            wszBuffer[0] = L'\0';
        }
        else if (uInputCursorPos) {


            unsigned int uLen = Asura_StringUtil::GetLength(wszBuffer);





            for (unsigned int u = uInputCursorPos; u <= uLen; ++u) {

                wszBuffer[u - 1] = wszBuffer[u];
            }


            --uInputCursorPos;
        }

        break;

    case ASURA_KEYID_GRAVE:


        break;

    default:
    {
        wchar_t wcKeyPressed;

        if (wcKey >= ASURA_KEYID_NUMPAD0 && wcKey <= ASURA_KEYID_NUMPAD9) {

            wcKeyPressed = wcKey - ASURA_KEYID_NUMPAD0 + L'0';


        } else if ((wcKey >= ASURA_KEYID_SPACE && wcKey < ASURA_KEYID_PAUSE) || wcKey > ASURA_SPECIAL_CHAR_END) {

            wcKeyPressed = wcKey;

        } else {


            return;
        }

        const unsigned int uLen = Asura_StringUtil::GetLength(wszBuffer);

        if (uInputCursorPos >= uMaxChars) {


            uInputCursorPos = 0;
            wszBuffer[uInputCursorPos++] = wcKeyPressed;
            wszBuffer[uInputCursorPos] = L'\0';
        }
        else if (uLen + 2 <= uMaxChars) {

            if (uLen == uInputCursorPos) {

                wszBuffer[uInputCursorPos++] = wcKeyPressed;
                wszBuffer[uInputCursorPos] = L'\0';
            } else {






                for (unsigned int u = uLen + 1; u-- > uInputCursorPos;) {

                    wszBuffer[u + 1] = wszBuffer[u];
                }



                wszBuffer[uInputCursorPos++] = wcKeyPressed;
            }
        }
        break;
    }
    }


}
