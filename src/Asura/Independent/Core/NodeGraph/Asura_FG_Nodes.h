#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Any_Expression.h"
#include "Core/NodeGraph/Asura_FlowGraph_WIP.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_ConstIterator_RandomAccess;
template <typename T> class Asura_Iterator_RandomAccess;
class Asura_Message;
template <typename T1, typename T2> class Asura_Pair;

// pdbx: 0x206C1, 60 bytes, vtable 0x0193C9C0
class Asura_FG_StartNode : public Asura_FG_Node {
public:
    static const unsigned int uTYPE_HASH = 0x81217164u;
    // match: 0x00D16840
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_StartNode();
    virtual ~Asura_FG_StartNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const int iCHUNK_VERSION = 0;
};

// pdbx: 0x206D3, 60 bytes, vtable 0x0193CA54
class Asura_FG_EndNode : public Asura_FG_Node {
public:
    static const unsigned int uTYPE_HASH = 0xA03F515Du;
    // match: 0x00D16C30
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_EndNode();
    virtual ~Asura_FG_EndNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00D16C70
    virtual unsigned int GetMaxOutputs() const { return 0u; }
private:
    static const int iCHUNK_VERSION = 0;
};

// pdbx: 0x206E8, 64 bytes, vtable 0x0193CA88
class Asura_FG_FlowGraphNode : public Asura_FG_Node {
public:
    static const unsigned int uTYPE_HASH = 0x1E8A8AE2u;
    // match: 0x00D16F80
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_FlowGraphNode();
    virtual ~Asura_FG_FlowGraphNode();
    virtual void OnEnterNode();
    virtual void OnUpdateNode();
    virtual void OnExitNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual Asura_FlowGraph_WIP *GetNestedGraph() const;
protected:
    virtual Asura_FlowGraph_WIP *CreateFlowGraph(); // vtable +0x2C
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    /* 0x003C */ Asura_FlowGraph_WIP *m_pxChildFlowGraph;
private:
    static const int iCHUNK_VERSION = 0;
};

// pdbx: 0x206FA, 60 bytes, vtable 0x0193CAC4
class Asura_FG_GuideNode : public Asura_FG_Node {
public:
    static const unsigned int uTYPE_HASH = 0xD23ECD83u;
    // match: 0x00D17730
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_GuideNode();
    virtual ~Asura_FG_GuideNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    static const int iCHUNK_VERSION = 0;
};

// pdbx: 0x2070C, 72 bytes, vtable 0x0193CAF8
class Asura_FG_PauseNode : public Asura_FG_Node {
public:
    static const unsigned int uTYPE_HASH = 0x317BE8F8u;
    // match: 0x00D17AC0
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_PauseNode();
    virtual ~Asura_FG_PauseNode();
    virtual void OnEnterNode();
    virtual void OnUpdateNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    /* 0x003C */ float m_fStartTime;
    /* 0x0040 */ float m_fPauseDuration;
    /* 0x0044 */ bool m_bUseGameTimescale;
    /* 0x0045 */ bool m_bPauseIndefinite;
private:
    static const int iCHUNK_VERSION = 0;
};

// pdbx: 0x20722, 76 bytes, vtable 0x0193CB2C
class Asura_FG_RandomNode : public Asura_FG_Node {
public:
    static const unsigned int uTYPE_HASH = 0x06F07945u;
    // match: 0x00D17FD0
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_RandomNode();
    virtual ~Asura_FG_RandomNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00D18010
    virtual unsigned int GetMaxOutputs() const { return 16u; }
protected:
    float CalcTotalWeight() const;
public:
    typedef Asura_Collection_Vector<Asura_Pair<int,float> > OutputWeightCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > > OutputWeightIter;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > > OutputWeightConstIter;
private:
    /* 0x003C */ Asura_Collection_Vector<Asura_Pair<int,float> > m_xOutputWeights;
    static const int iCURRENT_CHUNK_VERSION = 0;
};

// pdbx: 0x20773, 64 bytes, vtable 0x0193CBB8
class Asura_FG_SendMsgNode : public Asura_FG_Node {
public:
    static const unsigned int uTYPE_HASH = 0xC5FE277Fu;
    // match: 0x00D18790
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_SendMsgNode();
    virtual ~Asura_FG_SendMsgNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    /* 0x003C */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
private:
    static const int iCHUNK_VERSION = 0;
};

// pdbx: 0x20785, 72 bytes, vtable 0x0193CBEC
class Asura_FG_BranchNode : public Asura_FG_Node {
public:
    static const unsigned int uTYPE_HASH = 0x50B332A4u;
    // match: 0x00D18B70
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_BranchNode();
    virtual ~Asura_FG_BranchNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00D18BB0
    virtual unsigned int GetMaxOutputs() const { return 2u; }
protected:
    /* 0x003C */ Asura_Any_Expression m_xCondition;
    /* 0x0040 */ int m_iTrueOutputHandle;
    /* 0x0044 */ int m_iFalseOutputHandle;
private:
    static const int iCHUNK_VERSION = 0;
};

// pdbx: 0x20797, 64 bytes, vtable 0x0193CC20
class Asura_FG_AssignNode : public Asura_FG_Node {
public:
    static const unsigned int uTYPE_HASH = 0x3D2C1F71u;
    // match: 0x00D19150
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_AssignNode();
    virtual ~Asura_FG_AssignNode();
    virtual void OnEnterNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    /* 0x003C */ Asura_Any_Expression m_xExpression;
private:
    static const int iCHUNK_VERSION = 0;
};

// pdbx: 0x207AB, 80 bytes, vtable 0x0193CC54
class Asura_FG_SwitchNode : public Asura_FG_Node {
public:
    struct ConditionOutput {
        /* 0x0000 */ int m_iOutputHandle;
        /* 0x0004 */ Asura_Any_Expression m_xCondition;
        bool operator==(const Asura_FG_SwitchNode::ConditionOutput &) const;
    };
    static const unsigned int uTYPE_HASH = 0xEB58AB36u;
    // match: 0x00D19DD0
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }
    Asura_FG_SwitchNode();
    virtual ~Asura_FG_SwitchNode();
    virtual void OnEnterNode();
    virtual void OnUpdateNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00D19E10
    virtual unsigned int GetMaxOutputs() const { return 16u; }
private:
    /* 0x003C */ Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> m_xConditionOutputs;
    /* 0x004C */ bool m_bUseDefault;
    static const int iCHUNK_VERSION = 0;
};
