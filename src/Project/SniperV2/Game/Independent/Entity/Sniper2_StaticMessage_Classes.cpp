#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Entity/PhysicalObject/Sniper2_PhysicalObject_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Entity/StaticMessages/Intangible/Squad/Sniper2_Message_SetSquadRoleLimit.h"
#include "Entity/StaticMessages/PhysicalObject/Actor/Sniper2_Message_AddAnchor.h"
#include "Entity/StaticMessages/PhysicalObject/Actor/Sniper2_Message_ClearAnchor.h"
#include "Entity/StaticMessages/PhysicalObject/Actor/Sniper2_Message_StowWeapon.h"
#include "Entity/StaticMessages/PhysicalObject/Actor/Sniper2_Message_UnstowWeapon.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_AddKnowledge.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_RemoveKnowledge.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_SetAlertState.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_SetTargetingPriority.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_ShootAtTarget.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_CommanderEmerge.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_CommanderUnemerge.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_DismountPassengers.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_FireTankGun.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_SetMaxSpeed.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StartVehicle.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopAtNode.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopVehicle.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_VehicleCanStop.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_VehicleCantStop.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_VehicleForceLinkToTake.h"
#include "Entity/StaticMessages/Spawners/Sniper2_Message_Spawn.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"




// data: 0x01A342C0
char *Sniper2_Message_HUD_Prompt_Request::s_szControlMaps[55] = {
    "Pick Up Body", "Reload", "Search Body", "Tag", "Sound Masking",
    "Use Item", "Resuscitate Buddy", "Exit Cover", "Emerge Cover", "Toggle Zoom",
    "Stealth Kill", "Zoom IO", "Leave Turret", "Drop Body", "Vault",
    "Mantle", "Climb", "Look", "Move", "Cover",
    "Crouch/Prone", "Use Turret", "Pick Up Weapon", "Swap Weapon", "Swap Item",
    "Use Crate", "Use Weapon", "Empty Lung", "Show Objective", "Show Map",
    "Binoculars", "Custom 1", "Custom 2", "Custom 3", "Custom 4",
    "Custom 5", "Custom 6", "Custom 7", "Custom 8", "Custom 9",
    "Custom 10", "Custom 11", "Custom 12", "Custom 13", "Custom 14",
    "Custom 15", "Cancel Use Item", "Failed Corpse Search", "Sprint", "Use Trip Mine",
    "Place Item", "Throw Item", "Move Cover", "Dismount Turret", "No Prompt",
};

// data: 0x01E63F28
Sniper2_Message_ConvertPlayerToAI *Sniper2_Message_ConvertPlayerToAI::s_pxCurrentMessage = NULL;
// data: 0x01E63F2C
Sniper2_Message_HUD_Prompt_Request *Sniper2_Message_HUD_Prompt_Request::s_pxCurrentMessage = NULL;
// data: 0x01E63F30
Sniper2_Message_Incoming_Wave_Description *Sniper2_Message_Incoming_Wave_Description::s_pxThis = NULL;























// match: 0x0150F600
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_StaticMessage_System::Project_RegisterStaticMessages()
{
    Asura_StaticMessageNode **ppxNode;
    ppxNode = s_xStaticMessageNodes.Find(121);
    if (ppxNode != NULL)
    {
        delete *ppxNode;
        s_xStaticMessageNodes.Erase(121);
    }


    s_xStaticMessageNodes.Insert(32769, new Asura_StaticMessageDesc<Sniper2_Message_SaveCheckpoint>(32769, NULL));
    s_xStaticMessageNodes.Insert(32817, new Asura_StaticMessageDesc<Sniper2_Message_ReturnToCheckpoint>(32817, NULL));
    s_xStaticMessageNodes.Insert(32771, new Asura_StaticMessageDesc<Sniper2_Message_ForceScoped>(32771, NULL));
    s_xStaticMessageNodes.Insert(32770, new Asura_StaticMessageDesc<Sniper2_Message_ForceUnScoped>(32770, NULL));
    s_xStaticMessageNodes.Insert(32772, new Asura_StaticMessageDesc<Sniper2_Message_ForceCrouch>(32772, NULL));
    s_xStaticMessageNodes.Insert(32773, new Asura_StaticMessageDesc<Sniper2_Message_ForceProne>(32773, NULL));
    s_xStaticMessageNodes.Insert(32774, new Asura_StaticMessageDesc<Sniper2_Message_EndLevel>(32774, NULL));
    s_xStaticMessageNodes.Insert(32776, new Asura_StaticMessageDesc<Sniper2_Message_Squad_AddOrRemove_Member>(32776, NULL));
    s_xStaticMessageNodes.Insert(32777, new Asura_StaticMessageDesc<Sniper2_Message_AddKnowledge>(32777, NULL));
    s_xStaticMessageNodes.Insert(32778, new Asura_StaticMessageDesc<Sniper2_Message_RemoveKnowledge>(32778, NULL));
    s_xStaticMessageNodes.Insert(32779, new Asura_StaticMessageDesc<Sniper2_Message_SetTargetingPriority>(32779, NULL));
    s_xStaticMessageNodes.Insert(32780, new Asura_StaticMessageDesc<Sniper2_Message_SetAlertState>(32780, NULL));
    s_xStaticMessageNodes.Insert(32781, new Asura_StaticMessageDesc<Sniper2_Message_ForceState>(32781, NULL));
    s_xStaticMessageNodes.Insert(121, new Asura_StaticMessageDesc<Sniper2_Message_Spawn>(121, NULL));
    s_xStaticMessageNodes.Insert(32784, new Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Use_Turret>(32784, NULL));
    s_xStaticMessageNodes.Insert(32785, new Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Leave_Turret>(32785, NULL));
    s_xStaticMessageNodes.Insert(32786, new Asura_StaticMessageDesc<Sniper2_Message_Turret_Force_Occupier_Off>(32786, NULL));
    s_xStaticMessageNodes.Insert(32787, new Asura_StaticMessageDesc<Sniper2_Message_StowWeapon>(32787, NULL));
    s_xStaticMessageNodes.Insert(32788, new Asura_StaticMessageDesc<Sniper2_Message_UnstowWeapon>(32788, NULL));
    s_xStaticMessageNodes.Insert(32789, new Asura_StaticMessageDesc<Sniper2_Message_ConvertPlayerToAI>(32789, NULL));
    s_xStaticMessageNodes.Insert(32790, new Asura_StaticMessageDesc<Sniper2_Message_ConvertAIToPlayer>(32790, NULL));
    s_xStaticMessageNodes.Insert(32791, new Asura_StaticMessageDesc<Sniper2_Message_StartVehicle>(32791, NULL));
    s_xStaticMessageNodes.Insert(32792, new Asura_StaticMessageDesc<Sniper2_Message_StopVehicle>(32792, NULL));
    s_xStaticMessageNodes.Insert(32793, new Asura_StaticMessageDesc<Sniper2_Message_DismountPassengers>(32793, NULL));
    s_xStaticMessageNodes.Insert(32794, new Asura_StaticMessageDesc<Sniper2_Message_SetSquadRoleLimit>(32794, NULL));
    s_xStaticMessageNodes.Insert(32795, new Asura_StaticMessageDesc<Sniper2_Message_AddAnchor>(32795, NULL));
    s_xStaticMessageNodes.Insert(32796, new Asura_StaticMessageDesc<Sniper2_Message_ClearAnchor>(32796, NULL));
    s_xStaticMessageNodes.Insert(32797, new Asura_StaticMessageDesc<Sniper2_Message_Add_Tutorial_Prompt>(32797, NULL));
    s_xStaticMessageNodes.Insert(32798, new Asura_StaticMessageDesc<Sniper2_Message_Remove_Tutorial_Prompt>(32798, NULL));
    s_xStaticMessageNodes.Insert(32799, new Asura_StaticMessageDesc<Sniper2_Message_ShootAtTarget>(32799, NULL));
    s_xStaticMessageNodes.Insert(32801, new Asura_StaticMessageDesc<Sniper2_Message_CommanderEmerge>(32801, NULL));
    s_xStaticMessageNodes.Insert(32802, new Asura_StaticMessageDesc<Sniper2_Message_CommanderUnemerge>(32802, NULL));
    s_xStaticMessageNodes.Insert(32800, new Asura_StaticMessageDesc<Sniper2_Message_FireTankGun>(32800, NULL));
    s_xStaticMessageNodes.Insert(32803, new Asura_StaticMessageDesc<Sniper2_Message_StopAtNode>(32803, NULL));
    s_xStaticMessageNodes.Insert(32804, new Asura_StaticMessageDesc<Sniper2_Message_PhysicalObject_SetHealth>(32804, NULL));
    s_xStaticMessageNodes.Insert(32805, new Asura_StaticMessageDesc<Sniper2_Message_Auto_Tag>(32805, NULL));
    s_xStaticMessageNodes.Insert(32806, new Asura_StaticMessageDesc<Sniper2_Message_SetMaxSpeed>(32806, NULL));
    s_xStaticMessageNodes.Insert(32807, new Asura_StaticMessageDesc<Sniper2_Message_DisableControls>(32807, NULL));
    s_xStaticMessageNodes.Insert(32808, new Asura_StaticMessageDesc<Sniper2_Message_EnableControls>(32808, NULL));
    s_xStaticMessageNodes.Insert(32809, new Asura_StaticMessageDesc<Sniper2_Message_LockZoom>(32809, NULL));
    s_xStaticMessageNodes.Insert(32810, new Asura_StaticMessageDesc<Sniper2_Message_UnlockZoom>(32810, NULL));
    s_xStaticMessageNodes.Insert(32811, new Asura_StaticMessageDesc<Sniper2_Message_GiveWeapon>(32811, NULL));
    s_xStaticMessageNodes.Insert(32812, new Asura_StaticMessageDesc<Sniper2_Message_Incoming_Wave_Description>(32812, NULL));
    s_xStaticMessageNodes.Insert(32813, new Asura_StaticMessageDesc<Sniper2_Message_Display_Round_Stats>(32813, NULL));
    s_xStaticMessageNodes.Insert(32814, new Asura_StaticMessageDesc<Sniper2_Message_VehicleForceLinkToTake>(32814, NULL));
    s_xStaticMessageNodes.Insert(32815, new Asura_StaticMessageDesc<Sniper2_Message_VehicleCanStop>(32815, NULL));
    s_xStaticMessageNodes.Insert(32816, new Asura_StaticMessageDesc<Sniper2_Message_VehicleCantStop>(32816, NULL));
    s_xStaticMessageNodes.Insert(32818, new Asura_StaticMessageDesc<Sniper2_Message_SetBulletCamOverrideBlueprint>(32818, NULL));
}







