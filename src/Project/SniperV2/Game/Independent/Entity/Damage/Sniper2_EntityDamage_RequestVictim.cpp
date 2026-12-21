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

#define uMAX_NUM_PHYSICS_RESULTS 64u

// data: 0x01E65510
const Asura_Vector_3 g_axRadialDamageDirections[6] = {
    Asura_Vector_3(1.0f, 0.0f, 0.0f),
    Asura_Vector_3(-1.0f, 0.0f, 0.0f),
    Asura_Vector_3(0.0f, 1.0f, 0.0f),
    Asura_Vector_3(0.0f, -1.0f, 0.0f),
    Asura_Vector_3(0.0f, 0.0f, 1.0f),
    Asura_Vector_3(0.0f, 0.0f, -1.0f)
};












































// match: 0x01609D60
// ConvertGuidForLOS
unsigned int ConvertGuidForLOS(unsigned int uGuid)
{
    if (uGuid == 999u) {

        return 0u;
    }
    return uGuid;
}









// match: 0x0160D5F0
// Sniper2_PhysicsQueryResult::Sniper2_PhysicsQueryResult
Sniper2_PhysicsQueryResult::Sniper2_PhysicsQueryResult()
    : m_uEntityGuid(999u), m_uContainerUID(0xFFFFFFFF), m_xCollMeshCentre(Asura_Maths::ZeroVector3)
{ m_fMaxRadius = 1.0f; }
// match: 0x0160BDA0
// Sniper2_PhysicsQueryResult::Set
void Sniper2_PhysicsQueryResult::Set(const Asura_Physics_RigidBodyInstance *const pxBody, unsigned int uContainerUID)
{
    if (pxBody != NULL) {

        m_uEntityGuid = pxBody->GetAssociatedEntityGuid();
        m_uContainerUID = uContainerUID;
        m_xCollMeshCentre = pxBody->GetCollisionMeshCentre();

        if (pxBody->GetDefinition()) {

            m_fMaxRadius = pxBody->GetDefinition()->GetMaximumRadius();
        }
    }
}
















// match: 0x0160D580
// Sniper2_PhysicsQueryResultStorage::Sniper2_PhysicsQueryResultStorage
Sniper2_PhysicsQueryResultStorage::Sniper2_PhysicsQueryResultStorage()
    : m_uNumResults(0u)
{ }
// match: 0x0160BC50
// Sniper2_PhysicsQueryResultStorage::Reset
void Sniper2_PhysicsQueryResultStorage::Reset()
{
    m_uNumResults = 0u;
}
// match: 0x0160BCA0
// stop: __LINE__ push: the target pushes the literal 137; the 15.00.30729.01 front end emits __LINE__Var+1 for the same ASURA_ASSERT expansion (rest exact)
// Sniper2_PhysicsQueryResultStorage::AddResult
void Sniper2_PhysicsQueryResultStorage::AddResult(const Asura_Physics_RigidBodyInstance *const pxBody, unsigned int uContainerUID)
{
    ASURA_ASSERT(m_uNumResults < uMAX_NUM_PHYSICS_RESULTS, "Too many physics results returned by query. Ignoring the rest.");
    if (m_uNumResults < uMAX_NUM_PHYSICS_RESULTS) {
        m_axResult[m_uNumResults].Set(pxBody, uContainerUID);
        m_uNumResults = m_uNumResults + 1;
    }
}
// match: 0x0160BE50
// Sniper2_PhysicsQueryResultStorage::GetNumResults
unsigned int Sniper2_PhysicsQueryResultStorage::GetNumResults() const
{ return m_uNumResults; }
// match: 0x0160BE90
// stop: __LINE__ push: the target pushes the literal 149; the 15.00.30729.01 front end emits __LINE__Var+1 for the same ASURA_ASSERT expansion (rest exact)
// Sniper2_PhysicsQueryResultStorage::GetResult
const Sniper2_PhysicsQueryResult &Sniper2_PhysicsQueryResultStorage::GetResult(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < m_uNumResults, "Invalid array index");
    return m_axResult[uIndex];
}
// data: 0x01E65558
static Sniper2_PhysicsQueryResultStorage s_xResultStorage;
// match: 0x01609DB0
// Sniper2_EntityDamage_RequestVictim::GetDamageResistanceForEntity
float Sniper2_EntityDamage_RequestVictim::GetDamageResistanceForEntity(unsigned int uVictim, unsigned int uDamageType)
{
    unsigned int uResistance;
    Sniper2_ServerEntity_PhysicalObject *pxPhysicalVictim;
    const Asura_Blueprint *pxPhysBP;
    Sniper2_ServerEntity_Container *pxToContainer;
    const Asura_Container_Blueprint *pxResistContainer;
    uResistance = 0u;
    pxPhysicalVictim = Sniper2_ServerEntity_PhysicalObject::FindEntity(uVictim);
    if (pxPhysicalVictim != NULL) {
        pxPhysBP = pxPhysicalVictim->GetBlueprint();
        if (pxPhysBP != NULL) {
            uResistance = pxPhysBP->GetParameterAsHash(0x81D8F709, 0u);
        }
    } else {
        pxToContainer = Sniper2_ServerEntity_Container::FindEntity(uVictim);
        if (pxToContainer != NULL) {
            pxResistContainer = pxToContainer->FindBlueprint(0x81D8F709, false);
            if (pxResistContainer != NULL) {
                uResistance = pxResistContainer->GetBlueprintHash();
            }
        }
    }
    return Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(uResistance, uDamageType);
}




