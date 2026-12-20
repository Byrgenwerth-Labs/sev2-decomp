#pragma once

#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
struct Asura_TimelineTrigger_MessageBlock;

// pdbx: 0x1DFEA, 60 bytes, vtable 0x01959370
class Asura_ServerEntity_TimelineTrigger : public Asura_ServerEntity_Activatable {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1001,
    };
    Asura_ServerEntity_TimelineTrigger(unsigned short usClassification);
    Asura_ServerEntity_TimelineTrigger(unsigned short usClassification, const unsigned int uGuid);
    virtual ~Asura_ServerEntity_TimelineTrigger();
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00E8D550
    bool IsLooped() const { return static_cast<bool>(m_uTimelineTriggerFlags & 1); }
    // match: 0x00E8D1F0
    bool IsPaused() const { return (m_uTimelineTriggerFlags & 2) ? true : false; }
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    unsigned int GetNumberOfMessageBlocks() const;
    void SetNumberOfMessageBlock(unsigned int);
    const Asura_TimelineTrigger_MessageBlock *GetMessageBlocks() const;
    Asura_TimelineTrigger_MessageBlock *GetMessageBlocks();
    static void CreateFromChunkStream(const unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(const unsigned int uGuid);
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void SetTimer(float fTimer);
    void SetTriggerTime(unsigned int uOutput, float fTime);
    void TriggerMessages(float fStartTime, float fEndTime);
    float GetMaxTriggerTime() const;
    // match: 0x00E8CE90
    void InvalidateMaxTriggerTime() { m_fMaxTriggerTime = -1.0f; }
    /* 0x0028 */ unsigned int m_uNumberOfMessageBlocks;
    /* 0x002C */ Asura_TimelineTrigger_MessageBlock *m_pxMessageBlocks;
    /* 0x0030 */ float m_fTimer;
    /* 0x0034 */ unsigned int m_uTimelineTriggerFlags;
    /* 0x0038 */ mutable float m_fMaxTriggerTime;
public:
    static Asura_ServerEntity_TimelineTrigger *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_TimelineTrigger> *GetList();
private:
    static Asura_Hashed_List<Asura_ServerEntity_TimelineTrigger> s_xList;
public:
    typedef Asura_ServerEntity_Activatable PARENT;
};

// guess: Asura_TimelineTrigger_MessageBlock: out-of-line functions in Asura_ServerEntity_TimelineTrigger.cpp (1)
// pdbx: 0x1DFEF, 12 bytes
struct Asura_TimelineTrigger_MessageBlock {
    void SetDefaultValues();
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ float m_fTime;
    /* 0x0008 */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
    union {
        /* 0x000A */ unsigned short m_usFlags;
        struct {
            /* 0x000A:0 */ unsigned short m_bActive : 1;
            /* 0x000A:1 */ unsigned short m_usSpareBits : 15;
        };
    };
};
