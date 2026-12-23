#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Interface.h"

class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// guess: Axon_GS2_NodeExitConditions: its type record stands among enums of headers Axon_Brain.cpp reads;
// it does not read Axon_BehaviourParams_GS2Node.h. HasNextGuidControl compares m_iExitConditions with 3
// pdbx: 0x4840, 4 bytes
enum Axon_GS2_NodeExitConditions {
    AXON_GS2_NEC_NONE = 0,
    AXON_GS2_NEC_TIMEOUT = 1,
    AXON_GS2_NEC_ANIMS_FINISHED = 2,
    AXON_GS2_NEC_NEXT_NODE_FREE = 3,
    AXON_GS2_NEC_NUM_CORE_CONDITIONS = 4,
    AXON_GS2_NEC_FIRST_PROJECT_SPECIFIC = 1000,
};

// vtable: 0x01A13270
class Axon_Behaviour_GS2Node : public Axon_Behaviour_GS2Interface {
public:
    enum State {
        UNSET = 0,
        WAITING = 1,
        FINISHED = 2,
        NUM_STATES = 3,
    };
    typedef Axon_Behaviour_GS2Interface PARENT;
    Axon_Behaviour_GS2Node(Axon_Brain &xBrain);
    Axon_Behaviour_GS2Node(const unsigned int uBehaviourType, Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    // match: 0x01805700
    virtual Axon_Behaviour::CanRunResult CanRun() { return Axon_Behaviour::CAN_RUN; }
    // match: 0x01805740
    virtual const char *GetName() const { return "GS2 Node"; }
    // match: 0x01805780
    virtual bool HasNextGuidControl() { return m_iExitConditions == 3; }
    // match: 0x018057D0
    virtual unsigned int GetNextGamesceneEntityGuid() { return m_uLinkToTake; }
    // match: 0x01805810
    virtual float GetRemainingTimeslice() { return m_fRemainingTimeslice; }
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool InitialiseExitConditions(); // vtable +0x84
    virtual bool UpdateExitConditions(const float fTimeslice); // vtable +0x88
    virtual void ShutdownExitConditions(); // vtable +0x8C
    int GetExitConditions() const;
public:
protected:
    void SwitchToState(Axon_Behaviour_GS2Node::State iState);
    bool GetLinkToNextFreeNode(unsigned int &uLinkGuid) const;
private:
    /* 0x0024 */ int m_iState;
    /* 0x0028 */ bool m_bStopHere;
    /* 0x002C */ unsigned int m_uAnimSet;
    /* 0x0030 */ int m_iExitConditions;
    /* 0x0034 */ float m_fExitWaitTime;
    /* 0x0038 */ unsigned int m_uLinkToTake;
    /* 0x003C */ float m_fRemainingTimeslice;
    static const char *s_pszStateStrings[3];
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
