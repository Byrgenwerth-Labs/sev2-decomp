#pragma once
#include "Entity/Triggers/Asura_ClientEntity_Activatable.h"
#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"
class Asura_Chunk_Stream;
struct Asura_EventAndMessage;
// vtable: 0x01956C78
// vtable: 0x01956CE8
// pdbx: 0x11E47, 48 bytes
class Asura_ClientEntity_Trigger : public Asura_ClientEntity_Activatable {
public:
    Asura_ClientEntity_Trigger(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ClientEntity_Trigger();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
protected:
    virtual void ReadFromClientCreateStream(Asura_Chunk_Stream &xStream); // vtable +0x18
    virtual bool ShouldTrigger() = 0; // vtable +0x1C
    // match: 0x00E74850
    virtual bool ShouldUnTrigger() { return false; } // vtable +0x20
    // match: 0x00E74890
    virtual void Reset() {} // vtable +0x24
    virtual void OnActivation();
    virtual void OnDeactivation();
    virtual void OnTrigger();
    virtual void OnDestruction();
    virtual void OnUnTrigger();
    // match: 0x00E748D0
    virtual bool SendMessagesOnClient() { return false; } // vtable +0x28
    void SendMessages(int iEventID);
    /* 0x000C */ int m_iNumberOfEvents;
    /* 0x0010 */ Asura_EventAndMessage *m_pxEvents;
};
