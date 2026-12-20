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
    unsigned int GetAnimID() const;
    void SetAnimFileID(unsigned int);
    unsigned int GetAnimFileID() const;
    void SetFlags(int);
    int GetFlags() const;
    void SetTweenDuration(float);
    float GetTweenDuration() const;
    void SetShouldUseStartTime(bool);
    bool ShouldUseStartTime() const;
    void SetStartTime(float);
    float GetStartTime() const;
    void SetShouldUseEndTime(bool);
    bool ShouldUseEndTime() const;
    void SetEndTime(float);
    float GetEndTime() const;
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
};
