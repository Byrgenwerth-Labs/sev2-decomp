#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F25, 32 bytes
class Asura_Message_PhysicalObject_ChangeAnimation : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetAnimID(unsigned int);

    void SetAnimFileID(unsigned int);
    unsigned int GetAnimFileID() const;
    void SetFlags(int);

    void SetTweenDuration(float);

    void SetShouldUseStartTime(bool);

    void SetStartTime(float);

    void SetShouldUseEndTime(bool);

    void SetEndTime(float);

private:
    int ConvertOldAnimFlags(int iOldFlags);
    /* 0x0000 */ unsigned int m_uAnimID;
    /* 0x0004 */ unsigned int m_uAnimFileID;
    /* 0x0008 */ int m_iFlags;
    /* 0x000C */ float m_fTweenDuration;
    /* 0x0010 */ unsigned int m_uUseStartTime;
    /* 0x0014 */ float m_fStartTime;
    /* 0x0018 */ unsigned int m_uUseEndTime;
    /* 0x001C */ float m_fEndTime;
public:



















    // match: 0x00E12B20
    unsigned int GetAnimID() const { return m_uAnimID; }


    // match: 0x00E12B60
    int GetFlags() const { return m_iFlags; }
    // match: 0x00E12BA0
    float GetTweenDuration() const { return m_fTweenDuration; }
    // match: 0x00E12BE0
    bool ShouldUseStartTime() const { return m_uUseStartTime > 0; }
    // match: 0x00E12C30
    float GetStartTime() const { return m_fStartTime; }
    // match: 0x00E12C70
    bool ShouldUseEndTime() const { return m_uUseEndTime > 0; }
    // match: 0x00E12CC0
    float GetEndTime() const { return m_fEndTime; }
};
