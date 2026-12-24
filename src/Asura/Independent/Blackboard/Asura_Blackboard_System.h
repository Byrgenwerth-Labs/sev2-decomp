#pragma once

#include "Blackboard/Asura_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Deprecated/Asura_HashTable.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_Mempool.h"
#include "Collections/Asura_Collection_Vector.h"
class Asura_Chunk_Stream;
class Asura_FlowGraph;
class Asura_FlowGraph_WIP;
class Asura_String;
template <typename T> class Asura_TemplateHashTree;
class Axon_Behaviour;
class Axon_BehaviourParams;

// vtable: 0x019C7084
class Asura_Blackboard_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();






























    // match: 0x01875E50
    static Asura_Blackboard_System *GetInstance() { return s_pxInstance; }

    static Asura_Blackboard *AddBBTemplateFromStream(Asura_Chunk_Stream &xStream);
    static Asura_Blackboard *GetBBTemplate(const unsigned int uBBTemplateHashID);
    static unsigned int CreateBBTemplate(const Asura_String &xRoot, const Asura_String &xName);
    static void DestroyBBTemplate(const unsigned int uBBTemplateHashID);
    static Asura_Blackboard *CreateBBInstance(const unsigned int uBBTemplateHashID);
    virtual bool ImportFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x00
protected:
















    // match: 0x0143D2E0
    Asura_Blackboard_System() { }
    // match: 0x0143D3A0
    virtual ~Asura_Blackboard_System() { } // vtable +0x04

    virtual void InitialiseThis(); // vtable +0x08
    virtual void ResetThis(); // vtable +0x0C
    virtual void ShutdownThis(); // vtable +0x10
private:
    static Asura_Blackboard_System *Project_CreateBlackboardSystem();
    static Asura_Blackboard_System *s_pxInstance;
    static Asura_TemplateHashTree<Asura_Blackboard *> s_xBlackboardTemplateTree;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};


// guess: the three iterators below belong to this header: in the PDB their type records stand
// between those of Asura_Blackboard_System and Asura_Blackboard_Fetcher
// pdbx: 0x1764, 20 bytes
class Asura_Blackboard_Template_Iterator {
    Asura_Blackboard_Template_Iterator(const Asura_Blackboard_Template_Iterator &);
public:
    Asura_Blackboard_Template_Iterator();
    void Restart();
    bool Done();
    void Next();
    Asura_Blackboard *GetCurrent();
    unsigned int GetCurrentHash();
private:
    /* 0x0000 */ Asura_TemplateHashTree_Iterator<Asura_Blackboard *> m_xBBIter;
    Asura_Blackboard_Template_Iterator &operator=(const Asura_Blackboard_Template_Iterator &);
};

// pdbx: 0x180E, 8 bytes
class Asura_Blackboard_Template_Var_Iterator {
    Asura_Blackboard_Template_Var_Iterator(const Asura_Blackboard_Template_Var_Iterator &);
public:
    Asura_Blackboard_Template_Var_Iterator(Asura_Blackboard &);
    ~Asura_Blackboard_Template_Var_Iterator();
    void Restart();
    Asura_Any_Type *GetCurrentVar() const;
    Asura_String *GetCurrentVarName() const;
    unsigned int GetCurrentHash() const;
    bool Done() const;
    void Next();
private:
    /* 0x0000 */ Asura_Blackboard &m_xBlackboard;
    /* 0x0004 */ Asura_TemplateHashTree_Iterator<Asura_Blackboard::ValueAndName> *m_pxVarIter;
    Asura_Blackboard_Template_Var_Iterator &operator=(const Asura_Blackboard_Template_Var_Iterator &);
};

// pdbx: 0x1846, 8 bytes
class Asura_Blackboard_Template_Var_ConstIterator {
    Asura_Blackboard_Template_Var_ConstIterator(const Asura_Blackboard_Template_Var_Iterator &);
public:
    Asura_Blackboard_Template_Var_ConstIterator(const Asura_Blackboard &);
    ~Asura_Blackboard_Template_Var_ConstIterator();
    void Restart();
    const Asura_Any_Type *GetCurrentVar() const;
    const Asura_String *GetCurrentVarName() const;
    unsigned int GetCurrentHash() const;
    bool Done() const;
    void Next();
private:
    /* 0x0000 */ const Asura_Blackboard &m_xBlackboard;
    /* 0x0004 */ Asura_TemplateHashTree_ConstIterator<Asura_Blackboard::ValueAndName> *m_pxVarIter;
    Asura_Blackboard_Template_Var_ConstIterator &operator=(const Asura_Blackboard_Template_Var_Iterator &);
};












































































































