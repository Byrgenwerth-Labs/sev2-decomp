#include "Sniper2_Behaviour_BTA_ChangeWeapon.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ChangeWeapon.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"




// data: 0x01A31CBC
static const char *s_aszChangeWeaponToStrings[Sniper2_BehaviourParams_BTA_ChangeWeapon::NUM_SNIPER2_CHANGE_WEAPON_TO_TYPES] = { "RIFLE", "PISTOL", "OTHER" };















// match: 0x01484FD0
// Sniper2_Behaviour_BTA_ChangeWeapon::Sniper2_Behaviour_BTA_ChangeWeapon
Sniper2_Behaviour_BTA_ChangeWeapon::Sniper2_Behaviour_BTA_ChangeWeapon(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_CHANGEWEAPON, xBrain), m_iChangeWeaponToType(0)
{
}
// match: 0x01485110
bool Sniper2_Behaviour_BTA_ChangeWeapon::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_CHANGEWEAPON) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01485190
bool Sniper2_Behaviour_BTA_ChangeWeapon::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    if (bOk) {

        if (DoChangeWeapon()) {

            SetFinished(true);
        }
        else {

            bOk = false;
        }
    }

    if (!bOk) {

        SetInError(true);
        SetFinished(true);
    }

    return bOk;
}
// match: 0x01485240
void Sniper2_Behaviour_BTA_ChangeWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_ChangeWeapon::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        xStream >> m_iChangeWeaponToType;
    }
}
// match: 0x01485390
void Sniper2_Behaviour_BTA_ChangeWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_iChangeWeaponToType;
}
// match: 0x01485410
void Sniper2_Behaviour_BTA_ChangeWeapon::HandleParams(const Axon_BehaviourParams *pxParams)
{
    if (pxParams->IsBaseOrDerivativeOf(SNIPER2_BEHAVIOUR_TYPE_BTA_CHANGEWEAPON)) {

        const Sniper2_BehaviourParams_BTA_ChangeWeapon *pxCWParams = static_cast<const Sniper2_BehaviourParams_BTA_ChangeWeapon *>(pxParams);
        m_iChangeWeaponToType = pxCWParams->m_iChangeWeaponToType;
    }
}
// match: 0x014854A0
// stop: relocation CRC: ucIgnore scope 17, ours 14; three more scopes before the assert, no PDB block or line entry shows whose
bool Sniper2_Behaviour_BTA_ChangeWeapon::DoChangeWeapon() const {
    Sniper2_ServerEntity_Actor &xOurServerActor = GetProjectBrain().GetActor();
    if (xOurServerActor.GetInventorySystem()) {

        Sniper2_Inventory_System *pxInventorySystem = xOurServerActor.GetInventorySystem();
        Sniper2_Inventory_Group *pxWeaponGroup = pxInventorySystem->GetGroup(0xD0CDC21C);

        if (pxWeaponGroup != NULL && pxWeaponGroup->IsCurrentItemActive()) {

            Sniper2_Inventory_Item *pxCurrentWeapon = pxWeaponGroup->GetCurrentInventoryItem();

            if (pxCurrentWeapon != NULL && pxCurrentWeapon->IsIdling(true)) {

                switch (m_iChangeWeaponToType)
                {
                case Sniper2_BehaviourParams_BTA_ChangeWeapon::SNIPER2_CHANGE_WEAPON_TO_RIFLE:

                        return pxWeaponGroup->SetCurrentItem(xOurServerActor.GetWeaponInSlot(SNIPER2_WEAPON_SLOT_SNIPERRIFLE), false);


                case Sniper2_BehaviourParams_BTA_ChangeWeapon::SNIPER2_CHANGE_WEAPON_TO_PISTOL:

                        return pxWeaponGroup->SetCurrentItem(xOurServerActor.GetWeaponInSlot(SNIPER2_WEAPON_SLOT_PISTOL), false);


                case Sniper2_BehaviourParams_BTA_ChangeWeapon::SNIPER2_CHANGE_WEAPON_TO_OTHER:

                        return pxWeaponGroup->SetCurrentItem(xOurServerActor.GetWeaponInSlot(SNIPER2_WEAPON_SLOT_OTHER), false);


                default:
                    ASURA_ASSERT(false, "Sniper2_Behaviour_BTA_ChangeWeapon::DoChangeWeapon() - Tried to change to unknown weapon type");
                }
            }
        }
    }

    return false;
}








// match: 0x014859D0
// Sniper2_Behaviour_BTA_ChangeWeapon::RenderDebugInfo
void Sniper2_Behaviour_BTA_ChangeWeapon::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "Change Weapon To: %s ", s_aszChangeWeaponToStrings[m_iChangeWeaponToType]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
