#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_PhysicsCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_PhysicsCheck.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Axon_Brain.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Guid.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Rendering/Asura_Font_System.h"
#include "AI/Asura_AI_Navigation.h"
#include "Animation/Asura_Animation_BlendError_LogEntry.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
// data: 0x01A3B178
static float dbg_fMinPathfindPeriod = 1.0f;























// match: 0x0183CED0
// Axon_Behaviour_BTC_PhysicsCheck::Axon_Behaviour_BTC_PhysicsCheck
Axon_Behaviour_BTC_PhysicsCheck::Axon_Behaviour_BTC_PhysicsCheck(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_PHYSICS_CHECK, xBrain)
{
}
// match: 0x0183D010
bool Axon_Behaviour_BTC_PhysicsCheck::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_PHYSICS_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0183D090
void Axon_Behaviour_BTC_PhysicsCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_PhysicsCheck::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x0183D1D0
void Axon_Behaviour_BTC_PhysicsCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}


// match: 0x0183D240
void Axon_Behaviour_BTC_PhysicsCheck::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
// match: 0x0183D340
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTC_PhysicsCheck::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xBaseParams = GetParams();
    if (!xBaseParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_PHYSICS_CHECK)) { return false; }
    const Axon_BehaviourParams_BTC_PhysicsCheck &xParams = static_cast<const Axon_BehaviourParams_BTC_PhysicsCheck &>(xBaseParams);


    Asura_Any_Type xP1AnyType;
    Asura_Vector_3 xPositionFrom;
    if (!xParams.m_xPositionFrom.ResolveToValue(*this, xP1AnyType, Asura_Any_Type::s_xEmpty) || !xP1AnyType.CopyTo<Asura_Vector_3>(xPositionFrom)) {


        return false;
    }

    Asura_Any_Type xP2AnyType;
    Asura_Vector_3 xPositionTo;
    if (!xParams.m_xPositionTo.ResolveToValue(*this, xP2AnyType, Asura_Any_Type::s_xEmpty) || !xP2AnyType.CopyTo<Asura_Vector_3>(xPositionTo)) {


        return false;
    }

    Asura_AVector3 xAPositionFrom(xPositionFrom);
    Asura_AVector3 xAPositionTo(xPositionTo);
    Asura_OBB xOBB;
    Asura_Physics_MovementQuery::ASURA_PMQ_COLLISION_PROXY eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_OBB;
    int xHandleToIgnore = -1;

    switch (xParams.m_ePhysicsCheckType) {
    case AXON_PHYSCHECK_OWNER:
    {
        Asura_Bounding_Box xBB;

        if (!GetBrain().GetBoundingBox(xBB)) {


            return false;
        }
        xOBB = Asura_OBB(xBB);

        Axon_PhysicsObjectData xPhysObjData;
        GetBrain().GetPhysicsObjectData(xPhysObjData);
        switch (xPhysObjData.m_iCollisionProxyType) {
        case 1: {


            eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE;
            break;
        }
        case 2: {


            eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK;
            break;
        }
        default: {




            eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_OBB;
        }
        }


        xHandleToIgnore = xPhysObjData.m_xPhysicsObjectHandle;

        break;
    }

    case AXON_PHYSCHECK_OBB:
    {
        Asura_Any_Type xObjectAnyType;
        Asura_GuidAndUserData xGandT;
        if (!xParams.m_xObjectForOBB.ResolveToValue(*this, xObjectAnyType, Asura_Any_Type::s_xEmpty) || !xObjectAnyType.CopyTo<Asura_GuidAndUserData>(xGandT)) {


            return false;
        }

        Asura_ServerEntity_PhysicalObject *pxObject = Asura_ServerEntity_PhysicalObject::FindEntity(xGandT.m_uGuid);
        if (pxObject != NULL) {

            const Asura_Bounding_Box *pxBB = pxObject->GetBB();
            if (pxBB != NULL) {

                xOBB = Asura_OBB(*pxBB);
            }



            xHandleToIgnore = pxObject->GetPhysicsObjectHandle();
        }
        break;
    }

    case AXON_PHYSCHECK_SPHERE:
    {
        Asura_Any_Type xRadiusAnyType;
        float fRadius;
        if (!xParams.m_xSphereRadius.ResolveToValue(*this, xRadiusAnyType, Asura_Any_Type::s_xEmpty) || !xRadiusAnyType.CopyTo<float>(fRadius)) {


            return false;
        }

        xOBB = Asura_OBB(fRadius);
        eProxy = Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE;


        Axon_PhysicsObjectData xPhysObjData;
        GetBrain().GetPhysicsObjectData(xPhysObjData);
        xHandleToIgnore = xPhysObjData.m_xPhysicsObjectHandle;

        break;
    }

    default: {

        ASURA_ASSERTF(false, "Unknown physics check type %d\n", xParams.m_ePhysicsCheckType);
    }
    }













    Asura_Physics_MovementQuery xInput(xAPositionFrom, xAPositionTo - xAPositionFrom, xOBB, eProxy, 4, true, xParams.m_bCollideWithStaticObjects, xParams.m_bCollideWithExternalControlObjects, xParams.m_bCollideWithActorObjects, xParams.m_bCollideWithEnvironment, xParams.m_bCollideWithDynamicObjects, 0xFFFFFFFFu, 0xFFFFFFFFu);

    xInput.SetHandleToIgnore(xHandleToIgnore);


    Asura_Any_Type xSecondObjectAnyType;
    Asura_GuidAndUserData xSecondGnT;
    if (xParams.m_xSecondObjectToIgnore.ResolveToValue(*this, xSecondObjectAnyType, Asura_Any_Type::s_xEmpty) && xSecondObjectAnyType.CopyTo<Asura_GuidAndUserData>(xSecondGnT)) {

        const Asura_ServerEntity_PhysicalObject *pxObject = Asura_ServerEntity_PhysicalObject::FindEntity(xSecondGnT.m_uGuid);
        if (pxObject != NULL) {

            xInput.SetSecondHandleToIgnore(pxObject->GetPhysicsObjectHandle());
        }
    }

    Asura_Physics_MovementQuery_Results xResults(xInput);
    return xResults.GetEndPosition().ApproximatelyEquals(xAPositionTo, 0.000001f);
}
