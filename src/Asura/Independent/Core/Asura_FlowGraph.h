#pragma once

#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Blackboard/Asura_Blackboard.h"
class Asura_Blackboard;
class Asura_Chunk_Stream;
class Asura_FlowGraph_Comment;
class Asura_FlowGraph_DefaultNodeFactory;
class Asura_FlowGraph_Node;
class Asura_FlowGraph_NodeFactory;
class Asura_Message;

// pdbx: 0x187C2, 88 bytes, vtable 0x01932824
// vtable: 0x01932824
class Asura_FlowGraph {
public:
    static const int iSTART_NODE_HANDLE;
    static const int iEND_NODE_HANDLE;
    Asura_FlowGraph();
    virtual ~Asura_FlowGraph(); // vtable +0x00
    void Execute();
    void Restart();
    void Stop();
    void Pause();
    void Resume();
    void Update();
    bool IsFinished() const;
    bool IsExecuting() const;
    bool IsPaused() const;
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0x04
    void SetOwnerGuid(const unsigned int uGuid);
    unsigned int GetOwnerGuid() const;
    virtual Asura_FlowGraph_Node *GetNode(int iNodeHandle); // vtable +0x0C
    virtual const Asura_FlowGraph_Node *GetNode(int iNodeHandle) const; // vtable +0x08
    virtual void DestroyNode(int iNodeHandle); // vtable +0x10
    virtual void Clear(); // vtable +0x14
    bool NodeHasInputs(int iNodeHandle);
    bool NodeHasOutputs(int iNodeHandle);
    // match: 0x00C9CB70
    void SetParentFlowGraph(Asura_FlowGraph *pxParentFlowGraph) { m_pxParentFlowGraph = pxParentFlowGraph; }
    // match: 0x00C964E0
    Asura_FlowGraph *GetParentFlowGraph() const { return m_pxParentFlowGraph; }
    // match: 0x011941F0
    void SetNodeFactory(Asura_FlowGraph_NodeFactory *pxNodeFactory) { m_pxNodeFactory = pxNodeFactory; }
    int CreateNode(unsigned int uNodeType);
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x18
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x1C
    Asura_Blackboard *FindBlackboardRecursive(const unsigned int uBBDTemplateHashID) const;
protected:
    /* 0x0004 */ Asura_Collection_LinkedList<Asura_FlowGraph_Node *> m_xNodes;
    /* 0x0024 */ Asura_Collection_LinkedList<Asura_FlowGraph_Comment *> m_xComments;
private:
    const Asura_FlowGraph_NodeFactory *GetNodeFactory() const;
    static int GetNextNodeHandle();
    static const int iCHUNK_VERSION;
    /* 0x0044 */ bool m_bIsPaused;
    /* 0x0048 */ unsigned int m_uOwnerGuid;
    /* 0x004C */ Asura_Blackboard *m_pxBlackboard;
    /* 0x0050 */ Asura_FlowGraph *m_pxParentFlowGraph;
    /* 0x0054 */ Asura_FlowGraph_NodeFactory *m_pxNodeFactory;
    static Asura_FlowGraph_DefaultNodeFactory s_xDefaultNodeFactory;
    static int s_iNextHandle;
};

// pdbx: 0x18AB6, 36 bytes, vtable 0x01932918
// vtable: 0x01932918
class Asura_FlowGraph_Node {
    friend class Asura_FlowGraph;
public:
    enum FLOWGRAPH_NODE_EXECUTION {
        FLOWGRAPH_NODE_EXECUTION_IDLE = 0,
        FLOWGRAPH_NODE_EXECUTION_DEBUGPAUSED = 1,
        FLOWGRAPH_NODE_EXECUTION_STARTING = 2,
        FLOWGRAPH_NODE_EXECUTION_RUNNING = 3,
    };
    virtual unsigned int GetTypeHash() const = 0; // vtable +0x00
    void AddOutput(const Asura_FlowGraph_Node *pxNode);
    void AddOutput(int iHandle);
    void ClearOutputs();
    void RemoveOutput(int iHandle);
    virtual unsigned int GetMaxOutputs() const; // vtable +0x04
    unsigned int GetNumOutputs() const;
    int GetOutput(unsigned int uOutputIndex) const;
    bool FindOutputIndex(const int iHandle, unsigned int &uOutputIndex) const;
    bool IsOutput(int iHandle) const;
    int GetHandle() const;
    bool IsActivated() const;
    bool IsEnabled() const;
    bool HasNestedGraph() const;
    virtual Asura_FlowGraph *GetNestedGraph() const; // vtable +0x08
protected:
    static const int iNODE_MAX_OUTPUTS;
    void Finish(int iOutputNodeHandle);
    // match: 0x00C965D0
    virtual void OnEnterNode() {} // vtable +0x0C
    // match: 0x00C96610
    virtual void OnUpdateNode() {} // vtable +0x10
    // match: 0x00C96650
    virtual void OnPauseNode(bool) {} // vtable +0x14
    // match: 0x00C96690
    virtual void OnExitNode() {} // vtable +0x18
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x1C
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x20
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0x24
    virtual unsigned int GetOwnerGuid(); // vtable +0x28
    Asura_FlowGraph_Node();
    virtual ~Asura_FlowGraph_Node(); // vtable +0x2C
    /* 0x0004 */ Asura_FlowGraph *m_pxParentFlowGraph;
    /* 0x0008 */ bool m_bEnabled;
public:
private:
    static const int iNODE_CHUNK_VERSION;
    void SetActivated(const bool bActivated);
    void Update();
    /* 0x000C */ Asura_Collection_Vector<int> m_xOutputs;
    /* 0x001C */ int m_iHandle;
    /* 0x0020 */ Asura_FlowGraph_Node::FLOWGRAPH_NODE_EXECUTION m_eExecutionState;
};

// pdbx: 0x18B6D, 8 bytes
class Asura_FlowGraph_Comment {
    friend class Asura_FlowGraph;
protected:
    Asura_FlowGraph_Comment();
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x00C95B30
    int GetHandle() const { return m_iHandle; }
private:
    /* 0x0000 */ int m_iHandle;
    /* 0x0004 */ Asura_FlowGraph *m_pxParentFlowGraph;
    static const int iCURRENT_CHUNK_VERSION;
};
