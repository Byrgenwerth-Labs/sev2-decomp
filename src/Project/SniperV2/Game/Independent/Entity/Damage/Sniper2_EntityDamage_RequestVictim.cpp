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
#include "Core/Asura_LOS.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Core/Sniper2_LOS.h"
#include "Core/Sniper2_Settings.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEnvironment.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_ServerEntity_PhysicsObject.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ServerEntity_Trap.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"

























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
    // match: 0x0160BDA0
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
    // match: 0x0160BC50
    void Reset()
    {
        m_uNumResults = 0;
    }
    // match: 0x0160BCA0
    void AddResult(const Asura_Physics_RigidBodyInstance *const pxBody, unsigned int uContainerUID)
    {
        ASURA_ASSERT(m_uNumResults < uMAX_NUM_PHYSICS_RESULTS, "Too many physics results returned by query. Ignoring the rest.");
        if (m_uNumResults < uMAX_NUM_PHYSICS_RESULTS)
        {
            m_axResult[m_uNumResults].Set(pxBody, uContainerUID);
            ++m_uNumResults;
        }
    }
    // match: 0x0160BE50
    unsigned int GetNumResults() const { return m_uNumResults; }
    // match: 0x0160BE90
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





// match: 0x0160A200
bool Sniper2_EntityDamage_RequestSpatial::LOSTest(Sniper2_ServerEntity_PhysicalObject &xFrom, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const float fMaxRange, const float fParametric, const bool bIgnoreEntities) const
{
    Asura_LOS_InputData xLOSInput(xPosition, xDirection, ConvertGuidForLOS(m_uAttackerGuid), fMaxRange);






    Asura_Vector_3 xRealPosition(xPosition);
    float fRealMaxRange = fMaxRange;

    bool bAdjustLOS = false;









    Asura_LOS_InputData xRealLOSInput(xRealPosition, xDirection, ConvertGuidForLOS(m_uAttackerGuid), fRealMaxRange);


    bool bHitEnv = false;
    float fDistance = LargeFloat;

    Asura_LOS_OutputData xEntLOSOutput;

    if (!bIgnoreEntities)
    {
        xEntLOSOutput = *Asura_LOS::TestAgainstEntities(&xRealLOSInput);
        if (xEntLOSOutput.m_uHitEntity != Asura_LOS::uNO_ENTITY && xEntLOSOutput.m_uHitEntity != m_uIgnoreGuid)
        {
            fDistance = xEntLOSOutput.m_fDistanceToIntersection;
        }
    }

    Asura_LOS_OutputData xEnvLOSOutput(*Asura_LOS::TestAgainstEnvironment(&xRealLOSInput));
    if (xEnvLOSOutput.m_bHitEnvironment && xEnvLOSOutput.m_fDistanceToIntersection < fDistance)
    {
        fDistance = xEnvLOSOutput.m_fDistanceToIntersection;
        bHitEnv = true;
    }

    if (bAdjustLOS)
    {
        fDistance -= 0.1f;
        fDistance = Asura_Maths::Max<float>(0.0f, fDistance);
    }


    if (fDistance < fMaxRange)
    {
        Asura_Vector_3 xHitPosition(xLOSInput.m_xDirection);


        xHitPosition *= fDistance;
        xHitPosition += xPosition;


        if (bHitEnv)
        {

            if (ApplyToEnvironment(xLOSInput, xEnvLOSOutput))
            {













                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            if (ApplyToEntity(xFrom, xLOSInput, xEntLOSOutput, fParametric))
            {












                return true;
            }
            else
            {
                return false;
            }
        }
    }










    return false;
}











// match: 0x0160A650
bool Sniper2_EntityDamage_RequestSpatial::ApplyToEntity(Sniper2_ServerEntity_PhysicalObject &xFrom, const Asura_LOS_InputData &xLOSInput, const Asura_LOS_OutputData &xLOSOutput, const float fParametric) const
{
    const unsigned int uVictimGuid = xLOSOutput.m_uHitEntity;





    if (uVictimGuid == ASURA_GUID_UNREGISTERED)
    {
        return false;
    }
    else
    {

        if (uVictimGuid == m_uAttackerGuid)
        {
            return false;
        }
        else
        {
            bool bHitContainer = false;
            Asura_Entity_Server *pxVictim = Sniper2_ServerEntity_PhysicalObject::FindEntity(uVictimGuid);


            if (pxVictim == NULL)
            {

                pxVictim = Sniper2_ServerEntity_Container::FindEntity(uVictimGuid);
                if (pxVictim != NULL)
                {
                    bHitContainer = true;
                }
            }


            if (pxVictim == NULL)
            {
                return false;
            }
            else
            {
                bool bIsFriend = false;


                if (bIsFriend)
                {
                    return false;
                }
                else
                {
                    const int iHitAttachmentID = xLOSOutput.m_iHitAttachmentID;
                    const int iHitBoneID = xLOSOutput.m_iHitBoneID;



                    if (bHitContainer || iHitBoneID >= 0)
                    {
                        float fInitialDamage = m_fInitialDamage * fParametric;
                        const float fImpulseStrength = m_fMaxImpulseStrength * fParametric;

                        const Asura_Vector_3 &xDirection = xLOSInput.m_xDirection;
                        const Asura_Vector_3 &xNormal = xLOSOutput.m_xNormal;
                        const Asura_Vector_3 &xPosition = xLOSInput.m_xOrigin;

                        Asura_Vector_3 xHitPosition = xPosition + xDirection * xLOSOutput.m_fDistanceToIntersection;

                        unsigned int uSurfaceHash = 0;
                        const Asura_MaterialResponse *pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(xLOSOutput.m_uMaterialResponseHashID, true);
                        if (pxMaterial != NULL)
                        {
                            uSurfaceHash = pxMaterial->GetSurfaceTypeHash();
                        }

                        Sniper2_EntityDamage_RequestVictim xDamage(GetDamageType(),
                            GetWeaponBPHash(),
                            fInitialDamage,
                            m_uAttackerGuid,
                            m_uFromMarkerPointHash,
                            m_fTimeStamp,
                            uVictimGuid,
                            xHitPosition,
                            xDirection,
                            xNormal,
                            uSurfaceHash,
                            GetCollisionTypeHash(),
                            false,
                            fImpulseStrength,
                            iHitBoneID,
                            m_uParentGuid,
                            iHitAttachmentID,
                            false,
                            -1,
                            false,
                            false,
                            false,
                            false,
                            GetDamageTicket());


                        xDamage.Apply();
                        return true;
                    }
                    else
                    {
                        return false;
                    }
                }
            }
        }
    }
}











// match: 0x0160AA70
bool Sniper2_EntityDamage_RequestSpatial::ApplyToEnvironment(const Asura_LOS_InputData &xLOSInput, const Asura_LOS_OutputData &xLOSOutput) const
{

    if (xLOSOutput.m_bHitEnvironment)
    {
        const Asura_Vector_3 &xNormal = xLOSOutput.m_xNormal;
        const Asura_Vector_3 &xStartPosition = xLOSInput.m_xOrigin;
        const Asura_Vector_3 &xDirection = xLOSInput.m_xDirection;

        Asura_Vector_3 xPointOfImpact = xStartPosition + xDirection * xLOSOutput.m_fDistanceToIntersection;



        const unsigned int uMaterialResponseHash = xLOSOutput.m_uMaterialResponseHashID;
        const unsigned short usPolyFlags = xLOSOutput.m_usPolyFlags;
        Sniper2_EntityDamage_ApplyToEnvironment xDamage(GetDamageType(), GetWeaponBPHash(),
            m_fInitialDamage,
            m_uAttackerGuid,
            m_fTimeStamp,
            xPointOfImpact,
            xDirection,
            xNormal,
            uMaterialResponseHash,
            usPolyFlags,
            m_uCollisionTypeHash,
            ASURA_GUID_UNREGISTERED,
            0);

        Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(xDamage, m_uAttackerGuid, ASURA_GUID_ALL_CLIENTMACHINES, 0.0f, 0);



        return true;
    }
    else
    {
        ASURA_ASSERT(false, "The LOS-test didn't hit the environment - cannot apply to it.");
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
// match: 0x0160B100
bool Sniper2_EntityDamage_RequestRadial::Apply() const
{
    if (Asura_Network::IsServer())
    {
        const float fRadiusDifference = m_fRadiusFor0PercentDamage - m_fRadiusFor100PercentDamage;
        bool bSuccess = false;


        if (fRadiusDifference >= 0.0f)
        {
            Asura_Vector_3 xPosition(GetOrigin());


            Asura_Bounding_Box xAABB;
            xAABB.SetToPoint(xPosition);
            if (m_fRadiusFor0PercentDamage > 0.0f)
            {
                ASURA_ASSERTF(m_fRadiusFor0PercentDamage < 25.0f, "Very large radial damage radius (%0.1f), may cause issues", m_fRadiusFor0PercentDamage);
                xAABB.Grow(m_fRadiusFor0PercentDamage);
            }













            for (unsigned int u = 0; u < 6; u++)
            {
                const Asura_Vector_3 &xDirection = g_axRadialDamageDirections[u];

                float fSize = m_fRadiusFor0PercentDamage != 0.0f ? m_fRadiusFor0PercentDamage * 0.5f : 0.2f;

                Asura_LOS_InputData xLOSInput(xPosition, xDirection, ConvertGuidForLOS(m_uIgnoreGuid), fSize);
                Asura_LOS_OutputData pxLOSOutput(*Asura_LOS::TestAgainstEnvironment(&xLOSInput));

                if (pxLOSOutput.m_bHitEnvironment)
                {
                    ApplyToEnvironment(xLOSInput, pxLOSOutput);
                }
            }


            Asura_Hashed_List_It<Sniper2_ServerEntity_Actor> xActorIt(Sniper2_ServerEntity_Actor::GetList());
            for (; !xActorIt.Done(); xActorIt.Next())
            {
                Sniper2_ServerEntity_Actor *pxActor = xActorIt.GetCurrent();


                if (pxActor->IsEntityActive() && (pxActor->IsRagdoll() || pxActor->IsADeadBody()) && pxActor->GetGuid() != GetIgnoreGuid())
                {
                    bool bOK = ApplyToEntity(*pxActor);
                    bSuccess |= bOK;
                }
            }





            Asura_Physics_Broadphase_Query xQuery;
            xQuery.MakeQuery(xAABB, true, true, true, true);





            s_xResultStorage.Reset();


            for (const Asura_Physics_Broadphase_Entry *pxEntry = xQuery.GetFirstEntry(); pxEntry != NULL; pxEntry = pxEntry->GetNextEntry())
            {
                Asura_Physics_RigidBodyInstance *pxBody = pxEntry->GetInstance();
                if (pxBody == NULL)
                {
                    continue;
                }

                const unsigned int uTargetGuid = pxBody->GetAssociatedEntityGuid();

                if (uTargetGuid == ASURA_GUID_UNREGISTERED || uTargetGuid == GetIgnoreGuid())
                {
                    continue;
                }

                Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(uTargetGuid, true);
                if (pxEntity == NULL)
                {

                    continue;
                }

                if (!pxEntity->IsEntityActive() || pxEntity->IsDestroyed())
                {

                    continue;
                }

                unsigned int uContainerUID = uASURA_CONTAINER_UNIQUE_ID_INVALID;

                Sniper2_ServerEntity_PhysicalObject *pxPhysicalObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(uTargetGuid);
                if (pxPhysicalObject != NULL)
                {
                    if (pxPhysicalObject->IsMergedWithEnvironment())
                    {

                        continue;
                    }

                    Sniper2_ServerEntity_PhysicsObject *pxPhysicsObject = Sniper2_ServerEntity_PhysicsObject::FindEntity(uTargetGuid);
                    if (pxPhysicsObject != NULL)
                    {

                        if (pxPhysicsObject->IsStatic() && !pxPhysicsObject->IsDamageable())
                        {

                            continue;
                        }
                    }
                }
                else
                {
                    Sniper2_ClientEntity_Container *const pxClientContainer = Sniper2_ClientEntity_Container::FindEntity(uTargetGuid);
                    if (pxClientContainer != NULL)
                    {
                        uContainerUID = pxClientContainer->FindUniqueIDFromRigidBodyHandle(pxBody->GetHandle());
                        if (uContainerUID == uASURA_CONTAINER_UNIQUE_ID_INVALID)
                        {

                            continue;
                        }
                    }
                }

                s_xResultStorage.AddResult(pxBody, uContainerUID);
            }


            for (unsigned int u = 0; u < s_xResultStorage.GetNumResults(); u++)
            {
                const Sniper2_PhysicsQueryResult &xResult = s_xResultStorage.GetResult(u);
                const unsigned int uTargetGuid = xResult.m_uEntityGuid;

                if (xResult.m_uContainerUID == uASURA_CONTAINER_UNIQUE_ID_INVALID)
                {

                    Sniper2_ServerEntity_PhysicalObject *const pxPhysicalObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(uTargetGuid);
                    if (pxPhysicalObject != NULL)
                    {
                        bSuccess |= ApplyToEntity(*pxPhysicalObject);
                    }

                }
                else
                {


                    Sniper2_ServerEntity_Container *const pxContainer = Sniper2_ServerEntity_Container::FindEntity(uTargetGuid);
                    if (pxContainer != NULL)
                    {
                        bSuccess |= ApplyToContainerEntity(*pxContainer, xResult);
                    }
                }

            }



            Asura_Hashed_List_It<Sniper2_ServerEntity_Trap> xTrapIt(Sniper2_ServerEntity_Trap::GetList());
            while (!xTrapIt.Done())
            {
                Sniper2_ServerEntity_Trap *pxTrap = xTrapIt.GetCurrent();


                if (pxTrap->VolumeOverlapsTrigger(xAABB) && !pxTrap->IsDestroyed() && !pxTrap->IsDead())
                {
                    ApplyToEntity(*pxTrap);
                }
                xTrapIt.Next();
            }

        }
        else
        {
            ASURA_ASSERTF(false, "Bad radius values - 100%% = %.3f -> 0%% = %.3f, ignoring damage.", m_fRadiusFor100PercentDamage, m_fRadiusFor0PercentDamage);
        }

        return bSuccess;
    }
    else
    {
        ASURA_ASSERT(false, "Cannot call damage application functions on client-machines.");
        return false;
    }
}
// match: 0x0160BF50
bool Sniper2_EntityDamage_RequestRadial::ApplyToEntity(Sniper2_ServerEntity_PhysicalObject &xTo) const
{
    Asura_Vector_3 xBSCentre;
    float fBSRadius;

    if (xTo.GetBoundingSphere(xBSCentre, fBSRadius))
    {
        const unsigned int uVictimGuid = xTo.GetGuid();

        Asura_Vector_3 xPosition(m_xOrigin);
        Asura_Vector_3 xDirection = xBSCentre - xPosition;

        const float fDistance = xDirection.Normalise();
        Asura_Vector_3 xNormal = -xDirection;

        float fClosestDistance = fDistance - fBSRadius;


        if (fClosestDistance < m_fRadiusFor0PercentDamage)
        {
            Asura_Vector_3 xImpactPosition(xBSCentre);
            int iHitBoneID = -1;
            bool bBlockedByEnvironment = false;

            Asura_Entity_Renderable *pxRenderable = Asura_Entity_Renderable::FindEntity(uVictimGuid);
            if (pxRenderable != NULL)
            {
                Asura_Vector_3 xLOSDir(xDirection);
                float fLOSRange = fDistance;
                const Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(uVictimGuid);
                if (pxActor != NULL)
                {
                    Asura_Vector_3 xChestPos;
                    pxActor->GetChestPosition(xChestPos, true);
                    xLOSDir = xChestPos - xPosition;
                    fLOSRange = xLOSDir.Normalise();
                }
                fLOSRange += fBSRadius * 2.0f;
                Asura_LOS_InputData xInData(xPosition, xLOSDir, ConvertGuidForLOS(m_uAttackerGuid), fLOSRange);
                Asura_LOS_OutputData xOutData;
                xOutData.Reset(fLOSRange);

                pxRenderable->LOSTest(&xInData, &xOutData);
                if (xOutData.m_uHitEntity == uVictimGuid)
                {
                    iHitBoneID = xOutData.m_iHitBoneID;
                    xNormal = xOutData.m_xNormal;
                    xImpactPosition = xPosition + xDirection * xOutData.m_fDistanceToIntersection;
                    fClosestDistance = xOutData.m_fDistanceToIntersection;
                    if (fClosestDistance >= m_fRadiusFor0PercentDamage)
                    {
                        return false;
                    }
                }
                if (m_bPerformLOSTest)
                {


                    const Asura_LOS_OutputData *pxOutput = Sniper2_LOS::TestAgainstEnvPlusPhysicsAndLiftsObj(&xInData, 0, NULL);

                    if (pxOutput->m_bHitEnvironment || (pxOutput->m_uHitEntity != uVictimGuid && pxOutput->m_uHitEntity != Asura_LOS::uNO_ENTITY))
                    {
                        if (pxActor != NULL)
                        {

                            Asura_Vector_3 xEyePos;
                            pxActor->GetEyesPosition(xEyePos, true);
                            xLOSDir = xEyePos - xPosition;
                            fLOSRange = xLOSDir.Normalise();
                            Asura_LOS_InputData xInDataHead(xPosition, xLOSDir, ConvertGuidForLOS(m_uAttackerGuid), fLOSRange);
                            pxOutput = Sniper2_LOS::TestAgainstEnvPlusPhysicsAndLiftsObj(&xInDataHead, 0, NULL);
                            if (pxOutput->m_bHitEnvironment || (pxOutput->m_uHitEntity != uVictimGuid && pxOutput->m_uHitEntity != Asura_LOS::uNO_ENTITY))
                            {
                                bBlockedByEnvironment = true;
                            }
                        }
                        else
                        {
                            return false;
                        }
                    }
                }
            }

            float fParametric = 1.0f;

            if (fClosestDistance > m_fRadiusFor100PercentDamage)
            {
                const float fMaxDifference = m_fRadiusFor0PercentDamage - m_fRadiusFor100PercentDamage;
                const float fDifference = m_fRadiusFor0PercentDamage - fClosestDistance;

                fParametric = fDifference / fMaxDifference;
            }

            float fInitialAmount = m_fInitialDamage * fParametric;
            float fImpulseStrength = m_fMaxImpulseStrength * fParametric;

            if (xTo.IsPlayer())
            {
                if (Sniper2_ServerEntity_PlayerInfo::IsPlayer(m_uParentGuid))
                {

                    if (!Sniper2_Settings::IsAdversarialMP() || m_uParentGuid == xTo.GetGuid())
                    {
                        const Asura_Blueprint *pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();

                        float fScale = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxWeaponDiff, 0x45B49973, 1.0f);
                        fInitialAmount *= fScale;
                    }
                }
                else
                {
                    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();

                    float fScale = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0xFA77F999, 1.0f);
                    fInitialAmount *= fScale;
                }
            }

            if (bBlockedByEnvironment)
            {
                fInitialAmount *= 0.5f;
                fImpulseStrength *= 0.5f;
            }

            Sniper2_EntityDamage_RequestVictim xDamage(m_uTypeHash,
                m_uWeaponBPHash,
                fInitialAmount,
                m_uAttackerGuid,
                m_uFromMarkerPointHash,
                m_fTimeStamp,
                uVictimGuid,
                xImpactPosition,
                xDirection,
                xNormal,
                0,
                0,
                false,
                fImpulseStrength,
                iHitBoneID,
                m_uParentGuid,
                -1,
                false,
                -1,
                false,
                false,
                false,
                false,
                GetDamageTicket());


            xDamage.Apply();
            return true;
        }
    }

    return false;
}


// match: 0x0160C960
bool Sniper2_EntityDamage_RequestRadial::ApplyToContainerEntity(const Sniper2_ServerEntity_Container &xTo, const Sniper2_PhysicsQueryResult &xResult) const
{
    Asura_Vector_3 xPosition(m_xOrigin);
    const Asura_Vector_3 &xBSCentre = xResult.m_xCollMeshCentre;

    Asura_Vector_3 xDirection = xBSCentre - xPosition;
    const float fDistance = xDirection.Normalise();

    Asura_Vector_3 xNormal = -xDirection;

    const float fBSRadius = xResult.m_fMaxRadius;
    float fClosestDistance = fDistance - fBSRadius;


    if (fClosestDistance < m_fRadiusFor0PercentDamage)
    {
        Asura_Vector_3 xImpactPosition(xBSCentre);
        int iHitBoneID = -1;
        int iAttachmentID = xResult.m_uContainerUID;

        const unsigned int uVictimGuid = xTo.GetGuid();
        Sniper2_ClientEntity_Container *const pxClientContainer = Sniper2_ClientEntity_Container::FindEntity(uVictimGuid);
        if (pxClientContainer != NULL)
        {
            Asura_Vector_3 xLOSDir(xDirection);
            float fLOSRange = fDistance;
            fLOSRange += fBSRadius * 2.0f;
            Asura_LOS_InputData xInData(xPosition, xLOSDir, ConvertGuidForLOS(m_uAttackerGuid), fLOSRange);
            Asura_LOS_OutputData xOutData;
            xOutData.Reset(fLOSRange);

            pxClientContainer->LOSTest(&xInData, &xOutData);

            if (xOutData.m_uHitEntity == uVictimGuid && xOutData.m_iHitAttachmentID == iAttachmentID)
            {
                iHitBoneID = xOutData.m_iHitBoneID;
                xNormal = xOutData.m_xNormal;
                xImpactPosition = xPosition + xDirection * xOutData.m_fDistanceToIntersection;
                fClosestDistance = xOutData.m_fDistanceToIntersection;
                if (fClosestDistance >= m_fRadiusFor0PercentDamage)
                {
                    return false;
                }
            }
            if (m_bPerformLOSTest)
            {


                const Asura_LOS_OutputData *pxOutput = Sniper2_LOS::TestAgainstEnvPlusPhysicsAndLiftsObj(&xInData, 0, NULL);

                if (pxOutput->m_bHitEnvironment)
                {
                    return false;
                }
                if (pxOutput->m_uHitEntity != Asura_LOS::uNO_ENTITY)
                {

                    if (pxOutput->m_iHitAttachmentID != iAttachmentID || pxOutput->m_uHitEntity != uVictimGuid)
                    {
                        return false;
                    }
                }
            }
        }

        float fParametric = 1.0f;

        if (fClosestDistance > m_fRadiusFor100PercentDamage)
        {
            const float fMaxDifference = m_fRadiusFor0PercentDamage - m_fRadiusFor100PercentDamage;
            const float fDifference = m_fRadiusFor0PercentDamage - fClosestDistance;

            fParametric = fDifference / fMaxDifference;
        }

        float fInitialAmount = m_fInitialDamage * fParametric;
        float fImpulseStrength = m_fMaxImpulseStrength * fParametric;

        Sniper2_EntityDamage_RequestVictim xDamage(m_uTypeHash,
            m_uWeaponBPHash,
            fInitialAmount,
            m_uAttackerGuid,
            m_uFromMarkerPointHash,
            m_fTimeStamp,
            uVictimGuid,
            xImpactPosition,
            xDirection,
            xNormal,
            0,
            0,
            false,
            fImpulseStrength,
            iHitBoneID,
            m_uParentGuid,
            iAttachmentID,
            false,
            -1,
            false,
            false,
            false,
            false,
            GetDamageTicket());


        xDamage.Apply();
        return true;
    }

    return false;
}
