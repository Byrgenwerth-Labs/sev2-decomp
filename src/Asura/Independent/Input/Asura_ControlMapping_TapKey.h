#pragma once

#include "Input/Asura_ControlMapping.h"











































// vtable: 0x0197397C
class Asura_ControlMapping_TapKey : public Asura_ControlMapping {
    Asura_ControlMapping_TapKey(const Asura_ControlMapping_TapKey &);
    Asura_ControlMapping_TapKey();

public:
    Asura_ControlMapping_TapKey(const Asura_ControlMappingSetup &);
    virtual void ResetValue();
    virtual void UpdateValue(const bool, float &);

    // match: 0x00FFE030
    virtual int GetControlID() const { return m_iKeyID; }

    // match: 0x00FFE070
    virtual ASURA_CONTROL_MAPPING_TYPES GetType() const { return ASURA_CONTROL_MAPPING_KEY_TAP; }

    static void SetPressedThreshold(const float);
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);

    enum State {
        INACTIVE = 0,
        PRESSING = 1,
        RELEASING = 2,
        MAX_STATES = 3
    };

protected:
    int m_iKeyID;
    unsigned int m_uNumTaps;
    Asura_ControlMapping::KeyHoldType m_eHoldType;
    float m_fMaxPressDuration;
    float m_fMaxReleaseDuration;
    State m_eState;
    unsigned int m_uCurrentNumTaps;
    float m_fCurrentDuration;
    static float s_fPressedThreshold;
    typedef Asura_ControlMapping PARENT;

private:
    Asura_ControlMapping_TapKey &operator=(const Asura_ControlMapping_TapKey &);
};
