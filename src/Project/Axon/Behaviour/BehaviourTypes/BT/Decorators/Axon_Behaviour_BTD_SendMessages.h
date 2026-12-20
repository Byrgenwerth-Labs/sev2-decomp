#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_SendMessages.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// guess: Axon_BTD_SendMessage_Event: read by 2 modules; narrowest common header (2 readers)
// pdbx: 0x4858, 4 bytes
enum Axon_BTD_SendMessage_Event {
    AXON_BTD_SENDMESSAGES_ONENTRY = 0,
    AXON_BTD_SENDMESSAGES_ONEXIT = 1,
    AXON_BTD_SENDMESSAGES_ONSUCCESS = 2,
    AXON_BTD_SENDMESSAGES_ONFAILURE = 3,
    AXON_BTD_SENDMESSAGES_LASTEVENT = 4,
};

// guess: Axon_Behaviour_BTD_SendMessages: out-of-line functions in Axon_Behaviour_BTD_SendMessages.cpp (10)
// pdbx: 0x53A4, 92 bytes, vtable 0x01A1AE00
class Axon_Behaviour_BTD_SendMessages : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Axon_Behaviour_BTD_SendMessages(Axon_Brain &xBrain);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool Activate();
    virtual void Deactivate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
    void TriggerEvent(Axon_BTD_SendMessage_Event eEvent);
    /* 0x003C */ Axon_BTD_SendMessages_Messages m_axMessages[4];
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
