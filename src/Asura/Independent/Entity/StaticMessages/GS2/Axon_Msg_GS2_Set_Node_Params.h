#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;




















































class Axon_Msg_GS2_Set_Node_Params : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;
public:
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    int GetDataValidFlags() const;
    void SetDataValidFlags(int iDataValidFlags);

    // match: 0x018580F0
    // Axon_Msg_GS2_Set_Node_Params::GetStopAtNode
    bool GetStopAtNode() const { return m_bStopAtNode; }
    void SetStopAtNode(bool bStopAtNode);
    // match: 0x01858130
    // Axon_Msg_GS2_Set_Node_Params::GetAnimSet
    unsigned int GetAnimSet() const { return m_uAnimSet; }
    void SetAnimSet(unsigned int uAnimSet);
    // match: 0x01858170
    // Axon_Msg_GS2_Set_Node_Params::GetExitCondition
    int GetExitCondition() const { return m_iExitCondition; }
    void SetExitCondition(int iExitCondition);
    // match: 0x018581B0
    // Axon_Msg_GS2_Set_Node_Params::GetMinExitWaitTime
    float GetMinExitWaitTime() const { return m_fMinExitWaitTime; }
    void SetMinExitWaitTime(float fMinExitWaitTime);
    // match: 0x018581F0
    // Axon_Msg_GS2_Set_Node_Params::GetMaxExitWaitTime
    float GetMaxExitWaitTime() const { return m_fMaxExitWaitTime; }
    void SetMaxExitWaitTime(float fMaxExitWaitTime);
    // match: 0x01858230
    // Axon_Msg_GS2_Set_Node_Params::IsStopAtNodeSet
    bool IsStopAtNodeSet() const { return (m_iDataValidFlags & STOP_AT_NODE) != 0; }
    // match: 0x01858280
    // Axon_Msg_GS2_Set_Node_Params::IsAnimSetSet
    bool IsAnimSetSet() const { return (m_iDataValidFlags & ANIM_SET) != 0; }
    // match: 0x018582D0
    // Axon_Msg_GS2_Set_Node_Params::IsExitConditionSet
    bool IsExitConditionSet() const { return (m_iDataValidFlags & EXIT_CONDITION) != 0; }
    // match: 0x01858320
    // Axon_Msg_GS2_Set_Node_Params::IsMinExitWaitTimeSet
    bool IsMinExitWaitTimeSet() const { return (m_iDataValidFlags & MIN_EXIT_WAIT_TIME) != 0; }
    // match: 0x01858370
    // Axon_Msg_GS2_Set_Node_Params::IsMaxExitWaitTimeSet
    bool IsMaxExitWaitTimeSet() const { return (m_iDataValidFlags & MAX_EXIT_WAIT_TIME) != 0; }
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
private:
    /* 0x0000 */ int m_iDataValidFlags;
    /* 0x0004 */ bool m_bStopAtNode;
    /* 0x0008 */ unsigned int m_uAnimSet;
    /* 0x000C */ int m_iExitCondition;
    /* 0x0010 */ float m_fMinExitWaitTime;
    /* 0x0014 */ float m_fMaxExitWaitTime;
    static bool s_bRequestRefreshMessageOverlay;
};
