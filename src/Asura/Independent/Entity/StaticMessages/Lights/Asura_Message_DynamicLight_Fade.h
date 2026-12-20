#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F31, 28 bytes
class Asura_Message_DynamicLight_Fade : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetTargetRedValue(float fRedValue);
    float GetTargetRedValue() const;
    void SetTargetGreenValue(float fGreenValue);
    float GetTargetGreenValue() const;
    void SetTargetBlueValue(float fBlueValue);
    float GetTargetBlueValue() const;
    void SetTargetRangeValue(float fTargetRange);
    float GetTargetRangeValue() const;
    void SetTargetIntensityValue(float fTargetIntensity);
    float GetTargetIntensityValue() const;
    void SetDuration(float fDuration);
    float GetDuration() const;
    void SetFlags(unsigned int uFlags);
    unsigned int GetFlags() const;
private:
    /* 0x0000 */ float m_fTargetR;
    /* 0x0004 */ float m_fTargetG;
    /* 0x0008 */ float m_fTargetB;
    /* 0x000C */ float m_fTargetRange;
    /* 0x0010 */ float m_fTargetIntensity;
    /* 0x0014 */ float m_fDuration;
    /* 0x0018 */ unsigned int m_uFlags;
public:
};
