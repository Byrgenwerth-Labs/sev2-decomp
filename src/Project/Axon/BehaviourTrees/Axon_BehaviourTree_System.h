#pragma once

#include "Collections/Asura_Collection_HashTable.h"

class Asura_Chunk_Stream;
class Asura_String;
class Axon_BehaviourParams;

// pdbx: 0x2085, 12 bytes
class Axon_BehaviourTree {
public:
    // match: 0x00DE32B0
    Axon_BehaviourTree() : m_uHashID(0u), m_uNodeIDMarker(0u), m_pxRootNode(NULL) {}
    // match: 0x00DE2E10
    Axon_BehaviourTree(const Asura_String &xName) : m_uHashID(CalculateUniqueID(xName)), m_uNodeIDMarker(0u), m_pxRootNode(NULL) {}
    ~Axon_BehaviourTree();
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void SetHashID(const unsigned int uHashID);
    // match: 0x00DE2E90
    unsigned int GetHashID() const { return m_uHashID; }
    unsigned int AllocateNewNodeID();
    // match: 0x01892350
    void SetRootNode(Axon_BehaviourParams *pxParams) { m_pxRootNode = pxParams; }
    // match: 0x00DE37A0
    Axon_BehaviourParams *GetRootNode() { return m_pxRootNode; }
    // match: 0x014AAFA0
    const Axon_BehaviourParams *GetRootNode() const { return m_pxRootNode; }
    Axon_BehaviourParams *GetNodeByID(unsigned int uParamsID);
    const Axon_BehaviourParams *GetNodeByID(unsigned int uParamsID) const;
    void AdoptNodes(Axon_BehaviourParams *pxParams);
    static const unsigned int uINVALID_NODE_ID = 0;
private:
    unsigned int CalculateUniqueID(const Asura_String &xName);
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ unsigned int m_uNodeIDMarker;
    /* 0x0008 */ Axon_BehaviourParams *m_pxRootNode;
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};


















































// match: 0x017F7140
inline unsigned int Axon_BehaviourTree::AllocateNewNodeID() { return ++m_uNodeIDMarker; }
































































// vtable: 0x019D4084
class Axon_BehaviourTree_System {
public:
    typedef Asura_Collection_HashTable<unsigned int,Axon_BehaviourTree *,Asura_Default_Hash<unsigned int> > BehaviourTreeCollection;
    static void Initialise();
    static void Shutdown();
    // match: 0x01875BD0
    static Axon_BehaviourTree_System *GetInstance() { return Axon_BehaviourTree_System::s_pxThis; }
    static bool AddBT(Axon_BehaviourTree *pxBT);
    static Axon_BehaviourTree *GetBT(const unsigned int uHashID);
    static void DestroyBT(const unsigned int uHashID);
    virtual bool ImportFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x00
    static void ConvertOldGnUDData(const int iOldUserData, unsigned short &usClassification);







protected:
    // match: 0x014B9100
    virtual ~Axon_BehaviourTree_System() { } // vtable +0x04
private:
    static Axon_BehaviourTree_System *Project_CreateBehaviourTreeSystem();
    static bool Project_ConvertOldGnUDData(const int iOldUserData, unsigned short &usClassification);
    static Axon_BehaviourTree_System *s_pxThis;
    static Asura_Collection_HashTable<unsigned int,Axon_BehaviourTree *,Asura_Default_Hash<unsigned int> > s_xBTCollection;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
// guess: Axon_BehaviourTree_Iterator: its type record directly follows that of Axon_BehaviourTree_System
// pdbx: 0x2CED, 12 bytes
class Axon_BehaviourTree_Iterator {
public:
    Axon_BehaviourTree_Iterator();
    void Restart();
    Axon_BehaviourTree *GetCurrent() const;
    bool Done() const;
    void Next();
    unsigned int GetCurrentHash() const;
private:
    /* 0x0000 */ Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Axon_BehaviourTree *,Asura_Default_Hash<unsigned int> >,Axon_BehaviourTree *,Asura_CollectionNode_HashTable<unsigned int,Axon_BehaviourTree *> > m_xIterator;
};
