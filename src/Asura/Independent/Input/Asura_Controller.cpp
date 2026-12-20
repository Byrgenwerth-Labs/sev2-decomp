#include "Input/Asura_Controller.h"
#include "Input/Asura_Input.h"




















// match: 0x00FF0B40
Asura_Controller::Asura_Controller(unsigned int uControllerIndex, unsigned int uNumKeys, unsigned int uPlatformType)
    : m_uControllerIndex(uControllerIndex),
      m_uNumKeys(uNumKeys),
      m_uPlatformControllerType(uPlatformType)
{
    m_pfCurrentKeys = new(__FILE__, __LINE__, 0) float[uNumKeys];
    m_pfPreviousKeys = new(__FILE__, __LINE__, 0) float[uNumKeys];
    Asura_Mem::Set(m_pfCurrentKeys, 0, uNumKeys * sizeof(float));
    Asura_Mem::Set(m_pfPreviousKeys, 0, uNumKeys * sizeof(float));
    Asura_Input::RegisterController(m_uControllerIndex, this);
}
// match: 0x00FF0F20
Asura_Controller::~Asura_Controller()
{

    delete[] m_pfCurrentKeys;
    delete[] m_pfPreviousKeys;
    Asura_Input::UnregisterController(m_uControllerIndex);
}
// match: 0x00FF0FD0
void Asura_Controller::Update()
{


    Asura_Mem::Copy(m_pfPreviousKeys, m_pfCurrentKeys, m_uNumKeys * sizeof(float));


    Internal_Update();
    Platform_Update();







}
// match: 0x00FF1080
bool Asura_Controller::HasAnyKeyBeenPressed(bool bShouldIncludeAxes) const
{
    if (IsActive()) {

        for (unsigned int uKey = 0; uKey < m_uNumKeys; ++uKey) {

            if (bShouldIncludeAxes || !IsAxis(uKey)) {

                if (m_pfCurrentKeys[uKey] > GetDeadZoneForKey(uKey)) {

                    return true;
                }
            }
        }
    }
    return false;
}
// match: 0x00FF1190
bool Asura_Controller::DebouncedHasAnyKeyBeenPressed(bool bShouldIncludeAxes) const
{
    if (IsActive()) {

        for (unsigned int uKey = 0; uKey < m_uNumKeys; ++uKey) {

            if (bShouldIncludeAxes || !IsAxis(uKey)) {

                if (m_pfCurrentKeys[uKey] > GetDeadZoneForKey(uKey) && !(m_pfPreviousKeys[uKey] > GetDeadZoneForKey(uKey))) {

                    return true;
                }
            }
        }
    }
    return false;
}
// match: 0x00FF12E0
float Asura_Controller::GetRelatedAxisValue(unsigned int uBaseAxis) const
{
    unsigned int uPositiveAxis = 0;
    unsigned int uNegativeAxis = 0;
    if (GetRelatedAxisPair(uBaseAxis, uPositiveAxis, uNegativeAxis)) {

        return GetAxisValue(uPositiveAxis, uNegativeAxis);
    }
    ASURA_ASSERT(0, "Axis has no relative - check control config");
    return 0.0f;
}

// match: 0x00FF15C0
const char *Asura_Controller::GetDebugButtonName(unsigned int uIndex) const
{
    ASURA_ASSERT(false, "Debug overlay not implemented for this controller");

    static char ls_acTemp[3];
    Asura_PrintfToBfr(ls_acTemp, "%02u", sizeof(ls_acTemp), true, uIndex);
    return ls_acTemp;
}
// match: 0x00FF1690
void Asura_Controller::GetDebugKeyPos(unsigned int uIndex, Asura_Vector_2 &xPos) const {
    ASURA_ASSERT(false, "Debug overlay not implemented for this controller");

    float fX = static_cast<float>(uIndex) / static_cast<float>(GetNumKeys());
    xPos.x = fX - 0.45f;
    xPos.y = 0.0f;
}

// match: 0x00FF1800
void Asura_Controller::SetDpadValues(float fUp, float fDown, float fLeft, float fRight)
{
    ASURA_ASSERT(IsStandardPad(), "Asura_Controller::SetDpadValues - Function only for controllers that use standard pad enum");

    if (Asura_Input::GetRemoveDpadDiagonals()) {

        SetKeyValue(ASURA_PAD_INPUT_UP, 0.0f);
        SetKeyValue(ASURA_PAD_INPUT_DOWN, 0.0f);
        SetKeyValue(ASURA_PAD_INPUT_LEFT, 0.0f);
        SetKeyValue(ASURA_PAD_INPUT_RIGHT, 0.0f);
        // The original tests the current values immediately after clearing them.
        if (GetKeyValue(ASURA_PAD_INPUT_LEFT) != 0.0f) {

            SetKeyValue(ASURA_PAD_INPUT_LEFT, fLeft);

        } else if (GetKeyValue(ASURA_PAD_INPUT_RIGHT) != 0.0f) {

            SetKeyValue(ASURA_PAD_INPUT_RIGHT, fRight);

        } else if (GetKeyValue(ASURA_PAD_INPUT_UP) != 0.0f) {

            SetKeyValue(ASURA_PAD_INPUT_UP, fUp);

        } else if (GetKeyValue(ASURA_PAD_INPUT_DOWN) != 0.0f) {

            SetKeyValue(ASURA_PAD_INPUT_DOWN, fDown);

        } else if (fLeft != 0.0f) {

            SetKeyValue(ASURA_PAD_INPUT_LEFT, fLeft);

        } else if (fRight != 0.0f) {

            SetKeyValue(ASURA_PAD_INPUT_RIGHT, fRight);

        } else if (fUp != 0.0f) {

            SetKeyValue(ASURA_PAD_INPUT_UP, fUp);

        } else if (fDown != 0.0f) {

            SetKeyValue(ASURA_PAD_INPUT_DOWN, fDown);

        }
    } else {

        SetKeyValue(ASURA_PAD_INPUT_UP, fUp);
        SetKeyValue(ASURA_PAD_INPUT_DOWN, fDown);
        SetKeyValue(ASURA_PAD_INPUT_LEFT, fLeft);
        SetKeyValue(ASURA_PAD_INPUT_RIGHT, fRight);
    }
}
