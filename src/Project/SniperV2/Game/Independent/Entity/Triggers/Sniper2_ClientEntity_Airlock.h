#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Triggers/Asura_ClientEntity_VolumeTrigger.h"
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;
// vtable: 0x019DCB58
// vtable: 0x019DCBC8
// pdbx: 0x23828, 84 bytes
class Sniper2_ClientEntity_Airlock : public Asura_ClientEntity_VolumeTrigger {
public:
    virtual ~Sniper2_ClientEntity_Airlock();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    // match: 0x017124F0
    // Sniper2_ClientEntity_Airlock::GetList
    static const Asura_Hashed_List<Sniper2_ClientEntity_Airlock> *GetList() { return &s_xList; }
    static Sniper2_ClientEntity_Airlock *FindEntity(unsigned int);
    // match: 0x01712530
    // Sniper2_ClientEntity_Airlock::GetCurrentDirection
    const Asura_Vector_3 &GetCurrentDirection() const { return m_xCurrentDirection; }
    // match: 0x01712570
    // Sniper2_ClientEntity_Airlock::IsBlocker
    bool IsBlocker() const { return m_bBlocker; }
    // match: 0x017125B0
    // Sniper2_ClientEntity_Airlock::IsReversed
    bool IsReversed() const { return m_bReversed; }
protected:
    Sniper2_ClientEntity_Airlock(unsigned int uGuid);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Stream &xStream);
    virtual bool ShouldTrigger();
    virtual bool ShouldUnTrigger();
    virtual bool IsVolumeOccupied();
    virtual void OnUnTrigger();
    virtual void OnTrigger();
    /* 0x0028 */ Asura_Vector_3 m_xCurrentDirection;
    /* 0x0034 */ bool m_bBlocker;
    /* 0x0035 */ bool m_bReversed;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_Airlock> s_xList;
public:
    typedef Asura_ClientEntity_VolumeTrigger PARENT;
};
