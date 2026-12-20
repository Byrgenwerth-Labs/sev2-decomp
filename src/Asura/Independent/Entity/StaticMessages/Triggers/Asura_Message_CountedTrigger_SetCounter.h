#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F02, 8 bytes
class Asura_Message_CountedTrigger_SetCounter : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 2,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetCounter(int);
    // match: 0x00E7BCB0
    int GetCounter() const { return m_iCounter; }
    void SetSendMessages(bool);
    // match: 0x00E7BCF0
    int GetSendMessages() const { return m_bSendMessages; }
    void SetSendInterveningMessages(bool);
    // match: 0x00E7BD30
    int GetSendInterveningMessages() const { return m_bSendInterveningMessages; }
protected:
    static bool ShouldEnableSendMessages(void *);
    static bool ShouldEnableSendInterveningMessages(void *);
private:
    /* 0x0000 */ int m_iCounter;
    /* 0x0004 */ bool m_bSendMessages;
    /* 0x0005 */ bool m_bSendInterveningMessages;
public:
};
