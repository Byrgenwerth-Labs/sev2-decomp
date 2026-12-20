#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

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
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
