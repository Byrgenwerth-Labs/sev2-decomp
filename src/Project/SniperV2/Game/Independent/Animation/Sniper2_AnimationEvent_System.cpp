#include "Animation/Sniper2_AnimationEvent_System.h"
#include "Animation/Asura_Animation.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_LOS.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Shakes/Asura_Shake_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Sniper2_CollisionFX_System.h"
#include "Rendering/Sniper2_Primitive_Render.h"
// data: 0x019D5E08
const float fSNIPER2_ANIMATION_IMPACT_LOS_TEST_NUDGE = 0.1f;

// data: 0x01A33880
unsigned int Sniper2_AnimationEvent_System::s_axEventTypeHashes[30] = {
    0x18E7614C, 0x3E3C42F5, 0x7FEFF434, 0x802A3883, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0xC4851A1C, 0xFE12F13F, 0, 0x9312B61F, 0, 0,
    0, 0, 0x85C70D45, 0x35FF7F17, 0, 0, 0xA3441B6F, 0, 0, 0,
};

// data: 0x01A338F8
unsigned int Sniper2_AnimationEvent_System::s_aaxFootEventTypeHashes[2][5] = {
    { 0xBEC2FEC1, 0x036DF3BD, 0x3FF8B48C, 0xBFFFB368, 0x1EA0801D },
    { 0xDB283DAA, 0x73B091F4, 0x61EB7483, 0x87499891, 0x8EE31E54 },
};

// data: 0x01E627F0
unsigned int Sniper2_AnimationEvent_System::s_uLastFlag = 0;
// data: 0x01E627F4
unsigned int Sniper2_AnimationEvent_System::s_uLastEventType = 0;
// data: 0x01A3387C
unsigned int Sniper2_AnimationEvent_System::s_uLastEntity = ASURA_GUID_UNREGISTERED;
// data: 0x01E627F8
unsigned int Sniper2_AnimationEvent_System::s_uLastEvent = 0;













































































// match: 0x014DF450
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_AnimationEvent_System::CreateAnimationEventForObject
void Sniper2_AnimationEvent_System::CreateAnimationEventForObject(const unsigned int uEventTypeHash, const Sniper2_ClientEntity_PhysicalObject *const pxObject)
{
    const Asura_Blueprint *const pxObjectBlueprint = pxObject->GetBlueprint();

    if (pxObjectBlueprint == NULL)
    {


        ASURA_ASSERTF(pxObjectBlueprint, "No blueprint for physical object with GUID %u", pxObject->GetGuid());
        return;
    }


    const unsigned int uEventHash = pxObjectBlueprint->GetParameterAsHash(uEventTypeHash, 0);


    SetLastEvent(uEventHash);


    if (uEventHash == 0)
    {


        return;
    }


    const Asura_Blueprint *const pxEventBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xAA13E996, uEventHash);
    Asura_Animation *const pxAnimation = pxObject->GetAnimation();

    if (pxEventBlueprint == NULL || pxAnimation == NULL)
    {
        ASURA_ASSERT(pxEventBlueprint, "Trying to trigger animation event with no blueprint");




        ASURA_ASSERTF(pxAnimation, "Actor GUID %d has no animation, and we are trying to trigger an animation event from it!", pxObject->GetGuid());
        return;
    }

    const unsigned int uMarkerPointHash = pxEventBlueprint->GetParameterAsHash(0xBF8C943A, 0);


    const unsigned int uPFXHash = pxEventBlueprint->GetParameterAsHash(Asura_ConcatenateHashID(0x1B142, ".01"), 0);


    const unsigned int uCFXHash = pxEventBlueprint->GetParameterAsHash(0xA3D05343, 0);

    const bool bOnlyOnGround = pxEventBlueprint->GetParameterAsBool(0xEF6D77D2, false);

    const unsigned int uShakeHash = pxEventBlueprint->GetParameterAsHash(0x06854F06, 0);

    if (bOnlyOnGround)
    {
        Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxObject->GetGuid());
        if (pxActor == NULL || pxActor->IsFalling())
        {
            return;
        }
    }

    Asura_Vector_3 xPosition(pxObject->GetCurrentPosition());
    Asura_Matrix_3x3 xOrientation(Asura_Maths::IdentityMatrix3x3);
    if (uMarkerPointHash != 0)
    {
        pxAnimation->GetMarkerLocationFromHash(uMarkerPointHash, &xPosition, &xOrientation, true, -1);
    }

    if (uPFXHash != 0)
    {
        Asura_PFX_Effect::Create(xPosition, xOrientation, uPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
    }


    if (uCFXHash != 0)
    {


        Asura_Vector_3 xTestDirection(0.0f, 1.0f, 0.0f);
        Asura_Vector_3 xForwardDirection = Asura_Vector_3(0.0f, 0.0f, 1.0f) * xOrientation;





        Asura_LOS_InputData xLOSInput(xPosition - xTestDirection * fSNIPER2_ANIMATION_IMPACT_LOS_TEST_NUDGE, xTestDirection, pxAnimation->GetParentEntityGUID(), 1.0f);

        const Asura_LOS_OutputData *const pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSInput);

        if (pxLOSOutput && pxLOSOutput->m_bHitEnvironment)
        {







            Sniper2_CollisionFX_System::RegisterAnimationEventCollision(xLOSInput.m_xOrigin + xLOSInput.m_xDirection * (pxLOSOutput->m_fDistanceToIntersection * 0.75f), xForwardDirection, pxLOSOutput->m_xNormal, uCFXHash, pxLOSOutput->m_uMaterialResponseHashID, pxObject->IsLocalPlayer(), pxObject->GetGuid());


        }
    }
    if (uShakeHash != 0)
    {
        Asura_Shake_System::StartShake(uShakeHash, xPosition);
    }
}