class Asura_Blackboard_Fetcher {
public:
    class Impl;
    Asura_Blackboard_Fetcher();
    Asura_Blackboard_Fetcher(const Asura_Blackboard_Fetcher &xRHS);
    Asura_Blackboard_Fetcher(const Axon_BehaviourParams &xBehaviourParams);
    Asura_Blackboard_Fetcher(const Axon_Behaviour &xBehaviour);
    Asura_Blackboard_Fetcher(const Asura_FlowGraph &xFlowgraph);
    Asura_Blackboard_Fetcher(const Asura_FlowGraph_WIP &xFlowgraph);
    ~Asura_Blackboard_Fetcher();
    Asura_Blackboard_Fetcher &operator=(const Asura_Blackboard_Fetcher &xRHS);

    // match: 0x00E664F0
    bool operator==(const Asura_Blackboard_Fetcher &xRHS) const
    {

        return m_pxImpl == xRHS.m_pxImpl;
    }

    Asura_Blackboard *GetBlackboard(const unsigned int uBBDTemplateHashID) const;

    enum ImplID {
        IMPL_ID_NONE = 0,
        IMPL_ID_GLOBAL = 1,
        IMPL_ID_FLOW_GRAPH = 2,
        IMPL_ID_FLOW_GRAPH_WIP = 3,
        IMPL_ID_BEHAVIOURPARAMS = 4,
        IMPL_ID_BEHAVIOUR = 5,
    };
    // vtable: 0x019BB26C
    class Impl {
        friend class Asura_Blackboard_Fetcher;
    public:
        virtual Asura_Blackboard *GetBlackboard(const unsigned int) const = 0; // vtable +0x00
        unsigned int GetImplID() const;
    protected:






        // match: 0x013D2B10
        Impl(const unsigned int uImplID) : m_uImplID(uImplID) { }
        // match: 0x013D2D10
        virtual ~Impl() { } // vtable +0x04

        virtual Impl *Clone() const = 0; // vtable +0x08
    private:
        /* 0x0004 */ const unsigned int m_uImplID;
        static const unsigned int uCURRENT_CHUNK_VERSION;
    };

private:
    Impl *GetImpl();
    class Impl_Global : public Impl {
        friend class Asura_Blackboard_Fetcher;
    public:
        virtual Asura_Blackboard *GetBlackboard(const unsigned int uBBDTemplateHashID) const;
    protected:
        Impl_Global();
        Impl_Global(const Impl_Global &);
        virtual Impl *Clone() const;
    private:
        static const unsigned int uCURRENT_CHUNK_VERSION;
    };
    // vtable: 0x019BB28C
    class Impl_Flow_Graph : public Impl {
        friend class Asura_Blackboard_Fetcher;
    public:
        virtual Asura_Blackboard *GetBlackboard(const unsigned int uBBDTemplateHashID) const;
    protected:

        // match: 0x013D3310
        Impl_Flow_Graph(const Impl_Flow_Graph &xRHS) : Impl(IMPL_ID_FLOW_GRAPH), m_xFlowGraph(xRHS.m_xFlowGraph) { }
        // match: 0x013D31F0
        Impl_Flow_Graph(const Asura_FlowGraph &xFlowGraph) : Impl(IMPL_ID_FLOW_GRAPH), m_xFlowGraph(xFlowGraph) { }
        // match: 0x013D3260
        virtual Impl *Clone() const { return new Impl_Flow_Graph(*this); }
    private:
        /* 0x0008 */ const Asura_FlowGraph &m_xFlowGraph;
    };
    // vtable: 0x019BB29C
    class Impl_Flow_Graph_WIP : public Impl {
        friend class Asura_Blackboard_Fetcher;
    public:
        virtual Asura_Blackboard *GetBlackboard(const unsigned int uBBDTemplateHashID) const;
    protected:

