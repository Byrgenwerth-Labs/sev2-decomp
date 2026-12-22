#pragma once

#include "Blackboard/Asura_Blackboard_System.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Entity/Asura_Entity_Property.h"
class Asura_Any_Expression_Node;
class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_FlowGraph;
class Asura_FlowGraph_WIP;
class Axon_Behaviour;
class Axon_BehaviourParams;

// pdbx: 0x4D5E, 4 bytes
class Asura_Any_Expression {
public:
    struct Context {
        // match: 0x00D70570
        Context() : m_uOwnerGuid(999u), m_uEnumerationAccessFlags(0u) {}
        Context(const unsigned int, const Axon_BehaviourParams &);
        // match: 0x01821470
        Context(const unsigned int uOwnerGuid, const Axon_Behaviour &xBehaviour)
            : m_uOwnerGuid(uOwnerGuid), m_xBlackboardFetcher(xBehaviour), m_uEnumerationAccessFlags(1) {}
        // match: 0x00C9E530
        Context(const unsigned int uOwnerGuid, const Asura_FlowGraph &xFlowGraph)
            : m_uOwnerGuid(uOwnerGuid), m_xBlackboardFetcher(xFlowGraph), m_uEnumerationAccessFlags(1) {}
        Context(const unsigned int uOwnerGuid, const Asura_FlowGraph_WIP &xFlowGraph) : m_uOwnerGuid(uOwnerGuid), m_xBlackboardFetcher(xFlowGraph), m_uEnumerationAccessFlags(1) {} // match: 0x00D18E20
        /* 0x0000 */ unsigned int m_uOwnerGuid;
        /* 0x0004 */ Asura_Blackboard_Fetcher m_xBlackboardFetcher;
        /* 0x0008 */ unsigned int m_uEnumerationAccessFlags;
    };
    Asura_Any_Expression();
    Asura_Any_Expression(const Asura_Any_Expression &xOther);
    ~Asura_Any_Expression();
    void Reset();
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    Asura_Any_Expression &operator=(const Asura_Any_Expression &xOther);
    bool IsEmpty() const;
    bool IsValid(const Asura_Any_Expression::Context &xContext) const;
    bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    void GetExpressionString(char *szBuffer, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
private:
    static const unsigned int uCHUNK_VERSION = 0u;
    static void WriteTreeToStream(Asura_Any_Expression_Node *pxExpression, Asura_Chunk_Stream &xStream);
    static Asura_Any_Expression_Node *CreateTreeFromStream(Asura_Chunk_Stream &xStream);
    static Asura_Any_Expression_Node *CreateTreeNode(unsigned int uType);
    static void GetExpressionString_Internal(Asura_Any_Expression_Node *pxExpressionTree, char *szBuffer, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext);
    /* 0x0000 */ Asura_Any_Expression_Node *m_pxExpressionTree;
};

// guess: Asura_Any_Expression_Node: out-of-line functions in Asura_Any_Expression.cpp (17)
// vtable: 0x01930BB4
class Asura_Any_Expression_Node {
public:
    Asura_Any_Expression_Node();
    virtual ~Asura_Any_Expression_Node(); // vtable +0x00
    virtual bool Evaluate(Asura_Any_Type &, const Asura_Any_Expression::Context &) const = 0; // vtable +0x04
    virtual unsigned int GetTypeHash() const = 0; // vtable +0x08
    void LinkChild(Asura_Any_Expression_Node &xNewChild);
    void UnlinkChild(Asura_Any_Expression_Node &xOldChild);
    void LinkChildBefore(Asura_Any_Expression_Node &xNewChild, Asura_Any_Expression_Node &xExistingChild);
    void LinkChildAfter(Asura_Any_Expression_Node &xNewChild, Asura_Any_Expression_Node &xExistingChild);
    void ReplaceChild(Asura_Any_Expression_Node &xNewChild, Asura_Any_Expression_Node &xExistingChild);
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const; // vtable +0x0C
    virtual bool IsFunction() const = 0; // vtable +0x10
    virtual unsigned int GetNumOperands() const; // vtable +0x14
    bool HasParent() const;
    Asura_Any_Expression_Node &operator=(const Asura_Any_Expression_Node &xOther);
    virtual void GetRenderText(char *, unsigned int, const Asura_Any_Expression::Context &) const = 0; // vtable +0x18
protected:
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const = 0; // vtable +0x1C
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &) = 0; // vtable +0x20
    Asura_Any_Expression_Node *GetOperand(unsigned int uOperand);
    const Asura_Any_Expression_Node *GetOperand(unsigned int uOperand) const;
    bool EvaluateOperand(unsigned int uOperand, Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    void Unlink();
private:
    void LinkSibling(Asura_Any_Expression_Node &xSibling);
    void UnlinkSibling(Asura_Any_Expression_Node &xSibling);
    /* 0x0004 */ Asura_Any_Expression_Node *m_pxParentExpr;
    /* 0x0008 */ Asura_Any_Expression_Node *m_pxChildExpr;
    /* 0x000C */ Asura_Any_Expression_Node *m_pxSiblingExpr;
    friend class Asura_Any_Expression;        // guess: WriteTreeToStream calls its protected members
    friend class Asura_Any_Expression_Walker; // guess: the walker reads the child and sibling links
};

// guess: Asura_Any_Expression_Walker: out-of-line functions in Asura_Any_Expression.cpp (8)
// pdbx: 0x21E37, 44 bytes
class Asura_Any_Expression_Walker {
public:
    enum EXPRESSION_WALK_TYPE {
        EXPRESSION_WALK_READ_ORDER = 0,
        EXPRESSION_WALK_BREADTH_FIRST = 1,
    };
    Asura_Any_Expression_Walker(Asura_Any_Expression_Node *pxExpressionTree, Asura_Any_Expression_Walker::EXPRESSION_WALK_TYPE eWalkType);
    ~Asura_Any_Expression_Walker();
    Asura_Any_Expression_Node *GetCurrent(bool bProgress);
    void Next();
    void Next_SkipChildren();
    bool IsDone();
private:
    Asura_Any_Expression_Node *Recurse_Down(Asura_Any_Expression_Node *pxStart);
    Asura_Any_Expression_Node *Recurse_Up(Asura_Any_Expression_Node *pxStart);
    /* 0x0000 */ Asura_Collection_LinkedList<Asura_Any_Expression_Node *> m_xSearchQueue;
    /* 0x0020 */ Asura_Any_Expression_Node *m_pxRoot;
    /* 0x0024 */ Asura_Any_Expression_Node *m_pxCurrent;
    /* 0x0028 */ Asura_Any_Expression_Walker::EXPRESSION_WALK_TYPE m_eWalkType;
};
