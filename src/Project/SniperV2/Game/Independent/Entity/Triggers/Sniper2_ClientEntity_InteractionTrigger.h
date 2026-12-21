#pragma once

#include "Entity/Triggers/Asura_ClientEntity_VolumeTrigger.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;
// vtable: 0x019DCCB8
// vtable: 0x019DCD28
class Sniper2_ClientEntity_InteractionTrigger : public Asura_ClientEntity_VolumeTrigger {
public:
    typedef Asura_ClientEntity_VolumeTrigger PARENT;
    virtual ~Sniper2_ClientEntity_InteractionTrigger();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    // match: 0x0170DEB0
    // Sniper2_ClientEntity_InteractionTrigger::GetList
    static Asura_Hashed_List<Sniper2_ClientEntity_InteractionTrigger> *GetList() { return &s_xList; }
    static Sniper2_ClientEntity_InteractionTrigger *FindEntity(unsigned int);
    void SetUseDirection(bool);
    void SetDirectionTolerance(float);
    void SetDirection(Asura_Vector_3);
    bool CanBeTriggered();
    // match: 0x0170DEF0
    // Sniper2_ClientEntity_InteractionTrigger::SetTriggered
    void SetTriggered() { m_bTrigger = true; }
protected:
    Sniper2_ClientEntity_InteractionTrigger(unsigned short uClassification, unsigned int uGuid);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Stream &xStream);
    virtual bool ShouldTrigger();
    virtual bool ShouldUnTrigger();
    virtual bool IsVolumeOccupied();
    virtual void OnUnTrigger();
    virtual void OnTrigger();
    /* 0x0028 */ bool m_bUseDirection;
    /* 0x002C */ float m_fDirectionTolerance;
    /* 0x0030 */ Asura_Vector_3 m_xDirection;
    /* 0x003C */ unsigned int m_uPromptTextPage;
    /* 0x0040 */ unsigned int m_uPromptTextHash;
    /* 0x0044 */ bool m_bTrigger;
    /* 0x0045 */ bool m_bWaitForCrouch;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_InteractionTrigger> s_xList;
};
