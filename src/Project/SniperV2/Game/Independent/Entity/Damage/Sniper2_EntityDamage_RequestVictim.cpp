#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_RigidBodyDefinition.h"
#include "Core/Asura_Maths.h"
#include "Debugging/Asura_Assert.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Entity/Container/Asura_Container.h"
#include "Network/Asura_Network.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/Container/Sniper2_ServerEntity_Container.h"
#include "Entity/PhysicalObject/Asura_ApplyForce_Messages.h"
#include "Entity/StaticMessages/Rewards/Asura_Message_TriggerRewardEvent.h"
#include "Core/Asura_Timers.h"









































// data: 0x01E65510
const Asura_Vector_3 g_axRadialDamageDirections[6] = {
    Asura_Vector_3(1.0f, 0.0f, 0.0f),
    Asura_Vector_3(-1.0f, 0.0f, 0.0f),

    Asura_Vector_3(0.0f, 1.0f, 0.0f),
    Asura_Vector_3(0.0f, -1.0f, 0.0f),

    Asura_Vector_3(0.0f, 0.0f, 1.0f),
    Asura_Vector_3(0.0f, 0.0f, -1.0f),
};


// match: 0x01609D60
unsigned int ConvertGuidForLOS(unsigned int uGuid)
{
    if (uGuid == ASURA_GUID_UNREGISTERED)
    {
        return 0;
    }
    return uGuid;
}










class Sniper2_PhysicsQueryResult {
public:
    // match: 0x0160D5F0
    Sniper2_PhysicsQueryResult() : m_uEntityGuid(ASURA_GUID_UNREGISTERED), m_uContainerUID(uASURA_CONTAINER_UNIQUE_ID_INVALID), m_xCollMeshCentre(Asura_Maths::ZeroVector3), m_fMaxRadius(1.0f) {}

    void Set(const Asura_Physics_RigidBodyInstance *const pxBody, unsigned int uContainerUID)
    {
        if (pxBody != NULL)
        {
            m_uEntityGuid = pxBody->GetAssociatedEntityGuid();
            m_uContainerUID = uContainerUID;
            m_xCollMeshCentre = pxBody->GetCollisionMeshCentre();

            if (pxBody->GetDefinition())
            {
                m_fMaxRadius = pxBody->GetDefinition()->GetMaximumRadius();
            }
        }
    }

    /* 0x0000 */ unsigned int m_uEntityGuid;
    /* 0x0004 */ unsigned int m_uContainerUID;
    /* 0x0008 */ Asura_Vector_3 m_xCollMeshCentre;
    /* 0x0014 */ float m_fMaxRadius;
};








// guess: named by the target's assert text; a const unsigned int as in Asura_PhysicsQueryResultStorage, but not a member here (this class's PDB type has none)
const unsigned int uMAX_NUM_PHYSICS_RESULTS = 64;

class Sniper2_PhysicsQueryResultStorage {
public:

    // match: 0x0160D580
    Sniper2_PhysicsQueryResultStorage() : m_uNumResults(0) {}

    void Reset()
    {
        m_uNumResults = 0;
    }

    void AddResult(const Asura_Physics_RigidBodyInstance *const pxBody, unsigned int uContainerUID)
    {
        ASURA_ASSERT(m_uNumResults < uMAX_NUM_PHYSICS_RESULTS, "Too many physics results returned by query. Ignoring the rest.");
        if (m_uNumResults < uMAX_NUM_PHYSICS_RESULTS)
        {
            m_axResult[m_uNumResults].Set(pxBody, uContainerUID);
            ++m_uNumResults;
        }
    }

    unsigned int GetNumResults() const { return m_uNumResults; }

    const Sniper2_PhysicsQueryResult &GetResult(unsigned int uIndex)
    {
        ASURA_ASSERT(uIndex < m_uNumResults, "Invalid array index");
        return m_axResult[uIndex];
    }

private:
    /* 0x0000 */ Sniper2_PhysicsQueryResult m_axResult[uMAX_NUM_PHYSICS_RESULTS];
    /* 0x0600 */ unsigned int m_uNumResults;
};