        // match: 0x013D3630
        Impl_Flow_Graph_WIP(const Impl_Flow_Graph_WIP &xRHS) : Impl(IMPL_ID_FLOW_GRAPH), m_xFlowGraph(xRHS.m_xFlowGraph) { }
        // match: 0x013D3510
        Impl_Flow_Graph_WIP(const Asura_FlowGraph_WIP &xFlowGraph) : Impl(IMPL_ID_FLOW_GRAPH), m_xFlowGraph(xFlowGraph) { }
        // match: 0x013D3580
        virtual Impl *Clone() const { return new Impl_Flow_Graph_WIP(*this); }
    private:
        /* 0x0008 */ const Asura_FlowGraph_WIP &m_xFlowGraph;
    };
    // vtable: 0x019BB25C
    class Impl_BehaviourParams : public Impl {
        friend class Asura_Blackboard_Fetcher;
    public:
        virtual Asura_Blackboard *GetBlackboard(const unsigned int uBBDTemplateHashID) const;
    protected:






        // match: 0x013D2AA0
        Impl_BehaviourParams(const Axon_BehaviourParams &xBehaviourParams) : Impl(IMPL_ID_BEHAVIOURPARAMS), m_xBehaviourParams(xBehaviourParams) { }

        // match: 0x013D2C20
        Impl_BehaviourParams(const Impl_BehaviourParams &xRHS) : Impl(IMPL_ID_BEHAVIOURPARAMS), m_xBehaviourParams(xRHS.m_xBehaviourParams) { }
        // match: 0x013D2B70
        virtual Impl *Clone() const { return new Impl_BehaviourParams(*this); }
    private:
        /* 0x0008 */ const Axon_BehaviourParams &m_xBehaviourParams;
    };
    // vtable: 0x019BB27C
    class Impl_Behaviour : public Impl {
        friend class Asura_Blackboard_Fetcher;
    public:
        virtual Asura_Blackboard *GetBlackboard(const unsigned int uBBDTemplateHashID) const;
    protected:





        // match: 0x013D2ED0
        Impl_Behaviour(const Axon_Behaviour &xBehaviour) : Impl(IMPL_ID_BEHAVIOUR), m_xBehaviour(xBehaviour) { }

        // match: 0x013D2FF0
        Impl_Behaviour(const Impl_Behaviour &xRHS) : Impl(IMPL_ID_BEHAVIOUR), m_xBehaviour(xRHS.m_xBehaviour) { }
        // match: 0x013D2F40
        virtual Impl *Clone() const { return new Impl_Behaviour(*this); }
    private:
        /* 0x0008 */ const Axon_Behaviour &m_xBehaviour;
    };

    Impl *CreateImpl(const unsigned int);
    /* 0x0000 */ Impl *m_pxImpl;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};


struct Asura_Blackboard_Var_Ref {













    // match: 0x00C7B270
    Asura_Blackboard_Var_Ref() : m_uBlackboardTemplateHashID(0u), m_uBlackboardVarHashID(0u) {
    }


    // match: 0x014B2690
    Asura_Blackboard_Var_Ref(const unsigned int uBlackboardTemplateHashID, const unsigned int uBlackboardVarHashID) : m_uBlackboardTemplateHashID(uBlackboardTemplateHashID), m_uBlackboardVarHashID(uBlackboardVarHashID) {
    }

    void SetData(const unsigned int, const unsigned int);
    void Clear();






    // match: 0x00C804D0
    bool IsSet() const
    {
        return (m_uBlackboardTemplateHashID != 0u && m_uBlackboardVarHashID != 0u);
    }
    // match: 0x00C870B0
    bool operator==(const Asura_Blackboard_Var_Ref &xRHS) const {


        return (m_uBlackboardTemplateHashID == xRHS.m_uBlackboardTemplateHashID && m_uBlackboardVarHashID == xRHS.m_uBlackboardVarHashID);
    }
    // match: 0x00C7B4E0
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const
    {
        xStream << 0u;
        xStream << m_uBlackboardTemplateHashID;
        xStream << m_uBlackboardVarHashID;
    }
    // match: 0x00C7B620
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream)
    {
        unsigned int uVer;
        xStream >> uVer;
        if (uVer > 0u) {

            ASURA_ASSERT(false, "Unknown chunk version in BBD var ref");
            return false;
        }
        xStream >> m_uBlackboardTemplateHashID;
        xStream >> m_uBlackboardVarHashID;

        return true;
    }

    static const unsigned int uCHUNK_VERSION;
    /* 0x0000 */ unsigned int m_uBlackboardTemplateHashID;
    /* 0x0004 */ unsigned int m_uBlackboardVarHashID;
};

Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Blackboard_Var_Ref &xValue);
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_Blackboard_Var_Ref &xValue);

// addr: 0x01E5CDB4
extern const Asura_Blackboard_Var_Ref xASURA_BBD_VAR_REF_UNSET;
