#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Dialogue_FlowGraph;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;

// guess: Asura_ServerEntity_DialogueGraph: out-of-line functions in Asura_ServerEntity_DialogueGraph.cpp (17)
// pdbx: 0x18C8C, 44 bytes, vtable 0x01955938
class Asura_ServerEntity_DialogueGraph : public Asura_ServerEntity_Activatable {
public:
    virtual void Update();
    Asura_ServerEntity_DialogueGraph(unsigned short usClassification);
    Asura_ServerEntity_DialogueGraph(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_DialogueGraph();
    bool IsExecuting() const;
    bool IsPaused() const;
    bool IsFinished() const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData) const;
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_ServerEntity_DialogueGraph *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_DialogueGraph> *GetList();
    const Asura_Dialogue_FlowGraph *GetDialogueFlowgraph() const;
protected:
    virtual void OnTrigger();
    virtual void OnUnTrigger();
    virtual bool IsTriggered(); // vtable +0x90
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    /* 0x0028 */ Asura_Dialogue_FlowGraph *m_pxFlowGraph;
private:
    static const int iCHUNK_VERSION = 0;
    void Constructor();
public:
    typedef Asura_ServerEntity_Activatable PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_DialogueGraph> s_xList;
};
