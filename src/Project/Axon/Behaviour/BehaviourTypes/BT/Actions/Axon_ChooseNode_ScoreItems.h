#pragma once

#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Blueprint/Asura_Blueprint_System.h"

class Asura_Chunk_Stream;
class Asura_Entity_Server;
class Asura_ServerEntity_Node;
class Asura_Vector_3;
class Axon_Behaviour;


// guess: that this header defines it; Sniper2_ChooseNode_ScoreItems.h starts SNIPER2_OVT_ACTOR_OBJECT from it, and the ObjectType score item holds its values
enum Axon_ObjectVar_Types {
    AX_OVT_BASE_OBJECT = 0,
    AX_OVT_TRIGGER_OBJECT = 1,
    AX_OVT_NODE_OBJECT = 2,
    AX_OVT_PLAYER_OBJECT = 3,
    AX_OVT_PHYSICAL_OBJECT = 4,
    AX_OVT_SPAWN_CONTROLLER_OBJECT = 5,
    AX_OVT_BEGIN_PROJECT_TYPES = 1000,
};






















struct Axon_ChooseNode_ObjectData {
    // match: 0x0149D880
    void SetServerEntity(const Asura_Entity_Server *pxServerEntity) { m_pxServerEntity = pxServerEntity; }
    // match: 0x0149AD60
    const Asura_Entity_Server *GetServerEntity() const { return m_pxServerEntity; }
    // match: 0x0149D8D0
    void SetPosition(const Asura_Vector_3 &xPosition) { m_xPosition = xPosition; }
    // match: 0x0182CA20
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x0149D930
    void ResetScore() { m_fScore = 0.0f; }
    // match: 0x01828D30
    float GetScore() const { return m_fScore; }
    // match: 0x01814AC0
    void AddToScore(const float fDelta) { m_fScore += fDelta; }
private:
    /* 0x0000 */ const Asura_Entity_Server *m_pxServerEntity;
    /* 0x0004 */ Asura_Vector_3 m_xPosition;
    /* 0x0010 */ float m_fScore;
};


enum Axon_ChooseNode_ScoreItemTypes {
    AXON_CN_SIT_NODE_TYPE = 0,
    AXON_CN_SIT_BLUEPRINT = 1,
    AXON_CN_SIT_SET = 2,
    AXON_CN_SIT_LOF = 3,
    AXON_CN_SIT_RANGE = 4,
    AXON_CN_SIT_DIRECTION = 5,
    AXON_CN_SIT_COVERFROM = 6,
    AXON_CN_SIT_RANDOM_REJECTION = 7,
    AXON_CN_SIT_OBJECT_TYPE = 8,
    AXON_CN_SIT_WAYPOINT_ZONE = 9,
    AXON_CN_SIT_FIRST_PROJECT_SPECIFIC = 100000,
};





// vtable: 0x019CE89C
class Axon_ChooseNode_ScoreItem {
public:
    Axon_ChooseNode_ScoreItem(const unsigned int uType);
    Axon_ChooseNode_ScoreItem(const Axon_ChooseNode_ScoreItem &xRHS);

    // match: 0x01499E50
    virtual ~Axon_ChooseNode_ScoreItem() {} // vtable +0x00
    // match: 0x01814B20
    unsigned int GetType() const { return m_uType; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08



    // match: 0x01499C20
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour) { return true; } // vtable +0x0C

    // match: 0x01499C60
    virtual void PostScoreShutdown() {} // vtable +0x10
    virtual Axon_ChooseNode_ScoreItem *Clone() const = 0; // vtable +0x14



