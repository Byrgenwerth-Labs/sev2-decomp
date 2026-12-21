#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Rendering/Asura_Font_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Network/Asura_Guid.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
// data: 0x01A3241C
static float dbg_fPostReviveWaitTime = 1.5f;


























// match: 0x014932E0
// Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI::Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI
Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI::Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI(Axon_Brain &xBrain)
    : Axon_Behaviour_BTA_Base(SNIPER2_BEHAVIOUR_TYPE_BTA_RESUSCITATEINCAPACITATEDAI, xBrain), m_fWaitToReviveIncapacitatedAITimer(dbg_fPostReviveWaitTime)
{

}
// match: 0x01493420
bool Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_RESUSCITATEINCAPACITATEDAI) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x014934A0
void Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x014935D0
void Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01493640
bool Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    if (GetProjectBrain().GetActorToRescueGuid() != ASURA_GUID_UNREGISTERED) {

        if (bOk) {

            Sniper2_ClientEntity_Actor *pxAIClient = GetProjectBrain().GetClientActor();
            if (pxAIClient != NULL) {

                Sniper2_ServerEntity_Actor *pxIncapacitatedActor = Sniper2_ServerEntity_Actor::FindEntity(GetProjectBrain().GetActorToRescueGuid());

                if (pxIncapacitatedActor != NULL && pxIncapacitatedActor->IsIncapacitated()) {

                    bOk = !pxAIClient->IsCarryingBody();
                    if (bOk) {

                        pxIncapacitatedActor->InitialiseResuscitation(GetProjectBrain().GetOwnerGuid(), true, -1.0f);
                        GetProjectBrain().GetActor().SetResuscitationTarget(GetProjectBrain().GetActorToRescueGuid());
                        m_fWaitToReviveIncapacitatedAITimer = dbg_fPostReviveWaitTime;
                    }

                } else {

                    bOk = false;

                }
            } else {

                bOk = false;

            }
        }
    } else {


        bOk = false;
    }

    if (!bOk) {

        SetFinished(true);
        SetInError(true);
    }

    return bOk;
}
// match: 0x014938E0
void Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI::PerFrameUpdate(const float fTimeslice)
{
    if (GetProjectBrain().GetActorToRescueGuid() == ASURA_GUID_UNREGISTERED) {

        SetFinished(true);
        SetInError(true);

    } else {

        Sniper2_ServerEntity_Actor *pxIncapacitatedActor = Sniper2_ServerEntity_Actor::FindEntity(GetProjectBrain().GetActorToRescueGuid());

        if (pxIncapacitatedActor != NULL && !pxIncapacitatedActor->IsDead()) {

            if (!GetProjectBrain().GetActor().IsResuscitating()) {

                m_fWaitToReviveIncapacitatedAITimer -= fTimeslice;

                if (0.0f > m_fWaitToReviveIncapacitatedAITimer) {

                    SetFinished(true);
                    SetInError(false);
                }
            }

        } else {

            GetProjectBrain().GetActor().SetResuscitationTarget(ASURA_GUID_UNREGISTERED);
            SetFinished(true);
            SetInError(true);
        }
    }

    Axon_Behaviour::PerFrameUpdate(fTimeslice);
}

// match: 0x01493AC0
void Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);










    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
