#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_ScoreItems.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Entity_Server;
class Asura_Vector_3;
class Axon_Behaviour;

// guess: the header that defines it is unknown; the Sniper2 score items hold its values
enum Sniper2_ChooseNode_ScoreItemTypes {
    SNIPER2_CN_SIT_SNIPERPOINT_EXPOSURE = AXON_CN_SIT_FIRST_PROJECT_SPECIFIC,
    SNIPER2_CN_SIT_SNIPERPOINT_SCORE = 100001,
    SNIPER2_CN_SIT_IS_CONNECTED_TO = 100002,
    SNIPER2_CN_SIT_FACES_TOWARDS = 100003,
    SNIPER2_CN_SIT_COVERPOINT_DROPBODY_OK = 100004,
    SNIPER2_CN_SIT_SET_FOR_SEARCH = 100005,
    SNIPER2_CN_SIT_SNIPERPOINT_EXCLUDE_CURRENT = 100006,
    SNIPER2_CN_SIT_IS_DEAD = 100007,
};

// guess: the header that defines it is unknown; the Sniper2 ObjectType score item holds its values
enum Sniper2_ObjectVar_Types {
    SNIPER2_OVT_ACTOR_OBJECT = AX_OVT_BEGIN_PROJECT_TYPES,
    SNIPER2_OVT_TACTICAL_NODE = 1001,
};


















// vtable: 0x019CE7E8
class Sniper2_ChooseNode_ScoreItem_NodeType : public Axon_ChooseNode_ScoreItem_NodeType {
public:
    typedef Axon_ChooseNode_ScoreItem_NodeType PARENT;
    Sniper2_ChooseNode_ScoreItem_NodeType();
    Sniper2_ChooseNode_ScoreItem_NodeType(const Sniper2_ChooseNode_ScoreItem_NodeType &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01499CA0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_NodeType(*this); }
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};






















// vtable: 0x019CE9EC
class Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure();
    Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure(const Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    // match: 0x0149A8F0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};






























// vtable: 0x019CEA8C
class Sniper2_ChooseNode_ScoreItem_SniperPoint_Score : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_SniperPoint_Score();
    Sniper2_ChooseNode_ScoreItem_SniperPoint_Score(const Sniper2_ChooseNode_ScoreItem_SniperPoint_Score &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    // match: 0x0149AE50
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_SniperPoint_Score(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};































// vtable: 0x019CEFB4
class Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent();
    Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent(const Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    // match: 0x0149E080
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};


























// vtable: 0x019CEB28
class Sniper2_ChooseNode_ScoreItem_IsConnectedTo : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_IsConnectedTo();
    Sniper2_ChooseNode_ScoreItem_IsConnectedTo(const Sniper2_ChooseNode_ScoreItem_IsConnectedTo &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    // match: 0x0149B3C0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_IsConnectedTo(*this); }
    /* 0x000C */ unsigned int m_uObjectType;
    /* 0x0010 */ unsigned int m_uObjectGuid;
    /* 0x0014 */ Axon_MetaValue m_xObject;
    /* 0x0034 */ Asura_Entity_Server *m_pxSearchEntity;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};





































// vtable: 0x019CEBC4
class Sniper2_ChooseNode_ScoreItem_FacesTowards : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_FacesTowards();
    Sniper2_ChooseNode_ScoreItem_FacesTowards(const Sniper2_ChooseNode_ScoreItem_FacesTowards &xRHS);
    virtual ~Sniper2_ChooseNode_ScoreItem_FacesTowards();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    // match: 0x0149BBF0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_FacesTowards(*this); }
    /* 0x000C */ Axon_MetaValue m_xTargetPosition;
    /* 0x002C */ Asura_Vector_3 m_xTargetPositionVec;
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};













































// vtable: 0x019CEC58
class Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk();
    Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk(const Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    // match: 0x0149C3B0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
    bool SetBoxSizeFromBlueprint(Asura_Bounding_Box &xVolumeBox, const unsigned int uBPHash) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};



































// vtable: 0x019CE9BC
class Sniper2_ChooseNode_ScoreItem_ObjectType : public Axon_ChooseNode_ScoreItem_ObjectType {
public:
    typedef Axon_ChooseNode_ScoreItem_ObjectType PARENT;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0149A650
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_ObjectType(*this); }
    virtual unsigned short GetObjectClassification() const;
    virtual unsigned int GetMaxObjectCount() const;
    virtual void BuildObjectDataList(const Axon_Behaviour &xOwnerBehaviour, const float fRange, const Asura_Vector_3 &xBasePosition, Axon_ChooseNode_ObjectData *pxODs, unsigned int &uNumODs, const unsigned int uMaxNumODs) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};























// vtable: 0x019CEF18
class Sniper2_ChooseNode_ScoreItem_Set_For_Search : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_Set_For_Search();
    Sniper2_ChooseNode_ScoreItem_Set_For_Search(const Sniper2_ChooseNode_ScoreItem_Set_For_Search &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    // match: 0x0149DAB0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_Set_For_Search(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ bool m_bInSet;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};

































// vtable: 0x019CF05C
class Sniper2_ChooseNode_ScoreItem_IsDead : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Sniper2_ChooseNode_ScoreItem_IsDead();
    Sniper2_ChooseNode_ScoreItem_IsDead(const Sniper2_ChooseNode_ScoreItem_IsDead &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0149E6A0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Sniper2_ChooseNode_ScoreItem_IsDead(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
    /* 0x000C */ bool m_bIsDead;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
