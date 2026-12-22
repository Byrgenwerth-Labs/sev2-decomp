#include "Entity/PhysicalObject/Projectile/Sniper2_ClientEntity_Projectile.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_Projectile_Messages.h"
#include "Animation/Asura_Hierarchy.h"
#include "Core/Asura_HashedList.h"
#include "Network/Asura_Message.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"






























// data: 0x01E6475C
Asura_Hashed_List<Sniper2_ClientEntity_Projectile> Sniper2_ClientEntity_Projectile::s_xList(6u, false);

















// match: 0x015BD1F0
// Sniper2_ClientEntity_Projectile::Sniper2_ClientEntity_Projectile
Sniper2_ClientEntity_Projectile::Sniper2_ClientEntity_Projectile(unsigned short usClassification)
    : Asura_Entity(usClassification, 999u)
    , Asura_ClientEntity_PhysicalObject(usClassification)
    , PARENT(usClassification)
    , m_uOwnerGuid(999u)
    , m_uParentMarkerHashID(0u)
    , m_bIsLaunched(false)
{
    SetEntityAlwaysMoves(true);
    s_xList.AddToList(this, true);
}

// match: 0x015BD3B0
// Sniper2_ClientEntity_Projectile::~Sniper2_ClientEntity_Projectile
Sniper2_ClientEntity_Projectile::~Sniper2_ClientEntity_Projectile()
{
    s_xList.RemoveFromList(this);
}

// match: 0x015BD4D0
// Sniper2_ClientEntity_Projectile::HandleMessage
bool Sniper2_ClientEntity_Projectile::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_CLIENTUPDATE:
        {
            const Sniper2_Message_ProjectileClientUpdate *pxData = static_cast<const Sniper2_Message_ProjectileClientUpdate *>(pxMessage->GetData());
            ProcessClientUpdate(pxData, pxMessage->GetSentTime(), true);
            return true;
        }
    case ASURA_MSG_LINK_TO_PARENT:
        {
            const Asura_Message_PhysicalObject_LinkToParent *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParent *>(pxMessage->GetData());
            if (pxData == NULL) {
                return true;
            }
            if (GetParentGuid() == pxData->GetParentGuid() && m_uParentMarkerHashID == pxData->GetMarkerHash()) {
                return true;
            }
            if (GetParentGuid() != 999u) {
                UnlinkFromParent(pxMessage->GetSentTime());
            }
            if (pxData->GetParentGuid() == 999u) {
                m_uParentMarkerHashID = 0u;
                return true;
            }
            m_uParentMarkerHashID = pxData->GetMarkerHash();
            return PARENT::HandleMessage(pxMessage);
        }
    case ASURA_MSG_UNLINK_FROM_PARENT:
        {
            m_uParentMarkerHashID = 0u;
            if (GetParentGuid() == 999u) {
                return true;
            }
            return PARENT::HandleMessage(pxMessage);
        }
    default:
        return PARENT::HandleMessage(pxMessage);
    }
}

// match: 0x015BD750
// Sniper2_ClientEntity_Projectile::ProcessClientUpdate
void Sniper2_ClientEntity_Projectile::ProcessClientUpdate(const Sniper2_Message_ProjectileClientUpdate *pxData, float fServerTime, const bool bProcessPosAndOri)
{
    m_uOwnerGuid = pxData->GetOwnerGuid();
    m_bIsLaunched = pxData->IsLaunched();
    Asura_ClientEntity_PhysicalObject::ProcessClientUpdate(pxData, fServerTime, bProcessPosAndOri, ASURA_MSG_CLIENTUPDATE);
}
