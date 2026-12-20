#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Msg_Move;

// vtable: 0x01A1DBA0
class Axon_BehaviourParams_BTA_PlayMove : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_PlayMove(const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams_BTA_PlayMove();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0185EC50
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185ECA0
    static const char *GetTypeNameStatic() { return "Play Move"; }
    /* 0x0020 */ unsigned int m_uMoveHashID;
    /* 0x0024 */ Asura_Msg_Move *m_pxMsgMove;
    /* 0x0028 */ bool m_xCanBeInterrupted;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};
