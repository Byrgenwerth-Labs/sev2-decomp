#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/BT/Axon_Behaviour_BT_Base.h"

class Asura_Chunk_Stream;
class Axon_BehaviourParams;
class Axon_Brain;

// vtable: 0x01A179C8
class Axon_Behaviour_BTC_Base : public Axon_Behaviour_BT_Base {
public:
    enum ConditionCheckContext {
        CCC_CAN_RUN = 0,
        CCC_ACTIVATE = 1,
        CCC_UPDATE = 2,
        CCC_NUM_ENTRIES = 3,
    };
    typedef Axon_Behaviour_BT_Base PARENT;
    Axon_Behaviour_BTC_Base(const unsigned int uBehaviourType, Axon_Brain &xBrain);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool Activate();
    virtual Axon_Behaviour::CanRunResult CanRun();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual bool DoCheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext); // vtable +0x74
    static const float s_fUPDATE_PERIOD_ALWAYS;
    static const float s_fUPDATE_PERIOD_ONCE_PER_FRAME;
    static const float s_fDEFAULT_UPDATE_PERIOD;
protected:
    virtual void Update(const float fTimeslice);
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext) = 0; // vtable +0x78
    bool InMonitorMode() const;
    float GetConditionCheckPeriod() const;
    // match: 0x01831AA0
    void SetConditionResult(const bool bOk) { m_bConditionOk = bOk; }
    // match: 0x01831AF0
    bool GetConditionResult() const { return m_bConditionOk; }
    virtual unsigned int GetDebugTextColour() const;
    const char *GetConditionString() const;
    bool CanCheckCondition() const;
    void OnConditionChecked();
private:
    /* 0x003C */ float m_fConditionCheckTime;
    /* 0x0040 */ bool m_bInMonitorMode;
    /* 0x0041 */ bool m_bConditionOk;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};





























// match: 0x014A4AC0
// Axon_Behaviour_BTC_Base::GetDebugTextColour
inline unsigned int Axon_Behaviour_BTC_Base::GetDebugTextColour() const { return 0xFFFFFC09; }
// match: 0x014A5CD0
inline const char *Axon_Behaviour_BTC_Base::GetConditionString() const { return m_bConditionOk ? "T" : "F"; }
