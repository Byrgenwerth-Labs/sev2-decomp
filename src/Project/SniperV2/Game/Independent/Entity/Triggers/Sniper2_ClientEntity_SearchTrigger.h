#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Triggers/Sniper2_ClientEntity_InteractionTrigger.h"
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
// vtable: 0x019DCEB8
// vtable: 0x019DCF28
// pdbx: 0x24BED, 116 bytes
class Sniper2_ClientEntity_SearchTrigger : public Sniper2_ClientEntity_InteractionTrigger {
public:
    typedef Sniper2_ClientEntity_InteractionTrigger PARENT;
    virtual ~Sniper2_ClientEntity_SearchTrigger();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    // match: 0x0170DF30
    // Sniper2_ClientEntity_SearchTrigger::GetList
    static const Asura_Hashed_List<Sniper2_ClientEntity_SearchTrigger> *GetList() { return &s_xList; }
    static Sniper2_ClientEntity_SearchTrigger *FindEntity(unsigned int);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    bool UsedForSearchingParts() const;
    // match: 0x01521E00
    bool UsedForPlacingParts() const { return m_bIsPlaced; }
    bool ProcessInput(bool bControlActive);
protected:
    Sniper2_ClientEntity_SearchTrigger(unsigned short uClassification, unsigned int uGuid);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Stream &xStream);
    virtual void OnUnTrigger();
    virtual void OnTrigger();
    virtual void OnStartSearch(unsigned int uSearchingEntity, const bool bSearchActiveFromThisEntity); // vtable +0x34
    virtual void OnCancelSearch(); // vtable +0x38
private:
    void SendStartSearchMessage();
    void SendCancelSearchMessage();
    static Asura_Hashed_List<Sniper2_ClientEntity_SearchTrigger> s_xList;
    /* 0x0048 */ float m_fMaxHoldTime;
    /* 0x004C */ float m_fCurrentHoldTimer;
    /* 0x0050 */ bool m_bSearching;
    /* 0x0051 */ bool m_bIsSearched;
    /* 0x0052 */ bool m_bIsPlaced;
    /* 0x0054 */ unsigned int m_uSearchingEntity;
};
