#include "Sniper2_Behaviour_BTA_GetSquadTargetingData.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"



























// match: 0x0148AA80
Sniper2_Behaviour_BTA_GetSquadTargetingData::Sniper2_Behaviour_BTA_GetSquadTargetingData(Axon_Project_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_GETSQUADTARGETINGDATA, xBrain)
    , m_xProjectBrain(xBrain)
{

}


// match: 0x0148ABC0
bool Sniper2_Behaviour_BTA_GetSquadTargetingData::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_GETSQUADTARGETINGDATA) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}


// match: 0x0148AC40
void Sniper2_Behaviour_BTA_GetSquadTargetingData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_GetSquadTargetingData::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x0148AD70
void Sniper2_Behaviour_BTA_GetSquadTargetingData::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}


// match: 0x0148ADE0
bool Sniper2_Behaviour_BTA_GetSquadTargetingData::Activate()
{
    bool bOk = PARENT::Activate();
    const Axon_BehaviourParams &xParams = GetParams();
    Asura_Any_Type xAnyType;

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_GETSQUADTARGETINGDATA)) { // RULE-EXCEPTION: R17, empty if needed for $LN label numbering in relocation CRC
    }

























































    if (!bOk) {

        SetInError(true);
    }

    SetFinished(true);

    return bOk;
}













// match: 0x0148AF00
void Sniper2_Behaviour_BTA_GetSquadTargetingData::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
}
