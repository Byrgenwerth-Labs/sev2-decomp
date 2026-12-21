#pragma once

#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Entity/Asura_Entity_Property.h"

enum Axon_BehaviourParams_Types {
    AXON_BP_TYPE_NONE = 0,
    AXON_BP_TYPE_BLANK = 1,
    AXON_BP_TYPE_GS2_NODE = 2,
    AXON_BP_TYPE_GS2_SPLINE = 3,
    AXON_BP_TYPE_GS2_ATTRACTOR_ENROUTE = 4,
    AXON_BP_TYPE_BT_BASE = 99,
    AXON_BP_TYPE_BTA_BASE = 100,
    AXON_BP_TYPE_BTA_USE_GUARD_ZONE = 101,
    AXON_BP_TYPE_BTA_FOLLOW_ACTOR = 102,
    AXON_BP_TYPE_BTA_IDLE = 103,
    AXON_BP_TYPE_BTA_LOOK_AT = 104,
    AXON_BP_TYPE_BTA_WANDER = 105,
    AXON_BP_TYPE_BTA_USE_GS2 = 106,
    AXON_BP_TYPE_BTA_MOVE_TO = 107,
    AXON_BP_TYPE_BTA_PLAY_ANIM = 108,
    AXON_BP_TYPE_BTA_CHOOSE_NODE = 109,
    AXON_BP_TYPE_BTA_SET_VARIABLE = 110,
    AXON_BP_TYPE_BTA_PLAY_MOVE = 111,
    AXON_BP_TYPE_BTA_TURN_TO = 112,
    AXON_BP_TYPE_BTA_PLAY_DIALOGUE = 113,
    AXON_BP_TYPE_BTA_LEAVE_GS2_NODE = 114,
    AXON_BP_TYPE_BTA_EXIT_GAMESCENE = 115,
    AXON_BP_TYPE_BTA_DBG_OUTPUT_TO_LOG = 116,
    AXON_BP_TYPE_BTA_MOVE_AWAY_FROM = 117,
    AXON_BP_TYPE_BTA_USE_COVERPOINT = 118,
    AXON_BP_TYPE_BTA_DBG_OUTPUT_TO_ACTOR = 119,
    AXON_BP_TYPE_BTA_DBG_BREAKPOINT = 120,
    AXON_BP_TYPE_BTA_EXPR_SET_VARIABLE = 121,
    AXON_BP_TYPE_BTA_PLAY_SOUND_EVENT = 122,
    AXON_BP_TYPE_BTA_TELEPORT_TO = 123,
    AXON_BP_TYPE_BTM_BASE = 700,
    AXON_BP_TYPE_BTM_SERIAL = 701,
    AXON_BP_TYPE_BTM_PROBABILITY = 702,
    AXON_BP_TYPE_BTM_PARALLEL = 703,
    AXON_BP_TYPE_BTM_CONTINUOUS = 704,
    AXON_BP_TYPE_BTM_REFERENCE = 705,
    AXON_BP_TYPE_BTM_SENTINEL = 706,
    AXON_BP_TYPE_BTD_BASE = 800,
    AXON_BP_TYPE_BTD_TIMER = 801,
    AXON_BP_TYPE_BTD_LOOP = 802,
    AXON_BP_TYPE_BTD_ALWAYS_FAIL = 803,
    AXON_BP_TYPE_BTD_ALWAYS_SUCCEED = 804,
    AXON_BP_TYPE_BTD_BLACKBOARD = 805,
    AXON_BP_TYPE_BTD_LOCK_NODE = 806,
    AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_LOG = 807,
    AXON_BP_TYPE_BTD_TIMER_FILTER = 808,
    AXON_BP_TYPE_BTD_SEND_MESSAGES = 809,
    AXON_BP_TYPE_BTD_SET_VARIABLE = 810,
    AXON_BP_TYPE_BTD_MODIFY_PATH_FIND = 811,
    AXON_BP_TYPE_BTD_SPEED = 812,
    AXON_BP_TYPE_BTD_STOPWATCH = 813,
    AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_ACTOR = 814,
    AXON_BP_TYPE_BTD_DBG_BREAKPOINT = 815,
    AXON_BP_TYPE_BTD_EXPR_SET_VARIABLE = 816,
    AXON_BP_TYPE_BTC_BASE = 900,
    AXON_BP_TYPE_BTC_HAS_THREAT = 901,
    AXON_BP_TYPE_BTC_HEALTH_CHECK = 903,
    AXON_BP_TYPE_BTC_RANGE_CHECK = 904,
    AXON_BP_TYPE_BTC_LOS_CHECK = 905,
    AXON_BP_TYPE_BTC_CAN_PATHFIND_BETWEEN = 906,
    AXON_BP_TYPE_BTC_CONDITION = 907,
    AXON_BP_TYPE_BTC_AND = 908,
    AXON_BP_TYPE_BTC_OR = 909,
    AXON_BP_TYPE_BTC_PLAYING_MOVE = 910,
    AXON_BP_TYPE_BTC_CAN_SEE = 911,
    AXON_BP_TYPE_BTC_PROVIDES_COVER_FROM = 912,
    AXON_BP_TYPE_BTC_ORIENTATION_CHECK = 913,
    AXON_BP_TYPE_BTC_CAN_PLAY_MOVE = 914,
    AXON_BP_TYPE_BTC_NOT = 915,
    AXON_BP_TYPE_BTC_TRUE = 916,
    AXON_BP_TYPE_BTC_FALSE = 917,
    AXON_BP_TYPE_BTC_LOOK_DIRECTION_CHECK = 918,
    AXON_BP_TYPE_BTC_CAN_CHOOSE_NODE = 919,
    AXON_BP_TYPE_BTC_EXPR_CONDITION = 920,
    AXON_BP_TYPE_BTC_LOF_CHECK = 921,
    AXON_BP_TYPE_BTC_PHYSICS_CHECK = 922,
    AXON_BP_TYPE_BTC_WAYPOINT_ZONE_CHECK = 923,
    AXON_BP_TYPE_FIRST_PROJECT_SPECIFIC = 1000,
};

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
    // match: 0x018537A0
    bool IsEnabled() const { return m_bEnabled; }
    // match: 0x014B3CA0
    void SetRequestUpdateOnFinish(const bool bRequestUpdate) { m_bRequestUpdateOnFinish = bRequestUpdate; }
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
    static const unsigned int uCURRENT_TREE_CHUNK_VERSION = 0;
    static const unsigned int uCURRENT_CHUNK_VERSION = 8;
};











