#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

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

// pdbx: 0x4D18, 64 bytes, vtable 0x01A2105C
class Axon_BehaviourParams_BTD_SendMessages : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_SendMessages(const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams_BTD_SendMessages();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ Axon_BTD_SendMessages_Messages m_axMessages[4];
    static const char *s_aszEventStrings[4];
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};







// match: 0x0186E9C0
inline Axon_BehaviourParams_BTD_SendMessages::~Axon_BehaviourParams_BTD_SendMessages() { }



// match: 0x0186E8C0
inline const char *Axon_BehaviourParams_BTD_SendMessages::GetTypeName() const { return Axon_BehaviourParams_BTD_SendMessages::GetTypeNameStatic(); }
// match: 0x0186E910
inline const char *Axon_BehaviourParams_BTD_SendMessages::GetTypeNameStatic() { return "Send Messages"; }
