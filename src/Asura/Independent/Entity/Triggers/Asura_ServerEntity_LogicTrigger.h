#pragma once

#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;

// guess: Asura_LogicTriggerInput: out-of-line functions in Asura_ServerEntity_LogicTrigger.cpp (1)
// pdbx: 0x1E0C0, 8 bytes
struct Asura_LogicTriggerInput {
    void SetDefaultValues();
    /* 0x0000 */ unsigned int m_uHashID;
    union {
        /* 0x0004 */ unsigned int m_uFlags;
        struct {
            /* 0x0004:0 */ unsigned int m_bActive : 1;
            /* 0x0004:1 */ unsigned int m_uSpareBits : 31;
        };
    };
};

// pdbx: 0x1E0BC, 60 bytes, vtable 0x01958450
class Asura_ServerEntity_LogicTrigger : public Asura_ServerEntity_Activatable {
public:
    enum {
        MESSAGE_BLOCK_ON = 0,
        MESSAGE_BLOCK_OFF = 1,
        NUM_MESSAGE_BLOCKS = 2,
    };
    typedef Asura_ServerEntity_Activatable PARENT;
    Asura_ServerEntity_LogicTrigger(unsigned short usClassification);
    Asura_ServerEntity_LogicTrigger(unsigned short usClassification, unsigned int uGuid);
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual ~Asura_ServerEntity_LogicTrigger();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    unsigned int GetNumberOfInputs() const;
protected:
    bool EvaluateState() const;
public:
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    /* 0x0028 */ unsigned int m_uNumberOfInputs;
    /* 0x002C */ Asura_LogicTriggerInput *m_pxInputs;
    /* 0x0030 */ unsigned int m_uType;
    /* 0x0034 */ Asura_Entity_StaticMessageBlock m_xMessageBlockOn;
    /* 0x0036 */ Asura_Entity_StaticMessageBlock m_xMessageBlockOff;
    /* 0x0038 */ unsigned int m_uLogicFlags;
public:
    static Asura_ServerEntity_LogicTrigger *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_LogicTrigger> *GetList();
private:
    static Asura_Hashed_List<Asura_ServerEntity_LogicTrigger> s_xList;


public:
    // match: 0x00D78EF0
    static Asura_Entity *Create(unsigned int uGuid) { return new Asura_ServerEntity_LogicTrigger(AsuraEntityClass_LogicTrigger, uGuid); }
};
