#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_ScoreItems.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Entity_Server;
class Asura_ServerEntity_Node;
class Asura_Vector_3;
class Axon_Behaviour;
class Sniper2_ServerEntity_AnchorPoint;

// pdbx: 0x16DCF, 16 bytes, vtable 0x019CE7E8
class Sniper2_ChooseNode_ScoreItem_NodeType : public Axon_ChooseNode_ScoreItem_NodeType {
public:
    typedef Axon_ChooseNode_ScoreItem_NodeType PARENT;
    Sniper2_ChooseNode_ScoreItem_NodeType();
    Sniper2_ChooseNode_ScoreItem_NodeType(const Sniper2_ChooseNode_ScoreItem_NodeType &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x16DE3, 12 bytes, vtable 0x019CE9EC
class Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure();
    Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure(const Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x16DF7, 12 bytes, vtable 0x019CEA8C
class Sniper2_ChooseNode_ScoreItem_SniperPoint_Score : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_SniperPoint_Score();
    Sniper2_ChooseNode_ScoreItem_SniperPoint_Score(const Sniper2_ChooseNode_ScoreItem_SniperPoint_Score &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x16E0B, 12 bytes, vtable 0x019CEFB4
class Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent();
    Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent(const Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x16E1F, 56 bytes, vtable 0x019CEB28
class Sniper2_ChooseNode_ScoreItem_IsConnectedTo : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_IsConnectedTo();
    Sniper2_ChooseNode_ScoreItem_IsConnectedTo(const Sniper2_ChooseNode_ScoreItem_IsConnectedTo &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
    /* 0x000C */ unsigned int m_uObjectType;
    /* 0x0010 */ unsigned int m_uObjectGuid;
    /* 0x0014 */ Axon_MetaValue m_xObject;
    /* 0x0034 */ Asura_Entity_Server *m_pxSearchEntity;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x16E33, 56 bytes, vtable 0x019CEBC4
class Sniper2_ChooseNode_ScoreItem_FacesTowards : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_FacesTowards();
    Sniper2_ChooseNode_ScoreItem_FacesTowards(const Sniper2_ChooseNode_ScoreItem_FacesTowards &xRHS);
    virtual ~Sniper2_ChooseNode_ScoreItem_FacesTowards();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
    /* 0x000C */ Axon_MetaValue m_xTargetPosition;
    /* 0x002C */ Asura_Vector_3 m_xTargetPositionVec;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x16E49, 12 bytes, vtable 0x019CEC58
class Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk();
    Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk(const Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
    bool SetBoxSizeFromBlueprint(Asura_Bounding_Box &xVolumeBox, const unsigned int uBPHash) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x16E5E, 20 bytes, vtable 0x019CE9BC
class Sniper2_ChooseNode_ScoreItem_ObjectType : public Axon_ChooseNode_ScoreItem_ObjectType {
public:
    typedef Axon_ChooseNode_ScoreItem_ObjectType PARENT;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
    virtual unsigned short GetObjectClassification() const;
    virtual unsigned int GetMaxObjectCount() const;
    virtual void BuildObjectDataList(const Axon_Behaviour &xOwnerBehaviour, const float fRange, const Asura_Vector_3 &xBasePosition, Axon_ChooseNode_ObjectData *pxODs, unsigned int &uNumODs, const unsigned int uMaxNumODs) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x16E72, 16 bytes, vtable 0x019CEF18
class Sniper2_ChooseNode_ScoreItem_Set_For_Search : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_Set_For_Search();
    Sniper2_ChooseNode_ScoreItem_Set_For_Search(const Sniper2_ChooseNode_ScoreItem_Set_For_Search &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ bool m_bInSet;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x16E85, 16 bytes, vtable 0x019CF05C
class Sniper2_ChooseNode_ScoreItem_IsDead : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_IsDead();
    Sniper2_ChooseNode_ScoreItem_IsDead(const Sniper2_ChooseNode_ScoreItem_IsDead &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual Axon_ChooseNode_ScoreItem *Clone() const;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
    /* 0x000C */ bool m_bIsDead;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// guess: Sniper2NodeResultFunctor: out-of-line functions in Sniper2_ChooseNode_ScoreItems.cpp (2)
// pdbx: 0x1706D, 20 bytes
class Sniper2NodeResultFunctor {
public:
    Sniper2NodeResultFunctor(Axon_ChooseNode_ObjectData *pxODs, unsigned int &uNumODs, const unsigned int uMaxNumODs, const bool bIncludeOccupiedNodes, const Sniper2_ServerEntity_AnchorPoint *pxAnchorPoint);
    void Result(const Asura_ServerEntity_Node *pxNode);
private:
    /* 0x0000 */ Axon_ChooseNode_ObjectData *m_pxODs;
    /* 0x0004 */ unsigned int &m_uNumODs;
    /* 0x0008 */ const unsigned int m_uMaxNumODs;
    /* 0x000C */ const bool m_bIncludeOccupiedNodes;
    /* 0x0010 */ const Sniper2_ServerEntity_AnchorPoint *const m_pxAnchorPoint;
};