// match: 0x014DFB90
// Sniper2_AnimationEvent_System::TriggerEventFromFlag
void Sniper2_AnimationEvent_System::TriggerEventFromFlag(const Sniper2_ClientEntity_PhysicalObject *const pxObject, const unsigned int uAnimationFlag)

{

    s_uLastEntity = ASURA_GUID_UNREGISTERED;
    s_uLastEvent = 0;
    s_uLastEventType = 0;
    s_uLastFlag = 0;


    if (pxObject == NULL)
    {
        ASURA_ASSERT(pxObject, "Trying to trigger animation event with a NULL physical object pointer!");
        return;
    }

    s_uLastFlag = uAnimationFlag;
    s_uLastEntity = pxObject->GetGuid();


    const unsigned int uEventTypeHash = GetEventTypeFromFlag(pxObject, uAnimationFlag);
    if (uEventTypeHash == 0)
    {

        return;
    }

    CreateAnimationEventForObject(uEventTypeHash, pxObject);
}

// match: 0x014DFCD0
// Sniper2_AnimationEvent_System::GetEventTypeFromFlag
unsigned int Sniper2_AnimationEvent_System::GetEventTypeFromFlag(const Sniper2_ClientEntity_PhysicalObject *const pxObject, const unsigned int uAnimationFlag)

{
    unsigned int uEventTypeHash = 0;

    if (uAnimationFlag >= 2 && uAnimationFlag < 32)
    {
        uEventTypeHash = s_axEventTypeHashes[uAnimationFlag - 2];
    }
    if (uAnimationFlag < 2)
    {
        ACTORSTATE eState = GetActorState(pxObject);
        uEventTypeHash = s_aaxFootEventTypeHashes[uAnimationFlag][eState];
    }


    s_uLastEventType = uEventTypeHash;


    return uEventTypeHash;
}
// match: 0x014DFD80
// Sniper2_AnimationEvent_System::GetActorState
Sniper2_AnimationEvent_System::ACTORSTATE Sniper2_AnimationEvent_System::GetActorState(const Sniper2_ClientEntity_PhysicalObject *const pxObject) {
    const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxObject->GetGuid());
    if (pxActor)
    {
        if (pxActor->IsProned())
        {
            return ACTOR_PRONE;
        }

        if (pxActor->IsCrouching() || pxActor->IsInCover(false))
        {
            return ACTOR_CROUCH;
        }
        Sniper2_MovementSpeed eSpeed = pxActor->GetMovementSpeed();
        if (eSpeed == SNIPER2_MOVESPEED_FAST)
        {
            return ACTOR_SPRINT;
        }
        if (eSpeed == SNIPER2_MOVESPEED_MEDIUM)
        {
            return ACTOR_RUN;
        }
    }
    return ACTOR_WALK;
}



// match: 0x014DFEC0
// Sniper2_AnimationEvent_System::TriggerEventsFromFlags
void Sniper2_AnimationEvent_System::TriggerEventsFromFlags(const Sniper2_ClientEntity_PhysicalObject *const pxObject, const int iAnimationFlags)
{
    for (int iFlag = 0; iFlag < 32; ++iFlag)
    {
        if (iAnimationFlags & (1 << iFlag))

            TriggerEventFromFlag(pxObject, iFlag);
    }

}


// match: 0x014DFF50
// Sniper2_AnimationEvent_System::DebugRender
void Sniper2_AnimationEvent_System::DebugRender()
{


    Asura_Primitive_Render::SetRenderParams(0.0f, 0xAA13E996, false);

    Asura_Vector_2 xTextPosition(10.0f, 28.0f);




    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "The most recent animation event triggered was by entity %d", s_uLastEntity);
    xTextPosition.y += 14.0f;



    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "The animation flag hit was 0x%X", s_uLastFlag);
    xTextPosition.y += 14.0f;


    if (s_uLastEventType)
    {



        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "This flag is associated with event type 0x%X", s_uLastEventType);
    }
    else
    {



        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "This flag is does not have an event type hash - no event was played");
        return;
    }


    xTextPosition.y += 14.0f;


    const Sniper2_ClientEntity_PhysicalObject *const pxObject = Sniper2_ClientEntity_PhysicalObject::FindEntity(s_uLastEntity, true);
    if (pxObject == NULL)
    {




        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "GUID %u no longer exists", s_uLastEntity);

        return;
    }
    if (pxObject->GetBlueprint())
    {
        if (s_uLastEvent)
        {




            Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "The animation event hash 0x%X was found from the entity's blueprint", s_uLastEvent);
        }
        else
        {




            Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "The entity's blueprint doesn't have a parameter matching the animation event type - no event was played");
            return;
        }
    }
    else
    {



        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "The entity has no blueprint - no event was played");
        return;
    }

    xTextPosition.y += 14.0f;



    const Asura_Blueprint *const pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xAA13E996, s_uLastEvent);

    if (pxBlueprint)
    {




        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "The animation event blueprint %s was played", pxBlueprint->GetIdentifierString());
    }
    else
    {




        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "There is no animation event with hash 0x%X - no event was played", s_uLastEvent);
    }




}