// match: 0x01510E00
void Sniper2_Message_SaveCheckpoint::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01510E40
void Sniper2_Message_SaveCheckpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x01510EA0
void Sniper2_Message_SaveCheckpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}
















// match: 0x01510F40
void Sniper2_Message_ReturnToCheckpoint::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01510F80
void Sniper2_Message_ReturnToCheckpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x01510FE0
void Sniper2_Message_ReturnToCheckpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}
















// match: 0x01511080
void Sniper2_Message_ForceScoped::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x015110C0
void Sniper2_Message_ForceScoped::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x01511120
void Sniper2_Message_ForceScoped::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}
















// match: 0x015111C0
void Sniper2_Message_ForceUnScoped::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01511200
void Sniper2_Message_ForceUnScoped::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x01511260
void Sniper2_Message_ForceUnScoped::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}
















// match: 0x01511300
void Sniper2_Message_ForceCrouch::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01511340
void Sniper2_Message_ForceCrouch::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x015113A0
void Sniper2_Message_ForceCrouch::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}
















// match: 0x01511440
void Sniper2_Message_ForceProne::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01511480
void Sniper2_Message_ForceProne::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x015114E0
void Sniper2_Message_ForceProne::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}
















// match: 0x01511580
void Sniper2_Message_EndLevel::Initialise(Asura_StaticMessage *pxMessage)
{
    m_bIsSuccess = true;
    m_uTextHashID = 0u;
    m_uEndGameState = 0u;
    m_bDisableFade = false;
}

// match: 0x015115E0
void Sniper2_Message_EndLevel::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 3u;

    xStream << m_bIsSuccess;
    xStream << m_uTextHashID;
    xStream << m_uEndGameState;
    xStream << m_bDisableFade;
}

// match: 0x01511680
void Sniper2_Message_EndLevel::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 3u) {

        if (uVersion > 0u) {

            xStream >> m_bIsSuccess;
            if (uVersion < 3u) {


                xStream.Skip(3u);
            }
            xStream >> m_uTextHashID;
            xStream >> m_uEndGameState;
        }
        if (uVersion > 1u) {

            xStream >> m_bDisableFade;
            if (uVersion < 3u) {


                xStream.Skip(3u);


            }
        }
    }
} // pdbx: the closing brace's line entry is line 399
































































// match: 0x015117D0
void Sniper2_Message_InfiltrateMode::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01511810
void Sniper2_Message_InfiltrateMode::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x01511870
void Sniper2_Message_InfiltrateMode::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}














// match: 0x01511910
void Sniper2_Message_Squad_AddOrRemove_Member::Initialise(Asura_StaticMessage *pxMessage)
{
    m_bAdd = true;
    m_uGuidOfEntity = 999u;
}

// match: 0x01511960
void Sniper2_Message_Squad_AddOrRemove_Member::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 2u;
    xStream << m_bAdd;
    xStream << m_uGuidOfEntity;
}
// pdbx: overlap: the first line entry of Sniper2_Message_Squad_AddOrRemove_Member::ReadFromChunkStream is line 513, but line 510 is the first free one
// match: 0x015119E0
void Sniper2_Message_Squad_AddOrRemove_Member::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage) {
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 2u) {
        xStream >> m_bAdd;
        if (uVersion < 2u) {


            xStream.Skip(3u);
        }
        xStream >> m_uGuidOfEntity;
    }
}










































































// match: 0x01511AD0
void Sniper2_Message_SquadOrAI_Use_Turret::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uTurretToUseGuid = 999u;
}

// match: 0x01511B20
void Sniper2_Message_SquadOrAI_Use_Turret::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
    xStream << m_uTurretToUseGuid;
}
// pdbx: overlap: the first line entry of Sniper2_Message_SquadOrAI_Use_Turret::ReadFromChunkStream is line 614, but line 611 is the first free one
// match: 0x01511B90
void Sniper2_Message_SquadOrAI_Use_Turret::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage) {
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_uTurretToUseGuid;
    }
} // pdbx: the closing brace's line entry is line 621





































































// match: 0x01511C40
void Sniper2_Message_SquadOrAI_Leave_Turret::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01511C80
void Sniper2_Message_SquadOrAI_Leave_Turret::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x01511CE0
void Sniper2_Message_SquadOrAI_Leave_Turret::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}
















// match: 0x01511D80
void Sniper2_Message_Turret_Force_Occupier_Off::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01511DC0
void Sniper2_Message_Turret_Force_Occupier_Off::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x01511E20
void Sniper2_Message_Turret_Force_Occupier_Off::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}






















// match: 0x01511EC0
void Sniper2_Message_ForceState::Initialise(Asura_StaticMessage *pxMessage)
{
    m_bForceStance = false;
    m_bForceADS = false;
    m_bForceWeapon = false;
    SetWeaponSlotToUse(SNIPER2_WEAPON_SLOT_NUMSLOTS);
    m_bAiming = false;
    SetStanceToUse(SNIPER2_NUM_STANCES);

}

// match: 0x01511FF0
void Sniper2_Message_ForceState::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 1u;

    xStream << m_uWeaponSlot;
    xStream << m_uStance;
    xStream << m_bAiming;
    xStream << m_bForceStance;
    xStream << m_bForceADS;
    xStream << m_bForceWeapon;
    xStream << m_bInstantTransition;
}

// match: 0x015120D0
void Sniper2_Message_ForceState::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 1u) {

        xStream >> m_uWeaponSlot;
        xStream >> m_uStance;
        xStream >> m_bAiming;
        xStream >> m_bForceStance;
        xStream >> m_bForceADS;
        xStream >> m_bForceWeapon;
        xStream >> m_bInstantTransition;
        if (uVersion < 1u) {


            xStream.Skip(3u);

        }
    }
} // pdbx: the closing brace's line entry is line 809

































































// match: 0x01512220
void Sniper2_Message_ConvertPlayerToAI::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uGS2NodeGuid = 999u;
}

// match: 0x01512270
void Sniper2_Message_ConvertPlayerToAI::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;

    xStream << m_uGS2NodeGuid;
}

// match: 0x015122E0
void Sniper2_Message_ConvertPlayerToAI::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == 0u) {

        xStream >> m_uGS2NodeGuid;
    }
}





























































// match: 0x01512390
void Sniper2_Message_ConvertAIToPlayer::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x015123D0
void Sniper2_Message_ConvertAIToPlayer::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}

// match: 0x01512430
void Sniper2_Message_ConvertAIToPlayer::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}












































































// match: 0x015124D0
void Sniper2_Message_HUD_Prompt_Request::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uPromptID = 54u;
}























// match: 0x01512520
void Sniper2_Message_Add_Tutorial_Prompt::Initialise(Asura_StaticMessage *pxMessage)
{
    Sniper2_Message_HUD_Prompt_Request::Initialise(pxMessage);

    m_bUseCustomText = false;
    m_bPriorityPrompt = false;
    m_uPageHash = 0u;
    m_uTextHash = 0u;
}
// pdbx: overlap: the first line entry of Sniper2_Message_Add_Tutorial_Prompt::WriteToChunkStream is line 1095, but line 1092 is the first free one
// match: 0x015125A0
void Sniper2_Message_Add_Tutorial_Prompt::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const {
    xStream << 10u;
    xStream << m_uPromptID;
    xStream << m_bUseCustomText;
    xStream << m_bUseTimer;
    xStream << m_bPriorityPrompt;
    if (m_bUseCustomText) {

        xStream << m_uPageHash;
        xStream << m_uTextHash;

        return;
    }
    xStream << 0u;
    xStream << 0u;

}
// pdbx: overlap: the first line entry of Sniper2_Message_Add_Tutorial_Prompt::ReadFromChunkStream is line 1116, but line 1113 is the first free one