    // match: 0x01814B60
    float GetScore(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
    {
        return ScoreNode(xOwnerBehaviour, xOD) * GetWeight();
    }
    static Axon_ChooseNode_ScoreItem *Create(const unsigned int uScoreItemType);
    static void Destroy(Axon_ChooseNode_ScoreItem *pxScoreItem);
protected:
    virtual float ScoreNode(const Axon_Behaviour &, const Axon_ChooseNode_ObjectData &) const = 0; // vtable +0x18

    // match: 0x01814BF0
    float GetWeight() const { return m_fWeight; }
private:
    static Axon_ChooseNode_ScoreItem *Project_Create(const unsigned int uScoreItemType);
    Axon_ChooseNode_ScoreItem &operator=(const Axon_ChooseNode_ScoreItem &);
    /* 0x0004 */ unsigned int m_uType;
    /* 0x0008 */ float m_fWeight;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};



































































// vtable: 0x01A17088
class Axon_ChooseNode_ScoreItem_NodeType : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_NodeType();
    Axon_ChooseNode_ScoreItem_NodeType(const Axon_ChooseNode_ScoreItem_NodeType &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;






    // match: 0x0182AEC0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_NodeType(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ unsigned int m_uClassification;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
































// vtable: 0x01A17198
class Axon_ChooseNode_ScoreItem_Blueprint : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_Blueprint();
    Axon_ChooseNode_ScoreItem_Blueprint(const Axon_ChooseNode_ScoreItem_Blueprint &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);





    // match: 0x0182B390
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_Blueprint(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ Axon_MetaValue m_xBlueprint;
    /* 0x002C */ Asura_Blueprint_Reference m_xBPRef;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};








































// vtable: 0x01A1722C
class Axon_ChooseNode_ScoreItem_Set : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_Set();
    Axon_ChooseNode_ScoreItem_Set(const Axon_ChooseNode_ScoreItem_Set &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);





    // match: 0x0182BA20
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_Set(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ bool m_bInSet;
    /* 0x0010 */ Axon_MetaValue m_xNode;
    /* 0x0030 */ unsigned int m_uNodeGuid;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};































// vtable: 0x01A172B4
class Axon_ChooseNode_ScoreItem_Range : public Axon_ChooseNode_ScoreItem {
public:
    enum Preference {
        PREF_NONE = 0,
        PREF_NEAREST = 1,
        PREF_FURTHEST = 2,
        PREF_CENTRAL = 3,
        PREF_NUM_PREFS = 4,
    };
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_Range();
    Axon_ChooseNode_ScoreItem_Range(const Axon_ChooseNode_ScoreItem_Range &xRHS);
    virtual ~Axon_ChooseNode_ScoreItem_Range();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);
    // match: 0x0182C210
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_Range(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    float ScoreNodeInternal(const Asura_Vector_3 &xObjectPosition) const;
public:
private:
    /* 0x000C */ unsigned int m_uPref;
    /* 0x0010 */ Axon_MetaValue m_xMinRange;
    /* 0x0030 */ Axon_MetaValue m_xMaxRange;
    /* 0x0050 */ Axon_MetaValue m_xBasePosition;
    /* 0x0070 */ float m_fMinRange;
    /* 0x0074 */ float m_fMaxRange;
    /* 0x0078 */ Asura_Vector_3 m_xBasePositionVec;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};





















































// vtable: 0x01A1739C
class Axon_ChooseNode_ScoreItem_LOF : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_LOF();
    Axon_ChooseNode_ScoreItem_LOF(const Axon_ChooseNode_ScoreItem_LOF &xRHS);
    virtual ~Axon_ChooseNode_ScoreItem_LOF();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);




    // match: 0x0182CFC0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_LOF(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ bool m_bShouldHaveLOF;
    /* 0x0010 */ Axon_MetaValue m_xTargetPosition;
    /* 0x0030 */ unsigned int m_uTargetWPID;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};












































// vtable: 0x01A17424
class Axon_ChooseNode_ScoreItem_CoverFrom : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_CoverFrom();
    Axon_ChooseNode_ScoreItem_CoverFrom(const Axon_ChooseNode_ScoreItem_CoverFrom &xRHS);
    virtual ~Axon_ChooseNode_ScoreItem_CoverFrom();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);




    // match: 0x0182D720
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_CoverFrom(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ Axon_MetaValue m_xTargetPosition;
    /* 0x002C */ bool m_bMustSeePositionFromEmerge;
    /* 0x0030 */ Asura_Vector_3 m_xTargetPositionVec;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};











































