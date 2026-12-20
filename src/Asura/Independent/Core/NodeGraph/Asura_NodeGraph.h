#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Iterator_HashTable.h"

class Asura_Chunk_Stream;
template <typename T1, typename T2, typename T3> class Asura_ConstIterator_List;
template <typename T> class Asura_ConstIterator_RandomAccess;
template <typename T1, typename T2, typename T3> class Asura_Iterator_List;
template <typename T> class Asura_Iterator_RandomAccess;
class Asura_Message;
class Asura_NG_CommentGroup;
class Asura_NG_Connector;
class Asura_NG_Link;
class Asura_NG_Node;
class Asura_NG_NodeFactory;

// pdbx: 0x187EC, 48 bytes, vtable 0x0193CE34
class Asura_NodeGraph {
public:
    typedef Asura_Collection_HashTable<int,Asura_NG_Node *,Asura_Default_Hash<int> > NodeCollection;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<int,Asura_NG_Node *,Asura_Default_Hash<int> >,Asura_NG_Node *,Asura_CollectionNode_HashTable<int,Asura_NG_Node *> > NodeIter;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<int,Asura_NG_Node *,Asura_Default_Hash<int> >,Asura_NG_Node *,Asura_CollectionNode_HashTable<int,Asura_NG_Node *> > NodeConstIter;
    typedef Asura_Collection_HashTable<int,Asura_NG_CommentGroup *,Asura_Default_Hash<int> > CommentGroupCollection;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<int,Asura_NG_CommentGroup *,Asura_Default_Hash<int> >,Asura_NG_CommentGroup *,Asura_CollectionNode_HashTable<int,Asura_NG_CommentGroup *> > CommentGroupIter;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<int,Asura_NG_CommentGroup *,Asura_Default_Hash<int> >,Asura_NG_CommentGroup *,Asura_CollectionNode_HashTable<int,Asura_NG_CommentGroup *> > CommentGroupConstIter;
    Asura_NodeGraph();
    virtual ~Asura_NodeGraph(); // vtable +0x00
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0x0C
    Asura_NG_Node *GetNode(const int iHandle);
    const Asura_NG_Node *GetNode(const int iHandle) const;
    void SetNodeFactory(Asura_NG_NodeFactory *);
    Asura_NG_NodeFactory *GetNodeFactory() const;
    int CreateNode(const unsigned int uNodeTypeHash);
    void Clear();
    void DestroyNode(const int iHandle);
    static void RegisterHandle(const int iHandle);
    static int AllocateHandle();
protected:
    // match: 0x00D1C660
    NodeIter BeginNodeIteration() { return m_xNodes.BeginIteration(); }
    // match: 0x00D1C7B0
    NodeConstIter BeginNodeIteration() const { return m_xNodes.BeginIteration(); }
private:
    /* 0x0004 */ Asura_NG_NodeFactory *m_pxNodeFactory;
    /* 0x0008 */ Asura_Collection_HashTable<int,Asura_NG_Node *,Asura_Default_Hash<int> > m_xNodes;
    /* 0x001C */ Asura_Collection_HashTable<int,Asura_NG_CommentGroup *,Asura_Default_Hash<int> > m_xCommentGroups;
    static Asura_NG_NodeFactory s_xDefaultNodeFactory;
    static int s_iNextHandle;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x188A1, 52 bytes, vtable 0x0193CFA0
class Asura_NG_Node {
public:
    typedef Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> > ConnectorCollection;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> >,Asura_NG_Connector *,Asura_CollectionNode_HashTable<unsigned int,Asura_NG_Connector *> > ConnectorConstIter;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> >,Asura_NG_Connector *,Asura_CollectionNode_HashTable<unsigned int,Asura_NG_Connector *> > ConnectorIter;
    static const unsigned int uTYPE_HASH = 0xE6007BC3u;
    // match: 0x00D1DCD0
    virtual unsigned int GetTypeHash() const { return uTYPE_HASH; } // vtable +0x00
    int GetHandle() const;
    Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> >,Asura_NG_Connector *,Asura_CollectionNode_HashTable<unsigned int,Asura_NG_Connector *> > BeginInputConnectorIteration() const;
protected:
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> >,Asura_NG_Connector *,Asura_CollectionNode_HashTable<unsigned int,Asura_NG_Connector *> > BeginInputConnectorIteration();
public:
    Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> >,Asura_NG_Connector *,Asura_CollectionNode_HashTable<unsigned int,Asura_NG_Connector *> > BeginOutputConnectorIteration() const;
protected:
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> >,Asura_NG_Connector *,Asura_CollectionNode_HashTable<unsigned int,Asura_NG_Connector *> > BeginOutputConnectorIteration();
public:
    unsigned int GetNumInputConnectors() const;
    unsigned int GetNumOutputConnectors() const;
protected:
    Asura_NG_Node();
    virtual ~Asura_NG_Node(); // vtable +0x04
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x08
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x0C
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0x10
    // match: 0x00D1DC10
    Asura_NodeGraph *GetParentNodeGraph() const { return m_pxParentNodeGraph; }
private:
    /* 0x0004 */ int m_iHandle;
    /* 0x0008 */ Asura_NodeGraph *m_pxParentNodeGraph;
    /* 0x000C */ Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> > m_xInputConnectors;
    /* 0x0020 */ Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> > m_xOutputConnectors;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x18974, 24 bytes
class Asura_NG_Connector {
public:
    typedef Asura_Collection_Vector<Asura_NG_Link *> LinkCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_NG_Link *> > LinkIter;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_NG_Link *> > LinkConstIter;
    Asura_NG_Connector();
    ~Asura_NG_Connector();
    unsigned int GetHashID() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_NG_Link *> > BeginLinkIteration() const;
private:
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_NG_Link *> > BeginLinkIteration();
public:
    unsigned int GetNumLinks() const;
private:
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ bool m_bSupportsMultipleLinks;
    /* 0x0008 */ Asura_Collection_Vector<Asura_NG_Link *> m_xLinks;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x18A6C, 16 bytes
class Asura_NG_LinkConstIterator {
public:
    Asura_NG_LinkConstIterator(const Asura_NG_Node &xNode, const bool bOutputNotInputLinks);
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
    /* 0x0000 */ Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> >,Asura_NG_Connector *,Asura_CollectionNode_HashTable<unsigned int,Asura_NG_Connector *> > m_xConnectorIter;
    /* 0x000C */ Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_NG_Link *> > *m_pxLinkIter;
};

// pdbx: 0x18A42, 20 bytes
class Asura_NG_Link {
public:
    class CmpLinksSourceDataOnly;
    class CmpLinksTargetDataOnly;
    class CmpLinksSourceDataOnly {
    public:
        bool operator()(const Asura_NG_Link *, const Asura_NG_Link *) const;
    };
    class CmpLinksTargetDataOnly {
    public:
        bool operator()(const Asura_NG_Link *, const Asura_NG_Link *) const;
    };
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
public:
private:
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0000 */ int m_iHandle;
    /* 0x0004 */ int m_iSourceNodeHandle;
    /* 0x0008 */ unsigned int m_uSourceConnectorHash;
    /* 0x000C */ int m_iTargetNodeHandle;
    /* 0x0010 */ unsigned int m_uTargetConnectorHash;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x18A7F, 8 bytes
class Asura_NG_CommentGroup {
    Asura_NG_CommentGroup();
    int GetHandle() const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0000 */ int m_iHandle;
    /* 0x0004 */ Asura_NodeGraph *m_pxParentNodeGraph;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x188B1, 36 bytes, vtable 0x0193CE28
class Asura_NG_NodeFactory {
public:
    Asura_NG_NodeFactory();
    // match: 0x00D1E120
    virtual ~Asura_NG_NodeFactory() {} // vtable +0x00
    void AddSupportedType(const unsigned int uNodeTypeHash);
    void RemoveSupportedType(const unsigned int uNodeTypeHash);
    virtual Asura_NG_Node *CreateNode(const unsigned int uNodeTypeHash) const; // vtable +0x04
    typedef Asura_Collection_LinkedList<unsigned int> Collection;
    typedef Asura_ConstIterator_List<Asura_Collection_LinkedList<unsigned int>,unsigned int,Asura_CollectionNode_DoublyLinkedList_Base<unsigned int> > ConstIter;
    typedef Asura_Iterator_List<Asura_Collection_LinkedList<unsigned int>,unsigned int,Asura_CollectionNode_DoublyLinkedList_Base<unsigned int> > Iter;
private:
    /* 0x0004 */ Asura_Collection_LinkedList<unsigned int> m_xSupportedNodeTypeHashes;
};

// guess: Asura_NG_LinkIterator: out-of-line functions in Asura_NodeGraph.cpp (6)
// pdbx: 0x18A56, 16 bytes
class Asura_NG_LinkIterator {
public:
    Asura_NG_LinkIterator(Asura_NG_Node &xNode, const bool bOutputNotInputLinks);
    ~Asura_NG_LinkIterator();
    void Next();
    Asura_NG_Link *GetData() const;
    bool IsIterating() const;
    bool IsDone() const;
    bool IsValid() const;
    bool IsInvalid() const;
    Asura_NG_Connector *GetCurrentConnector() const;
private:
    /* 0x0000 */ Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_NG_Connector *,Asura_Default_Hash<unsigned int> >,Asura_NG_Connector *,Asura_CollectionNode_HashTable<unsigned int,Asura_NG_Connector *> > m_xConnectorIter;
    /* 0x000C */ Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_NG_Link *> > *m_pxLinkIter;
};
