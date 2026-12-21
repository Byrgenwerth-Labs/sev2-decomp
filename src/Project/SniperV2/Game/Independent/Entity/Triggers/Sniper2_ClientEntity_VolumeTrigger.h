#pragma once

#include "Entity/Triggers/Asura_ClientEntity_VolumeTrigger.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
// vtable: 0x019DD090
// vtable: 0x019DD020
// pdbx: 0x23A33, 72 bytes
class Sniper2_ClientEntity_VolumeTrigger : public Asura_ClientEntity_VolumeTrigger {
public:
    virtual ~Sniper2_ClientEntity_VolumeTrigger();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual void Update();
protected:
    Sniper2_ClientEntity_VolumeTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Stream &xStream);
    virtual bool IsVolumeOccupied();
    // match: 0x01522A70
    virtual bool SendMessagesOnClient() { return m_bTriggersOnClient; }
    /* 0x0028 */ unsigned int m_uTriggerTypeFlags;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_VolumeTrigger> s_xList;
public:
    typedef Asura_ClientEntity_VolumeTrigger PARENT;
};