// vtable: 0x01A174B4
class Axon_ChooseNode_ScoreItem_Direction : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_Direction();
    Axon_ChooseNode_ScoreItem_Direction(const Axon_ChooseNode_ScoreItem_Direction &xRHS);
    virtual ~Axon_ChooseNode_ScoreItem_Direction();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);




    // match: 0x0182E090
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_Direction(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ Axon_MetaValue m_xStart1;
    /* 0x002C */ Axon_MetaValue m_xStart2;
    /* 0x004C */ Axon_MetaValue m_xEnd2;
    /* 0x006C */ Axon_MetaValue m_xAngle;
    /* 0x008C */ Axon_MetaValue m_xMaxAngle;
    /* 0x00AC */ Asura_Vector_3 m_xStart1V;
    /* 0x00B8 */ Asura_Vector_3 m_xDirection2;
    /* 0x00C4 */ float m_fIdealAngle;
    /* 0x00C8 */ float m_fRangeScalar;
    /* 0x00CC */ float m_fMaximumAngle;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};


















































// vtable: 0x01A17544
class Axon_ChooseNode_ScoreItem_RandomRejection : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_RandomRejection();
    Axon_ChooseNode_ScoreItem_RandomRejection(const Axon_ChooseNode_ScoreItem_RandomRejection &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);





    // match: 0x0182EE10
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_RandomRejection(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ Axon_MetaValue m_xRejectionProbability;
    /* 0x002C */ float m_fRejectionProbability;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};



















































// vtable: 0x01A175D8
class Axon_ChooseNode_ScoreItem_ObjectType : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_ObjectType();
    Axon_ChooseNode_ScoreItem_ObjectType(const Axon_ChooseNode_ScoreItem_ObjectType &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;






    // match: 0x0182F4C0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_ObjectType(*this); }
    virtual unsigned short GetObjectClassification() const; // vtable +0x1C
    virtual unsigned int GetMaxObjectCount() const; // vtable +0x20
    virtual void BuildObjectDataList(const Axon_Behaviour &xOwnerBehaviour, const float fRange, const Asura_Vector_3 &xBasePosition, Axon_ChooseNode_ObjectData *pxODs, unsigned int &uNumODs, const unsigned int uMaxNumODs) const; // vtable +0x24
    void ForceObjectType(const unsigned int);








    // match: 0x0149D980
    bool GetIncludeOccupiedNodes() const { return m_bIncludeOccupiedNodes; }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;

    // match: 0x0149D010
    unsigned int GetObjectType() const { return m_uObjectType; }
private:
    /* 0x000C */ unsigned int m_uObjectType;
    /* 0x0010 */ bool m_bIncludeOccupiedNodes;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION;
};








































// vtable: 0x01A177A4
class Axon_ChooseNode_ScoreItem_WaypointZone : public Axon_ChooseNode_ScoreItem {
public:
    typedef Axon_ChooseNode_ScoreItem PARENT;
    Axon_ChooseNode_ScoreItem_WaypointZone();
    Axon_ChooseNode_ScoreItem_WaypointZone(const Axon_ChooseNode_ScoreItem_WaypointZone &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour);


    // match: 0x0182FEE0
    virtual Axon_ChooseNode_ScoreItem *Clone() const { return new Axon_ChooseNode_ScoreItem_WaypointZone(*this); }
protected:
    virtual float ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const;
private:
    /* 0x000C */ Axon_MetaValue m_xPositionOfValidWaypointZone;
    /* 0x002C */ unsigned int m_uValidWaypointZone;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};

Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Axon_ChooseNode_ScoreItem &xValue);
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Axon_ChooseNode_ScoreItem &xValue);