// data: 0x01E65558
static Sniper2_PhysicsQueryResultStorage s_xResultStorage;
// match: 0x01609DB0
float Sniper2_EntityDamage_RequestVictim::GetDamageResistanceForEntity(unsigned int uVictim, unsigned int uDamageType)
{
    unsigned int uResistance = 0;
    Sniper2_ServerEntity_PhysicalObject *pxPhysicalVictim = Sniper2_ServerEntity_PhysicalObject::FindEntity(uVictim);

    if (pxPhysicalVictim != NULL)
    {
        const Asura_Blueprint *pxPhysBP = pxPhysicalVictim->GetBlueprint();
        if (pxPhysBP != NULL)
        {
            uResistance = pxPhysBP->GetParameterAsHash(0x81D8F709, 0u);
        }


    }
    else
    {
        Sniper2_ServerEntity_Container *pxToContainer = Sniper2_ServerEntity_Container::FindEntity(uVictim);
        if (pxToContainer != NULL)
        {
            const Asura_Container_Blueprint *pxResistContainer = pxToContainer->FindBlueprint(0x81D8F709, false);
            if (pxResistContainer != NULL)
            {
                uResistance = pxResistContainer->GetBlueprintHash();
            }
        }
    }


    return GetDamageResistanceFromBP(uResistance, uDamageType);
}
// match: 0x01609EB0
float Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(unsigned int uResistance, unsigned int uDamageType)
{
    float fResist = 1.0f;
    const Asura_Blueprint *pxResistBP = Asura_Blueprint_System::GetBlueprintByHashID(0x81D8F709, uResistance);
    if (pxResistBP != NULL)
    {


        Asura_Value xValue;
        const Asura_Blueprint *pxDTBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, uDamageType);
        if (pxDTBP == NULL)
        {

            ASURA_ASSERTF(false, "unknown damage type 0x%08x - zeroing damage", uDamageType);
            fResist = 0.0f;
        }
        bool bFound = false;
        while (pxDTBP != NULL && !bFound)
        {
            if (pxResistBP->GetParameterValueByHashID(pxDTBP->GetHashID(), xValue))
            {
                bFound = true;
            }
            else
            {
                pxDTBP = pxDTBP->GetParent();
            }
        }
        if (bFound)
        {
            fResist = xValue.GetFloatValue();
        }
    }

    return fResist;
}
// match: 0x0160A090
bool Sniper2_EntityDamage_RequestVictim::Apply()
{
    m_fInitialDamage *= GetDamageResistanceForEntity(m_uEntityToDamage, m_uTypeHash);
    if (Asura_Network::IsServer())
    {
        Sniper2_ServerEntity_PhysicalObject *pxPhysicalVictim = Sniper2_ServerEntity_PhysicalObject::FindEntity(m_uEntityToDamage);

        if (pxPhysicalVictim != NULL)
        {
            pxPhysicalVictim->TakeDamageExtended(*this, false, true);

            return true;
        }
        else
        {


            Sniper2_ServerEntity_Container *pxToContainer = Sniper2_ServerEntity_Container::FindEntity(m_uEntityToDamage);
            if (pxToContainer != NULL)
            {
                pxToContainer->TakeDamageExtended(*this, false, true);
                return true;
            }



            return false;
        }
    }
    else
    {
        ASURA_ASSERT(false, "Cannot call damage application functions on client-machines.");
        return false;
    }
}




















































































































































































































































































































// match: 0x0160ACB0
void Sniper2_EntityDamage_RequestRadial::ApplyEngineRadialForce(const ApplyForceMsg_ImpulseData &xImpulseData, const Asura_Vector_3 &xSourcePosition, unsigned int uSourceGuid, unsigned int uIgnoreGuid)
{
    unsigned int uCFX = 0;
    const Asura_Blueprint *pxForceBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xB45FD2E8, xImpulseData.GetExtraInfoBPHash());
    if (pxForceBlueprint != NULL)
    {
        uCFX = pxForceBlueprint->GetParameterAsHash(0x18075, uCFX);
    }
    unsigned int uParentGuid = ASURA_GUID_UNREGISTERED;
    unsigned int uDamageTicket = 0;
    const Sniper2_ServerEntity_Container *pxSourceContainer = Sniper2_ServerEntity_Container::FindEntityIncludingDestroyed(uSourceGuid);
    if (pxSourceContainer != NULL)
    {
        uParentGuid = pxSourceContainer->GetLastDamageParent();
        uDamageTicket = pxSourceContainer->GetLastDamageTicket();
        if (uDamageTicket != 0)
        {
            Asura_Blueprint *pxDamageBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, pxSourceContainer->GetLastDamageType());
            if (pxDamageBlueprint != NULL)
            {
                if (!pxDamageBlueprint->GetParameterAsBool(0xE2AF55FB, false))
                {
                    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER_REWARD_EVENT, sizeof(Asura_Message_TriggerRewardEvent), 0, NULL);
                    if (pxMessage != NULL)
                    {
                        Asura_Message_TriggerRewardEvent *pxData = static_cast<Asura_Message_TriggerRewardEvent *>(pxMessage->GetData());
                        pxData->SetEventHash(0x664C29C9);
                        pxMessage->UseGuaranteedDelivery();

                        pxMessage->SetToGuid(uParentGuid);
                        pxMessage->SetFromGuid(uSourceGuid);
                        Asura_Network::Send(pxMessage, true, true);
                    }
                }
            }
        }
    }
    Sniper2_EntityDamage_RequestRadial xDamage(xSourcePosition,
        xImpulseData.GetDamageTypeBPHash(),
        0,
        uSourceGuid,
        0,
        Asura_Timers::GetServerAbsoluteTime(),
        xImpulseData.GetDamageAtNearRange(),
        xImpulseData.GetImpulseAtNearRange(),
        uIgnoreGuid,
        xImpulseData.GetNearRange(),
        xImpulseData.GetFarRange(),
        true,
        uCFX,
        uParentGuid,
        false,
        uDamageTicket);
    xDamage.Apply();
}