// match: 0x01609EB0
// Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP
float Sniper2_EntityDamage_RequestVictim::GetDamageResistanceFromBP(unsigned int uResistance, unsigned int uDamageType)
{
    float fResist = 1.0f;
    const Asura_Blueprint *pxResistBP = Asura_Blueprint_System::GetBlueprintByHashID(0x81D8F709, uResistance);
    if (pxResistBP != NULL) {



        Asura_Value xValue;
        const Asura_Blueprint *pxDTBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, uDamageType);
        if (pxDTBP == NULL) {


            ASURA_ASSERTF(false, "unknown damage type 0x%08x - zeroing damage", uDamageType);
            fResist = 0.0f;
        }
        bool bFound = false;
        while (pxDTBP != NULL && !bFound) {

            if (pxResistBP->GetParameterValueByHashID(pxDTBP->GetHashID(), xValue)) {

                bFound = true;
            } else {


                pxDTBP = pxDTBP->GetParent();
            }
        }
        if (bFound) {

            fResist = xValue.GetFloatValue();
        }
    }

    return fResist;
}
// match: 0x0160A090
bool Sniper2_EntityDamage_RequestVictim::Apply() // Sniper2_EntityDamage_RequestVictim::Apply
{
    m_fInitialDamage = Sniper2_EntityDamage_RequestVictim::GetDamageResistanceForEntity(m_uEntityToDamage, m_uTypeHash) * m_fInitialDamage;
    if (Asura_Network::IsServer()) {
        Sniper2_ServerEntity_PhysicalObject *pxPhysicalVictim;
        pxPhysicalVictim = Sniper2_ServerEntity_PhysicalObject::FindEntity(m_uEntityToDamage);

        if (pxPhysicalVictim != NULL) {

            pxPhysicalVictim->TakeDamageExtended(*this, false, true);

            return true;

        } else {
            Sniper2_ServerEntity_Container *pxToContainer;


            pxToContainer = Sniper2_ServerEntity_Container::FindEntity(m_uEntityToDamage);
            if (pxToContainer != NULL) {

                pxToContainer->TakeDamageExtended(*this, false, true);
                return true;
            }



            return false;
        }
    }
    else {

        ASURA_ASSERT(false, "Cannot call damage application functions on client-machines.");
        return false;
    }
}
