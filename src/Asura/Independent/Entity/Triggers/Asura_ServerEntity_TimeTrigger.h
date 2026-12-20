#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"

class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Message;

// pdbx: 0x1F385, 52 bytes, vtable 0x01959500
class Asura_ServerEntity_TimeTrigger : public Asura_ServerEntity_Trigger {
public:
    Asura_ServerEntity_TimeTrigger(unsigned short usClassification, float time, bool bActive);
    Asura_ServerEntity_TimeTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_TimeTrigger();
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void Update();
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    bool IsLooped() const;
    bool IsPaused() const;
    float GetRemainingTime() const;
    float GetElapsedTime() const;
protected:
    virtual bool ShouldTrigger();
    virtual void Reset();
    virtual bool IsTriggered() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    /* 0x0028 */ float Time;
    /* 0x002C */ float m_fTimeRemaining;
    /* 0x0030 */ unsigned int m_uTimeTriggerFlags;
public:
    typedef Asura_ServerEntity_Trigger PARENT;
};