// match: 0x01512690
void Sniper2_Message_Add_Tutorial_Prompt::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion == 0u) {
        xStream >> m_uPromptID;



        if (m_uPromptID >= 9u) {

            m_uPromptID = m_uPromptID + 1;




            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }



        if (m_uPromptID >= 35u) {

            m_uPromptID = m_uPromptID + 10;
        }


        m_bPriorityPrompt = false;
    }
    else if (uVersion == 1u) {
        xStream >> m_uPromptID;



        if (m_uPromptID >= 9u) {

            m_uPromptID = m_uPromptID + 1;




            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }



        if (m_uPromptID >= 35u) {

            m_uPromptID = m_uPromptID + 10;
        }

        xStream >> m_bUseCustomText;

        if (m_bUseCustomText) {

            xStream >> m_uPageHash;
            xStream >> m_uTextHash;
        }


        m_bPriorityPrompt = false;
    }
    else if (uVersion == 2u) {
        xStream >> m_uPromptID;






        if (m_uPromptID >= 9u) {

            m_uPromptID = m_uPromptID + 1;




            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }



        if (m_uPromptID >= 35u) {

            m_uPromptID = m_uPromptID + 10;
        }

        xStream >> m_bUseCustomText;

        if (m_bUseCustomText) {

            xStream >> m_uPageHash;
            xStream >> m_uTextHash;
        }

        xStream >> m_bUseTimer;


        m_bPriorityPrompt = false;
    }
    else if (uVersion == 3u) {
        xStream >> m_uPromptID;



        if (m_uPromptID >= 9u) {

            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }


        if (m_uPromptID >= 35u) {

            m_uPromptID = m_uPromptID + 10;
        }

        xStream >> m_bUseCustomText;

        if (m_bUseCustomText) {

            xStream >> m_uPageHash;
            xStream >> m_uTextHash;
        }

        xStream >> m_bUseTimer;


        m_bPriorityPrompt = false;
    }
    else if (uVersion == 4u) {
        xStream >> m_uPromptID;



        if (m_uPromptID >= 9u) {

            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }


        if (m_uPromptID >= 35u) {

            m_uPromptID = m_uPromptID + 10;
        }

        xStream >> m_bUseCustomText;
        xStream.Skip(3u);

        if (m_bUseCustomText) {

            xStream >> m_uPageHash;
            xStream >> m_uTextHash;
        }

        xStream >> m_bUseTimer;


        m_bPriorityPrompt = false;
    }
    else if (uVersion == 5u) {
        xStream >> m_uPromptID;



        if (m_uPromptID >= 9u) {

            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }


        if (m_uPromptID >= 35u) {

            m_uPromptID = m_uPromptID + 10;
        }

        xStream >> m_bUseCustomText;
        xStream >> m_bUseTimer;
        xStream.Skip(2u);

        xStream >> m_uPageHash;
        xStream >> m_uTextHash;


        m_bPriorityPrompt = false;
    }
    else if (uVersion == 6u) {
        xStream >> m_uPromptID;



        if (m_uPromptID >= 9u) {

            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }


        if (m_uPromptID >= 35u) {

            m_uPromptID = m_uPromptID + 10;
        }

        xStream >> m_bUseCustomText;
        xStream >> m_bUseTimer;

        xStream >> m_uPageHash;
        xStream >> m_uTextHash;


        m_bPriorityPrompt = false;
    }
    else if (uVersion == 7u) {
        xStream >> m_uPromptID;



        if (m_uPromptID >= 9u) {

            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }


        if (m_uPromptID >= 35u) {

            m_uPromptID = m_uPromptID + 10;
        }

        xStream >> m_bUseCustomText;
        xStream >> m_bUseTimer;
        xStream >> m_bPriorityPrompt;

        m_bPriorityPrompt = false;

        xStream >> m_uPageHash;
        xStream >> m_uTextHash;
    }
    else if (uVersion == 8u) {
        xStream >> m_uPromptID;



        if (m_uPromptID >= 9u) {

            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }


        if (m_uPromptID >= 35u) {

            m_uPromptID = m_uPromptID + 10;
        }

        xStream >> m_bUseCustomText;
        xStream >> m_bUseTimer;
        xStream >> m_bPriorityPrompt;

        xStream >> m_uPageHash;
        xStream >> m_uTextHash;
    }
    else if (uVersion == 9u) {
        xStream >> m_uPromptID;



        if (m_uPromptID >= 9u) {

            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }

        xStream >> m_bUseCustomText;
        xStream >> m_bUseTimer;
        xStream >> m_bPriorityPrompt;

        xStream >> m_uPageHash;
        xStream >> m_uTextHash;
    }
    else if (uVersion == 10u) {
        xStream >> m_uPromptID;
        xStream >> m_bUseCustomText;
        xStream >> m_bUseTimer;
        xStream >> m_bPriorityPrompt;

        xStream >> m_uPageHash;
        xStream >> m_uTextHash;

    }
}












































































































// match: 0x01512FB0
void Sniper2_Message_Remove_Tutorial_Prompt::Initialise(Asura_StaticMessage *pxMessage)
{
    Sniper2_Message_HUD_Prompt_Request::Initialise(pxMessage);
}
// pdbx: overlap: the first line entry of Sniper2_Message_Remove_Tutorial_Prompt::WriteToChunkStream is line 1586, but line 1583 is the first free one
// match: 0x01513010
void Sniper2_Message_Remove_Tutorial_Prompt::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const {
    xStream << 2u;
    xStream << m_uPromptID;
} // pdbx: the closing brace's line entry is line 1590
// pdbx: overlap: the first line entry of Sniper2_Message_Remove_Tutorial_Prompt::ReadFromChunkStream is line 1593, but line 1591 is the first free one
// match: 0x01513080
void Sniper2_Message_Remove_Tutorial_Prompt::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == 0u) {

        xStream >> m_uPromptID;

        if (m_uPromptID >= 9u) {

            m_uPromptID = m_uPromptID + 1;




            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }
    }
    else if (uVersion == 1u) {

        xStream >> m_uPromptID;




        if (m_uPromptID >= 9u) {

            if (m_uPromptID >= 52u) {

                m_uPromptID = m_uPromptID + 1;

            } else {

                m_uPromptID = m_uPromptID + 2;
            }
        }
    }
    else if (uVersion == 2u) {

        xStream >> m_uPromptID;
    }
}
// pdbx: overlap: the first line entry of Sniper2_Message_Auto_Tag::Initialise is line 1644, but line 1641 is the first free one
// match: 0x015131E0
void Sniper2_Message_Auto_Tag::Initialise(Asura_StaticMessage *pxMessage) {
} // pdbx: the closing brace's line entry is line 1645
// pdbx: overlap: the first line entry of Sniper2_Message_Auto_Tag::WriteToChunkStream is line 1648, but line 1647 is the first free one
// match: 0x01513220
void Sniper2_Message_Auto_Tag::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const {
    xStream << 0u;
} // pdbx: the closing brace's line entry is line 1650
// pdbx: overlap: the first line entry of Sniper2_Message_Auto_Tag::ReadFromChunkStream is line 1653, but line 1654 is the first free one
// match: 0x01513280
void Sniper2_Message_Auto_Tag::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage) {
    unsigned int uVersion;
    xStream >> uVersion;
} // pdbx: the closing brace's line entry is line 1656
// pdbx: overlap: the first line entry of Sniper2_Message_DisableControls::Initialise is line 1659, but line 1662 is the first free one
// match: 0x01513320
void Sniper2_Message_DisableControls::Initialise(Asura_StaticMessage *pxMessage) {
    unsigned int u;
    m_uBitfieldSize = 2u;
    u = 0u;
    for (; u < 2u; u = u + 1) {
        m_auControlBitfields[u] = 0u;
    }
} // pdbx: the closing brace's line entry is line 1666
// pdbx: overlap: the first line entry of Sniper2_Message_DisableControls::WriteToChunkStream is line 1669, but line 1674 is the first free one
// match: 0x015133A0
void Sniper2_Message_DisableControls::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const {
    unsigned int u;
    xStream << 0u;
    xStream << 2u;
    u = 0u;
    for (; u < 2u; u = u + 1) {
        xStream << m_auControlBitfields[u];
    }
} // pdbx: the closing brace's line entry is line 1677
// pdbx: overlap: the first line entry of Sniper2_Message_DisableControls::ReadFromChunkStream is line 1680, but line 1687 is the first free one
// match: 0x01513440
void Sniper2_Message_DisableControls::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage) {
    unsigned int uVersion;
    xStream >> uVersion;

    unsigned int uSavedSize;
    xStream >> uSavedSize;
    for (unsigned int u = 0; u < uSavedSize; ++u) {

        if (u < uBITFIELD_SIZE) {

            xStream >> m_auControlBitfields[u];

        } else {

            unsigned int uTemp;
            xStream >> uTemp;
        }
    }
}
// pdbx: overlap: the first line entry of Sniper2_Message_DisableControls::GetControlFlagged is line 1701, but line 1710 is the first free one
// match: 0x01513570
bool Sniper2_Message_DisableControls::GetControlFlagged(unsigned int uControlID) const {
    unsigned int uField;
    unsigned int uBit;
    uField = uControlID >> 5;
    uBit = uControlID - (uField << 5);
    return (1 << uBit & m_auControlBitfields[uField]) != 0;
} // pdbx: the closing brace's line entry is line 1705




























































































// match: 0x015135F0
void Sniper2_Message_LockZoom::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uTarget = 999u;
    m_fCone = 0.0f;
    m_bLockCamera = false;
}
// pdbx: overlap: the first line entry of Sniper2_Message_LockZoom::WriteToChunkStream is line 1809, but line 1806 is the first free one
// match: 0x01513650
void Sniper2_Message_LockZoom::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const {
    xStream << 1u;
    xStream << m_uTarget;
    xStream << m_fCone;
    xStream << m_bLockCamera;
} // pdbx: the closing brace's line entry is line 1815
// pdbx: overlap: the first line entry of Sniper2_Message_LockZoom::ReadFromChunkStream is line 1818, but line 1816 is the first free one
// match: 0x015136E0
void Sniper2_Message_LockZoom::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    xStream >> m_uTarget;
    xStream >> m_fCone;
    if (uVersion >= 1u) {

        xStream >> m_bLockCamera;

    } else {

        m_bLockCamera = false;
    }

}



























































// match: 0x015137C0
void Sniper2_Message_UnlockZoom::Initialise(Asura_StaticMessage *pxMessage)
{
}
// pdbx: overlap: the first line entry of Sniper2_Message_UnlockZoom::WriteToChunkStream is line 1899, but line 1896 is the first free one
// match: 0x01513800
void Sniper2_Message_UnlockZoom::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const {
    xStream << 0u;
} // pdbx: the closing brace's line entry is line 1901
// pdbx: overlap: the first line entry of Sniper2_Message_UnlockZoom::ReadFromChunkStream is line 1904, but line 1903 is the first free one
// match: 0x01513860
void Sniper2_Message_UnlockZoom::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage) {
    unsigned int uVersion;
    xStream >> uVersion;
} // pdbx: the closing brace's line entry is line 1907


