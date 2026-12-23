#pragma once

#include "Core/Asura_Maths.h"
#include "Input/Asura_Input.h"
const float fASURA_CONTROLLER_INPUT_MAX = 1.0f;


















// vtable: 0x019728F4
class Asura_Controller {
public:
    Asura_Controller(unsigned int uControllerIndex, unsigned int uNumKeys, unsigned int uPlatformType);
    virtual ~Asura_Controller();
    void Update();



    // match: 0x00FF0CB0
    virtual void Reset() { }
    // match: 0x00FFF030
    unsigned int GetPlatformControllerType() const { return m_uPlatformControllerType; }
    // match: 0x00FF17C0
    unsigned int GetNumKeys() const { return m_uNumKeys; }
    // match: 0x00FF0CF0
    virtual bool IsStandardPad() const { return false; }
    virtual const char *GetDebugButtonName(unsigned int uIndex) const;
    virtual void GetDebugKeyPos(unsigned int uIndex, Asura_Vector_2 &xPos) const;

    // match: 0x00FF0D30
    virtual bool IsActive() const { return true; }


    // match: 0x00FF14D0
    float GetKeyValue(unsigned int uIndex) const
    {
        ASURA_ASSERT(uIndex < m_uNumKeys, "Key index out of range");
        return uIndex < m_uNumKeys ? m_pfCurrentKeys[uIndex] : 0.0f;
    }
    // match: 0x00FFF7D0
    bool IsKeyPressed(unsigned int uIndex) const
    {
        return GetKeyValue(uIndex) > GetDeadZoneForKey(uIndex);
    }



    // match: 0x00FFFAB0
    float GetPrevKeyValue(unsigned int uIndex) const
    {
        ASURA_ASSERT(uIndex < m_uNumKeys, "Key index out of range");
        return uIndex < m_uNumKeys ? m_pfPreviousKeys[uIndex] : 0.0f;
    }
    // match: 0x00FFFA00
    bool WasKeyPressed(unsigned int uIndex) const
    {
        return GetPrevKeyValue(uIndex) > GetDeadZoneForKey(uIndex);
    }


    // match: 0x00FFF960
    bool IsDebouncedKeyPressed(unsigned int uIndex) const
    {
        return IsKeyPressed(uIndex) && !WasKeyPressed(uIndex);
    }
    // match: 0x00FFFC80
    bool IsDebouncedKeyNotPressed(unsigned int uIndex) const
    {
        return !IsKeyPressed(uIndex) && WasKeyPressed(uIndex);
    }





    // match: 0x00FF1450
    float GetAxisValue(unsigned int uPositiveIndex, unsigned int uNegativeIndex) const
    {
        return GetKeyValue(uPositiveIndex) - GetKeyValue(uNegativeIndex);
    }

    float GetRelatedAxisValue(unsigned int uBaseAxis) const;
    // match: 0x00FF0D70
    virtual bool GetRelatedAxisPair(unsigned int uBaseAxis, unsigned int &uPosRelative, unsigned int &uNegRelative) const { return false; }
    // match: 0x00FF0DB0
    virtual float GetDeadZoneForKey(unsigned int uIndex) const { return 0.0f; }
    virtual bool HasAnyKeyBeenPressed(bool bShouldIncludeAxes) const;
    virtual bool DebouncedHasAnyKeyBeenPressed(bool bShouldIncludeAxes) const;



    // match: 0x00FF0DF0
    virtual bool IsAxis(unsigned int uKeyIndex) const { return false; }
protected:
    // match: 0x00FF0E30
    virtual void Internal_Update() { }
    // match: 0x00FF0E70
    virtual void Platform_Update() { }
    // match: 0x00FF1B60
    void SetKeyValue(unsigned int uKeyIndex, float fValue) {
        ASURA_ASSERT(uKeyIndex < m_uNumKeys, "Key index out of range");
        ASURA_ASSERT(0.f <= fValue && fValue <= fASURA_CONTROLLER_INPUT_MAX, "Key value out of range");
        m_pfCurrentKeys[uKeyIndex] = fValue;
    }

    void SetAxisValues(unsigned int, unsigned int, float);
    void SetDpadValues(float fUp, float fDown, float fLeft, float fRight);

    unsigned int m_uControllerIndex;
    unsigned int m_uNumKeys;
    unsigned int m_uPlatformControllerType;
    float *m_pfCurrentKeys;
    float *m_pfPreviousKeys;
};
