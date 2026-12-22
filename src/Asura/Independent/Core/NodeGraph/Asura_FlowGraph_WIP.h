#pragma once

#include "Core/NodeGraph/Asura_NodeGraph.h"

class Asura_Blackboard;
class Asura_Chunk_Stream;
class Asura_FG_Node;

// vtable: 0x0193CC88
class Asura_FlowGraph_WIP : public Asura_NodeGraph {
public:
    Asura_FlowGraph_WIP();
    virtual ~Asura_FlowGraph_WIP();
    void Execute();
    void Restart();
    void Stop();
    void Pause();
    void Resume();
    void Update();
    bool IsFinished() const;
    bool IsExecuting() const;
    bool IsPaused() const;
    Asura_FG_Node *GetFlowGraphNode(const int iHandle);
    const Asura_FG_Node *GetFlowGraphNode(const int iHandle) const;
    void SetOwnerGuid(const unsigned int uGuid);
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; } // match: 0x00D18EA0
    void SetParentFlowGraph(Asura_FlowGraph_WIP *pxParentFlowGraph) { m_pxParentFlowGraph = pxParentFlowGraph; } // match: 0x00D17450
    // match: 0x00D1D3E0
    Asura_FlowGraph_WIP *GetParentFlowGraph() const { return m_pxParentFlowGraph; }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Blackboard *FindBlackboardRecursive(const unsigned int uBBDTemplateHashID) const;
private:
    /* 0x0030 */ int m_iStartNodeHandle;
    /* 0x0034 */ int m_iEndNodeHandle;
    /* 0x0038 */ bool m_bIsPaused;
    /* 0x003C */ unsigned int m_uOwnerGuid;
    /* 0x0040 */ Asura_Blackboard *m_pxBlackboard;
    /* 0x0044 */ Asura_FlowGraph_WIP *m_pxParentFlowGraph;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0u;
public:
    typedef Asura_NodeGraph PARENT;
};

// vtable: 0x0193CDE8
class Asura_FG_Node : public Asura_NG_Node {
    friend class Asura_FlowGraph_WIP;
public:
    enum FLOWGRAPH_NODE_EXECUTION {
        FLOWGRAPH_NODE_EXECUTION_IDLE = 0,
        FLOWGRAPH_NODE_EXECUTION_DEBUGPAUSED = 1,
        FLOWGRAPH_NODE_EXECUTION_STARTING = 2,
        FLOWGRAPH_NODE_EXECUTION_RUNNING = 3,
    };
    virtual unsigned int GetMaxOutputs() const { return 1u; } // match: 0x00D16700 // vtable +0x14
    bool IsActivated() const;
    bool IsEnabled() const;
    // match: 0x00D1CFD0
    bool HasNestedGraph() const { return GetNestedGraph() != NULL; }
    virtual Asura_FlowGraph_WIP *GetNestedGraph() const { return NULL; } // match: 0x00D16740 // vtable +0x18
protected:
    static const int iNODE_MAX_OUTPUTS;
    void Finish(int iOutputNodeHandle);
    virtual void OnEnterNode() {} // match: 0x00D16BF0 // vtable +0x1C
    virtual void OnUpdateNode() {} // match: 0x00D16780 // vtable +0x20
    virtual void OnPauseNode(bool bPaused) {} // match: 0x00D167C0 // vtable +0x24
    virtual void OnExitNode() {} // match: 0x00D16800 // vtable +0x28
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetOwnerGuid();
    Asura_FG_Node();
    Asura_FlowGraph_WIP *GetParentFlowGraph() const;
    /* 0x0034 */ bool m_bEnabled;
public:
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0u;
    void SetActivated(const bool bActivated);
    void Update();
    /* 0x0038 */ Asura_FG_Node::FLOWGRAPH_NODE_EXECUTION m_eExecutionState;
public:
    typedef Asura_NG_Node PARENT;
};

// guess: Asura_FG_NodeFactory: out-of-line functions in Asura_FlowGraph_WIP.cpp (2)
// vtable: 0x0193CE1C
class Asura_FG_NodeFactory : public Asura_NG_NodeFactory {
public:
    Asura_FG_NodeFactory();
    virtual Asura_NG_Node *CreateNode(const unsigned int uNodeTypeHash) const;
    typedef Asura_NG_NodeFactory PARENT;
};
