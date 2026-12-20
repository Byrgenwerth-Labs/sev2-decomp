#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
class Asura_FlowGraph;
class Asura_Message;
class Asura_String;

// pdbx: 0x18CD8, 60 bytes, vtable 0x0195A620
class Asura_ServerEntity_FlowGraphBlock : public Asura_ServerEntity_Activatable {
public:
    typedef Asura_ServerEntity_Activatable PARENT;
    Asura_ServerEntity_FlowGraphBlock(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_FlowGraphBlock();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    // match: 0x00E9ABC0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    static Asura_Entity *Create(const unsigned int uGuid);
protected:
    virtual void OnTrigger();
    virtual void OnUnTrigger();
    virtual bool IsTriggered(); // vtable +0x90
private:
    /* 0x0028 */ Asura_FlowGraph *m_pxFlowGraph;
    /* 0x002C */ unsigned int m_uNumInputs;
    /* 0x0030 */ unsigned int *m_puInputHashIDs;
    /* 0x0034 */ bool *m_pbInputStates;
    /* 0x0038 */ Asura_String *m_pxInputNames;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
