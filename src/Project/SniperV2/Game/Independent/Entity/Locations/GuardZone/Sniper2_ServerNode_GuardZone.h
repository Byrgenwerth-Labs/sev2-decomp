#pragma once
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Locations/GuardZone/Asura_ServerNode_GuardZone.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Vector_3;
class Sniper2_ServerNode_OrientedNode;

// vtable: 0x019EC550
class Sniper2_ServerNode_GuardZone : public Asura_ServerNode_GuardZone {
public:
    enum GUARD_ZONE_PATROL_TYPES {
        GUARD_ZONE_PATROL_TYPE_LOOPING = 0,
        GUARD_ZONE_PATROL_TYPE_PING_PONG = 1,
        GUARD_ZONE_PATROL_TYPE_RANDOM = 2,
        NUM_GUARD_ZONE_PATROL_TYPES = 3,
    };
    enum {
        CURRENT_CHUNK_VERSION = 1000,
    };
    Sniper2_ServerNode_GuardZone(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerNode_GuardZone();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);




















    // match: 0x0150EA20
    static Asura_Entity *Create(unsigned int uGuid) { return new Sniper2_ServerNode_GuardZone(SNIPER2_ENTITYCLASS_GUARDZONE, uGuid); }
    static Sniper2_ServerNode_GuardZone *FindEntity(unsigned int);
    // match: 0x0160F5A0
    static const Asura_Hashed_List<Sniper2_ServerNode_GuardZone> *GetList() { return &s_xList; }
    Sniper2_ServerNode_OrientedNode *GetNearestGuardPoint(const Asura_Vector_3 &xPosition);
    Sniper2_ServerNode_OrientedNode *GetRandomGuardPoint();
    Sniper2_ServerNode_OrientedNode *GetNextLoopingGuardPoint(const unsigned int uCurrentGPGuid);
    Sniper2_ServerNode_OrientedNode *GetNextPingPongGuardPoint(const unsigned int uCurrentGPGuid);
    unsigned int GetGuidFromGPPatrolOrder(const unsigned int uPatrolOrder) const;
    unsigned int GetPatrolType();
    unsigned int GetNextLoopingPatrolOrderPos(unsigned int uPatrolOrderPos);
    unsigned int GetNextPingPongPatrolOrderPos(unsigned int uPatrolOrderPos);
    typedef Asura_ServerNode_GuardZone PARENT;
private:
    static Asura_Hashed_List<Sniper2_ServerNode_GuardZone> s_xList;
    /* 0x0064 */ unsigned int m_iPatrolType;
    /* 0x0068 */ unsigned int m_uPingPongDirection;
public:
};
