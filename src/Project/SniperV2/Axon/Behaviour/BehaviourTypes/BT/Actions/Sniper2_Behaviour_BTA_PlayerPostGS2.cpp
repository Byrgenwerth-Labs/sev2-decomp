#include "Sniper2_Behaviour_BTA_PlayerPostGS2.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Rendering/Asura_Font_System.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"















// match: 0x0148F880
Sniper2_Behaviour_BTA_PlayerPostGS2::Sniper2_Behaviour_BTA_PlayerPostGS2(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_PLAYERPOSTGS2, xBrain)
{
}
// match: 0x0148F9B0
bool Sniper2_Behaviour_BTA_PlayerPostGS2::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{

    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_PLAYERPOSTGS2) || PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0148FA40
void Sniper2_Behaviour_BTA_PlayerPostGS2::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {


        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_PlayerPostGS2::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x0148FB70
void Sniper2_Behaviour_BTA_PlayerPostGS2::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x0148FBE0
bool Sniper2_Behaviour_BTA_PlayerPostGS2::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    if (bOk) {

        GetProjectBrain().GetActor().SetPlayerGS2Finished();
    }

    if (!bOk) {

        SetInError(true);
        SetFinished(true);
    }



    return bOk;
}

// match: 0x0148FCE0
void Sniper2_Behaviour_BTA_PlayerPostGS2::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: Player GS2 Finished (%s)", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x0148FDD0
Axon_Project_Brain &Sniper2_Behaviour_BTA_PlayerPostGS2::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}
