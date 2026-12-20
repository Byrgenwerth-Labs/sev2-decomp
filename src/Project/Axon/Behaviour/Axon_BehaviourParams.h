#pragma once

class Asura_Chunk_Stream;
template <typename T1, typename T2, typename T3> class Asura_Collection_HashTable;
template <typename T> struct Asura_Default_Hash;
class Asura_Message;
class Axon_BehaviourTree;

// pdbx: 0x1919, 32 bytes, vtable 0x01A127AC
class Axon_BehaviourParams {
public:
    Axon_BehaviourParams(const unsigned int uBehaviourType);
    Axon_BehaviourParams(const unsigned int uParamsType, const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams(); // vtable +0x00
    unsigned int GetPerTreeUniqueID() const;
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const; // vtable +0x04
    unsigned int GetParamsType() const;
    unsigned int GetBehaviourType() const;
    bool IsEnabled() const;
    void SetRequestUpdateOnFinish(const bool bRequestUpdate);
    bool ShouldRequestUpdateOnFinish() const;
    Axon_BehaviourParams *GetParentWithType(const unsigned int uParamsType) const;
    void DoAllocatePerTreeUniqueID(Axon_BehaviourTree *pxBT, Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > &xUniqueIDMappings);
    void AllocatePerTreeUniqueID(Axon_BehaviourTree *pxBT);
    Axon_BehaviourParams *DoFindByUniqueID(unsigned int uID);
    const Axon_BehaviourParams *DoFindByUniqueID(unsigned int uID) const;
    unsigned int GetNumChildren(const bool bOnlyDirectChildren) const;
    void LinkChild(Axon_BehaviourParams *pxBehaviourParams);
    bool UnlinkChild(Axon_BehaviourParams *pxBehaviourParams);
    void LinkChildBefore(Axon_BehaviourParams *pxNewChild, Axon_BehaviourParams *pxExistingChild);
    void LinkChildAfter(Axon_BehaviourParams *pxNewChild, Axon_BehaviourParams *pxExistingChild);
    Axon_BehaviourParams *GetParent() const;
    Axon_BehaviourParams *GetChild() const;
    Axon_BehaviourParams *GetSibling() const;
    const char *GetName() const;
    virtual const char *GetTypeName() const; // vtable +0x08
    static const char *GetTypeNameStatic();
    bool DoHandleMessage(const Asura_Message *pxMessage);
    // match: 0x014AC470
    virtual bool IsDebugOnlyNode() const { return false; } // vtable +0x0C
    static Axon_BehaviourParams *ReadTreeFromChunkStream(Asura_Chunk_Stream &xStream, bool &bOk);
    static Axon_BehaviourParams *ReadTreeFromChunkStream(Asura_Chunk_Stream &xStream);
    static void WriteTreeToChunkStream(const Axon_BehaviourParams *pxBehaviourParams, Asura_Chunk_Stream &xStream);
    static void CreateTreeFromChunkStream(Asura_Chunk_Stream &xStream, Axon_BehaviourParams *&pxBehaviourParams);
    static Axon_BehaviourParams *Create(const unsigned int uParamType, const unsigned int uBehaviourType);
    static const Axon_BehaviourParams s_xEmptyParams;
protected:
    void LinkSibling(Axon_BehaviourParams *pxBehaviourParams);
    bool UnlinkSibling(Axon_BehaviourParams *pxBehaviourParams);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x10
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x14
    // match: 0x014AC4B0
    virtual bool HandleMessage(const Asura_Message *pxMessage) { return false; } // vtable +0x18
private:
    static Axon_BehaviourParams *Project_Create(const unsigned int uParamType, const unsigned int uBehaviourType);
    /* 0x0004 */ unsigned int m_uPerTreeUniqueID;
    /* 0x0008 */ unsigned int m_uParamsType;
    /* 0x000C */ unsigned int m_uBehaviourType;
    /* 0x0010 */ Axon_BehaviourParams *m_pxParent;
    /* 0x0014 */ Axon_BehaviourParams *m_pxChild;
    /* 0x0018 */ Axon_BehaviourParams *m_pxSibling;
    /* 0x001C */ bool m_bEnabled;
    /* 0x001D */ bool m_bRequestUpdateOnFinish;
    static const unsigned int uCURRENT_TREE_CHUNK_VERSION;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