// match: 0x017F7240
inline unsigned int Axon_BehaviourParams::GetPerTreeUniqueID() const { return m_uPerTreeUniqueID; }
// match: 0x017F7870
inline unsigned int Axon_BehaviourParams::GetParamsType() const { return m_uParamsType; }
// match: 0x017F78B0
inline unsigned int Axon_BehaviourParams::GetBehaviourType() const { return m_uBehaviourType; }
// match: 0x018049E0
inline bool Axon_BehaviourParams::ShouldRequestUpdateOnFinish() const { return m_bRequestUpdateOnFinish; }









// match: 0x017F6CC0
inline bool Axon_BehaviourParams::IsBaseOrDerivativeOf(const unsigned int uParamsType) const { return uParamsType == AXON_BP_TYPE_BLANK; }
// match: 0x017F6D10
inline const char *Axon_BehaviourParams::GetTypeName() const { return GetTypeNameStatic(); }
// match: 0x017F6FA0
inline Axon_BehaviourParams *Axon_BehaviourParams::GetChild() const { return m_pxChild; }
// match: 0x017F70A0
inline Axon_BehaviourParams *Axon_BehaviourParams::GetSibling() const { return m_pxSibling; }
// match: 0x01480C20
inline const char *Axon_BehaviourParams::GetName() const
{



    return GetTypeName();

}
// match: 0x017F6D60
inline const char *Axon_BehaviourParams::GetTypeNameStatic() { return "BT Node"; }
