#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Maths.h"

class Asura_Chunk_Stream;
class Asura_Message;
class Asura_NG_Node;
class Asura_NG_Connector;
class Asura_NG_Link;
class Asura_NG_CommentGroup;
class Asura_NG_NodeFactory;
class Asura_NG_LinkIterator;
class Asura_NG_LinkConstIterator;

// vtable: 0x0193CE28
class Asura_NG_NodeFactory {
public:
    typedef Asura_Collection_LinkedList<unsigned int> Collection;
    typedef Asura_ConstIterator_List<Asura_Collection_LinkedList<unsigned int>, unsigned int, Asura_CollectionNode_DoublyLinkedList_Base<unsigned int> > ConstIter;
    typedef Asura_Iterator_List<Asura_Collection_LinkedList<unsigned int>, unsigned int, Asura_CollectionNode_DoublyLinkedList_Base<unsigned int> > Iter;

    Asura_NG_NodeFactory();
    // match: 0x00D1E120
    virtual ~Asura_NG_NodeFactory() { }
    void AddSupportedType(const unsigned int);
    void RemoveSupportedType(const unsigned int);
    virtual Asura_NG_Node *CreateNode(const unsigned int) const;

private:
    Asura_Collection_LinkedList<unsigned int> m_xSupportedNodeTypeHashes;
};

// vtable: 0x0193CE34
class Asura_NodeGraph {
public:
    typedef Asura_Collection_HashTable<int, Asura_NG_Node *, Asura_Default_Hash<int> > NodeCollection;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<int, Asura_NG_Node *, Asura_Default_Hash<int> >, Asura_NG_Node *, Asura_CollectionNode_HashTable<int, Asura_NG_Node *> > NodeIter;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<int, Asura_NG_Node *, Asura_Default_Hash<int> >, Asura_NG_Node *, Asura_CollectionNode_HashTable<int, Asura_NG_Node *> > NodeConstIter;
    typedef Asura_Collection_HashTable<int, Asura_NG_CommentGroup *, Asura_Default_Hash<int> > CommentGroupCollection;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<int, Asura_NG_CommentGroup *, Asura_Default_Hash<int> >, Asura_NG_CommentGroup *, Asura_CollectionNode_HashTable<int, Asura_NG_CommentGroup *> > CommentGroupIter;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<int, Asura_NG_CommentGroup *, Asura_Default_Hash<int> >, Asura_NG_CommentGroup *, Asura_CollectionNode_HashTable<int, Asura_NG_CommentGroup *> > CommentGroupConstIter;

    Asura_NodeGraph();
    virtual ~Asura_NodeGraph();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual bool HandleMessage(const Asura_Message *);
    Asura_NG_Node *GetNode(const int);
    const Asura_NG_Node *GetNode(const int) const;
    void SetNodeFactory(Asura_NG_NodeFactory *);

    // match: 0x00D1F720
    Asura_NG_NodeFactory *GetNodeFactory() const { return m_pxNodeFactory; }

    int CreateNode(const unsigned int);
    void Clear();
    void DestroyNode(const int);

    // match: 0x00D20660
    static void RegisterHandle(const int iHandle) { s_iNextHandle = Asura_Maths::Max(iHandle + 1, s_iNextHandle); }

    // match: 0x00D1FBE0
    static int AllocateHandle() { return s_iNextHandle++; }

protected:
    // match: 0x00D1C660
    NodeIter BeginNodeIteration() { return m_xNodes.BeginIteration(); }
    // match: 0x00D1C7B0
    NodeConstIter BeginNodeIteration() const { return m_xNodes.BeginIteration(); }

private:
    Asura_NG_NodeFactory *m_pxNodeFactory;
    NodeCollection m_xNodes;
    CommentGroupCollection m_xCommentGroups;
    static Asura_NG_NodeFactory s_xDefaultNodeFactory;
    static int s_iNextHandle;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1u;
};

// vtable: 0x0193CFA0
class Asura_NG_Node {
    friend class Asura_NodeGraph;
    friend class Asura_NG_LinkIterator;
    friend class Asura_NG_LinkConstIterator;
    friend class Asura_NG_NodeFactory;
public:
    typedef Asura_Collection_HashTable<unsigned int, Asura_NG_Connector *, Asura_Default_Hash<unsigned int> > ConnectorCollection;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_NG_Connector *, Asura_Default_Hash<unsigned int> >, Asura_NG_Connector *, Asura_CollectionNode_HashTable<unsigned int, Asura_NG_Connector *> > ConnectorConstIter;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_NG_Connector *, Asura_Default_Hash<unsigned int> >, Asura_NG_Connector *, Asura_CollectionNode_HashTable<unsigned int, Asura_NG_Connector *> > ConnectorIter;

    static const unsigned int uTYPE_HASH = 0xE6007BC3u;

