#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F06, 8 bytes
class Asura_Message_CountedTrigger_AddCounter : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 2,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetChange(int);
    // match: 0x00E7BDB0
    int GetChange() const { return m_iChange; }
    void SetSendMessages(bool);
    // match: 0x00E7BDF0
    int GetSendMessages() const { return m_bSendMessages; }
    void SetSendInterveningMessages(bool);
    // match: 0x00E7BE30
    int GetSendInterveningMessages() const { return m_bSendInterveningMessages; }
protected:
    static bool ShouldEnableSendMessages(void *);
    static bool ShouldEnableSendInterveningMessages(void *);
private:
    /* 0x0000 */ int m_iChange;
    /* 0x0004 */ bool m_bSendMessages;
    /* 0x0005 */ bool m_bSendInterveningMessages;
public:
};
