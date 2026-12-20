#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23E8A, 12 bytes
class Asura_Message_SetNewFSFX : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x00F532A0
    void SetFSFXHashID(unsigned int uFSFXHashID) { m_uFSFXHashID = uFSFXHashID; }
    unsigned int GetFSFXHashID() const;
    // match: 0x00F532F0
    void SetValue(float fValue) { m_fValue = fValue; }
    float GetValue() const;
    void SetTime(float);
    float GetTime() const;
private:
    /* 0x0000 */ unsigned int m_uFSFXHashID;
    /* 0x0004 */ float m_fValue;
    /* 0x0008 */ float m_fTime;
public:
};
