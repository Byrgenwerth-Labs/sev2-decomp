#pragma once

#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_CountedTrigger_MessageBlock;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
class Asura_Message;

// pdbx: 0x1E15E, 52 bytes, vtable 0x01957860
class Asura_ServerEntity_CountedTrigger : public Asura_ServerEntity_Trigger {
public:
    typedef Asura_ServerEntity_Trigger PARENT;
    Asura_ServerEntity_CountedTrigger(unsigned short usClassification, bool bInitiallyActive);
    Asura_ServerEntity_CountedTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_CountedTrigger();
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    // match: 0x00DC8A10
    int GetCount() const { return m_iCounter; }
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(const unsigned int uGuid);
protected:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00E7B400
    virtual bool ShouldTrigger() { return false; }
    virtual void OnTrigger();
    virtual void OnUnTrigger();
    void TriggerMessages(int iOldCounter, int iNewCounter);
    void SetTriggerCount(unsigned int uOutput, int iTriggerCount);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0028 */ int m_iCounter;
    /* 0x002C */ unsigned int m_uNumberOfMessageBlocks;
    /* 0x0030 */ Asura_CountedTrigger_MessageBlock *m_pxMessageBlocks;
};

// guess: Asura_CountedTrigger_MessageBlock: out-of-line functions in Asura_ServerEntity_CountedTrigger.cpp (1)
// pdbx: 0x1E163, 12 bytes
class Asura_CountedTrigger_MessageBlock {
public:
    void SetDefaultValues();
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ int m_iTriggerCount;
    /* 0x0008 */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
    union {
        /* 0x000A */ unsigned short m_usFlags;
        struct {
            /* 0x000A:0 */ unsigned short m_bActive : 1;
            /* 0x000A:1 */ unsigned short m_bRetriggerable : 1;
        };
    };
};