    // match: 0x00D1DCD0
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; }

    // match: 0x00D1F760
    int GetHandle() const { return m_iHandle; }

    // match: 0x00D21790
    ConnectorConstIter BeginInputConnectorIteration() const { return m_xInputConnectors.BeginIteration(); }

protected:
    // match: 0x00D210C0
    ConnectorIter BeginInputConnectorIteration() { return m_xInputConnectors.BeginIteration(); }

public:
    // match: 0x00D217F0
    ConnectorConstIter BeginOutputConnectorIteration() const { return m_xOutputConnectors.BeginIteration(); }

protected:
    // match: 0x00D21120
    ConnectorIter BeginOutputConnectorIteration() { return m_xOutputConnectors.BeginIteration(); }

public:
    unsigned int GetNumInputConnectors() const;
    unsigned int GetNumOutputConnectors() const;

protected:
    Asura_NG_Node();
    virtual ~Asura_NG_Node();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual bool HandleMessage(const Asura_Message *);

    // match: 0x00D1DC10
    Asura_NodeGraph *GetParentNodeGraph() const { return m_pxParentNodeGraph; }

private:
    int m_iHandle;
    Asura_NodeGraph *m_pxParentNodeGraph;
    ConnectorCollection m_xInputConnectors;
    ConnectorCollection m_xOutputConnectors;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2u;
};

class Asura_NG_Connector {
    friend class Asura_NG_Node;
    friend class Asura_NG_LinkIterator;
    friend class Asura_NG_LinkConstIterator;
public:
    typedef Asura_Collection_Vector<Asura_NG_Link *> LinkCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_NG_Link *> > LinkIter;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_NG_Link *> > LinkConstIter;

    Asura_NG_Connector();
    ~Asura_NG_Connector();

    // match: 0x00D206D0
    unsigned int GetHashID() const { return m_uHashID; }

    LinkConstIter BeginLinkIteration() const { return m_xLinks.BeginIteration(); }

private:
    // match: 0x00D21180
    LinkIter BeginLinkIteration() { return m_xLinks.BeginIteration(); }

public:
    unsigned int GetNumLinks() const;

private:
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;

    unsigned int m_uHashID;
    bool m_bSupportsMultipleLinks;
    LinkCollection m_xLinks;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1u;
};

class Asura_NG_LinkIterator {
public:
    Asura_NG_LinkIterator(Asura_NG_Node &, const bool);
    ~Asura_NG_LinkIterator();
    void Next();
    Asura_NG_Link *GetData() const;
    bool IsIterating() const;
    bool IsDone() const { return !IsIterating(); }
    bool IsValid() const { return IsIterating(); }
    bool IsInvalid() const { return !IsIterating(); }
    Asura_NG_Connector *GetCurrentConnector() const;

private:
    Asura_NG_Node::ConnectorIter m_xConnectorIter;
    Asura_NG_Connector::LinkIter *m_pxLinkIter;
};

class Asura_NG_LinkConstIterator {
public:
    Asura_NG_LinkConstIterator(const Asura_NG_Node &, const bool);
    ~Asura_NG_LinkConstIterator();
    void Next();
    const Asura_NG_Link *GetData() const;
    bool IsIterating() const;
    // match: 0x00D1D8A0
    bool IsDone() const { return !IsIterating(); }
    // match: 0x00D1D900
    bool IsValid() const { return IsIterating(); }
    // match: 0x00D1D950
    bool IsInvalid() const { return !IsIterating(); }
    const Asura_NG_Connector *GetCurrentConnector() const;

private:
    Asura_NG_Node::ConnectorConstIter m_xConnectorIter;
    Asura_NG_Connector::LinkConstIter *m_pxLinkIter;
};

class Asura_NG_Link {
    friend class Asura_NG_Connector;
public:
    bool IsSourceless() const;
    bool IsTargetless() const;
    int GetHandle() const;
    // match: 0x00D1D9B0
    int GetTargetNodeHandle() const { return m_iTargetNodeHandle; }
    int GetSourceNodeHandle() const;
    unsigned int GetSourceConnectorHash() const;
    unsigned int GetTargetConnectorHash() const;

private:
    Asura_NG_Link();
    class CmpLinksSourceDataOnly;
    class CmpLinksTargetDataOnly;
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;

    int m_iHandle;
    int m_iSourceNodeHandle;
    unsigned int m_uSourceConnectorHash;
    int m_iTargetNodeHandle;
    unsigned int m_uTargetConnectorHash;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0u;
};

class Asura_NG_CommentGroup {
    friend class Asura_NodeGraph;
    Asura_NG_CommentGroup();

    // match: 0x00D1F7A0
    int GetHandle() const { return m_iHandle; }

    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;

    int m_iHandle;
    Asura_NodeGraph *m_pxParentNodeGraph;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0u;
};
