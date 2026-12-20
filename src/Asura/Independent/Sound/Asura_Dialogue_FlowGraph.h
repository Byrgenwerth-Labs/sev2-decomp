#pragma once

#include "Core/Asura_FlowGraph.h"
#include "Core/Asura_FlowGraph_Nodes.h"
#include "Sound/Asura_Dialogue.h"

class Asura_Chunk_Stream;
class Asura_Message;

// guess: ASURA_DLGG_PRIORITY_BEHAVIOUR: read by 5 modules; narrowest common header (5 readers)
// pdbx: 0x18CBB, 4 bytes
enum ASURA_DLGG_PRIORITY_BEHAVIOUR {
    ASURA_DLGG_PRIORITY_FINISHGRAPH = 0,
    ASURA_DLGG_PRIORITY_WAIT_RESUME = 1,
    ASURA_DLGG_PRIORITY_SKIPLINE = 2,
};

// vtable: 0x0199C6FC
// pdbx: 0x18C48, 52 bytes, vtable 0x0199C6FC
class Asura_FlowGraph_DialogueLineNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0xD5C9C5CE;
    // match: 0x011931B0
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_DialogueLineNode();
    virtual ~Asura_FlowGraph_DialogueLineNode();
    void SetDialogueLine(unsigned int uLine);
protected:
    virtual void OnEnterNode();
    virtual void OnUpdateNode();
    virtual void OnPauseNode(bool bPause);
    virtual void OnExitNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Play(); // vtable +0x30
    virtual void Stop(); // vtable +0x34
    /* 0x0024 */ unsigned int m_uDialogueLine;
    /* 0x0028 */ bool m_bWaitingToPlay;
    /* 0x0029 */ bool m_bIsRetryingPlay;
    /* 0x002A */ bool m_bCompleted;
    /* 0x002C */ float m_fLastPlayAttempt;
    /* 0x0030 */ unsigned int m_uTemplateOverride;
private:
    static const int iCHUNK_VERSION = 3;
};

// vtable: 0x0199C808
// pdbx: 0x18C59, 40 bytes, vtable 0x0199C808
class Asura_FlowGraph_DialogueFlowGraphNode : public Asura_FlowGraph_FlowGraphNode {
public:
    static const unsigned int uTYPE_HASH = 0xCFE5700A;
    // match: 0x01194040
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    // match: 0x01193FE0
    Asura_FlowGraph_DialogueFlowGraphNode() {}
protected:
    virtual Asura_FlowGraph *CreateFlowGraph();
};

// vtable: 0x0199C7FC
// pdbx: 0x18C69, 36 bytes, vtable 0x0199C7FC
class Asura_Dialogue_FlowGraphNodeFactory : public Asura_FlowGraph_DefaultNodeFactory {
public:
    Asura_Dialogue_FlowGraphNodeFactory();
    // match: 0x01193E30
    virtual ~Asura_Dialogue_FlowGraphNodeFactory() {}
    virtual Asura_FlowGraph_Node *CreateNode(const unsigned int uNodeType) const;
};

// vtable: 0x0199C848
// guess: Asura_Dialogue_FlowGraph: out-of-line functions in Asura_Dialogue_FlowGraph.cpp (14)
// pdbx: 0x18CBF, 112 bytes, vtable 0x0199C848
class Asura_Dialogue_FlowGraph : public Asura_FlowGraph {
public:
    Asura_Dialogue_FlowGraph();
    virtual ~Asura_Dialogue_FlowGraph();
    virtual Asura_Dialogue_FlowGraph &operator=(const Asura_Dialogue_FlowGraph &xRHS); // vtable +0x20
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
    virtual void DestroyNode(int iNodeHandle);
    virtual void Clear();
    unsigned int GetDialogueTemplateHash() const;
    void SetDialogueTemplateHash(unsigned int uTemplate);
    Asura_Dialogue_CharacterMappingList &GetCharacterMappings();
    const Asura_Dialogue_CharacterMappingList &GetCharacterMappings() const;
    unsigned char GetPriority() const;
    ASURA_DLGG_PRIORITY_BEHAVIOUR GetPriorityStartBehaviour() const;
    ASURA_DLGG_PRIORITY_BEHAVIOUR GetPriorityInterruptBehaviour() const;
protected:
    /* 0x0058 */ Asura_Dialogue_CharacterMappingList m_xCharMappings;
    /* 0x0060 */ unsigned int m_uDialogueTemplate;
    /* 0x0064 */ unsigned char m_ucPriority;
    /* 0x0068 */ ASURA_DLGG_PRIORITY_BEHAVIOUR m_ePriorityStart;
    /* 0x006C */ ASURA_DLGG_PRIORITY_BEHAVIOUR m_ePriorityInterrupt;
private:
    static const int iCHUNK_VERSION = 1;
    static Asura_Dialogue_FlowGraphNodeFactory s_xDefaultNodeFactory;
};

// guess: Asura_Msg_Dialogue_PlayLine_Graph: read by 2 modules; narrowest common header (5 readers)
// pdbx: 0x1CA39, 20 bytes
class Asura_Msg_Dialogue_PlayLine_Graph {
public:
    /* 0x0000 */ unsigned int m_uLineID;
    /* 0x0004 */ unsigned int m_uSpeaker;
    /* 0x0008 */ unsigned char m_ucPriority;
    /* 0x000C */ unsigned int m_uTemplate;
    /* 0x0010 */ int m_iNotifyFinishedMessageData;
};

// guess: Asura_Msg_Dialogue_StopLine_Graph: read by 2 modules; narrowest common header (5 readers)
// pdbx: 0x1CA3B, 4 bytes
class Asura_Msg_Dialogue_StopLine_Graph {
public:
    /* 0x0000 */ unsigned int m_uLineID;
};
