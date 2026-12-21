#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// guess: Axon_BTD_SendMessage_Event: the params module uses it and reads this header, not Axon_Behaviour_BTD_SendMessages.h
// pdbx: 0x4858, 4 bytes
enum Axon_BTD_SendMessage_Event {
    AXON_BTD_SENDMESSAGES_ONENTRY = 0,
    AXON_BTD_SENDMESSAGES_ONEXIT = 1,
    AXON_BTD_SENDMESSAGES_ONSUCCESS = 2,
    AXON_BTD_SENDMESSAGES_ONFAILURE = 3,
    AXON_BTD_SENDMESSAGES_LASTEVENT = 4,
};

// guess: Axon_BTD_SendMessages_Messages: out-of-line functions in Axon_BehaviourParams_BTD_SendMessages.cpp (1)
// pdbx: 0x4D1C, 8 bytes
struct Axon_BTD_SendMessages_Messages {
    Axon_BTD_SendMessages_Messages();
    /* 0x0000 */ unsigned short m_usMessageBlock;
    /* 0x0004 */ unsigned int m_uOwnerEventBlock;
};



















// vtable: 0x01A2105C
class Axon_BehaviourParams_BTD_SendMessages : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_SendMessages(const unsigned int uBehaviourType);
    // match: 0x0186E9C0
    virtual ~Axon_BehaviourParams_BTD_SendMessages() { }
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;


    // match: 0x0186E8C0
    virtual const char *GetTypeName() const { return Axon_BehaviourParams_BTD_SendMessages::GetTypeNameStatic(); }
    // match: 0x0186E910
    static const char *GetTypeNameStatic() { return "Send Messages"; }
    /* 0x0020 */ Axon_BTD_SendMessages_Messages m_axMessages[4];
    static const char *s_aszEventStrings[4];
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
