#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Msg_Move;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;






















// vtable: 0x01A15A20
// pdbx: 0x4BE6, 72 bytes, vtable 0x01A15A20
class Axon_Behaviour_BTA_PlayMove : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_PlayMove(Axon_Brain &xBrain);
    virtual ~Axon_Behaviour_BTA_PlayMove();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool Activate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:

    // match: 0x01490570
    // Axon_Behaviour_BTA_PlayMove::UpdateMessageData
    virtual bool UpdateMessageData() { return true; }
    // match: 0x014905B0
    Asura_Msg_Move *GetMoveMsgData() { return m_pxMoveMsg; }
    // match: 0x01490350
    unsigned int GetMoveHashID() const { return m_uMoveHashID; }
private:
    bool StartMove();
    virtual bool CanTerminate() const;
    bool GetCanBeInterrupted(bool &bCanBeInterrupted) const;
    /* 0x003C */ unsigned int m_uMoveHashID;
    /* 0x0040 */ Asura_Msg_Move *m_pxMoveMsg;
    /* 0x0044 */ bool m_bDeleteMoveMsg;
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};
