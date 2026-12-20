#pragma once

#include "Input/Asura_ControlMapping.h"









































// vtable: 0x019737D0
class Asura_ControlMapping_HoldKey : public Asura_ControlMapping {
public:
    enum RampType {
        NO_RAMPING = 0,
        LINEAR_RAMPING = 1,
        KEY_SCALED_NO_RAMPING = 2,
        KEY_SCALED_LINEAR_RAMPING = 3,
        MAX_RAMP_TYPES = 4
    };
    Asura_ControlMapping_HoldKey(const Asura_ControlMappingSetup &);
private:
    Asura_ControlMapping_HoldKey();
    Asura_ControlMapping_HoldKey(const Asura_ControlMapping_HoldKey &);
public:
    Asura_ControlMapping::KeyHoldType GetHoldType() const;
    virtual void ResetValue();
    virtual void UpdateValue(const bool, float &);
    // match: 0x00FFCA80
    virtual int GetControlID() const { return m_iKeyID; }

    // match: 0x00FFCAC0
    virtual ASURA_CONTROL_MAPPING_TYPES GetType() const { return ASURA_CONTROL_MAPPING_KEY_HOLD; }
    static void SetPressedThreshold(const float);
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    typedef Asura_ControlMapping PARENT;
private:
    int m_iKeyID;
    float m_fMinDuration;
    float m_fValueToReport;
    Asura_ControlMapping::KeyHoldType m_eHoldType;
    Asura_ControlMapping_HoldKey::RampType m_eRampType;
    float m_fCurrentDuration;
    static float s_fPressedThreshold;
    Asura_ControlMapping_HoldKey &operator=(const Asura_ControlMapping_HoldKey &);
};