// pdbx: overlap: the first line entry of Sniper2_Message_GiveWeapon::Initialise is line 1913, but line 1911 is the first free one
// match: 0x01513900
void Sniper2_Message_GiveWeapon::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uWeapon = 0u;
    m_iQuantity = -1;
    m_bSpawnPickup = false;
} // pdbx: the closing brace's line entry is line 1918
// pdbx: overlap: the first line entry of Sniper2_Message_GiveWeapon::WriteToChunkStream is line 1921, but line 1920 is the first free one
// match: 0x01513960
void Sniper2_Message_GiveWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 1u;
    xStream << m_uWeapon;
    xStream << m_iQuantity;
    xStream << m_bSpawnPickup;
} // pdbx: the closing brace's line entry is line 1927
// pdbx: overlap: the first line entry of Sniper2_Message_GiveWeapon::ReadFromChunkStream is line 1930, but line 1930 is the first free one
// match: 0x015139F0
void Sniper2_Message_GiveWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    xStream >> m_uWeapon;
    xStream >> m_iQuantity;
    xStream >> m_bSpawnPickup;
    if (uVersion == 0u) {
        xStream.Skip(3u);
    }
} // pdbx: the closing brace's line entry is line 1942
// pdbx: overlap: the first line entry of Enemy_Description::GetBlueprint is line 1981, but line 1979 is the first free one
// pdbx: overlap: the first line entry of Sniper2_Message_Incoming_Wave_Description::Initialise is line 1988, but line 1988 is the first free one




























// match: 0x01513AE0
const Enemy_Description &Enemy_Description::operator=(const Enemy_Description &xOther)
{
    Enemy_Description &xThisDescription = *this;

    xThisDescription.m_uEnemyBP = xOther.m_uEnemyBP;
    xThisDescription.m_uEnemyBPType = xOther.m_uEnemyBPType;
    xThisDescription.m_uEnemyCount = xOther.m_uEnemyCount;
    return xThisDescription;
}
// match: 0x01513B50
Asura_Blueprint *Enemy_Description::GetBlueprint() const {
    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(m_uEnemyBPType, m_uEnemyBP);

    return pxBlueprint;
}
// match: 0x01513BC0
void Sniper2_Message_Incoming_Wave_Description::Initialise(Asura_StaticMessage *pxMessage)
{

    m_uDescriptionCount = 0u;
    m_uWaveCount = 0u;

    Sniper2_Message_Incoming_Wave_Description::s_pxThis = this;
}
// match: 0x01513C20
void Sniper2_Message_Incoming_Wave_Description::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 2u;

    xStream << m_uDescriptionCount;
    xStream << m_uWaveCount;

    for (unsigned int u = 0; u < m_uDescriptionCount && m_axEnemyDescriptionList != NULL; ++u) {

        xStream << m_axEnemyDescriptionList[u].m_uEnemyBP;
        xStream << m_axEnemyDescriptionList[u].m_uEnemyBPType;
        xStream << m_axEnemyDescriptionList[u].m_uEnemyCount;
    }
}
// match: 0x01513D20
void Sniper2_Message_Incoming_Wave_Description::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    xStream >> m_uDescriptionCount;
    if (uVersion >= 1) {

        xStream >> m_uWaveCount;
    }


    for (unsigned int u = 0; u < m_uDescriptionCount; ++u) {

        xStream >> m_axEnemyDescriptionList[u].m_uEnemyBP;
        xStream >> m_axEnemyDescriptionList[u].m_uEnemyBPType;
        xStream >> m_axEnemyDescriptionList[u].m_uEnemyCount;
    }
    if (uVersion < 2) {



        const unsigned int uAmountToSkip = (uMAX_ENEMY_TYPES_PER_WAVE - m_uDescriptionCount) * sizeof(Enemy_Description) + 60;
        xStream.SkipPadding(uAmountToSkip);
    }


}

































































































































// match: 0x01513E80
void Sniper2_Message_Display_Round_Stats::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
}
// pdbx: overlap: the first line entry of Sniper2_Message_Display_Round_Stats::ReadFromChunkStream is line 2175, but line 2172 is the first free one
// match: 0x01513EE0
void Sniper2_Message_Display_Round_Stats::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage) {
    unsigned int uVersion;
    xStream >> uVersion;
} // pdbx: the closing brace's line entry is line 2178
// pdbx: overlap: the first line entry of Sniper2_Message_SetBulletCamOverrideBlueprint::Initialise is line 2182, but line 2180 is the first free one
// match: 0x01513F80
void Sniper2_Message_SetBulletCamOverrideBlueprint::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uOverrideBlueprint = 0u;
} // pdbx: the closing brace's line entry is line 2184
// pdbx: overlap: the first line entry of Sniper2_Message_SetBulletCamOverrideBlueprint::WriteToChunkStream is line 2188, but line 2187 is the first free one
// match: 0x01513FD0
void Sniper2_Message_SetBulletCamOverrideBlueprint::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
    xStream << m_uOverrideBlueprint;
} // pdbx: the closing brace's line entry is line 2192

// pdbx: overlap: the first line entry of Sniper2_Message_SetBulletCamOverrideBlueprint::ReadFromChunkStream is line 2196, but line 2195 is the first free one
// match: 0x01514040
void Sniper2_Message_SetBulletCamOverrideBlueprint::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion == 0u) {
        xStream >> m_uOverrideBlueprint;
    }
} // pdbx: the closing brace's line entry is line 2204

