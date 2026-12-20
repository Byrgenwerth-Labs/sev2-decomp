#pragma once

#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Any_Expression.h"
#include "Core/Asura_FlowGraph.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"

class Asura_Chunk_Stream;
class Asura_Message;

// vtable: 0x01932B78
// pdbx: 0x18AC5, 36 bytes, vtable 0x01932B78
class Asura_FlowGraph_NodeFactory {
public:
    Asura_FlowGraph_NodeFactory();
    // match: 0x00C9B580
    virtual ~Asura_FlowGraph_NodeFactory() {} // vtable +0x00
    void AddSupportedType(const unsigned int uNodeType);
    void RemoveSupportedType(const unsigned int uNodeType);
    virtual Asura_FlowGraph_Node *CreateNode(const unsigned int uNodeType) const; // vtable +0x04
protected:
    /* 0x0004 */ Asura_Collection_LinkedList<unsigned int> m_xSupportedNodeTypes;
};

// vtable: 0x01932B6C
// pdbx: 0x18B65, 36 bytes, vtable 0x01932B6C
class Asura_FlowGraph_DefaultNodeFactory : public Asura_FlowGraph_NodeFactory {
public:
    Asura_FlowGraph_DefaultNodeFactory();
    // match: 0x00C9B520
    virtual ~Asura_FlowGraph_DefaultNodeFactory() {}
    virtual Asura_FlowGraph_Node *CreateNode(const unsigned int uNodeType) const;
};

// vtable: 0x01932C18
// pdbx: 0x18B7F, 36 bytes, vtable 0x01932C18
class Asura_FlowGraph_StartNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0x81217164;
    // match: 0x00C9BFE0
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_StartNode();
    virtual ~Asura_FlowGraph_StartNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
private:
    static const int iCHUNK_VERSION = 0;
};

// vtable: 0x01932C84
// pdbx: 0x18B91, 36 bytes, vtable 0x01932C84
class Asura_FlowGraph_EndNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0xA03F515D;
    // match: 0x00C9C340
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_EndNode();
    virtual ~Asura_FlowGraph_EndNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x00C9C380
    virtual unsigned int GetMaxOutputs() const { return 0; }
private:
    static const int iCHUNK_VERSION = 0;
};

// vtable: 0x01932CC0
// pdbx: 0x18BA5, 40 bytes, vtable 0x01932CC0
class Asura_FlowGraph_FlowGraphNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0x1E8A8AE2;
    // match: 0x00C9C690
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_FlowGraphNode();
    virtual ~Asura_FlowGraph_FlowGraphNode();
    virtual void OnEnterNode();
    virtual void OnUpdateNode();
    virtual void OnExitNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
protected:
    virtual Asura_FlowGraph *CreateFlowGraph(); // vtable +0x30
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    /* 0x0024 */ Asura_FlowGraph *m_pxChildFlowGraph;
private:
    static const int iCHUNK_VERSION = 0;
};

// vtable: 0x01932D30
// pdbx: 0x18BB7, 36 bytes, vtable 0x01932D30
class Asura_FlowGraph_GuideNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0xD23ECD83;
    // match: 0x00C9CE10
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_GuideNode();
    virtual ~Asura_FlowGraph_GuideNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
protected:
    static const int iCHUNK_VERSION = 0;
};

// vtable: 0x01932DBC
// pdbx: 0x18BC9, 48 bytes, vtable 0x01932DBC
class Asura_FlowGraph_PauseNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0x317BE8F8;
    // match: 0x00C9D1A0
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_PauseNode();
    virtual ~Asura_FlowGraph_PauseNode();
    virtual void OnEnterNode();
    virtual void OnUpdateNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
protected:
    /* 0x0024 */ float m_fStartTime;
    /* 0x0028 */ float m_fPauseDuration;
    /* 0x002C */ bool m_bUseGameTimescale;
    /* 0x002D */ bool m_bPauseIndefinite;
private:
    static const int iCHUNK_VERSION = 0;
};

// vtable: 0x01932DF8
// pdbx: 0x18BDC, 52 bytes, vtable 0x01932DF8
class Asura_FlowGraph_RandomNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0x06F07945;
    // match: 0x00C9D720
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_RandomNode();
    virtual ~Asura_FlowGraph_RandomNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x00C9D760
    virtual unsigned int GetMaxOutputs() const { return 16; }
protected:
    float CalcTotalWeight() const;
private:
    /* 0x0024 */ Asura_Collection_Vector<float> m_xOutputWeights;
    static const int iCURRENT_CHUNK_VERSION = 0;
};

// vtable: 0x01932EAC
// pdbx: 0x18BEE, 40 bytes, vtable 0x01932EAC
class Asura_FlowGraph_SendMsgNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0xC5FE277F;
    // match: 0x00C9DE70
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_SendMsgNode();
    virtual ~Asura_FlowGraph_SendMsgNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
protected:
    /* 0x0024 */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
private:
    static const int iCHUNK_VERSION = 0;
};

// vtable: 0x01932F1C
// pdbx: 0x18C00, 44 bytes, vtable 0x01932F1C
class Asura_FlowGraph_BranchNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0x50B332A4;
    // match: 0x00C9E250
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_BranchNode();
    virtual ~Asura_FlowGraph_BranchNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x00C9E290
    virtual unsigned int GetMaxOutputs() const { return 2; }
protected:
    /* 0x0024 */ Asura_Any_Expression m_xCondition;
    /* 0x0028 */ bool m_bTrueIsFirstOutput;
private:
    static const int iCHUNK_VERSION = 0;
};

// vtable: 0x01932F58
// pdbx: 0x18C12, 40 bytes, vtable 0x01932F58
class Asura_FlowGraph_AssignNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH = 0x3D2C1F71;
    // match: 0x00C9E860
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_AssignNode();
    virtual ~Asura_FlowGraph_AssignNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
protected:
    /* 0x0024 */ Asura_Any_Expression m_xExpression;
private:
    static const int iCHUNK_VERSION = 0;
};

// vtable: 0x01932FC0
// pdbx: 0x18C26, 44 bytes, vtable 0x01932FC0
class Asura_FlowGraph_SwitchNode : public Asura_FlowGraph_Node {
public:
    class ConditionOutput {
    public:
        /* 0x0000 */ Asura_Any_Expression m_xCondition;
        /* 0x0004 */ int m_iOutputHandle;
    };
    static const unsigned int uTYPE_HASH = 0xEB58AB36;
    // match: 0x00C9F570
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FlowGraph_SwitchNode();
    virtual ~Asura_FlowGraph_SwitchNode();
    virtual void OnEnterNode();
    virtual void OnUpdateNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x00C9F5B0
    virtual unsigned int GetMaxOutputs() const { return 16; }
private:
    /* 0x0024 */ Asura_FlowGraph_SwitchNode::ConditionOutput *m_pxConditionOutputs;
    /* 0x0028 */ bool m_bUseDefault;
    static const int iCHUNK_VERSION = 0;
};
