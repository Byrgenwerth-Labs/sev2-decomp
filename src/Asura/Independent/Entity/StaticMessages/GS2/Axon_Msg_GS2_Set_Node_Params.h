#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x234C9, 24 bytes
class Axon_Msg_GS2_Set_Node_Params : public Asura_StaticMessage_Base {
public:
    enum DataFlags {
        STOP_AT_NODE = 1,
        ANIM_SET = 2,
        EXIT_CONDITION = 4,
        MIN_EXIT_WAIT_TIME = 8,
        MAX_EXIT_WAIT_TIME = 16,
    };
    enum {
        CURRENT_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    int GetDataValidFlags() const;
    void SetDataValidFlags(int);
    bool GetStopAtNode() const;
    void SetStopAtNode(bool);
    unsigned int GetAnimSet() const;
    void SetAnimSet(unsigned int);
    int GetExitCondition() const;
    void SetExitCondition(int);
    float GetMinExitWaitTime() const;
    void SetMinExitWaitTime(float);
    float GetMaxExitWaitTime() const;
    void SetMaxExitWaitTime(float);
    bool IsStopAtNodeSet() const;
    bool IsAnimSetSet() const;
    bool IsExitConditionSet() const;
    bool IsMinExitWaitTimeSet() const;
    bool IsMaxExitWaitTimeSet() const;
private:
    /* 0x0000 */ int m_iDataValidFlags;
    /* 0x0004 */ bool m_bStopAtNode;
    /* 0x0008 */ unsigned int m_uAnimSet;
    /* 0x000C */ int m_iExitCondition;
    /* 0x0010 */ float m_fMinExitWaitTime;
    /* 0x0014 */ float m_fMaxExitWaitTime;
    static bool s_bRequestRefreshMessageOverlay;
public:
};