// pdbx: globals the PDB places in Sniper2_StaticMessage_Classes.obj (their lines are not recorded):
//   0x019DC644  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x019DC648  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x019DC64C  const float LargeFloat;
//   0x019DC650  const float Pi;
//   0x019DC654  const float fSQRT_2;
//   0x01A34238  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A3423C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A34240  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A34244  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A34248  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A3424C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A34250  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A34254  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A34258  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A3425C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A34260  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A34264  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A34268  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A3426C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A34270  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A34274  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A34278  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A3427C  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A34280  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A34284  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A34288  float dbg_fOverLoadTimeout;
//   0x01A3428C  unsigned int g_auFixedStats[4][3];
//   0x01A342C0  char *Sniper2_Message_HUD_Prompt_Request::s_szControlMaps[55];
//   0x01E63F28  Sniper2_Message_ConvertPlayerToAI *Sniper2_Message_ConvertPlayerToAI::s_pxCurrentMessage;
//   0x01E63F2C  Sniper2_Message_HUD_Prompt_Request *Sniper2_Message_HUD_Prompt_Request::s_pxCurrentMessage;
//   0x01E63F30  Sniper2_Message_Incoming_Wave_Description *Sniper2_Message_Incoming_Wave_Description::s_pxThis;
//   0x01E63F34  unsigned char ucIgnore;
//   0x01E63F35  unsigned char ucIgnore;
//   0x01E63F38  const float Deg90;
//   0x01E63F3C  const float fONE_OVER_SQRT_2;
//   0x01E63F40  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;
//   0x01E63F44  const float fASURA_PFX_PHYSICS_TIMESLICE;
// pdbx: functions the PDB places in Sniper2_StaticMessage_Classes.obj whose lines are in other files (or that have none):
//   0x0151DDE0  Asura_Collection_HashTable<int,Asura_StaticMessageNode *,Asura_Default_Hash<int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:549
//   0x018E4850  `dynamic initializer for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x018E4710  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x015140F0  Asura_StaticMessageDesc<Sniper2_Message_SaveCheckpoint>::Asura_StaticMessageDesc<Sniper2_Message_SaveCheckpoint>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01514340  Asura_StaticMessageDesc<Sniper2_Message_ReturnToCheckpoint>::Asura_StaticMessageDesc<Sniper2_Message_ReturnToCheckpoint>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01514590  Asura_StaticMessageDesc<Sniper2_Message_ForceScoped>::Asura_StaticMessageDesc<Sniper2_Message_ForceScoped>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x015147E0  Asura_StaticMessageDesc<Sniper2_Message_ForceUnScoped>::Asura_StaticMessageDesc<Sniper2_Message_ForceUnScoped>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01514A30  Asura_StaticMessageDesc<Sniper2_Message_ForceCrouch>::Asura_StaticMessageDesc<Sniper2_Message_ForceCrouch>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01514C80  Asura_StaticMessageDesc<Sniper2_Message_ForceProne>::Asura_StaticMessageDesc<Sniper2_Message_ForceProne>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01514ED0  Asura_StaticMessageDesc<Sniper2_Message_EndLevel>::Asura_StaticMessageDesc<Sniper2_Message_EndLevel>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01515120  Asura_StaticMessageDesc<Sniper2_Message_Squad_AddOrRemove_Member>::Asura_StaticMessageDesc<Sniper2_Message_Squad_AddOrRemove_Member>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01515370  Asura_StaticMessageDesc<Sniper2_Message_AddKnowledge>::Asura_StaticMessageDesc<Sniper2_Message_AddKnowledge>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01515600  Asura_StaticMessageDesc<Sniper2_Message_RemoveKnowledge>::Asura_StaticMessageDesc<Sniper2_Message_RemoveKnowledge>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01515890  Asura_StaticMessageDesc<Sniper2_Message_SetTargetingPriority>::Asura_StaticMessageDesc<Sniper2_Message_SetTargetingPriority>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01515B20  Asura_StaticMessageDesc<Sniper2_Message_SetAlertState>::Asura_StaticMessageDesc<Sniper2_Message_SetAlertState>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01515DB0  Asura_StaticMessageDesc<Sniper2_Message_ForceState>::Asura_StaticMessageDesc<Sniper2_Message_ForceState>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01516000  Asura_StaticMessageDesc<Sniper2_Message_Spawn>::Asura_StaticMessageDesc<Sniper2_Message_Spawn>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01516290  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Use_Turret>::Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Use_Turret>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x015164E0  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Leave_Turret>::Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Leave_Turret>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01516730  Asura_StaticMessageDesc<Sniper2_Message_Turret_Force_Occupier_Off>::Asura_StaticMessageDesc<Sniper2_Message_Turret_Force_Occupier_Off>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01516980  Asura_StaticMessageDesc<Sniper2_Message_StowWeapon>::Asura_StaticMessageDesc<Sniper2_Message_StowWeapon>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01516C10  Asura_StaticMessageDesc<Sniper2_Message_UnstowWeapon>::Asura_StaticMessageDesc<Sniper2_Message_UnstowWeapon>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01516EA0  Asura_StaticMessageDesc<Sniper2_Message_ConvertPlayerToAI>::Asura_StaticMessageDesc<Sniper2_Message_ConvertPlayerToAI>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x015170F0  Asura_StaticMessageDesc<Sniper2_Message_ConvertAIToPlayer>::Asura_StaticMessageDesc<Sniper2_Message_ConvertAIToPlayer>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01517340  Asura_StaticMessageDesc<Sniper2_Message_StartVehicle>::Asura_StaticMessageDesc<Sniper2_Message_StartVehicle>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x015175D0  Asura_StaticMessageDesc<Sniper2_Message_StopVehicle>::Asura_StaticMessageDesc<Sniper2_Message_StopVehicle>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01517860  Asura_StaticMessageDesc<Sniper2_Message_DismountPassengers>::Asura_StaticMessageDesc<Sniper2_Message_DismountPassengers>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01517AF0  Asura_StaticMessageDesc<Sniper2_Message_SetSquadRoleLimit>::Asura_StaticMessageDesc<Sniper2_Message_SetSquadRoleLimit>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01517D80  Asura_StaticMessageDesc<Sniper2_Message_AddAnchor>::Asura_StaticMessageDesc<Sniper2_Message_AddAnchor>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01518010  Asura_StaticMessageDesc<Sniper2_Message_ClearAnchor>::Asura_StaticMessageDesc<Sniper2_Message_ClearAnchor>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x015182A0  Asura_StaticMessageDesc<Sniper2_Message_Add_Tutorial_Prompt>::Asura_StaticMessageDesc<Sniper2_Message_Add_Tutorial_Prompt>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x015184F0  Asura_StaticMessageDesc<Sniper2_Message_Remove_Tutorial_Prompt>::Asura_StaticMessageDesc<Sniper2_Message_Remove_Tutorial_Prompt>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01518740  Asura_StaticMessageDesc<Sniper2_Message_ShootAtTarget>::Asura_StaticMessageDesc<Sniper2_Message_ShootAtTarget>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x015189D0  Asura_StaticMessageDesc<Sniper2_Message_CommanderEmerge>::Asura_StaticMessageDesc<Sniper2_Message_CommanderEmerge>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01518C60  Asura_StaticMessageDesc<Sniper2_Message_CommanderUnemerge>::Asura_StaticMessageDesc<Sniper2_Message_CommanderUnemerge>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01518EF0  Asura_StaticMessageDesc<Sniper2_Message_FireTankGun>::Asura_StaticMessageDesc<Sniper2_Message_FireTankGun>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01519180  Asura_StaticMessageDesc<Sniper2_Message_StopAtNode>::Asura_StaticMessageDesc<Sniper2_Message_StopAtNode>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01519410  Asura_StaticMessageDesc<Sniper2_Message_PhysicalObject_SetHealth>::Asura_StaticMessageDesc<Sniper2_Message_PhysicalObject_SetHealth>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x015196A0  Asura_StaticMessageDesc<Sniper2_Message_Auto_Tag>::Asura_StaticMessageDesc<Sniper2_Message_Auto_Tag>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x015198F0  Asura_StaticMessageDesc<Sniper2_Message_SetMaxSpeed>::Asura_StaticMessageDesc<Sniper2_Message_SetMaxSpeed>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01519B80  Asura_StaticMessageDesc<Sniper2_Message_DisableControls>::Asura_StaticMessageDesc<Sniper2_Message_DisableControls>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x01519DD0  Asura_StaticMessageDesc<Sniper2_Message_EnableControls>::Asura_StaticMessageDesc<Sniper2_Message_EnableControls>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151A020  Asura_StaticMessageDesc<Sniper2_Message_LockZoom>::Asura_StaticMessageDesc<Sniper2_Message_LockZoom>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151A270  Asura_StaticMessageDesc<Sniper2_Message_UnlockZoom>::Asura_StaticMessageDesc<Sniper2_Message_UnlockZoom>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151A4C0  Asura_StaticMessageDesc<Sniper2_Message_GiveWeapon>::Asura_StaticMessageDesc<Sniper2_Message_GiveWeapon>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151A710  Asura_StaticMessageDesc<Sniper2_Message_Incoming_Wave_Description>::Asura_StaticMessageDesc<Sniper2_Message_Incoming_Wave_Description>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151A980  Asura_StaticMessageDesc<Sniper2_Message_Display_Round_Stats>::Asura_StaticMessageDesc<Sniper2_Message_Display_Round_Stats>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151AC10  Asura_StaticMessageDesc<Sniper2_Message_VehicleForceLinkToTake>::Asura_StaticMessageDesc<Sniper2_Message_VehicleForceLinkToTake>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151AEA0  Asura_StaticMessageDesc<Sniper2_Message_VehicleCanStop>::Asura_StaticMessageDesc<Sniper2_Message_VehicleCanStop>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151B130  Asura_StaticMessageDesc<Sniper2_Message_VehicleCantStop>::Asura_StaticMessageDesc<Sniper2_Message_VehicleCantStop>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151B3C0  Asura_StaticMessageDesc<Sniper2_Message_SetBulletCamOverrideBlueprint>::Asura_StaticMessageDesc<Sniper2_Message_SetBulletCamOverrideBlueprint>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:138
//   0x0151B680  Asura_StaticMessageDesc<Sniper2_Message_SaveCheckpoint>::~Asura_StaticMessageDesc<Sniper2_Message_SaveCheckpoint>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151B750  Asura_StaticMessageDesc<Sniper2_Message_ReturnToCheckpoint>::~Asura_StaticMessageDesc<Sniper2_Message_ReturnToCheckpoint>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151B820  Asura_StaticMessageDesc<Sniper2_Message_ForceScoped>::~Asura_StaticMessageDesc<Sniper2_Message_ForceScoped>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151B8F0  Asura_StaticMessageDesc<Sniper2_Message_ForceUnScoped>::~Asura_StaticMessageDesc<Sniper2_Message_ForceUnScoped>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151B9C0  Asura_StaticMessageDesc<Sniper2_Message_ForceCrouch>::~Asura_StaticMessageDesc<Sniper2_Message_ForceCrouch>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151BA90  Asura_StaticMessageDesc<Sniper2_Message_ForceProne>::~Asura_StaticMessageDesc<Sniper2_Message_ForceProne>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151BB60  Asura_StaticMessageDesc<Sniper2_Message_EndLevel>::~Asura_StaticMessageDesc<Sniper2_Message_EndLevel>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151BC30  Asura_StaticMessageDesc<Sniper2_Message_Squad_AddOrRemove_Member>::~Asura_StaticMessageDesc<Sniper2_Message_Squad_AddOrRemove_Member>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151BD00  Asura_StaticMessageDesc<Sniper2_Message_AddKnowledge>::~Asura_StaticMessageDesc<Sniper2_Message_AddKnowledge>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151BDD0  Asura_StaticMessageDesc<Sniper2_Message_RemoveKnowledge>::~Asura_StaticMessageDesc<Sniper2_Message_RemoveKnowledge>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151BEA0  Asura_StaticMessageDesc<Sniper2_Message_SetTargetingPriority>::~Asura_StaticMessageDesc<Sniper2_Message_SetTargetingPriority>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151BF70  Asura_StaticMessageDesc<Sniper2_Message_SetAlertState>::~Asura_StaticMessageDesc<Sniper2_Message_SetAlertState>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C040  Asura_StaticMessageDesc<Sniper2_Message_ForceState>::~Asura_StaticMessageDesc<Sniper2_Message_ForceState>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C110  Asura_StaticMessageDesc<Sniper2_Message_Spawn>::~Asura_StaticMessageDesc<Sniper2_Message_Spawn>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C1E0  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Use_Turret>::~Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Use_Turret>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C2B0  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Leave_Turret>::~Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Leave_Turret>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C380  Asura_StaticMessageDesc<Sniper2_Message_Turret_Force_Occupier_Off>::~Asura_StaticMessageDesc<Sniper2_Message_Turret_Force_Occupier_Off>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C450  Asura_StaticMessageDesc<Sniper2_Message_StowWeapon>::~Asura_StaticMessageDesc<Sniper2_Message_StowWeapon>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C520  Asura_StaticMessageDesc<Sniper2_Message_UnstowWeapon>::~Asura_StaticMessageDesc<Sniper2_Message_UnstowWeapon>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C5F0  Asura_StaticMessageDesc<Sniper2_Message_ConvertPlayerToAI>::~Asura_StaticMessageDesc<Sniper2_Message_ConvertPlayerToAI>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C6C0  Asura_StaticMessageDesc<Sniper2_Message_ConvertAIToPlayer>::~Asura_StaticMessageDesc<Sniper2_Message_ConvertAIToPlayer>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C790  Asura_StaticMessageDesc<Sniper2_Message_StartVehicle>::~Asura_StaticMessageDesc<Sniper2_Message_StartVehicle>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C860  Asura_StaticMessageDesc<Sniper2_Message_StopVehicle>::~Asura_StaticMessageDesc<Sniper2_Message_StopVehicle>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151C930  Asura_StaticMessageDesc<Sniper2_Message_DismountPassengers>::~Asura_StaticMessageDesc<Sniper2_Message_DismountPassengers>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151CA00  Asura_StaticMessageDesc<Sniper2_Message_SetSquadRoleLimit>::~Asura_StaticMessageDesc<Sniper2_Message_SetSquadRoleLimit>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151CAD0  Asura_StaticMessageDesc<Sniper2_Message_AddAnchor>::~Asura_StaticMessageDesc<Sniper2_Message_AddAnchor>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151CBA0  Asura_StaticMessageDesc<Sniper2_Message_ClearAnchor>::~Asura_StaticMessageDesc<Sniper2_Message_ClearAnchor>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151CC70  Asura_StaticMessageDesc<Sniper2_Message_Add_Tutorial_Prompt>::~Asura_StaticMessageDesc<Sniper2_Message_Add_Tutorial_Prompt>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151CD40  Asura_StaticMessageDesc<Sniper2_Message_Remove_Tutorial_Prompt>::~Asura_StaticMessageDesc<Sniper2_Message_Remove_Tutorial_Prompt>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151CE10  Asura_StaticMessageDesc<Sniper2_Message_ShootAtTarget>::~Asura_StaticMessageDesc<Sniper2_Message_ShootAtTarget>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151CEE0  Asura_StaticMessageDesc<Sniper2_Message_CommanderEmerge>::~Asura_StaticMessageDesc<Sniper2_Message_CommanderEmerge>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151CFB0  Asura_StaticMessageDesc<Sniper2_Message_CommanderUnemerge>::~Asura_StaticMessageDesc<Sniper2_Message_CommanderUnemerge>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D080  Asura_StaticMessageDesc<Sniper2_Message_FireTankGun>::~Asura_StaticMessageDesc<Sniper2_Message_FireTankGun>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D150  Asura_StaticMessageDesc<Sniper2_Message_StopAtNode>::~Asura_StaticMessageDesc<Sniper2_Message_StopAtNode>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D220  Asura_StaticMessageDesc<Sniper2_Message_PhysicalObject_SetHealth>::~Asura_StaticMessageDesc<Sniper2_Message_PhysicalObject_SetHealth>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D2F0  Asura_StaticMessageDesc<Sniper2_Message_Auto_Tag>::~Asura_StaticMessageDesc<Sniper2_Message_Auto_Tag>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D3C0  Asura_StaticMessageDesc<Sniper2_Message_SetMaxSpeed>::~Asura_StaticMessageDesc<Sniper2_Message_SetMaxSpeed>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D490  Asura_StaticMessageDesc<Sniper2_Message_DisableControls>::~Asura_StaticMessageDesc<Sniper2_Message_DisableControls>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D560  Asura_StaticMessageDesc<Sniper2_Message_EnableControls>::~Asura_StaticMessageDesc<Sniper2_Message_EnableControls>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D630  Asura_StaticMessageDesc<Sniper2_Message_LockZoom>::~Asura_StaticMessageDesc<Sniper2_Message_LockZoom>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D700  Asura_StaticMessageDesc<Sniper2_Message_UnlockZoom>::~Asura_StaticMessageDesc<Sniper2_Message_UnlockZoom>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D7D0  Asura_StaticMessageDesc<Sniper2_Message_GiveWeapon>::~Asura_StaticMessageDesc<Sniper2_Message_GiveWeapon>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151D8A0  Asura_StaticMessageDesc<Sniper2_Message_Incoming_Wave_Description>::~Asura_StaticMessageDesc<Sniper2_Message_Incoming_Wave_Description>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151DA40  Asura_StaticMessageDesc<Sniper2_Message_Display_Round_Stats>::~Asura_StaticMessageDesc<Sniper2_Message_Display_Round_Stats>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151DB10  Asura_StaticMessageDesc<Sniper2_Message_VehicleForceLinkToTake>::~Asura_StaticMessageDesc<Sniper2_Message_VehicleForceLinkToTake>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151DBE0  Asura_StaticMessageDesc<Sniper2_Message_VehicleCanStop>::~Asura_StaticMessageDesc<Sniper2_Message_VehicleCanStop>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151DCB0  Asura_StaticMessageDesc<Sniper2_Message_VehicleCantStop>::~Asura_StaticMessageDesc<Sniper2_Message_VehicleCantStop>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x0151DD80  Asura_StaticMessageDesc<Sniper2_Message_SetBulletCamOverrideBlueprint>::~Asura_StaticMessageDesc<Sniper2_Message_SetBulletCamOverrideBlueprint>  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:139
//   0x01514160  Asura_StaticMessageDesc<Sniper2_Message_SaveCheckpoint>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x015143B0  Asura_StaticMessageDesc<Sniper2_Message_ReturnToCheckpoint>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01514600  Asura_StaticMessageDesc<Sniper2_Message_ForceScoped>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01514850  Asura_StaticMessageDesc<Sniper2_Message_ForceUnScoped>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01514AA0  Asura_StaticMessageDesc<Sniper2_Message_ForceCrouch>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01514CF0  Asura_StaticMessageDesc<Sniper2_Message_ForceProne>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01514F40  Asura_StaticMessageDesc<Sniper2_Message_EndLevel>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01515190  Asura_StaticMessageDesc<Sniper2_Message_Squad_AddOrRemove_Member>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x015153E0  Asura_StaticMessageDesc<Sniper2_Message_AddKnowledge>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01515670  Asura_StaticMessageDesc<Sniper2_Message_RemoveKnowledge>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01515900  Asura_StaticMessageDesc<Sniper2_Message_SetTargetingPriority>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01515B90  Asura_StaticMessageDesc<Sniper2_Message_SetAlertState>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01515E20  Asura_StaticMessageDesc<Sniper2_Message_ForceState>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01516070  Asura_StaticMessageDesc<Sniper2_Message_Spawn>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01516300  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Use_Turret>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01516550  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Leave_Turret>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x015167A0  Asura_StaticMessageDesc<Sniper2_Message_Turret_Force_Occupier_Off>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x015169F0  Asura_StaticMessageDesc<Sniper2_Message_StowWeapon>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01516C80  Asura_StaticMessageDesc<Sniper2_Message_UnstowWeapon>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01516F10  Asura_StaticMessageDesc<Sniper2_Message_ConvertPlayerToAI>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01517160  Asura_StaticMessageDesc<Sniper2_Message_ConvertAIToPlayer>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x015173B0  Asura_StaticMessageDesc<Sniper2_Message_StartVehicle>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01517640  Asura_StaticMessageDesc<Sniper2_Message_StopVehicle>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x015178D0  Asura_StaticMessageDesc<Sniper2_Message_DismountPassengers>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01517B60  Asura_StaticMessageDesc<Sniper2_Message_SetSquadRoleLimit>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01517DF0  Asura_StaticMessageDesc<Sniper2_Message_AddAnchor>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01518080  Asura_StaticMessageDesc<Sniper2_Message_ClearAnchor>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01518310  Asura_StaticMessageDesc<Sniper2_Message_Add_Tutorial_Prompt>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01518560  Asura_StaticMessageDesc<Sniper2_Message_Remove_Tutorial_Prompt>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x015187B0  Asura_StaticMessageDesc<Sniper2_Message_ShootAtTarget>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01518A40  Asura_StaticMessageDesc<Sniper2_Message_CommanderEmerge>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01518CD0  Asura_StaticMessageDesc<Sniper2_Message_CommanderUnemerge>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01518F60  Asura_StaticMessageDesc<Sniper2_Message_FireTankGun>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x015191F0  Asura_StaticMessageDesc<Sniper2_Message_StopAtNode>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01519480  Asura_StaticMessageDesc<Sniper2_Message_PhysicalObject_SetHealth>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01519710  Asura_StaticMessageDesc<Sniper2_Message_Auto_Tag>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01519960  Asura_StaticMessageDesc<Sniper2_Message_SetMaxSpeed>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01519BF0  Asura_StaticMessageDesc<Sniper2_Message_DisableControls>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01519E40  Asura_StaticMessageDesc<Sniper2_Message_EnableControls>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x0151A090  Asura_StaticMessageDesc<Sniper2_Message_LockZoom>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x0151A2E0  Asura_StaticMessageDesc<Sniper2_Message_UnlockZoom>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x0151A530  Asura_StaticMessageDesc<Sniper2_Message_GiveWeapon>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x0151A780  Asura_StaticMessageDesc<Sniper2_Message_Incoming_Wave_Description>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x0151A9F0  Asura_StaticMessageDesc<Sniper2_Message_Display_Round_Stats>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x0151AC80  Asura_StaticMessageDesc<Sniper2_Message_VehicleForceLinkToTake>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x0151AF10  Asura_StaticMessageDesc<Sniper2_Message_VehicleCanStop>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x0151B1A0  Asura_StaticMessageDesc<Sniper2_Message_VehicleCantStop>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x0151B430  Asura_StaticMessageDesc<Sniper2_Message_SetBulletCamOverrideBlueprint>::GetDataSize  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:149
//   0x01514240  Asura_StaticMessageDesc<Sniper2_Message_SaveCheckpoint>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01514490  Asura_StaticMessageDesc<Sniper2_Message_ReturnToCheckpoint>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015146E0  Asura_StaticMessageDesc<Sniper2_Message_ForceScoped>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01514930  Asura_StaticMessageDesc<Sniper2_Message_ForceUnScoped>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01514B80  Asura_StaticMessageDesc<Sniper2_Message_ForceCrouch>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01514DD0  Asura_StaticMessageDesc<Sniper2_Message_ForceProne>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01515020  Asura_StaticMessageDesc<Sniper2_Message_EndLevel>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01515270  Asura_StaticMessageDesc<Sniper2_Message_Squad_AddOrRemove_Member>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01515500  Asura_StaticMessageDesc<Sniper2_Message_AddKnowledge>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01515790  Asura_StaticMessageDesc<Sniper2_Message_RemoveKnowledge>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01515A20  Asura_StaticMessageDesc<Sniper2_Message_SetTargetingPriority>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01515CB0  Asura_StaticMessageDesc<Sniper2_Message_SetAlertState>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01515F00  Asura_StaticMessageDesc<Sniper2_Message_ForceState>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01516190  Asura_StaticMessageDesc<Sniper2_Message_Spawn>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015163E0  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Use_Turret>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01516630  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Leave_Turret>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01516880  Asura_StaticMessageDesc<Sniper2_Message_Turret_Force_Occupier_Off>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01516B10  Asura_StaticMessageDesc<Sniper2_Message_StowWeapon>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01516DA0  Asura_StaticMessageDesc<Sniper2_Message_UnstowWeapon>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01516FF0  Asura_StaticMessageDesc<Sniper2_Message_ConvertPlayerToAI>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01517240  Asura_StaticMessageDesc<Sniper2_Message_ConvertAIToPlayer>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015174D0  Asura_StaticMessageDesc<Sniper2_Message_StartVehicle>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01517760  Asura_StaticMessageDesc<Sniper2_Message_StopVehicle>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015179F0  Asura_StaticMessageDesc<Sniper2_Message_DismountPassengers>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01517C80  Asura_StaticMessageDesc<Sniper2_Message_SetSquadRoleLimit>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01517F10  Asura_StaticMessageDesc<Sniper2_Message_AddAnchor>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015181A0  Asura_StaticMessageDesc<Sniper2_Message_ClearAnchor>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015183F0  Asura_StaticMessageDesc<Sniper2_Message_Add_Tutorial_Prompt>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01518640  Asura_StaticMessageDesc<Sniper2_Message_Remove_Tutorial_Prompt>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015188D0  Asura_StaticMessageDesc<Sniper2_Message_ShootAtTarget>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01518B60  Asura_StaticMessageDesc<Sniper2_Message_CommanderEmerge>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01518DF0  Asura_StaticMessageDesc<Sniper2_Message_CommanderUnemerge>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01519080  Asura_StaticMessageDesc<Sniper2_Message_FireTankGun>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01519310  Asura_StaticMessageDesc<Sniper2_Message_StopAtNode>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015195A0  Asura_StaticMessageDesc<Sniper2_Message_PhysicalObject_SetHealth>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015197F0  Asura_StaticMessageDesc<Sniper2_Message_Auto_Tag>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01519A80  Asura_StaticMessageDesc<Sniper2_Message_SetMaxSpeed>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01519CD0  Asura_StaticMessageDesc<Sniper2_Message_DisableControls>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x01519F20  Asura_StaticMessageDesc<Sniper2_Message_EnableControls>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x0151A170  Asura_StaticMessageDesc<Sniper2_Message_LockZoom>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x0151A3C0  Asura_StaticMessageDesc<Sniper2_Message_UnlockZoom>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x0151A610  Asura_StaticMessageDesc<Sniper2_Message_GiveWeapon>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x0151A880  Asura_StaticMessageDesc<Sniper2_Message_Incoming_Wave_Description>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x0151AB10  Asura_StaticMessageDesc<Sniper2_Message_Display_Round_Stats>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x0151ADA0  Asura_StaticMessageDesc<Sniper2_Message_VehicleForceLinkToTake>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x0151B030  Asura_StaticMessageDesc<Sniper2_Message_VehicleCanStop>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x0151B2C0  Asura_StaticMessageDesc<Sniper2_Message_VehicleCantStop>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x0151B510  Asura_StaticMessageDesc<Sniper2_Message_SetBulletCamOverrideBlueprint>::ReadMessageFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:172
//   0x015142B0  Asura_StaticMessageDesc<Sniper2_Message_SaveCheckpoint>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01514500  Asura_StaticMessageDesc<Sniper2_Message_ReturnToCheckpoint>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01514750  Asura_StaticMessageDesc<Sniper2_Message_ForceScoped>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x015149A0  Asura_StaticMessageDesc<Sniper2_Message_ForceUnScoped>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01514BF0  Asura_StaticMessageDesc<Sniper2_Message_ForceCrouch>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01514E40  Asura_StaticMessageDesc<Sniper2_Message_ForceProne>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01515090  Asura_StaticMessageDesc<Sniper2_Message_EndLevel>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x015152E0  Asura_StaticMessageDesc<Sniper2_Message_Squad_AddOrRemove_Member>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01515570  Asura_StaticMessageDesc<Sniper2_Message_AddKnowledge>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01515800  Asura_StaticMessageDesc<Sniper2_Message_RemoveKnowledge>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01515A90  Asura_StaticMessageDesc<Sniper2_Message_SetTargetingPriority>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01515D20  Asura_StaticMessageDesc<Sniper2_Message_SetAlertState>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01515F70  Asura_StaticMessageDesc<Sniper2_Message_ForceState>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01516200  Asura_StaticMessageDesc<Sniper2_Message_Spawn>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01516450  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Use_Turret>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x015166A0  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Leave_Turret>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x015168F0  Asura_StaticMessageDesc<Sniper2_Message_Turret_Force_Occupier_Off>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01516B80  Asura_StaticMessageDesc<Sniper2_Message_StowWeapon>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01516E10  Asura_StaticMessageDesc<Sniper2_Message_UnstowWeapon>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01517060  Asura_StaticMessageDesc<Sniper2_Message_ConvertPlayerToAI>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x015172B0  Asura_StaticMessageDesc<Sniper2_Message_ConvertAIToPlayer>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01517540  Asura_StaticMessageDesc<Sniper2_Message_StartVehicle>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x015177D0  Asura_StaticMessageDesc<Sniper2_Message_StopVehicle>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01517A60  Asura_StaticMessageDesc<Sniper2_Message_DismountPassengers>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01517CF0  Asura_StaticMessageDesc<Sniper2_Message_SetSquadRoleLimit>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01517F80  Asura_StaticMessageDesc<Sniper2_Message_AddAnchor>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01518210  Asura_StaticMessageDesc<Sniper2_Message_ClearAnchor>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01518460  Asura_StaticMessageDesc<Sniper2_Message_Add_Tutorial_Prompt>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x015186B0  Asura_StaticMessageDesc<Sniper2_Message_Remove_Tutorial_Prompt>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01518940  Asura_StaticMessageDesc<Sniper2_Message_ShootAtTarget>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01518BD0  Asura_StaticMessageDesc<Sniper2_Message_CommanderEmerge>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01518E60  Asura_StaticMessageDesc<Sniper2_Message_CommanderUnemerge>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x015190F0  Asura_StaticMessageDesc<Sniper2_Message_FireTankGun>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01519380  Asura_StaticMessageDesc<Sniper2_Message_StopAtNode>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01519610  Asura_StaticMessageDesc<Sniper2_Message_PhysicalObject_SetHealth>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01519860  Asura_StaticMessageDesc<Sniper2_Message_Auto_Tag>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01519AF0  Asura_StaticMessageDesc<Sniper2_Message_SetMaxSpeed>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01519D40  Asura_StaticMessageDesc<Sniper2_Message_DisableControls>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x01519F90  Asura_StaticMessageDesc<Sniper2_Message_EnableControls>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x0151A1E0  Asura_StaticMessageDesc<Sniper2_Message_LockZoom>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x0151A430  Asura_StaticMessageDesc<Sniper2_Message_UnlockZoom>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x0151A680  Asura_StaticMessageDesc<Sniper2_Message_GiveWeapon>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x0151A8F0  Asura_StaticMessageDesc<Sniper2_Message_Incoming_Wave_Description>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x0151AB80  Asura_StaticMessageDesc<Sniper2_Message_Display_Round_Stats>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x0151AE10  Asura_StaticMessageDesc<Sniper2_Message_VehicleForceLinkToTake>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x0151B0A0  Asura_StaticMessageDesc<Sniper2_Message_VehicleCanStop>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x0151B330  Asura_StaticMessageDesc<Sniper2_Message_VehicleCantStop>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x0151B580  Asura_StaticMessageDesc<Sniper2_Message_SetBulletCamOverrideBlueprint>::InitialiseMessageData  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\asura_staticmessage_classesbase.h:190
//   0x018E4800  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x0151DF20  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:73
//   0x018E4760  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x018E47B0  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
//   0x01519560  Sniper2_Message_PhysicalObject_SetHealth::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\sniper2_physicalobject_messages.h:128
//   0x01511F50  Sniper2_Message_ForceState::SetWeaponSlotToUse  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\sniper2_staticmessage_classes.h:394
//   0x01511FA0  Sniper2_Message_ForceState::SetStanceToUse  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\sniper2_staticmessage_classes.h:396
//   0x0151D970  Enemy_Description::Enemy_Description  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\sniper2_staticmessage_classes.h:782
//   0x0151AAD0  Sniper2_Message_Display_Round_Stats::Initialise  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\sniper2_staticmessage_classes.h:848
//   0x01517C40  Sniper2_Message_SetSquadRoleLimit::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\intangible\squad\sniper2_message_setsquadrolelimit.h:30
//   0x01517ED0  Sniper2_Message_AddAnchor::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\actor\sniper2_message_addanchor.h:30
//   0x01518160  Sniper2_Message_ClearAnchor::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\actor\sniper2_message_clearanchor.h:30
//   0x01516AD0  Sniper2_Message_StowWeapon::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\actor\sniper2_message_stowweapon.h:30
//   0x01516D60  Sniper2_Message_UnstowWeapon::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\actor\sniper2_message_unstowweapon.h:30
//   0x015154C0  Sniper2_Message_AddKnowledge::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\sniper2_message_addknowledge.h:30
//   0x01515750  Sniper2_Message_RemoveKnowledge::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\sniper2_message_removeknowledge.h:30
//   0x01515C70  Sniper2_Message_SetAlertState::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\sniper2_message_setalertstate.h:32
//   0x015159E0  Sniper2_Message_SetTargetingPriority::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\sniper2_message_settargetingpriority.h:50
//   0x01518890  Sniper2_Message_ShootAtTarget::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\sniper2_message_shootattarget.h:30
//   0x01518B20  Sniper2_Message_CommanderEmerge::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_commanderemerge.h:29
//   0x01518DB0  Sniper2_Message_CommanderUnemerge::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_commanderunemerge.h:29
//   0x015179B0  Sniper2_Message_DismountPassengers::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_dismountpassengers.h:29
//   0x01519040  Sniper2_Message_FireTankGun::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_firetankgun.h:29
//   0x01519A40  Sniper2_Message_SetMaxSpeed::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_setmaxspeed.h:29
//   0x01517490  Sniper2_Message_StartVehicle::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_startvehicle.h:29
//   0x015192D0  Sniper2_Message_StopAtNode::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_stopatnode.h:30
//   0x01517720  Sniper2_Message_StopVehicle::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_stopvehicle.h:29
//   0x0151AFF0  Sniper2_Message_VehicleCanStop::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_vehiclecanstop.h:30
//   0x0151B280  Sniper2_Message_VehicleCantStop::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_vehiclecantstop.h:30
//   0x0151AD60  Sniper2_Message_VehicleForceLinkToTake::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\physicalobject\vehicle\sniper2_message_vehicleforcelinktotake.h:30
//   0x01516150  Sniper2_Message_Spawn::GetDataSize  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\staticmessages\spawners\sniper2_message_spawn.h:52
//   0x0151B610  Asura_StaticMessageDesc<Sniper2_Message_SaveCheckpoint>::`scalar deleting destructor'  (no line entries)
//   0x0151B6E0  Asura_StaticMessageDesc<Sniper2_Message_ReturnToCheckpoint>::`scalar deleting destructor'  (no line entries)
//   0x0151B7B0  Asura_StaticMessageDesc<Sniper2_Message_ForceScoped>::`scalar deleting destructor'  (no line entries)
//   0x0151B880  Asura_StaticMessageDesc<Sniper2_Message_ForceUnScoped>::`scalar deleting destructor'  (no line entries)
//   0x0151B950  Asura_StaticMessageDesc<Sniper2_Message_ForceCrouch>::`scalar deleting destructor'  (no line entries)
//   0x0151BA20  Asura_StaticMessageDesc<Sniper2_Message_ForceProne>::`scalar deleting destructor'  (no line entries)
//   0x0151BAF0  Asura_StaticMessageDesc<Sniper2_Message_EndLevel>::`scalar deleting destructor'  (no line entries)
//   0x0151BBC0  Asura_StaticMessageDesc<Sniper2_Message_Squad_AddOrRemove_Member>::`scalar deleting destructor'  (no line entries)
//   0x0151BC90  Asura_StaticMessageDesc<Sniper2_Message_AddKnowledge>::`scalar deleting destructor'  (no line entries)
//   0x0151BD60  Asura_StaticMessageDesc<Sniper2_Message_RemoveKnowledge>::`scalar deleting destructor'  (no line entries)
//   0x0151BE30  Asura_StaticMessageDesc<Sniper2_Message_SetTargetingPriority>::`scalar deleting destructor'  (no line entries)
//   0x0151BF00  Asura_StaticMessageDesc<Sniper2_Message_SetAlertState>::`scalar deleting destructor'  (no line entries)
//   0x0151BFD0  Asura_StaticMessageDesc<Sniper2_Message_ForceState>::`scalar deleting destructor'  (no line entries)
//   0x0151C0A0  Asura_StaticMessageDesc<Sniper2_Message_Spawn>::`scalar deleting destructor'  (no line entries)
//   0x0151C170  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Use_Turret>::`scalar deleting destructor'  (no line entries)
//   0x0151C240  Asura_StaticMessageDesc<Sniper2_Message_SquadOrAI_Leave_Turret>::`scalar deleting destructor'  (no line entries)
//   0x0151C310  Asura_StaticMessageDesc<Sniper2_Message_Turret_Force_Occupier_Off>::`scalar deleting destructor'  (no line entries)
//   0x0151C3E0  Asura_StaticMessageDesc<Sniper2_Message_StowWeapon>::`scalar deleting destructor'  (no line entries)
//   0x0151C4B0  Asura_StaticMessageDesc<Sniper2_Message_UnstowWeapon>::`scalar deleting destructor'  (no line entries)
//   0x0151C580  Asura_StaticMessageDesc<Sniper2_Message_ConvertPlayerToAI>::`scalar deleting destructor'  (no line entries)
//   0x0151C650  Asura_StaticMessageDesc<Sniper2_Message_ConvertAIToPlayer>::`scalar deleting destructor'  (no line entries)
//   0x0151C720  Asura_StaticMessageDesc<Sniper2_Message_StartVehicle>::`scalar deleting destructor'  (no line entries)
//   0x0151C7F0  Asura_StaticMessageDesc<Sniper2_Message_StopVehicle>::`scalar deleting destructor'  (no line entries)
//   0x0151C8C0  Asura_StaticMessageDesc<Sniper2_Message_DismountPassengers>::`scalar deleting destructor'  (no line entries)
//   0x0151C990  Asura_StaticMessageDesc<Sniper2_Message_SetSquadRoleLimit>::`scalar deleting destructor'  (no line entries)
//   0x0151CA60  Asura_StaticMessageDesc<Sniper2_Message_AddAnchor>::`scalar deleting destructor'  (no line entries)
//   0x0151CB30  Asura_StaticMessageDesc<Sniper2_Message_ClearAnchor>::`scalar deleting destructor'  (no line entries)
//   0x0151CC00  Asura_StaticMessageDesc<Sniper2_Message_Add_Tutorial_Prompt>::`scalar deleting destructor'  (no line entries)
//   0x0151CCD0  Asura_StaticMessageDesc<Sniper2_Message_Remove_Tutorial_Prompt>::`scalar deleting destructor'  (no line entries)
//   0x0151CDA0  Asura_StaticMessageDesc<Sniper2_Message_ShootAtTarget>::`scalar deleting destructor'  (no line entries)
//   0x0151CE70  Asura_StaticMessageDesc<Sniper2_Message_CommanderEmerge>::`scalar deleting destructor'  (no line entries)
//   0x0151CF40  Asura_StaticMessageDesc<Sniper2_Message_CommanderUnemerge>::`scalar deleting destructor'  (no line entries)
//   0x0151D010  Asura_StaticMessageDesc<Sniper2_Message_FireTankGun>::`scalar deleting destructor'  (no line entries)
//   0x0151D0E0  Asura_StaticMessageDesc<Sniper2_Message_StopAtNode>::`scalar deleting destructor'  (no line entries)
//   0x0151D1B0  Asura_StaticMessageDesc<Sniper2_Message_PhysicalObject_SetHealth>::`scalar deleting destructor'  (no line entries)
//   0x0151D280  Asura_StaticMessageDesc<Sniper2_Message_Auto_Tag>::`scalar deleting destructor'  (no line entries)
//   0x0151D350  Asura_StaticMessageDesc<Sniper2_Message_SetMaxSpeed>::`scalar deleting destructor'  (no line entries)
//   0x0151D420  Asura_StaticMessageDesc<Sniper2_Message_DisableControls>::`scalar deleting destructor'  (no line entries)
//   0x0151D4F0  Asura_StaticMessageDesc<Sniper2_Message_EnableControls>::`scalar deleting destructor'  (no line entries)
//   0x0151D5C0  Asura_StaticMessageDesc<Sniper2_Message_LockZoom>::`scalar deleting destructor'  (no line entries)
//   0x0151D690  Asura_StaticMessageDesc<Sniper2_Message_UnlockZoom>::`scalar deleting destructor'  (no line entries)
//   0x0151D760  Asura_StaticMessageDesc<Sniper2_Message_GiveWeapon>::`scalar deleting destructor'  (no line entries)
//   0x0151D830  Asura_StaticMessageDesc<Sniper2_Message_Incoming_Wave_Description>::`scalar deleting destructor'  (no line entries)
//   0x0151D900  Sniper2_Message_Incoming_Wave_Description::Sniper2_Message_Incoming_Wave_Description  (no line entries)
//   0x0151D9D0  Asura_StaticMessageDesc<Sniper2_Message_Display_Round_Stats>::`scalar deleting destructor'  (no line entries)
//   0x0151DAA0  Asura_StaticMessageDesc<Sniper2_Message_VehicleForceLinkToTake>::`scalar deleting destructor'  (no line entries)
//   0x0151DB70  Asura_StaticMessageDesc<Sniper2_Message_VehicleCanStop>::`scalar deleting destructor'  (no line entries)
//   0x0151DC40  Asura_StaticMessageDesc<Sniper2_Message_VehicleCantStop>::`scalar deleting destructor'  (no line entries)
//   0x0151DD10  Asura_StaticMessageDesc<Sniper2_Message_SetBulletCamOverrideBlueprint>::`scalar deleting destructor'  (no line entries)
//   0x0190D350  `dynamic atexit destructor for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  (no line entries)
