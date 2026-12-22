#include "Camera/Sniper2_BulletCam_Phase.h"
#include "Animation/Asura_Animation.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PC_VectorMaths.h"
#include "Core/Asura_PrimeSearch.h"
#include "Core/Asura_Timers.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Sniper2_Messages.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "Debugging/Asura_Assert.h"
#include "Core/Asura_Spline.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Camera/Sniper2_Bullet_Camera.h"
#include "Camera/Sniper2_Rotating_Camera_Analyser.h"
#include "Camera/Sniper2_Tracking_Camera_Path.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Network/Asura_Guid.h"
#include "Entity/Cutscene/Asura_ServerEntity_CutsceneController.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Network/Sniper2_Player.h"
// data: 0x01A3A260
static float dbg_fCameraRadius = 0.08f;
// data: 0x01A3A264
static float dbg_fDefaultXRayRadius = 0.2f;
// data: 0x01A3A268
static float dbg_fDefaultInnerXRayRadius = 0.15f;
// data: 0x01A3A26C
static float dbg_fDefaultInnerXRayExpandTimeProportion = 0.3f;
// data: 0x01A3A270
static float dbg_fChasePathMovementQueryProportionalStep = 0.05f;
const float fEPSILON = 1.0e-5f;
const float fDEFAULT_FOV_DEG = 46.7f;
// data: 0x01E682BC
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_StartPhase_ViewFirer> g_xAsura_AbstractClassFactory_Registration47;
// data: 0x01E682C0
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_TravelPhase_Chase> g_xAsura_AbstractClassFactory_Registration48;
// data: 0x01E682C4
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_TravelPhase_ViewBoth> g_xAsura_AbstractClassFactory_Registration49;
// data: 0x01E682C8
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_HitPhase_CircleImpact> g_xAsura_AbstractClassFactory_Registration50;
// data: 0x01E682CC
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_HitPhase_ExplosiveXRay> g_xAsura_AbstractClassFactory_Registration51;
// data: 0x01E682D0
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_HitPhase_MultipleKill> g_xAsura_AbstractClassFactory_Registration52;
// data: 0x01E682D4
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_HitPhase_Cutscene> g_xAsura_AbstractClassFactory_Registration53;
// match: 0x0177B950
Sniper2_BulletCam_Phase::Sniper2_BulletCam_Phase()
: m_xOwner(Sniper2_Game_Core::GetPlayer()->GetBulletCamera())
, m_fDuration(0.0f)
, m_fElapsedTime(0.0f)
, m_fGameTimeScale(0.0f)
, m_fBulletSpinRate(0.0f)
, m_fInitialFOV(0.0f)
, m_fFinalFOV(0.0f)
, m_fInitialCameraOffset(0.0f)
, m_fFinalCameraOffset(0.0f)
, m_fMinCameraMovementProportion(1.0f)
{
}
// match: 0x0177BE60
void Sniper2_BulletCam_Phase::BeginPhase()
{
    m_fElapsedTime = 0.0f;
}
// match: 0x0177BEB0
void Sniper2_BulletCam_Phase::EndPhase()
{
}
// match: 0x0177BEF0
bool Sniper2_BulletCam_Phase::Update(float &fRemainingTimeslice)
{
    m_fElapsedTime += fRemainingTimeslice;
    if (m_fElapsedTime >= m_fDuration)
    {
        fRemainingTimeslice = m_fElapsedTime - m_fDuration;
        m_fElapsedTime = m_fDuration;
        return false;
    }
    else
    {
        fRemainingTimeslice = 0.0f;
        return true;
    }
}



// match: 0x0177BFB0
bool Sniper2_BulletCam_Phase::Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync)
{


    return m_fDuration > fEPSILON;
}
// match: 0x0177C020
bool Sniper2_BulletCam_Phase::GetStartsRightOfLine() const
{

    return m_xOwner.GetImpactCamIsRightOfLine();
}
// match: 0x0177C0C0
bool Sniper2_BulletCam_Phase::GetEndsRightOfLine() const
{

    return m_xOwner.GetImpactCamIsRightOfLine();
}
// match: 0x0177C120
void Sniper2_BulletCam_Phase::GetXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const
{
    xPos = m_xOwner.GetBulletPos();
    xOri = m_xOwner.GetBulletOriMatrix();
    fRadius = dbg_fDefaultXRayRadius;
}
// match: 0x0177C1F0
void Sniper2_BulletCam_Phase::GetInnerXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const
{

    xPos = m_xOwner.GetBulletPos();
    xOri = m_xOwner.GetBulletOriMatrix();
    fRadius = 0.0f;
}
// match: 0x0177C280
float Sniper2_BulletCam_Phase::GetFieldOfView() const
{
    if (m_fDuration > fEPSILON)
    {
        return m_fInitialFOV + (m_fFinalFOV - m_fInitialFOV) * (m_fElapsedTime / m_fDuration);
    }
    else
    {
        return m_fInitialFOV;
    }
}

// match: 0x0177C300
bool Sniper2_BulletCam_Phase::CreatePhaseFromBlueprint(const Asura_Blueprint *pxBlueprint, Sniper2_BulletCam_Phase *&pxNewPhase)
{
    if (!pxBlueprint) { return false; }


    unsigned int uPhaseHash = pxBlueprint->GetParameterAsHash(0x00368F3A, 0u);
    if (uPhaseHash == 0u) { return false; }

    return GetClassFactory().Create(uPhaseHash, pxNewPhase);
}
// match: 0x0177C390
void Sniper2_BulletCam_Phase::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    ASURA_ASSERT(pxMainBlueprint, "Shouldn't need to create a phase of a type whose main blueprint doesn't exist.");
    if (pxMainBlueprint)
    {

        m_fDuration = pxMainBlueprint->GetParameterAsFloat(0x89444D94, 0.0f);

        m_fGameTimeScale = pxMainBlueprint->GetParameterAsFloat(0x03416E9D, 0.0f);

        m_fBulletSpinRate = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0x1AB3638E, 0.0f));

        m_fInitialFOV = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0x5495D783, fDEFAULT_FOV_DEG));

        m_fFinalFOV = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0xC1944575, fDEFAULT_FOV_DEG));

        m_fInitialCameraOffset = pxMainBlueprint->GetParameterAsFloat(0xE5608ED2, 0.0f);

        m_fFinalCameraOffset = pxMainBlueprint->GetParameterAsFloat(0xB0F28484, 0.0f);

        m_fMinCameraMovementProportion = pxMainBlueprint->GetParameterAsFloat(0x05E5DE52, 1.0f);

        m_fMinCameraMovementProportion = Asura_Maths::ClampToRange<float>(m_fMinCameraMovementProportion, fEPSILON, 1.0f);
    }
}






// match: 0x0177C6D0
bool Sniper2_BulletCam_Phase::ValidateCameraPath(const Asura_Vector_3 &xInitialCamPos, const Asura_Vector_3 &xFinalCamPos, const Asura_Vector_3 &xLookAtTarget, const Sniper2_ClientEntity_PhysicalObject &xIgnoreEntity, Asura_Vector_3 &xAdjustedInitialPos, Asura_Vector_3 &xAdjustedFinalPos) const
{
    xAdjustedInitialPos = xInitialCamPos;
    xAdjustedFinalPos = xFinalCamPos;
    if (!xInitialCamPos.ApproximatelyEquals(xFinalCamPos))
    {
        Asura_AVector3 xAInitial(xInitialCamPos);
        Asura_AVector3 xAFinal(xFinalCamPos);
        Asura_Vector_3 xDir = xFinalCamPos - xInitialCamPos;
        Asura_AVector3 xDisplacement(xDir);
        float fDistance = xDir.Normalise();
        Asura_Bounding_Box xBB;
        xBB.SetToPoint(Asura_Maths::ZeroVector3);
        xBB.Grow(dbg_fCameraRadius);
        Asura_Collision_Box xCollBox(xBB);
        Asura_OBB xOBB(dbg_fCameraRadius);
        int iHandleToIgnore = xIgnoreEntity.GetPhysicsObjectHandle();
        if (iHandleToIgnore == -1)
        {
            if (Sniper2_Settings::GetIsServer())
            {
                const Sniper2_ServerEntity_PhysicalObject *pxServer = Sniper2_ServerEntity_PhysicalObject::FindEntity(xIgnoreEntity.GetGuid());
                if (pxServer)
                {
                    iHandleToIgnore = pxServer->GetPhysicsObjectHandle();
                }
            }
        }
        unsigned short usFlagsToIgnore = 2;
        float fFromInitialProportion = 0.0f;
        float fFromFinalProportion = 0.0f;
        if (Asura_Physics_System::CanPlaceObjectAt(xInitialCamPos, xCollBox, usFlagsToIgnore, iHandleToIgnore, 65535, true, true))
        {
            Asura_Physics_MovementQuery xMoveQuery(xAInitial, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, usFlagsToIgnore, true, true, true, true, true, true, 0xFFFFFFFF, 0xFFFFFFFF);
            xMoveQuery.SetAllowCollisionsWithRenderMesh(true);
            xMoveQuery.SetHandleToIgnore(iHandleToIgnore);
            Asura_Physics_MovementQuery_Results xResults(xMoveQuery);
            Asura_AVector3 xAllowedDisplacement = xResults.GetAllowedDisplacement();
            fFromInitialProportion = xAllowedDisplacement.Magnitude() / fDistance;
            if (Asura_Maths::ApproximatelyEquals(fFromInitialProportion, 1.0f, fEPSILON))
            {
                fFromInitialProportion = 1.0f;
            }
        }
        if (Asura_Physics_System::CanPlaceObjectAt(xFinalCamPos, xCollBox, usFlagsToIgnore, iHandleToIgnore, 65535, true, true))
        {
            Asura_Physics_MovementQuery xMoveQuery(xAFinal, -xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, usFlagsToIgnore, true, true, true, true, true, true, 0xFFFFFFFF, 0xFFFFFFFF);
            xMoveQuery.SetAllowCollisionsWithRenderMesh(true);
            xMoveQuery.SetHandleToIgnore(iHandleToIgnore);
            Asura_Physics_MovementQuery_Results xResults(xMoveQuery);
            Asura_AVector3 xAllowedDisplacement = xResults.GetAllowedDisplacement();
            fFromFinalProportion = xAllowedDisplacement.Magnitude() / fDistance;
            if (Asura_Maths::ApproximatelyEquals(fFromFinalProportion, 1.0f, fEPSILON))
            {
                fFromFinalProportion = 1.0f;
            }
        }
        bool bLOSClear = false;
        while (!bLOSClear && ((fFromInitialProportion >= m_fMinCameraMovementProportion) || (fFromFinalProportion >= m_fMinCameraMovementProportion)))
        {
            Asura_Vector_3 xTestPos1;
            Asura_Vector_3 xTestPos2;
            if (fFromFinalProportion > fFromInitialProportion)
            {
                xTestPos1 = xFinalCamPos;
                xTestPos2 = xFinalCamPos - xDir * fFromFinalProportion * fDistance;
            }
            else
            {
                xTestPos1 = xInitialCamPos;
                xTestPos2 = xInitialCamPos + xDir * fFromInitialProportion * fDistance;
            }
            Asura_Vector_3 xTestDir = xLookAtTarget - xTestPos1;
            float fTestDistance = xTestDir.Normalise();
            Asura_LOS_InputData xInput(xTestPos1, xTestDir, xIgnoreEntity.GetGuid(), fTestDistance, false);
            const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
            bLOSClear = !pxOutput->m_bHitEnvironment && (pxOutput->m_uHitEntity == 0u);
            xInput.m_xOrigin = xLookAtTarget;
            xInput.m_xDirection = -xTestDir;
            pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
            bLOSClear &= !pxOutput->m_bHitEnvironment && (pxOutput->m_uHitEntity == 0u);
            if (bLOSClear)
            {
                xTestDir = xLookAtTarget - xTestPos2;
                fTestDistance = xTestDir.Normalise();
                xInput.m_xOrigin = xTestPos2;
                xInput.m_xDirection = xTestDir;
                xInput.m_fInitialMaximumRange = fTestDistance;
                pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
                bLOSClear = !pxOutput->m_bHitEnvironment && (pxOutput->m_uHitEntity == 0u);
                xInput.m_xOrigin = xLookAtTarget;
                xInput.m_xDirection = -xTestDir;
                pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
                bLOSClear &= !pxOutput->m_bHitEnvironment && (pxOutput->m_uHitEntity == 0u);
            }
            if (!bLOSClear)
            {
                if (fFromFinalProportion > fFromInitialProportion)
                {
                    fFromFinalProportion = 0.0f;
                }
                else
                {
                    fFromInitialProportion = 0.0f;
                }
            }
        }
        if ((fFromInitialProportion < m_fMinCameraMovementProportion) && (fFromFinalProportion < m_fMinCameraMovementProportion))
        {
            return false;
        }
        if (Asura_Maths::Max<float>(fFromInitialProportion, fFromFinalProportion) < 1.0f)
        {
            if (fFromFinalProportion > fFromInitialProportion)
            {
                xAdjustedFinalPos = xFinalCamPos;
                xAdjustedInitialPos = xFinalCamPos - xDir * fDistance * fFromFinalProportion;
            }
            else
            {
                xAdjustedInitialPos = xInitialCamPos;
                xAdjustedFinalPos = xInitialCamPos + xDir * fDistance * fFromInitialProportion;
            }
        }
    }
    else
    {
        Asura_Vector_3 xTestDir = xLookAtTarget - xInitialCamPos;
        float fTestDistance = xTestDir.Normalise();
        Asura_LOS_InputData xInput(xInitialCamPos, xTestDir, xIgnoreEntity.GetGuid(), fTestDistance, false);
        const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
        if (pxOutput->m_bHitEnvironment || (pxOutput->m_uHitEntity != 0u))
        {
            return false;
        }
        xInput.m_xOrigin = xLookAtTarget;
        xInput.m_xDirection = -xTestDir;
        pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
        if (pxOutput->m_bHitEnvironment || (pxOutput->m_uHitEntity != 0u))
        {
            return false;
        }
    }
    return true;
}








































// match: 0x0177DA00
Sniper2_BulletCam_StartPhase::Sniper2_BulletCam_StartPhase()
: m_fFirerAnimTimeScale(0.0f)
, m_fBulletInitialShotOffset(0.0f)
, m_fBulletFinalShotOffset(0.0f)
{
}

// match: 0x0177DC50
void Sniper2_BulletCam_StartPhase::InitialiseFromSequence(const Sniper2_BulletCam_Phase *pxPredecessor, const Sniper2_BulletCam_Phase *pxSuccessor)
{
    PARENT::InitialiseFromSequence(pxPredecessor, pxSuccessor);


    if (pxSuccessor && (pxSuccessor->GetStartsRightOfLine() != GetEndsRightOfLine()))
    {
        ApplyMirroring();
    }
}
// match: 0x0177DD20
void Sniper2_BulletCam_StartPhase::EndPhase()
{
    PARENT::EndPhase();



    Sniper2_ClientEntity_Actor *pxFirer = m_xOwner.GetFirer();
    if (pxFirer)
    {
        pxFirer->ActivateBulletCamAnimUpdates();
    }
}
// match: 0x0177DDA0
bool Sniper2_BulletCam_StartPhase::Update(float &fRemainingTimeslice)
{
    float fAnimUpdateTime = fRemainingTimeslice;

    bool bUpdating = PARENT::Update(fRemainingTimeslice);



    fAnimUpdateTime -= fRemainingTimeslice;
    Sniper2_ClientEntity_Actor *pxFirer = m_xOwner.GetFirer();
    if (pxFirer && pxFirer->GetAnimation())
    {
        pxFirer->GetAnimation()->Update(m_fFirerAnimTimeScale * fAnimUpdateTime, true);
    }

    return bUpdating;
}
// match: 0x0177DEE0
void Sniper2_BulletCam_StartPhase::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    if (pxMainBlueprint)
    {

        m_fFirerAnimTimeScale = pxMainBlueprint->GetParameterAsFloat(0xDBC8123A, 0.0f);

        m_fBulletInitialShotOffset = pxMainBlueprint->GetParameterAsFloat(0x301611F9, 0.0f);

        m_fBulletFinalShotOffset = pxMainBlueprint->GetParameterAsFloat(0x41ACA56B, 0.0f);
    }

    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);
}

// match: 0x0177DFA0
Sniper2_BulletCam_TravelPhase::Sniper2_BulletCam_TravelPhase()
: m_fImpactTime(0.0f)
, m_fPostHitGameTimeScale(0.0f)
, m_fBulletFirstSplineInitialOffset(0.0f)
, m_fBulletImpactFinalOffset(0.0f)
, m_uInFlightSoundEventHash(0)
, m_fInFlightSoundDelay(0.0f)
, m_bHandledImpact(false)
, m_bHandlingInitialShot(false)
, m_bHandlingFinalImpact(false)
{
}


// match: 0x0177E260
void Sniper2_BulletCam_TravelPhase::InitialiseFromBlueprints(const Asura_Blueprint *pxStartBlueprint, const Asura_Blueprint *pxTravelBlueprint, const Asura_Blueprint *pxHitBlueprint)
{
    InitialiseFromMainBlueprint(pxTravelBlueprint);


    if (pxTravelBlueprint)
    {

        unsigned int uParamHash = pxHitBlueprint ? 0x40A9DCD9 : 0xCFF266BE;
        m_uInFlightSoundEventHash = pxTravelBlueprint->GetParameterAsHash(uParamHash, 0);

        uParamHash = pxHitBlueprint ? 0x6738CB5A : 0x10BDFAFF;
        m_fInFlightSoundDelay = pxTravelBlueprint->GetParameterAsFloat(uParamHash, 0.0f);
    }
}

// match: 0x0177E340
void Sniper2_BulletCam_TravelPhase::InitialiseFromSequence(const Sniper2_BulletCam_Phase *pxPredecessor, const Sniper2_BulletCam_Phase *pxSuccessor)
{


    if (pxPredecessor)
    {

        m_fBulletFirstSplineInitialOffset = Asura_Maths::Max<float>(pxPredecessor->GetFinalBulletOffset(), m_fBulletFirstSplineInitialOffset);
    }

    m_bHandlingInitialShot = (pxPredecessor == NULL);

    if (pxSuccessor)
    {

        m_fBulletImpactFinalOffset = Asura_Maths::Min<float>(pxSuccessor->GetInitialBulletOffset(), m_fBulletImpactFinalOffset);
    }

    m_bHandlingFinalImpact = (pxSuccessor == NULL) && (m_fBulletImpactFinalOffset >= 0.0f);


    if (m_fBulletImpactFinalOffset < 0.0f)
    {
        m_fDuration = m_fImpactTime;
    }
}
// match: 0x0177E4A0
void Sniper2_BulletCam_TravelPhase::BeginPhase()
{
    PARENT::BeginPhase();


    m_bHandledImpact = false;



    if (m_bHandlingInitialShot)
    {
        Sniper2_ClientEntity_Actor *pxFirer = m_xOwner.GetFirer();

        if (pxFirer)
        {
            pxFirer->ActivateBulletCamAnimUpdates();
        }
    }
}
// match: 0x0177E530
bool Sniper2_BulletCam_TravelPhase::Update(float &fRemainingTimeslice)
{
    float fOldElapsed = m_fElapsedTime;

    bool bUpdating = PARENT::Update(fRemainingTimeslice);


    if (!m_bHandledImpact)
    {
        if (((m_fElapsedTime >= m_fImpactTime) || !bUpdating) && (m_fBulletImpactFinalOffset >= 0.0f))
        {
            m_xOwner.TriggerCurrentVictimHit();
            m_xOwner.TriggerCurrentVictimExit();
            m_xOwner.ActivateCurrentVictimAnimation();
            m_xOwner.RequestNextSpline();
            m_bHandledImpact = true;
        }
    }


    if ((fOldElapsed < m_fInFlightSoundDelay) && (m_fElapsedTime >= m_fInFlightSoundDelay))
    {
        m_xOwner.PlayBulletTravelEvent(m_uInFlightSoundEventHash);
    }

    return bUpdating;
}
// match: 0x0177E780
void Sniper2_BulletCam_TravelPhase::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    if (pxMainBlueprint)
    {

        m_fImpactTime = pxMainBlueprint->GetParameterAsFloat(0xE750C9AD, 0.0f);

        m_fPostHitGameTimeScale = pxMainBlueprint->GetParameterAsFloat(0x1B1048A2, 0.0f);

        m_fBulletFirstSplineInitialOffset = pxMainBlueprint->GetParameterAsFloat(0xD90817D5, 0.0f);

        m_fBulletImpactFinalOffset = pxMainBlueprint->GetParameterAsFloat(0xD00FA441, 0.0f);
    }

    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);


    if (GetEndsRightOfLine() != m_xOwner.GetImpactCamIsRightOfLine())
    {
        ApplyMirroring();
    }
}

// match: 0x0177E8B0
Sniper2_BulletCam_HitPhase::Sniper2_BulletCam_HitPhase()
: m_fImpactTime(0.0f)
, m_fExitTime(0.0f)
, m_fPostHitGameTimeScale(0.0f)
, m_fBulletInitialImpactOffset(0.0f)
, m_fBulletFinalImpactOffset(0.0f)
, m_fHitEffectImpactOffset(0.0f)
, m_bUseXRay(false)
, m_uCrescendoSoundEventHash(0)
, m_xDamagePathStart(Asura_Maths::ZeroVector3)
, m_xDamagePathEnd(Asura_Maths::ZeroVector3)
, m_uLastDamagedBodyPart(0)
, m_uLastExternalDamage(0)
, m_uVictimPathIndex(0)
, m_bHandledImpact(false)
, m_bHandlingFinalImpact(false)
{
    for (unsigned int u = 0; u < uSNIPER2_MAX_DAMAGED_BODY_PARTS; u++)
    {
        m_afBodyPartDamageTimes[u] = 0.0f;
    }
    for (unsigned int u = 0; u < 8; u++)
    {
        m_afExternalDamageTimes[u] = 0.0f;
    }
}

// match: 0x0177ED10
void Sniper2_BulletCam_HitPhase::InitialiseFromSequence(const Sniper2_BulletCam_Phase *pxPredecessor, const Sniper2_BulletCam_Phase *pxSuccessor)
{


    m_bHandlingFinalImpact = (pxSuccessor == NULL);
}
// match: 0x0177ED60
void Sniper2_BulletCam_HitPhase::BeginPhase()
{
    PARENT::BeginPhase();
    m_bHandledImpact = false;
    m_uLastDamagedBodyPart = 0;
    m_uLastExternalDamage = 0;
    if (m_bUseXRay)
    {
        m_xOwner.InitialiseXRay(m_xOwner.GetCurrentVictimGuid());
    }
    m_uVictimPathIndex = m_xOwner.GetCurrentVictimPathIndex();
    Asura_Vector_3 xExitPos;
    if (!m_xOwner.GetVictimExitWoundPosition(m_uVictimPathIndex, xExitPos))
    {
        m_fExitPositionImpactOffset = 0.0f;
        m_fExitTime = m_fImpactTime;
    }
    else
    {
        m_fExitPositionImpactOffset = (xExitPos - m_xOwner.GetCurrentSplineEndPos()).Magnitude();
    }
    m_xOwner.PlayCrescendoEvent(m_uCrescendoSoundEventHash);
}








// match: 0x0177EF80
void Sniper2_BulletCam_HitPhase::EndPhase()
{
    PARENT::EndPhase();

    if (m_bUseXRay)
    {
        m_xOwner.ShutdownXRay();
    }
}
// match: 0x0177EFF0
bool Sniper2_BulletCam_HitPhase::Update(float &fRemainingTimeslice)
{
    float fPreviousTime = m_fElapsedTime;
    bool bUpdating = PARENT::Update(fRemainingTimeslice);
    if (!m_bHandledImpact)
    {
        if ((m_fElapsedTime >= m_fImpactTime) || !bUpdating)
        {
            m_xOwner.TriggerVictimHit(m_uVictimPathIndex);
            m_xOwner.RequestNextSpline();
            m_bHandledImpact = true;
        }
    }
    if ((m_fElapsedTime >= m_fExitTime) && (fPreviousTime < m_fExitTime))
    {
        m_xOwner.TriggerVictimExit(m_uVictimPathIndex);
        m_xOwner.ActivateVictimAnimation(m_uVictimPathIndex);
    }
    while ((m_uLastDamagedBodyPart < m_xOwner.GetNumDamagedBodyParts()) && (m_fElapsedTime >= m_afBodyPartDamageTimes[m_uLastDamagedBodyPart]))
    {
        m_xOwner.TriggerInternalDamageEffect(m_uLastDamagedBodyPart++);
    }
    while ((m_uLastExternalDamage < m_xOwner.GetNumCurrentVictimEffects()) && (m_fElapsedTime >= m_afExternalDamageTimes[m_uLastExternalDamage]))
    {
        m_xOwner.TriggerExternalDamageEffects(m_uLastExternalDamage++);
    }
    return bUpdating;
}










// match: 0x0177F270
void Sniper2_BulletCam_HitPhase::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    if (pxMainBlueprint)
    {

        m_fImpactTime = pxMainBlueprint->GetParameterAsFloat(0xE750C9AD, 0.0f);

        m_fExitTime = pxMainBlueprint->GetParameterAsFloat(0x1A8BF805, 0.0f);

        m_fPostHitGameTimeScale = pxMainBlueprint->GetParameterAsFloat(0x1B1048A2, 0.0f);

        m_fBulletInitialImpactOffset = pxMainBlueprint->GetParameterAsFloat(0x431CA205, 0.0f);

        m_fBulletFinalImpactOffset = pxMainBlueprint->GetParameterAsFloat(0x18EFC877, 0.0f);

        m_fHitEffectImpactOffset = pxMainBlueprint->GetParameterAsFloat(0xAD947AD9, 0.0f);

        m_bUseXRay = pxMainBlueprint->GetParameterAsBool(0x92BD37C1, false);

        m_uCrescendoSoundEventHash = pxMainBlueprint->GetParameterAsHash(0xECEC987B, 0);
    }

    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);

    ASURA_ASSERT(m_fImpactTime <= m_fExitTime, "Exit time must be no earlier than impact time, setting to the same.");
    m_fExitTime = Asura_Maths::Max<float>(m_fImpactTime, m_fExitTime);
}

// match: 0x0177F450
void Sniper2_BulletCam_HitPhase::GenerateBulletPathThroughDamage() {
    const Asura_Vector_3 &xImpactPos = m_xOwner.GetCurrentSplineEndPos();
    Asura_Vector_3 xExitPos;
    bool bHasExit = m_xOwner.GetVictimExitWoundPosition(m_xOwner.GetCurrentVictimPathIndex(), xExitPos);
    Asura_Vector_3 xDir;
    if (bHasExit)
    {
        xDir = xExitPos - xImpactPos;
        m_fExitPositionImpactOffset = xDir.Normalise();
    }
    else
    {
        const Asura_Vector_3 &xBulletPos = m_xOwner.GetBulletPos();
        xDir = xImpactPos - xBulletPos;
        xDir.Normalise();
    }
    m_xDamagePathStart = xImpactPos + xDir * m_fBulletInitialImpactOffset;
    m_xDamagePathEnd = xImpactPos + xDir * m_fBulletFinalImpactOffset;
    float fInternalDuration = m_fExitTime - m_fImpactTime;
    unsigned int uNumDamagedBodyParts = m_xOwner.GetNumDamagedBodyParts();
    if (m_bUseXRay && (uNumDamagedBodyParts > 0))
    {




        ASURA_ASSERT(bHasExit, "Should always have an exit position if damaging internal parts.");
        if (bHasExit && (m_fExitPositionImpactOffset > fEPSILON))
        {
            Asura_Vector_3 xTotalOffset = Asura_Maths::ZeroVector3;
            for (unsigned int u = 0; u < uNumDamagedBodyParts; u++)
            {
                Asura_Vector_3 xOffset;
                Asura_Maths::GetLeastOffsetBetweenLineSegmentAndRay(m_xDamagePathStart, xDir, m_xOwner.GetDamagedBodyPartCentre(u), Asura_Maths::ZeroVector3, xOffset, NULL, NULL);
                xTotalOffset += xOffset;
            }
            Asura_Vector_3 xShiftAmount = xTotalOffset / static_cast<float>(uNumDamagedBodyParts);
            m_xDamagePathStart += xShiftAmount;
            m_xDamagePathEnd += xShiftAmount;
            for (unsigned int u = 0; u < uNumDamagedBodyParts; u++)
            {
                float fOffsetFromImpact = (m_xOwner.GetDamagedBodyPartCentre(u) - xImpactPos) * xDir;
                float fProportion = (fOffsetFromImpact + m_fHitEffectImpactOffset) / m_fExitPositionImpactOffset;
                m_afBodyPartDamageTimes[u] = m_fImpactTime + fInternalDuration * fProportion;
            }
        }
    }
    unsigned int uNumVictimEffects = m_xOwner.GetNumCurrentVictimEffects();
    m_afExternalDamageTimes[0] = m_fImpactTime;
    for (unsigned int u = 1; u < uNumVictimEffects; u++)
    {
        float fOffsetFromImpact = (m_xOwner.GetVictimEffectPosition(u) - xImpactPos) * xDir;
        float fProportion = (fOffsetFromImpact + m_fHitEffectImpactOffset) / m_fExitPositionImpactOffset;
        m_afExternalDamageTimes[u] = m_fImpactTime + fInternalDuration * fProportion;
    }
}







// match: 0x0177FA40
Sniper2_BulletCam_StartPhase_ViewFirer::Sniper2_BulletCam_StartPhase_ViewFirer()
: m_uCameraTargetMarker(0)
, m_uCameraPositionMarker(0)
, m_fCameraAngleFromFirer(0.0f)
, m_bUsePositionMarkerOrientation(false)
{
    m_xTarget.Zero();
    m_xBasePosition.Zero();
    m_xBaseDirection.Zero();
}
// match: 0x0177FC80
void Sniper2_BulletCam_StartPhase_ViewFirer::BeginPhase()
{
    const Sniper2_ClientEntity_Actor *pxFirer = m_xOwner.GetFirer();
    if (!pxFirer)
    {

        ASURA_ASSERT(false, "No firer for bullet cam to look at.");
        m_xTarget = m_xOwner.GetCurrentSplineStartPos();
        m_xBasePosition = m_xOwner.GetCurrentSplineStartPos();

        return;
    }
    if (!pxFirer->GetMarkerLocationFromHash(m_uCameraTargetMarker, &m_xTarget, NULL, true, -1, NULL))
    {
        m_xTarget = m_xOwner.GetCurrentSplineStartPos();
    }
    if (!pxFirer->GetMarkerLocationFromHash(m_uCameraPositionMarker, &m_xBasePosition, NULL, true, -1, NULL))
    {
        m_xBasePosition = m_xOwner.GetCurrentSplineStartPos();
    }

}


// match: 0x0177FE80
void Sniper2_BulletCam_StartPhase_ViewFirer::UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri)
{
    if (m_fDuration > fEPSILON)
    {
        float fDist = m_fBulletInitialShotOffset;
        fDist += (m_fBulletFinalShotOffset - m_fBulletInitialShotOffset) * (m_fElapsedTime / m_fDuration);
        xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fDist);
    }
    else
    {
        xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, m_fBulletFinalShotOffset);
    }
    Asura_Matrix_3x3 xOffsetOri;
    Asura_Maths::OrientationFromDirection(xOffsetOri, m_xBaseDirection);
    float fDist;
    if (m_fDuration > fEPSILON)
    {
        fDist = m_fInitialCameraOffset + (m_fFinalCameraOffset - m_fInitialCameraOffset) * (m_fElapsedTime / m_fDuration);
    }
    else
    {
        fDist = m_fFinalCameraOffset;
    }
    Asura_Quat xOffsetQuat(xOffsetOri);
    Asura_Vector_3 xOffset(0.0f, 0.0f, -fDist);
    xOffset = xOffsetQuat.RotateVector(xOffset);
    xCameraPos = m_xBasePosition + xOffset;
    Asura_Vector_3 xTargetOffset = m_xTarget - xCameraPos;
    Asura_Maths::OrientationFromDirection(xCameraOri, xTargetOffset);
}












// match: 0x01780160
bool Sniper2_BulletCam_StartPhase_ViewFirer::Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync)
{
    if (!PARENT::Validate(pxNodes, uFirstRelevantNode, uLastRelevantNode, bMPSync))
    {
        return false;
    }
    const Sniper2_ClientEntity_Actor *pxFirer = m_xOwner.GetFirer();
    if (!pxFirer)
    {
        return false;
    }
    if (pxFirer->IsProned())
    {
        return false;
    }
    Asura_Vector_3 xTarget;
    if (!pxFirer->GetMarkerLocationFromHash(m_uCameraTargetMarker, &xTarget, NULL, true, -1, NULL))
    {
        return false;
    }
    Asura_Vector_3 xBasePosition;
    Asura_Matrix_3x3 xBaseOrientation;
    if (!pxFirer->GetMarkerLocationFromHash(m_uCameraPositionMarker, &xBasePosition, &xBaseOrientation, true, -1, NULL))
    {
        return false;
    }
    if (!m_bUsePositionMarkerOrientation)
    {
        Asura_AVector3 xADir;
        pxFirer->GetAimDirection(xADir);
        Asura_Vector_3 xDir(xADir);
        xDir.y = 0.0f;
        xDir.Normalise();
        Asura_Maths::OrientationFromDirection(xBaseOrientation, xDir);
    }
    float fSin;
    float fCos;
    Asura_Maths::SinCos(m_fCameraAngleFromFirer, fSin, fCos);
    Asura_Vector_3 xBaseDir(fSin, 0.0f, fCos);
    xBaseDir = -xBaseDir * xBaseOrientation;
    Asura_Vector_3 xInitialCamPos = xBasePosition + xBaseDir * m_fInitialCameraOffset;
    Asura_Vector_3 xFinalCamPos = xBasePosition + xBaseDir * m_fFinalCameraOffset;
    Asura_Vector_3 xAdjustedInitialPos;
    Asura_Vector_3 xAdjustedFinalPos;
    if (!ValidateCameraPath(xInitialCamPos, xFinalCamPos, xTarget, *pxFirer, xAdjustedInitialPos, xAdjustedFinalPos))
    {
        return false;
    }
    Asura_Matrix_3x3 xBaseOri;
    Asura_Maths::OrientationFromDirection(xBaseOri, xBaseDir);
    if (!xInitialCamPos.ApproximatelyEquals(xAdjustedInitialPos))
    {
        xAdjustedInitialPos = xBaseOri.ApplyTranspose(xAdjustedInitialPos - xBasePosition);
        m_fInitialCameraOffset = xAdjustedInitialPos.z;
    }
    if (!xFinalCamPos.ApproximatelyEquals(xAdjustedFinalPos))
    {
        xAdjustedFinalPos = xBaseOri.ApplyTranspose(xAdjustedFinalPos - xBasePosition);
        m_fFinalCameraOffset = xAdjustedFinalPos.z;
    }
    m_xBaseDirection = xBaseDir;
    return true;
}












// match: 0x01780820
void Sniper2_BulletCam_StartPhase_ViewFirer::ApplyMirroring()
{
    PARENT::ApplyMirroring();

    m_fCameraAngleFromFirer = -m_fCameraAngleFromFirer;
}
// match: 0x01780890
bool Sniper2_BulletCam_StartPhase_ViewFirer::GetStartsRightOfLine() const
{
    float fZeroCentredAngle = Asura_Maths::RadiansToZeroCentredRange(m_fCameraAngleFromFirer);
    return fZeroCentredAngle <= 0.0f;
}
// match: 0x01780A60
bool Sniper2_BulletCam_StartPhase_ViewFirer::GetEndsRightOfLine() const
{
    float fZeroCentredAngle = Asura_Maths::RadiansToZeroCentredRange(m_fCameraAngleFromFirer);
    return fZeroCentredAngle <= 0.0f;
}
// match: 0x01780B00
void Sniper2_BulletCam_StartPhase_ViewFirer::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    if (pxMainBlueprint)
    {

        m_uCameraTargetMarker = pxMainBlueprint->GetParameterAsHash(0x9CFD707A, 0);

        m_uCameraPositionMarker = pxMainBlueprint->GetParameterAsHash(0xFB68191D, 0);

        m_fCameraAngleFromFirer = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0xAC5BBE08, 0.0f));

        m_bUsePositionMarkerOrientation = pxMainBlueprint->GetParameterAsBool(0x142EA5D8, false);
    }

    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);
}

// match: 0x01780BE0
Sniper2_BulletCam_TravelPhase_Chase::Sniper2_BulletCam_TravelPhase_Chase()
: m_fCameraInitialAngleFromBullet(0.0f)
, m_fCameraFinalAngleFromBullet(0.0f)
, m_fCameraSwitchAngleFromBulletMagnitude(0.0f)
, m_iNumSideSwitches(0)
, m_fMinChasingProportion(1.0f)
, m_uWhooshSoundEvent(0)
, m_fWhooshRange(1.0f)
, m_fMinBulletSpeed(0.1f)
, m_fMaxBulletSpeed(LargeFloat)
, m_bFollowBulletAfterImpact(true)
, m_bIgnoreCameraCollisions(false)
, m_fStartDistance(0.0f)
, m_fStopDistance(0.0f)
, m_xStoppedCameraPos(Asura_Maths::ZeroVector3)
, m_xImpactPos(Asura_Maths::ZeroVector3)
, m_xLastCamPos(Asura_Maths::ZeroVector3)
, m_iFirstHandleToIgnore(-1)
, m_iSecondHandleToIgnore(-1)
, m_bObjectInWhooshRange(false)
{
    for (int i = 0; i < MAX_STRAIGHTENED_SECTIONS; i++)
    {
        m_abStraightenSection[i] = false;
    }
}
// match: 0x01780F10
void Sniper2_BulletCam_TravelPhase_Chase::BeginPhase()
{
    PARENT::BeginPhase();


    CreateTrackingCameraPath(m_xOwner.GetCurrentSplineStartPos(), m_xOwner.GetBulletDirection(), m_xOwner.GetTotalDist());




    float fClampedStopDistance = Asura_Maths::ClampToRange<float>(m_fStopDistance, 0.0f, m_xOwner.GetTotalDist() - fEPSILON);
    m_xStoppedCameraPos = Sniper2_Tracking_Camera_Path::GetPosition(true, fClampedStopDistance);
    m_xLastCamPos = Sniper2_Tracking_Camera_Path::GetPosition(true, 0.0f);
}


// match: 0x017810D0
void Sniper2_BulletCam_TravelPhase_Chase::UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri)
{
    float fDist;
    if (m_bHandledImpact)
    {
        float fPostHitDuration = m_fDuration - m_fImpactTime;
        if (fPostHitDuration > fEPSILON)
        {
            float fProportion = (m_fElapsedTime - m_fImpactTime) / fPostHitDuration;
            fDist = m_fBulletImpactFinalOffset * fProportion;
        }
        else
        {
            fDist = m_fBulletImpactFinalOffset;
        }
    }
    else
    {
        float fEndDist = Asura_Maths::Min<float>(m_xOwner.GetTotalDist(), m_xOwner.GetTotalDist() + m_fBulletImpactFinalOffset);
        if (m_fImpactTime > fEPSILON)
        {
            fDist = m_fBulletFirstSplineInitialOffset;
            fDist += (fEndDist - m_fBulletFirstSplineInitialOffset) * (m_fElapsedTime / m_fImpactTime);
        }
        else
        {
            fDist = fEndDist;
        }
    }
    xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fDist);
    if (!m_bHandledImpact && (fDist < m_fStopDistance))
    {
        xCameraPos = Sniper2_Tracking_Camera_Path::GetPosition(true, fDist);
    }
    else
    {
        xCameraPos = m_xStoppedCameraPos;
    }
    Asura_Vector_3 xTargetPos(xBulletPos);
    if (!m_xOwner.IsBulletVisible() || (m_bHandledImpact && !m_bFollowBulletAfterImpact))
    {
        xTargetPos = m_xImpactPos;
    }
    Asura_Maths::OrientationFromDirection(xCameraOri, xTargetPos - xCameraPos);
    if (m_uWhooshSoundEvent != 0)
    {
        Asura_OBB xOBB(m_fWhooshRange);
        unsigned short usFlagsToIgnore = 2;
        Asura_AVector3 xCurrentPos(xCameraPos);
        Asura_AVector3 xPreviousPos(m_xLastCamPos);
        m_xLastCamPos = xCameraPos;
        Asura_AVector3 xDisplacement = xCurrentPos - xPreviousPos;
        if (xDisplacement.MagnitudeSquared() > fEPSILON)
        {
            Asura_Physics_MovementQuery xMoveQuery(xPreviousPos, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, usFlagsToIgnore, true, true, true, true, true, true, 0xFFFFFFFF, 0xFFFFFFFF);
            xMoveQuery.SetAllowCollisionsWithRenderMesh(true);
            xMoveQuery.SetHandleToIgnore(m_iFirstHandleToIgnore);
            xMoveQuery.SetSecondHandleToIgnore(m_iSecondHandleToIgnore);
            Asura_Physics_MovementQuery_Results xResults(xMoveQuery);
            Asura_AVector3 xAllowedDisplacement = xResults.GetAllowedDisplacement();
            if (!xAllowedDisplacement.ApproximatelyEquals(xDisplacement))
            {
                if (!m_bObjectInWhooshRange)
                {
                    const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(m_uWhooshSoundEvent);
                    if (pxEvent)
                    {
                        Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999, 1.0f);
                    }
                }
                m_bObjectInWhooshRange = true;
            }
            else
            {
                m_bObjectInWhooshRange = false;
            }
        }
    }
}
























// match: 0x01782860
static float SetupTemporaryTrackingPath(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstPoint, unsigned int uLastPoint, Asura_Vector_3 &xDir, Asura_Spline<Asura_Vector_3> &xSpline)
{

    unsigned int uNumPoints = Asura_Maths::Max<unsigned int>(uLastPoint - uFirstPoint, 2);
    Asura_Vector_3 *pxSplinePoints = new Asura_Vector_3[uNumPoints];
    for (unsigned int u = 0; u < uNumPoints - 1; u++)
    {
        pxSplinePoints[u] = pxNodes[uFirstPoint + u].m_xPos;
    }
    pxSplinePoints[uNumPoints - 1] = pxNodes[uLastPoint].m_xPos;
    xDir = pxNodes[uLastPoint].m_xPos - pxNodes[uFirstPoint].m_xPos;
    float fDistance = xDir.Normalise();
    xSpline.SetPointPositions(uNumPoints, pxSplinePoints);
    delete[] pxSplinePoints;
    Sniper2_Tracking_Camera_Path::SetupPath(&xSpline, pxNodes[uFirstPoint].m_xPos, xDir, fDistance);
    return fDistance;
}


// match: 0x01781730
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_BulletCam_TravelPhase_Chase::Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync)
{
    if (!PARENT::Validate(pxNodes, uFirstRelevantNode, uLastRelevantNode, bMPSync))
    {
        return false;
    }
    unsigned int uHitIndex = uFirstRelevantNode + 1;
    while ((uHitIndex <= uLastRelevantNode) && ((pxNodes[uHitIndex].m_eType != Sniper2_BulletPathNode::HITENT) || !pxNodes[uHitIndex].m_bBCFatalHit))
    {
        uHitIndex++;
    }
    if (uHitIndex > uLastRelevantNode)
    {
        return false;
    }
    m_xImpactPos = pxNodes[uHitIndex].m_xPos;
    float fTravelDistance = (pxNodes[uHitIndex].m_xPos - pxNodes[uFirstRelevantNode].m_xPos).Magnitude();
    float fBulletSpeed = fTravelDistance / m_fDuration;
    float fImpactTimeDifference = m_fDuration - m_fImpactTime;
    if (fBulletSpeed < m_fMinBulletSpeed)
    {
        m_fImpactTime = fTravelDistance / m_fMinBulletSpeed;
    }
    else if (fBulletSpeed > m_fMaxBulletSpeed)
    {
        m_fImpactTime = fTravelDistance / m_fMaxBulletSpeed;
    }
    m_fDuration = m_fImpactTime + fImpactTimeDifference;
    Asura_Vector_3 xDir;
    Asura_Spline<Asura_Vector_3> xSpline;
    float fDistance = SetupTemporaryTrackingPath(pxNodes, uFirstRelevantNode, uHitIndex, xDir, xSpline);
    bool bStraighteningExists = false;
    float fStartDist = m_fBulletFirstSplineInitialOffset;
    float fEndDist = Asura_Maths::Min<float>(fDistance, fDistance + m_fBulletImpactFinalOffset);
    float fCameraDistance = fEndDist - fStartDist;
    float fHalfStep = fCameraDistance / static_cast<float>((m_iNumSideSwitches + 1) * 2);
    float afSectionEnds[MAX_STRAIGHTENED_SECTIONS];
    for (int i = 0; i < m_iNumSideSwitches + 2; i++)
    {
        afSectionEnds[i] = fStartDist + static_cast<float>(i + 1) * fHalfStep * 2.0f - fHalfStep;
    }
    const Sniper2_ClientEntity_Actor *pxFirer = m_xOwner.GetFirer();
    m_iFirstHandleToIgnore = pxFirer ? pxFirer->GetPhysicsObjectHandle() : -1;
    if (m_iFirstHandleToIgnore == -1)
    {
        const Sniper2_ServerEntity_Actor *pxServerFirer = pxFirer ? Sniper2_ServerEntity_Actor::FindEntity(pxFirer->GetGuid()) : NULL;
        m_iFirstHandleToIgnore = pxServerFirer ? pxServerFirer->GetPhysicsObjectHandle() : -1;
    }
    const Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxNodes[uHitIndex].m_uEntity, true);
    m_iSecondHandleToIgnore = pxVictim ? pxVictim->GetPhysicsObjectHandle() : -1;
    if (m_iSecondHandleToIgnore == -1)
    {
        const Sniper2_ServerEntity_PhysicalObject *pxServerVictim = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxNodes[uHitIndex].m_uEntity);
        m_iSecondHandleToIgnore = pxServerVictim ? pxServerVictim->GetPhysicsObjectHandle() : -1;
    }
    Asura_OBB xOBB(dbg_fCameraRadius);
    unsigned short usFlagsToIgnore = 2;
    if (!m_bIgnoreCameraCollisions)
    {
        if ((Asura_Maths::Abs(m_fCameraInitialAngleFromBullet) < fEPSILON) && (Asura_Maths::Abs(m_fCameraFinalAngleFromBullet) < fEPSILON) && ((m_iNumSideSwitches == 0) || (m_fCameraSwitchAngleFromBulletMagnitude < fEPSILON)))
        {
            m_iNumSideSwitches = 0;
            m_abStraightenSection[0] = true;
            m_abStraightenSection[1] = true;
            bStraighteningExists = true;
            afSectionEnds[1] = fEndDist + fCameraDistance * 0.5f;
        }
        else
        {
            CreateTrackingCameraPath(pxNodes[uFirstRelevantNode].m_xPos, xDir, fDistance);
            int iCurrentSection = 0;
            Asura_AVector3 xPreviousPos(Sniper2_Tracking_Camera_Path::GetPosition(true, fStartDist));
            float fCurrentDist = fStartDist;
            while ((fEndDist - fCurrentDist) > fEPSILON)
            {
                fCurrentDist += fCameraDistance * dbg_fChasePathMovementQueryProportionalStep;
                if (fCurrentDist > afSectionEnds[iCurrentSection])
                {
                    iCurrentSection++;
                }
                Asura_AVector3 xCurrentPos(Sniper2_Tracking_Camera_Path::GetPosition(true, fCurrentDist));
                if (!m_abStraightenSection[iCurrentSection])
                {
                    Asura_AVector3 xDisplacement = xCurrentPos - xPreviousPos;
                    Asura_Physics_MovementQuery xMoveQuery(xPreviousPos, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, usFlagsToIgnore, true, true, true, true, true, true, 0xFFFFFFFF, 0xFFFFFFFF);
                    xMoveQuery.SetAllowCollisionsWithRenderMesh(true);
                    xMoveQuery.SetHandleToIgnore(m_iFirstHandleToIgnore);
                    xMoveQuery.SetSecondHandleToIgnore(m_iSecondHandleToIgnore);
                    Asura_Physics_MovementQuery_Results xResults(xMoveQuery);
                    Asura_AVector3 xAllowedDisplacement = xResults.GetAllowedDisplacement();
                    if (!xAllowedDisplacement.ApproximatelyEquals(xDisplacement))
                    {
                        m_abStraightenSection[iCurrentSection] = true;
                        bStraighteningExists = true;
                    }
                }
                xPreviousPos = xCurrentPos;
            }
        }
    }
    m_fStartDistance = m_fBulletFirstSplineInitialOffset;
    m_fStopDistance = Asura_Maths::Min<float>(fDistance, fDistance + m_fBulletImpactFinalOffset);
    if (bStraighteningExists)
    {
        CreateTrackingCameraPath(pxNodes[uFirstRelevantNode].m_xPos, xDir, fDistance);
        float fBestSectionDistance = 0.0f;
        int iCurrentSection = 0;
        float fCurrentSectionStart = fStartDist;
        bool bTestingForSectionStart = false;
        Asura_AVector3 xPreviousPos(Sniper2_Tracking_Camera_Path::GetPosition(true, fStartDist));
        float fCurrentDist = fStartDist;
        while ((fEndDist - fCurrentDist) > fEPSILON)
        {
            fCurrentDist += fCameraDistance * dbg_fChasePathMovementQueryProportionalStep;
            if (fCurrentDist > afSectionEnds[iCurrentSection])
            {
                iCurrentSection++;
            }
            Asura_AVector3 xCurrentPos(Sniper2_Tracking_Camera_Path::GetPosition(true, fCurrentDist));
            Asura_AVector3 xDisplacement = bTestingForSectionStart ? xPreviousPos - xCurrentPos : xCurrentPos - xPreviousPos;
            Asura_Physics_MovementQuery xMoveQuery(xPreviousPos, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, usFlagsToIgnore, true, true, true, true, true, true, 0xFFFFFFFF, 0xFFFFFFFF);
            xMoveQuery.SetAllowCollisionsWithRenderMesh(true);
            xMoveQuery.SetHandleToIgnore(m_iFirstHandleToIgnore);
            xMoveQuery.SetSecondHandleToIgnore(m_iSecondHandleToIgnore);
            Asura_Physics_MovementQuery_Results xResults(xMoveQuery);
            Asura_AVector3 xAllowedDisplacement = xResults.GetAllowedDisplacement();
            if (!xAllowedDisplacement.ApproximatelyEquals(xDisplacement))
            {
                float fAllowedDist = xAllowedDisplacement.Magnitude();
                float fProportion = fAllowedDist / xDisplacement.Magnitude();
                if (bTestingForSectionStart)
                {
                    float fHitDistance = fCurrentDist - fCameraDistance * dbg_fChasePathMovementQueryProportionalStep * fProportion;
                    fCurrentSectionStart = fHitDistance;
                    bTestingForSectionStart = false;
                }
                else
                {
                    float fHitDistance = fCurrentDist - fCameraDistance * dbg_fChasePathMovementQueryProportionalStep * (1.0f - fProportion);
                    float fSectionDistance = fHitDistance - fCurrentSectionStart;
                    if (fSectionDistance > fBestSectionDistance)
                    {
                        m_fStartDistance = fCurrentSectionStart;
                        m_fStopDistance = fHitDistance;
                        fBestSectionDistance = fSectionDistance;
                    }
                    bTestingForSectionStart = true;
                }
            }
            xPreviousPos = xCurrentPos;
        }
        if (!bTestingForSectionStart)
        {
            float fSectionDistance = fEndDist - fCurrentSectionStart;
            if (fSectionDistance > fBestSectionDistance)
            {
                m_fStartDistance = fCurrentSectionStart;
                m_fStopDistance = fEndDist;
            }
        }
        if (((m_fStopDistance - m_fStartDistance) / fCameraDistance) < m_fMinChasingProportion)
        {
            return false;
        }
    }
    return true;
}




























































// match: 0x01782AA0
void Sniper2_BulletCam_TravelPhase_Chase::ApplyMirroring()
{
    PARENT::ApplyMirroring();

    m_fCameraInitialAngleFromBullet = -m_fCameraInitialAngleFromBullet;
    m_fCameraFinalAngleFromBullet = -m_fCameraFinalAngleFromBullet;
}
// match: 0x01782B30
bool Sniper2_BulletCam_TravelPhase_Chase::GetStartsRightOfLine() const
{
    float fAngleToUse = m_fCameraInitialAngleFromBullet;
    if (m_fFinalCameraOffset > 0.0f)
    {
        fAngleToUse += Asura_Maths::Deg180;
    }
    float fZeroCentredAngle = Asura_Maths::RadiansToZeroCentredRange(fAngleToUse);
    float f180CentredAngle = Asura_Maths::RadiansToZeroCentredRange(fZeroCentredAngle + Asura_Maths::Deg180);
    if ((Asura_Maths::Abs(fZeroCentredAngle) < fEPSILON) || (Asura_Maths::Abs(f180CentredAngle) < fEPSILON))
    {
        return GetEndsRightOfLine();
    }
    else
    {
        return fZeroCentredAngle <= 0.0f;
    }
}

// match: 0x01782C90
bool Sniper2_BulletCam_TravelPhase_Chase::GetEndsRightOfLine() const
{
    float fAngleToUse = m_fCameraFinalAngleFromBullet;
    if (m_fFinalCameraOffset > 0.0f)
    {
        fAngleToUse += Asura_Maths::Deg180;
    }
    float fZeroCentredAngle = Asura_Maths::RadiansToZeroCentredRange(fAngleToUse);
    float f180CentredAngle = Asura_Maths::RadiansToZeroCentredRange(fZeroCentredAngle + Asura_Maths::Deg180);
    if ((Asura_Maths::Abs(fZeroCentredAngle) < fEPSILON) || (Asura_Maths::Abs(f180CentredAngle) < fEPSILON))
    {
        return m_xOwner.GetImpactCamIsRightOfLine();
    }
    else
    {
        return fZeroCentredAngle <= 0.0f;
    }
}
// match: 0x01782DE0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_BulletCam_TravelPhase_Chase::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    if (pxMainBlueprint)
    {

        m_fCameraInitialAngleFromBullet = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0x9EE8AACC, 0.0f));

        m_fCameraFinalAngleFromBullet = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0x5BE556FE, 0.0f));

        m_fCameraSwitchAngleFromBulletMagnitude = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0xF33CA6AD, 0.0f));

        m_iNumSideSwitches = pxMainBlueprint->GetParameterAsInt(0x02FAA6F6, 0);


        ASURA_ASSERTF((m_iNumSideSwitches >= 0) && (m_iNumSideSwitches <= MAX_SIDE_SWITCHES), "Chase cam only supports crossing the bullet path %d times. If more are needed please request it in Mantis.", MAX_SIDE_SWITCHES);
        m_iNumSideSwitches = Asura_Maths::ClampToRange<int>(m_iNumSideSwitches, 0, MAX_SIDE_SWITCHES);

        m_fMinChasingProportion = pxMainBlueprint->GetParameterAsFloat(0x3D28DFDF, 1.0f);

        m_uWhooshSoundEvent = pxMainBlueprint->GetParameterAsHash(0x4541C045, 0);

        m_fWhooshRange = pxMainBlueprint->GetParameterAsFloat(0x4C935EA1, 1.0f);

        m_fMinBulletSpeed = pxMainBlueprint->GetParameterAsFloat(0x57E7F23F, 0.1f);

        m_fMaxBulletSpeed = pxMainBlueprint->GetParameterAsFloat(0x57E7F151, LargeFloat);

        m_bFollowBulletAfterImpact = pxMainBlueprint->GetParameterAsBool(0x924229D2, true);

        m_bIgnoreCameraCollisions = pxMainBlueprint->GetParameterAsBool(0xE8F42E7C, false);
    }

    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);
}


// match: 0x01783090
void Sniper2_BulletCam_TravelPhase_Chase::CreateTrackingCameraPath(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xDirection, const float fDistance)
{
    Sniper2_Tracking_Camera_Path::ResetPhasesAndInterpolators();
    float fStartDist = m_fBulletFirstSplineInitialOffset;
    float fEndDist = Asura_Maths::Min<float>(fDistance, fDistance + m_fBulletImpactFinalOffset);
    Sniper2_Tracking_Camera_Path::AddLinearPhase(fStartDist, fEndDist, m_fInitialCameraOffset, m_fFinalCameraOffset);
    if (m_iNumSideSwitches == 0)
    {
        AddInterpolatorsForSection(m_fCameraInitialAngleFromBullet, m_fCameraFinalAngleFromBullet, fStartDist, fEndDist - fStartDist, 0);
    }
    else
    {
        float fPos = fStartDist;
        float fStep = (fEndDist - fStartDist) / static_cast<float>(m_iNumSideSwitches + 1);
        float fCurrentSwitchAngle = -m_fCameraSwitchAngleFromBulletMagnitude * Asura_Maths::Sign(m_fCameraInitialAngleFromBullet);
        AddInterpolatorsForSection(m_fCameraInitialAngleFromBullet, fCurrentSwitchAngle, fPos, fStep, 0);
        fPos += fStep;
        for (int i = 1; i < m_iNumSideSwitches; i++)
        {
            AddInterpolatorsForSection(fCurrentSwitchAngle, -fCurrentSwitchAngle, fPos, fStep, i);
            fCurrentSwitchAngle = -fCurrentSwitchAngle;
            fPos += fStep;
        }
        AddInterpolatorsForSection(fCurrentSwitchAngle, m_fCameraFinalAngleFromBullet, fPos, fEndDist - fPos, m_iNumSideSwitches);
    }
}
























// match: 0x017833A0
void Sniper2_BulletCam_TravelPhase_Chase::AddInterpolatorsForSection(float fBaseInitialAngle, float fBaseFinalAngle, float fStartDist, float fSectionLength, int iSectionIndex)
{
    float fInitial = m_abStraightenSection[iSectionIndex] ? 0.0f : fBaseInitialAngle;
    float fFinal = m_abStraightenSection[iSectionIndex + 1] ? 0.0f : fBaseFinalAngle;
    if (m_abStraightenSection[iSectionIndex] == m_abStraightenSection[iSectionIndex + 1])
    {
        Sniper2_Tracking_Camera_Path::AddInterpolator(SNIPER2_INTERPOLATOR_ANGLE, SNIPER2_INTERPOLATION_C2POW, SNIPER2_INTERP_DIR_POSITIVE_TIME, fStartDist, fStartDist + fSectionLength, fInitial, fFinal, false, false);
    }
    else
    {
        Sniper2_Tracking_Camera_Path::AddInterpolator(SNIPER2_INTERPOLATOR_ANGLE, SNIPER2_INTERPOLATION_C2POW, SNIPER2_INTERP_DIR_POSITIVE_TIME, fStartDist, fStartDist + fSectionLength * 0.5f, fInitial, 0.0f, false, false);
        Sniper2_Tracking_Camera_Path::AddInterpolator(SNIPER2_INTERPOLATOR_ANGLE, SNIPER2_INTERPOLATION_C2POW, SNIPER2_INTERP_DIR_POSITIVE_TIME, fStartDist + fSectionLength * 0.5f, fStartDist + fSectionLength, 0.0f, fFinal, false, false);
    }
}






// match: 0x01783590
Sniper2_BulletCam_TravelPhase_ViewBoth::Sniper2_BulletCam_TravelPhase_ViewBoth()
: m_uFirerCameraTargetMarker(0)
, m_uVictimCameraTargetMarker(0)
, m_fVictimTargetProportionInitial(0.0f)
, m_fVictimTargetProportionFinal(0.0f)
, m_uVictimCameraPositionMarker(0)
, m_fInitialCameraSideOffset(0.0f)
, m_fFinalCameraSideOffset(0.0f)
, m_fOffsetForInitialFOV(0.0f)
, m_fNearInitialFOV(0.0f)
, m_fNearOffsetForInitialFOV(0.0f)
, m_fActualInitialFOV(0.0f)
{
    m_xFirerTarget.Zero();
    m_xVictimTarget.Zero();
    m_xCameraBase.Zero();
}
// match: 0x01783870
void Sniper2_BulletCam_TravelPhase_ViewBoth::BeginPhase()
{
    PARENT::BeginPhase();

    const Sniper2_ClientEntity_Actor *pxFirer = m_xOwner.GetFirer();

    const Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_xOwner.GetCurrentVictimGuid(), true);
    if (!pxFirer || !pxFirer->GetMarkerLocationFromHash(m_uFirerCameraTargetMarker, &m_xFirerTarget, NULL, true, -1, NULL))
    {
        m_xFirerTarget = m_xOwner.GetCurrentSplineStartPos();
    }
    if (!pxVictim || !pxVictim->GetMarkerLocationFromHash(m_uVictimCameraTargetMarker, &m_xVictimTarget, NULL, true, -1, NULL))
    {
        m_xVictimTarget = m_xOwner.GetCurrentSplineEndPos();
    }
    if (!pxVictim || !pxVictim->GetMarkerLocationFromHash(m_uVictimCameraPositionMarker, &m_xCameraBase, NULL, true, -1, NULL))
    {
        m_xCameraBase = m_xOwner.GetCurrentSplineEndPos();
    }

    float fDiff = (m_xFirerTarget - m_xVictimTarget).Magnitude();
    fDiff = Asura_Maths::ClampToRange<float>(fDiff, m_fNearOffsetForInitialFOV, m_fOffsetForInitialFOV);

    float fProportion = (m_fOffsetForInitialFOV > m_fNearOffsetForInitialFOV) ? (fDiff - m_fNearOffsetForInitialFOV) / (m_fOffsetForInitialFOV - m_fNearOffsetForInitialFOV) : 1.0f;
    m_fActualInitialFOV = (m_fInitialFOV - m_fNearInitialFOV) * fProportion + m_fNearInitialFOV;
}


// match: 0x01783B50
void Sniper2_BulletCam_TravelPhase_ViewBoth::UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri)
{
    if (m_bHandledImpact)
    {
        float fPostHitDuration = m_fDuration - m_fImpactTime;
        if (fPostHitDuration > fEPSILON)
        {
            float fProportion = (m_fElapsedTime - m_fImpactTime) / fPostHitDuration;
            float fDist = m_fBulletImpactFinalOffset * fProportion;
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fDist);
        }
        else
        {
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, m_fBulletImpactFinalOffset);
        }
    }
    else
    {
        float fEndDist = Asura_Maths::Min<float>(m_xOwner.GetTotalDist(), m_xOwner.GetTotalDist() + m_fBulletImpactFinalOffset);
        if (m_fImpactTime > fEPSILON)
        {
            float fDist = m_fBulletFirstSplineInitialOffset;
            fDist += (fEndDist - m_fBulletFirstSplineInitialOffset) * (m_fElapsedTime / m_fImpactTime);
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fDist);
        }
        else
        {
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fEndDist);
        }
    }
    Asura_Vector_3 xOffsetDirection = m_xFirerTarget - m_xVictimTarget;
    if (xOffsetDirection.ApproximatelyEquals(Asura_Maths::ZeroVector3))
    {
        xOffsetDirection.z = 1.0f;
    }
    else
    {
        xOffsetDirection.Normalise();
    }
    Asura_Matrix_3x3 xOffsetOri;
    Asura_Maths::OrientationFromDirection(xOffsetOri, xOffsetDirection);
    float fProportion = (m_fDuration > fEPSILON) ? m_fElapsedTime / m_fDuration : 1.0f;
    Asura_Vector_3 xOffset((m_fFinalCameraSideOffset - m_fInitialCameraSideOffset) * fProportion + m_fInitialCameraSideOffset, 0.0f, (m_fFinalCameraOffset - m_fInitialCameraOffset) * fProportion + m_fInitialCameraOffset);
    xOffset = xOffset * xOffsetOri;
    xCameraPos = m_xCameraBase + xOffset;
    Asura_Vector_3 xTargetDifference = m_xVictimTarget - m_xFirerTarget;
    float fVictimTargetProportion = (m_fVictimTargetProportionFinal - m_fVictimTargetProportionInitial) * fProportion + m_fVictimTargetProportionInitial;
    Asura_Vector_3 xTarget = m_xFirerTarget + xTargetDifference * fVictimTargetProportion;
    Asura_Vector_3 xCamDir = xTarget - xCameraPos;
    Asura_Maths::OrientationFromDirection(xCameraOri, xCamDir);
}

















// match: 0x017840C0
bool Sniper2_BulletCam_TravelPhase_ViewBoth::Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync)
{
    if (!PARENT::Validate(pxNodes, uFirstRelevantNode, uLastRelevantNode, bMPSync))
    {
        return false;
    }
    unsigned int uHitIndex = uFirstRelevantNode + 1;
    while ((uHitIndex <= uLastRelevantNode) && ((pxNodes[uHitIndex].m_eType != Sniper2_BulletPathNode::HITENT) || !pxNodes[uHitIndex].m_bBCFatalHit))
    {
        uHitIndex++;
    }
    if (uHitIndex > uLastRelevantNode)
    {
        return false;
    }
    const Sniper2_ClientEntity_Actor *pxFirer = m_xOwner.GetFirer();
    const Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxNodes[uHitIndex].m_uEntity, true);
    if (!pxFirer || !pxVictim)
    {
        return false;
    }
    Asura_Vector_3 xFirerTarget;
    if (!pxFirer->GetMarkerLocationFromHash(m_uFirerCameraTargetMarker, &xFirerTarget, NULL, true, -1, NULL))
    {
        return false;
    }
    Asura_Vector_3 xVictimTarget;
    if (!pxVictim->GetMarkerLocationFromHash(m_uVictimCameraTargetMarker, &xVictimTarget, NULL, true, -1, NULL))
    {
        return false;
    }
    Asura_Vector_3 xBasePosition;
    if (!pxVictim->GetMarkerLocationFromHash(m_uVictimCameraPositionMarker, &xBasePosition, NULL, true, -1, NULL))
    {
        return false;
    }
    Asura_Vector_3 xOffsetDirection = xFirerTarget - xVictimTarget;
    if (xOffsetDirection.ApproximatelyEquals(Asura_Maths::ZeroVector3))
    {
        return false;
    }
    else
    {
        xOffsetDirection.Normalise();
    }
    Asura_Matrix_3x3 xOffsetOri;
    Asura_Maths::OrientationFromDirection(xOffsetOri, xOffsetDirection);
    Asura_Vector_3 xInitialCamPos(m_fInitialCameraSideOffset, 0.0f, m_fInitialCameraOffset);
    xInitialCamPos = xBasePosition + xInitialCamPos * xOffsetOri;
    Asura_Vector_3 xFinalCamPos(m_fFinalCameraSideOffset, 0.0f, m_fFinalCameraOffset);
    xFinalCamPos = xBasePosition + xFinalCamPos * xOffsetOri;
    Asura_Vector_3 xAdjustedInitialPos;
    Asura_Vector_3 xAdjustedFinalPos;
    if (!ValidateCameraPath(xInitialCamPos, xFinalCamPos, xVictimTarget, *pxVictim, xAdjustedInitialPos, xAdjustedFinalPos))
    {
        return false;
    }
    if (!xInitialCamPos.ApproximatelyEquals(xAdjustedInitialPos))
    {
        xAdjustedInitialPos = xOffsetOri.ApplyTranspose(xAdjustedInitialPos - xBasePosition);
        m_fInitialCameraSideOffset = xAdjustedInitialPos.x;
        m_fInitialCameraOffset = xAdjustedInitialPos.z;
    }
    if (!xFinalCamPos.ApproximatelyEquals(xAdjustedFinalPos))
    {
        xAdjustedFinalPos = xOffsetOri.ApplyTranspose(xAdjustedFinalPos - xBasePosition);
        m_fFinalCameraSideOffset = xAdjustedFinalPos.x;
        m_fFinalCameraOffset = xAdjustedFinalPos.z;
    }
    return true;
}

















// match: 0x01784720
void Sniper2_BulletCam_TravelPhase_ViewBoth::ApplyMirroring()
{
    PARENT::ApplyMirroring();

    m_fInitialCameraSideOffset = -m_fInitialCameraSideOffset;
    m_fFinalCameraSideOffset = -m_fFinalCameraSideOffset;
}
// match: 0x017847B0
bool Sniper2_BulletCam_TravelPhase_ViewBoth::GetStartsRightOfLine() const
{
    return m_fInitialCameraSideOffset <= 0.0f;
}
// match: 0x01784820
bool Sniper2_BulletCam_TravelPhase_ViewBoth::GetEndsRightOfLine() const
{
    return m_fFinalCameraSideOffset <= 0.0f;
}
// match: 0x01784890
float Sniper2_BulletCam_TravelPhase_ViewBoth::GetFieldOfView() const
{
    if (m_fDuration > fEPSILON)
    {
        return (m_fFinalFOV - m_fActualInitialFOV) * (m_fElapsedTime / m_fDuration) + m_fActualInitialFOV;
    }
    else
    {
        return m_fActualInitialFOV;
    }
}
// match: 0x01784920
void Sniper2_BulletCam_TravelPhase_ViewBoth::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    if (pxMainBlueprint)
    {

        m_uFirerCameraTargetMarker = pxMainBlueprint->GetParameterAsHash(0x6F2F6A88, 0);

        m_uVictimCameraTargetMarker = pxMainBlueprint->GetParameterAsHash(0x9204D67C, 0);

        m_fVictimTargetProportionInitial = pxMainBlueprint->GetParameterAsFloat(0x5F387F4A, 0.0f);

        m_fVictimTargetProportionFinal = pxMainBlueprint->GetParameterAsFloat(0x667C32FC, 0.0f);

        m_uVictimCameraPositionMarker = pxMainBlueprint->GetParameterAsHash(0xFB68191D, 0);

        m_fInitialCameraSideOffset = pxMainBlueprint->GetParameterAsFloat(0x2769AB69, 0.0f);

        m_fFinalCameraSideOffset = pxMainBlueprint->GetParameterAsFloat(0x5EF7DADB, 0.0f);

        m_fNearInitialFOV = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0x04BF23B3, fDEFAULT_FOV_DEG));

        m_fOffsetForInitialFOV = pxMainBlueprint->GetParameterAsFloat(0xCFA89671, 0.0f);

        m_fNearOffsetForInitialFOV = pxMainBlueprint->GetParameterAsFloat(0x73D48985, 0.0f);
    }

    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);
}

// match: 0x01784AC0
Sniper2_BulletCam_HitPhase_CircleImpact::Sniper2_BulletCam_HitPhase_CircleImpact()
: m_fCirclingRate(0.0f)
, m_fSearchAngleRange(Asura_Maths::Deg180)
, m_fMinAngleRange(0.0f)
, m_fCloseUpStartTime(0.0f)
, m_fCloseUpEndTime(0.0f)
, m_fCloseUpPostHitGameTimeScale(0.0f)
, m_fCloseUpBulletInitialImpactOffset(0.0f)
, m_fCloseUpBulletFinalImpactOffset(0.0f)
, m_fCloseUpBulletSpinRate(0.0f)
, m_fCloseUpInitialFOV(0.0f)
, m_fCloseUpFinalFOV(0.0f)
, m_fCloseUpInitialCameraOffset(0.0f)
, m_fCloseUpFinalCameraOffset(0.0f)
, m_fCloseUpCirclingRate(0.0f)
, m_fCameraTargetLockTime(0.0f)
, m_fWideFOVAtCloseUpStart(0.0f)
, m_fWideCameraOffsetAtCloseUpStart(0.0f)
, m_fCurrentAngle(0.0f)
, m_xInitialHitOffsetDirection(0.0f, 0.0f, 1.0f)
, m_xInitialImpactPosition(Asura_Maths::ZeroVector3)
, m_bClockwiseRotation(true)
{
}
// match: 0x01784E70
void Sniper2_BulletCam_HitPhase_CircleImpact::BeginPhase()
{
    PARENT::BeginPhase();


    GenerateBulletPathThroughDamage();


    if ((m_fCloseUpEndTime - m_fCloseUpStartTime) > fEPSILON)
    {

        float fWideProportionAtCloseUp = m_fCloseUpStartTime / (m_fDuration - (m_fCloseUpEndTime - m_fCloseUpStartTime));
        m_fWideFOVAtCloseUpStart = (m_fFinalFOV - m_fInitialFOV) * fWideProportionAtCloseUp + m_fInitialFOV;

        m_fWideCameraOffsetAtCloseUpStart = (m_fFinalCameraOffset - m_fInitialCameraOffset) * fWideProportionAtCloseUp + m_fInitialCameraOffset;
    }
}
// match: 0x01784FA0
bool Sniper2_BulletCam_HitPhase_CircleImpact::Update(float &fRemainingTimeslice)
{
    float fRemainingForCircling = fRemainingTimeslice;
    float fCirclingElapsed = m_fElapsedTime;
    float fSign = m_bClockwiseRotation ? 1.0f : -1.0f;
    while (fRemainingForCircling > 0.0f)
    {
        if (fCirclingElapsed < m_fCloseUpStartTime)
        {
            if (fCirclingElapsed + fRemainingForCircling >= m_fCloseUpStartTime)
            {
                float fDiff = m_fCloseUpStartTime - fCirclingElapsed;
                m_fCurrentAngle += m_fCirclingRate * fDiff * fSign;
                fCirclingElapsed = m_fCloseUpStartTime;
                fRemainingForCircling -= fDiff;
            }
            else
            {
                m_fCurrentAngle += m_fCirclingRate * fRemainingForCircling * fSign;
                fCirclingElapsed += fRemainingForCircling;
                fRemainingForCircling = 0.0f;
            }
        }
        else if (fCirclingElapsed < m_fCloseUpEndTime)
        {
            if (fCirclingElapsed + fRemainingForCircling >= m_fCloseUpEndTime)
            {
                float fDiff = m_fCloseUpEndTime - fCirclingElapsed;
                m_fCurrentAngle += m_fCloseUpCirclingRate * fDiff * fSign;
                fCirclingElapsed = m_fCloseUpEndTime;
                fRemainingForCircling -= fDiff;
            }
            else
            {
                m_fCurrentAngle += m_fCloseUpCirclingRate * fRemainingForCircling * fSign;
                fCirclingElapsed += fRemainingForCircling;
                fRemainingForCircling = 0.0f;
            }
        }
        else
        {
            m_fCurrentAngle += m_fCirclingRate * fRemainingForCircling * fSign;
            fCirclingElapsed += fRemainingForCircling;
            fRemainingForCircling = 0.0f;
        }
    }
    return PARENT::Update(fRemainingTimeslice);
}






// match: 0x017852F0
void Sniper2_BulletCam_HitPhase_CircleImpact::UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri)
{
    if (m_fDuration > fEPSILON)
    {
        float fDistance;
        float fCloseUpDuration = m_fCloseUpEndTime - m_fCloseUpStartTime;
        if (fCloseUpDuration > fEPSILON)
        {
            if (m_fElapsedTime < m_fCloseUpStartTime)
            {
                fDistance = m_fElapsedTime / m_fCloseUpStartTime * (m_fCloseUpBulletInitialImpactOffset - m_fBulletInitialImpactOffset);
            }
            else if (m_fElapsedTime < m_fImpactTime)
            {
                fDistance = m_fCloseUpBulletInitialImpactOffset - m_fBulletInitialImpactOffset + (m_fElapsedTime - m_fCloseUpStartTime) / (m_fImpactTime - m_fCloseUpStartTime) * -m_fCloseUpBulletInitialImpactOffset;
            }
            else if (m_fElapsedTime < m_fExitTime)
            {
                fDistance = -m_fBulletInitialImpactOffset + (m_fElapsedTime - m_fImpactTime) / (m_fExitTime - m_fImpactTime) * (+m_fExitPositionImpactOffset);
            }
            else if (m_fElapsedTime < m_fCloseUpEndTime)
            {
                fDistance = m_fExitPositionImpactOffset - m_fBulletInitialImpactOffset + (m_fElapsedTime - m_fExitTime) / (m_fCloseUpEndTime - m_fExitTime) * (m_fCloseUpBulletFinalImpactOffset - m_fExitPositionImpactOffset);
            }
            else
            {
                fDistance = m_fCloseUpBulletFinalImpactOffset - m_fBulletInitialImpactOffset + (m_fElapsedTime - m_fCloseUpEndTime) / (m_fDuration - m_fCloseUpEndTime) * (m_fBulletFinalImpactOffset - m_fCloseUpBulletFinalImpactOffset);
            }
        }
        else
        {
            if (m_fElapsedTime < m_fImpactTime)
            {
                fDistance = m_fElapsedTime / m_fImpactTime * -m_fBulletInitialImpactOffset;
            }
            else if (m_fElapsedTime < m_fExitTime)
            {
                fDistance = -m_fBulletInitialImpactOffset + (m_fElapsedTime - m_fImpactTime) / (m_fExitTime - m_fImpactTime) * (+m_fExitPositionImpactOffset);
            }
            else
            {
                fDistance = m_fExitPositionImpactOffset - m_fBulletInitialImpactOffset + (m_fElapsedTime - m_fExitTime) / (m_fDuration - m_fExitTime) * (m_fBulletFinalImpactOffset - m_fExitPositionImpactOffset);
            }
        }
        xBulletPos = m_xDamagePathStart + (m_xDamagePathEnd - m_xDamagePathStart) * (fDistance / (m_fBulletFinalImpactOffset - m_fBulletInitialImpactOffset));
    }
    else
    {
        xBulletPos = m_xDamagePathEnd;
    }
    Asura_Quat xRot;
    xRot.FromRotation(m_fCurrentAngle, Asura_Vector_3(0.0f, 1.0f, 0.0f));
    Asura_Vector_3 xCamOffsetDir = xRot.RotateVector(m_xInitialHitOffsetDirection);
    float fDistance;
    if (m_fDuration > fEPSILON)
    {
        float fCloseUpDuration = m_fCloseUpEndTime - m_fCloseUpStartTime;
        if (fCloseUpDuration > fEPSILON)
        {
            if (m_fElapsedTime < m_fCloseUpStartTime)
            {
                fDistance = m_fElapsedTime / m_fCloseUpStartTime * (m_fWideCameraOffsetAtCloseUpStart - m_fInitialCameraOffset) + m_fInitialCameraOffset;
            }
            else if (m_fElapsedTime < m_fCloseUpEndTime)
            {
                fDistance = (m_fElapsedTime - m_fCloseUpStartTime) / fCloseUpDuration * (m_fCloseUpFinalCameraOffset - m_fCloseUpInitialCameraOffset) + m_fCloseUpInitialCameraOffset;
            }
            else
            {
                fDistance = (m_fElapsedTime - m_fCloseUpEndTime) / (m_fDuration - m_fCloseUpEndTime) * (m_fFinalCameraOffset - m_fWideCameraOffsetAtCloseUpStart) + m_fWideCameraOffsetAtCloseUpStart;
            }
        }
        else
        {
            fDistance = m_fElapsedTime / m_fDuration * (m_fFinalCameraOffset - m_fInitialCameraOffset) + m_fInitialCameraOffset;
        }
    }
    else
    {
        fDistance = m_fFinalCameraOffset;
    }
    Asura_Vector_3 xLookAtPos;
    if (m_xOwner.IsBulletVisible())
    {
        xLookAtPos = xBulletPos;
        if (m_bHandledImpact)
        {
            xLookAtPos += m_xInitialImpactPosition;
            xLookAtPos *= 0.5f;
        }
    }
    else
    {
        xLookAtPos = m_xInitialImpactPosition;
    }
    xCameraPos = m_xInitialImpactPosition + xCamOffsetDir * fDistance;
    Asura_Maths::OrientationFromDirection(xCameraOri, xLookAtPos - xCameraPos);
    m_xOwner.SetupPFXProjectRenderPlanes(m_xInitialImpactPosition);
}















































// data: 0x01E682E0
static Asura_Vector_3 xDOWN(0.0f, 1.0f, 0.0f);

// match: 0x01785C20
bool Sniper2_BulletCam_HitPhase_CircleImpact::Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync)
{
    if (!PARENT::Validate(pxNodes, uFirstRelevantNode, uLastRelevantNode, bMPSync))
    {
        return false;
    }
    unsigned int uHitIndex = uFirstRelevantNode + 1;
    while ((uHitIndex <= uLastRelevantNode) && ((pxNodes[uHitIndex].m_eType != Sniper2_BulletPathNode::HITENT) || !pxNodes[uHitIndex].m_bBCFatalHit))
    {
        uHitIndex++;
    }
    if (uHitIndex > uLastRelevantNode)
    {
        return false;
    }
    m_xOwner.GetOverallPreferredCamDirection(m_xInitialHitOffsetDirection);
    m_bClockwiseRotation = m_xOwner.GetImpactCamIsRightOfLine() == false;
    Sniper2_Rotating_Camera_Analyser::Analyse(pxNodes[uHitIndex].m_xPos, m_xInitialHitOffsetDirection, m_fSearchAngleRange, m_fInitialCameraOffset, m_fFinalCameraOffset, pxNodes[uHitIndex].m_uEntity, m_bClockwiseRotation, !m_bClockwiseRotation);
    const Sniper2_Rotating_Camera_Range *pxBestRange = Sniper2_Rotating_Camera_Analyser::GetGreatestValidRange();
    if (!pxBestRange)
    {
        Sniper2_Rotating_Camera_Analyser::Shutdown();
        return false;
    }
    float fAllowedAngle = Asura_Maths::Abs(pxBestRange->m_fAngleEnd - pxBestRange->m_fAngleStart);
    if (fAllowedAngle < m_fMinAngleRange)
    {
        Sniper2_Rotating_Camera_Analyser::Shutdown();
        return false;
    }
    m_xInitialImpactPosition = pxNodes[uHitIndex].m_xPos;
    if (fAllowedAngle < fEPSILON)
    {
        m_fCirclingRate = 0.0f;
        m_fCloseUpCirclingRate = 0.0f;
    }
    else
    {
        float fCloseUpDuration = m_fCloseUpEndTime - m_fCloseUpStartTime;
        float fWideDuration = m_fDuration - fCloseUpDuration;
        float fMaxAngle = fWideDuration * m_fCirclingRate + fCloseUpDuration * m_fCloseUpCirclingRate;
        if (fMaxAngle > fAllowedAngle)
        {
            float fMultiplier = fAllowedAngle / fMaxAngle;
            m_fCirclingRate *= fMultiplier;
            m_fCloseUpCirclingRate *= fMultiplier;
        }
    }
    Asura_Quat xRotationQuat;
    if (m_bClockwiseRotation)
    {
        xRotationQuat.FromRotation(pxBestRange->m_fAngleStart, xDOWN);
    }
    else
    {
        xRotationQuat.FromRotation(-pxBestRange->m_fAngleStart, xDOWN);
    }
    m_xInitialHitOffsetDirection = xRotationQuat.RotateVector(m_xInitialHitOffsetDirection);
    if (m_fSearchAngleRange > fEPSILON)
    {
        float fOffsetDifference = m_fFinalCameraOffset - m_fInitialCameraOffset;
        float fProportion = pxBestRange->m_fAngleStart / m_fSearchAngleRange;
        m_fInitialCameraOffset += fOffsetDifference * fProportion;
        float fCloseUpDuration = m_fCloseUpEndTime - m_fCloseUpStartTime;
        float fWideDuration = m_fDuration - fCloseUpDuration;
        float fMaxAngle = fWideDuration * m_fCirclingRate + fCloseUpDuration * m_fCloseUpCirclingRate;
        float fEndAngle = pxBestRange->m_fAngleStart + fMaxAngle;
        fProportion = 1.0f - fEndAngle / m_fSearchAngleRange;
        m_fFinalCameraOffset -= fOffsetDifference * fProportion;
    }
    Sniper2_Rotating_Camera_Analyser::Shutdown();
    return true;
}

























// match: 0x017861C0
void Sniper2_BulletCam_HitPhase_CircleImpact::GetXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const
{
    const Asura_Vector_3 &xBulletPos = m_xOwner.GetBulletPos();
    xOri = m_xOwner.GetBulletOriMatrix();
    if (m_fElapsedTime < m_fImpactTime)
    {
        Asura_Vector_3 xImpactPos = m_xDamagePathStart + (m_xDamagePathEnd - m_xDamagePathStart) * (-m_fBulletInitialImpactOffset / (m_fBulletFinalImpactOffset - m_fBulletInitialImpactOffset));
        Asura_Vector_3 xOffset = xImpactPos - xBulletPos;
        float fDistance = xOffset.Magnitude();
        if (fDistance < dbg_fDefaultXRayRadius)
        {
            fRadius = dbg_fDefaultXRayRadius - fDistance;
        }
        else
        {
            fRadius = 0.0f;
        }
    }
    else
    {
        fRadius = dbg_fDefaultXRayRadius;
    }
    if (m_fElapsedTime < m_fExitTime)
    {
        xPos = xBulletPos;
    }
    else
    {
        xPos = m_xDamagePathStart + (m_xDamagePathEnd - m_xDamagePathStart) * ((m_fExitPositionImpactOffset - m_fBulletInitialImpactOffset) / (m_fBulletFinalImpactOffset - m_fBulletInitialImpactOffset));
    }
}






// match: 0x01786440
void Sniper2_BulletCam_HitPhase_CircleImpact::GetInnerXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const
{
    xOri = m_xOwner.GetBulletOriMatrix();
    if (m_xOwner.GetNumDamagedBodyParts() == 0)
    {
        xPos = m_xOwner.GetBulletPos();
        fRadius = 0.0f;
    }
    else
    {
        xPos = m_xOwner.GetDamagedBodyPartCentre(0);
        float fInternalTime = m_fExitTime - m_fImpactTime;
        if ((fInternalTime < fEPSILON) || (m_fElapsedTime <= m_fImpactTime))
        {
            fRadius = 0.0f;
        }
        else
        {
            float fInternalElapsed = m_fElapsedTime - m_fImpactTime;
            float fInternalFadeEnd = fInternalTime * dbg_fDefaultInnerXRayExpandTimeProportion;
            if (fInternalElapsed >= fInternalFadeEnd)
            {
                fRadius = dbg_fDefaultInnerXRayRadius;
            }
            else
            {
                fRadius = fInternalElapsed / fInternalFadeEnd * dbg_fDefaultInnerXRayRadius;
            }
        }
    }
}

// match: 0x017865D0
bool Sniper2_BulletCam_HitPhase_CircleImpact::GetXRayOriginLocked() const
{
    return m_fElapsedTime >= m_fImpactTime;
}
// match: 0x01786640
float Sniper2_BulletCam_HitPhase_CircleImpact::GetGameTimeScale() const
{
    if (m_bHandlingFinalImpact && m_bHandledImpact)
    {
        if ((m_fElapsedTime >= m_fCloseUpStartTime) && (m_fElapsedTime < m_fCloseUpEndTime))
        {
            return m_fCloseUpPostHitGameTimeScale;
        }
        else
        {
            return m_fPostHitGameTimeScale;
        }
    }
    else
    {
        return m_fGameTimeScale;
    }
}
// match: 0x017866F0
float Sniper2_BulletCam_HitPhase_CircleImpact::GetBulletSpinRate() const
{
    if ((m_fElapsedTime >= m_fCloseUpStartTime) && (m_fElapsedTime < m_fCloseUpEndTime))
    {
        return m_fCloseUpBulletSpinRate;
    }
    else
    {
        return PARENT::GetBulletSpinRate();
    }
}
// match: 0x01786790
float Sniper2_BulletCam_HitPhase_CircleImpact::GetFieldOfView() const
{
    float fCloseUpDuration = m_fCloseUpEndTime - m_fCloseUpStartTime;
    if (fCloseUpDuration > fEPSILON)
    {
        if (m_fElapsedTime < m_fCloseUpStartTime)
        {
            return m_fElapsedTime / m_fCloseUpStartTime * (m_fWideFOVAtCloseUpStart - m_fInitialFOV) + m_fInitialFOV;
        }
        else if (m_fElapsedTime < m_fCloseUpEndTime)
        {
            return (m_fElapsedTime - m_fCloseUpStartTime) / fCloseUpDuration * (m_fCloseUpFinalFOV - m_fCloseUpInitialFOV) + m_fCloseUpInitialFOV;
        }
        else
        {
            return (m_fElapsedTime - m_fCloseUpEndTime) / (m_fDuration - m_fCloseUpEndTime) * (m_fFinalFOV - m_fWideFOVAtCloseUpStart) + m_fWideFOVAtCloseUpStart;
        }
    }
    else
    {
        return PARENT::GetFieldOfView();
    }
}





// match: 0x01786920
void Sniper2_BulletCam_HitPhase_CircleImpact::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    if (pxMainBlueprint)
    {

        m_fCirclingRate = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0x71AEA3ED, 0.0f));

        m_fSearchAngleRange = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0xB1556452, 180.0f));

        m_fMinAngleRange = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0xE59168C3, 0.0f));

        m_fCloseUpStartTime = pxMainBlueprint->GetParameterAsFloat(0x59FD6E16, 0.0f);

        m_fCloseUpEndTime = pxMainBlueprint->GetParameterAsFloat(0x1B8E1BCF, 0.0f);

        m_fCloseUpPostHitGameTimeScale = pxMainBlueprint->GetParameterAsFloat(0x460BDA07, 0.0f);

        m_fCloseUpBulletInitialImpactOffset = pxMainBlueprint->GetParameterAsFloat(0xD5975EAA, 0.0f);

        m_fCloseUpBulletFinalImpactOffset = pxMainBlueprint->GetParameterAsFloat(0xF3CB6A5C, 0.0f);

        m_fCloseUpBulletSpinRate = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0xDDBE0A33, 0.0f));

        m_fCloseUpInitialFOV = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0x4E0707BE, fDEFAULT_FOV_DEG));

        m_fCloseUpFinalFOV = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0xDC7A4870, fDEFAULT_FOV_DEG));

        m_fCloseUpInitialCameraOffset = pxMainBlueprint->GetParameterAsFloat(0x36981DE7, 0.0f);

        m_fCloseUpFinalCameraOffset = pxMainBlueprint->GetParameterAsFloat(0x7B7CD4D9, 0.0f);

        m_fCloseUpCirclingRate = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0xFD1D0768, 0.0f));
    }


    m_fCirclingRate = Asura_Maths::Abs(m_fCirclingRate);
    m_fSearchAngleRange = Asura_Maths::Abs(m_fSearchAngleRange);
    m_fMinAngleRange = Asura_Maths::Abs(m_fMinAngleRange);
    m_fCloseUpCirclingRate = Asura_Maths::Abs(m_fCloseUpCirclingRate);

    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);

    float fFullDistance = m_fBulletFinalImpactOffset - m_fBulletInitialImpactOffset;
    float fCloseUpDistance = m_fCloseUpBulletFinalImpactOffset - m_fCloseUpBulletInitialImpactOffset;

    ASURA_ASSERT(fCloseUpDistance < fFullDistance, "Bullet cam close-up covers more distance than the rest of the circling phase, falling back to never using the close-up.");
    if (fCloseUpDistance >= fFullDistance)
    {
        m_fCloseUpStartTime = m_fDuration;
        m_fCloseUpEndTime = m_fDuration;
    }


    float fCloseUpDuration = m_fCloseUpEndTime - m_fCloseUpStartTime;




    ASURA_ASSERT((fCloseUpDuration <= 0.0f) || ((m_fCloseUpStartTime < m_fImpactTime) && (m_fExitTime < m_fCloseUpEndTime) && (m_fCloseUpBulletInitialImpactOffset < m_fHitEffectImpactOffset) && (m_fHitEffectImpactOffset < m_fCloseUpBulletFinalImpactOffset)), "Bullet cam close-up definition doesn't enclose impact and exit, disabling close-up.");



    if ((fCloseUpDuration > 0.0f) && ((m_fCloseUpStartTime >= m_fImpactTime) || (m_fExitTime >= m_fCloseUpEndTime) || (m_fCloseUpBulletInitialImpactOffset >= m_fHitEffectImpactOffset) || (m_fHitEffectImpactOffset >= m_fCloseUpBulletFinalImpactOffset)))
    {
        m_fCloseUpStartTime = m_fDuration;
        m_fCloseUpEndTime = m_fDuration;
    }
}




// match: 0x01786EE0
Sniper2_BulletCam_HitPhase_ExplosiveXRay::Sniper2_BulletCam_HitPhase_ExplosiveXRay()
: m_fMaxXRayRadius(0.0f)
, m_uMinDamagedBodyParts(0)
, m_uMaxDamagedBodyParts(0)
, m_fMaxDamageRadius(0.0f)
, m_fDamageRadiusLag(0.0f)
, m_fImpactCameraOffset(0.0f)
, m_fImpactFieldOfView(0.0f)
, m_uContainerAttachment(0)
, m_uAttachmentMarker(0)
, m_xHitOffsetDirection(0.0f, 0.0f, 1.0f)
, m_xImpactPosition(Asura_Maths::ZeroVector3)
{
}
// match: 0x01787190
void Sniper2_BulletCam_HitPhase_ExplosiveXRay::BeginPhase()
{


    const Sniper2_ClientEntity_Actor *pxVictimActor = Sniper2_ClientEntity_Actor::FindEntity(m_xOwner.GetCurrentVictimGuid());
    if (pxVictimActor)
    {
        m_xOwner.ClearBodyPartsToDamage();
    }

    PARENT::BeginPhase();


    SetupBodyPartDamage();


    unsigned int uHitIndex = m_xOwner.GetCurrentVictimPathIndex();
    unsigned int uTicket = m_xOwner.GetShotTicket();

    Sniper2_MessageBuffer::RemoveMessage(SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT, uTicket, uHitIndex);

    Sniper2_MessageBuffer::RemoveMessage(SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT_COMPRESSED, uTicket, uHitIndex);
}
// match: 0x017872D0
void Sniper2_BulletCam_HitPhase_ExplosiveXRay::EndPhase()
{
    Sniper2_ClientEntity_Actor *pxVictim = Sniper2_ClientEntity_Actor::FindEntity(m_xOwner.GetCurrentVictimGuid());
    Asura_Animation *pxAnim = pxVictim ? pxVictim->GetAnimation() : NULL;
    if (pxAnim)
    {
        Asura_AnimationAttachment_ClientContainerInstance *pxAttachment = static_cast<Asura_AnimationAttachment_ClientContainerInstance *>(pxAnim->GetAttachmentByID(0xD11F0630));
        if (pxAttachment)
        {
            Asura_Container_InputState xState;
            xState.SetSingleInputState(0xD7D8C072);
            pxAttachment->ChangeState(xState);
        }
    }
    PARENT::EndPhase();
}



// match: 0x01787430
bool Sniper2_BulletCam_HitPhase_ExplosiveXRay::Update(float &fRemainingTimeslice)
{
    bool bHadHandledImpact = m_bHandledImpact;
    bool bContinue = PARENT::Update(fRemainingTimeslice);
    if (!bHadHandledImpact && m_bHandledImpact && (m_uContainerAttachment != 0))
    {
        Sniper2_ClientEntity_Actor *pxVictim = Sniper2_ClientEntity_Actor::FindEntity(m_xOwner.GetCurrentVictimGuid());
        Asura_Animation *pxAnim = pxVictim ? pxVictim->GetAnimation() : NULL;
        if (pxAnim)
        {




            Asura_AnimationAttachment_ClientContainerInstance *pxAttachment = new
                Asura_AnimationAttachment_ClientContainerInstance(m_uContainerAttachment, Asura_Container_InputState::On(), pxVictim->GetGuid());
            pxAttachment->LinkAttachment(pxAnim, m_uAttachmentMarker, true);
            pxAttachment->SetID(0xD11F0630);
        }
    }
    return bContinue;
}



// match: 0x01787640
void Sniper2_BulletCam_HitPhase_ExplosiveXRay::UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri)
{
    if (m_fElapsedTime < m_fImpactTime)
    {
        float fEndDist = m_xOwner.GetTotalDist();
        if (m_fImpactTime > fEPSILON)
        {
            float fDist = (1.0f - m_fElapsedTime / m_fImpactTime) * m_fBulletInitialImpactOffset + fEndDist;
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fDist);
        }
        else
        {
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fEndDist);
        }
    }
    else
    {
        xBulletPos = m_xImpactPosition;
    }
    float fCameraOffset = m_fImpactCameraOffset;
    if (m_fElapsedTime < m_fImpactTime)
    {
        fCameraOffset += (m_fInitialCameraOffset - m_fImpactCameraOffset) * (1.0f - m_fElapsedTime / m_fImpactTime);
    }
    else
    {
        float fPostHitDuration = m_fDuration - m_fImpactTime;
        if (fPostHitDuration > fEPSILON)
        {
            fCameraOffset += (m_fFinalCameraOffset - m_fImpactCameraOffset) * ((m_fElapsedTime - m_fImpactTime) / fPostHitDuration);
        }
        else
        {
            fCameraOffset = m_fFinalCameraOffset;
        }
    }
    xCameraPos = m_xImpactPosition + m_xHitOffsetDirection * fCameraOffset;
    Asura_Vector_3 xCamDir = xBulletPos - xCameraPos;
    Asura_Maths::OrientationFromDirection(xCameraOri, xCamDir);
}









// match: 0x01787920
bool Sniper2_BulletCam_HitPhase_ExplosiveXRay::Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync)
{
    if (!PARENT::Validate(pxNodes, uFirstRelevantNode, uLastRelevantNode, bMPSync))
    {
        return false;
    }
    unsigned int uHitIndex = uFirstRelevantNode + 1;
    while ((uHitIndex <= uLastRelevantNode) && ((pxNodes[uHitIndex].m_eType != Sniper2_BulletPathNode::HITENT) || !pxNodes[uHitIndex].m_bBCFatalHit))
    {
        uHitIndex++;
    }
    if (uHitIndex > uLastRelevantNode)
    {
        return false;
    }
    const Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxNodes[uHitIndex].m_uEntity, true);
    if (!pxVictim)
    {
        return false;
    }
    if (pxVictim->GetAnimation() && pxNodes[uHitIndex].m_pxDetailedEntityHit)
    {
        int iAttachID = pxNodes[uHitIndex].m_pxDetailedEntityHit->m_iImpactAttachID;
        if (iAttachID == -1)
        {
            iAttachID = pxNodes[uHitIndex].m_pxDetailedEntityHit->m_iExitAttachID;
        }
        if (iAttachID != -1)
        {
            const Asura_AnimationAttachment *pxAttachment = pxVictim->GetAnimation()->GetAttachmentByID(iAttachID);
            const Asura_Hierarchy_Skin *pxSkin = pxVictim->GetAnimation()->GetSkin();
            if (pxAttachment && pxSkin)
            {
                int iMarkerIndex = pxAttachment->GetMarkerPointIndex();
                m_uAttachmentMarker = pxSkin->GetMarkerPointHashID(iMarkerIndex);
            }
        }
    }
    m_xOwner.GetOverallPreferredCamDirection(m_xHitOffsetDirection);
    m_xImpactPosition = pxNodes[uHitIndex].m_xPos;
    Asura_Vector_3 xInitialCamPos = m_xImpactPosition + m_xHitOffsetDirection * m_fInitialCameraOffset;
    Asura_Vector_3 xImpactCamPos = m_xImpactPosition + m_xHitOffsetDirection * m_fImpactCameraOffset;
    Asura_Vector_3 xAdjustedInitialCamPos;
    Asura_Vector_3 xAdjustedImpactCamPos;
    if (!ValidateCameraPath(xInitialCamPos, xImpactCamPos, m_xImpactPosition, *pxVictim, xAdjustedInitialCamPos, xAdjustedImpactCamPos))
    {
        return false;
    }
    m_fInitialCameraOffset = (xAdjustedInitialCamPos - m_xImpactPosition) * m_xHitOffsetDirection;
    Asura_Vector_3 xFinalCamPos = m_xImpactPosition + m_xHitOffsetDirection * m_fFinalCameraOffset;
    Asura_Vector_3 xReadjustedImpactCamPos;
    Asura_Vector_3 xAdjustedFinalCamPos;
    if (!ValidateCameraPath(xAdjustedImpactCamPos, xFinalCamPos, m_xImpactPosition, *pxVictim, xReadjustedImpactCamPos, xAdjustedFinalCamPos))
    {
        return false;
    }
    m_fImpactCameraOffset = (xReadjustedImpactCamPos - m_xImpactPosition) * m_xHitOffsetDirection;
    m_fFinalCameraOffset = (xAdjustedFinalCamPos - m_xImpactPosition) * m_xHitOffsetDirection;
    if (!xReadjustedImpactCamPos.ApproximatelyEquals(xAdjustedImpactCamPos))
    {
        m_fInitialCameraOffset = m_fImpactCameraOffset;
    }
    return true;
}





























// match: 0x01787FA0
void Sniper2_BulletCam_HitPhase_ExplosiveXRay::GetXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const
{
    xPos = m_xImpactPosition;
    xOri = m_xOwner.GetBulletOriMatrix();
    if (m_fElapsedTime < m_fImpactTime)
    {
        fRadius = 0.0f;
    }
    else
    {
        float fPostHitDuration = m_fDuration - m_fImpactTime;
        if (fPostHitDuration > fEPSILON)
        {
            fRadius = (m_fElapsedTime - m_fImpactTime) / fPostHitDuration * m_fMaxXRayRadius;
        }
        else
        {
            fRadius = m_fMaxXRayRadius;
        }
    }
}
// match: 0x017880B0
float Sniper2_BulletCam_HitPhase_ExplosiveXRay::GetFieldOfView() const
{
    float fFOV = m_fImpactFieldOfView;
    if (m_fElapsedTime < m_fImpactTime)
    {
        fFOV += (m_fInitialFOV - m_fImpactFieldOfView) * (1.0f - m_fElapsedTime / m_fImpactTime);
    }
    else
    {
        float fPostHitDuration = m_fDuration - m_fImpactTime;
        if (fPostHitDuration > fEPSILON)
        {
            fFOV += (m_fFinalFOV - m_fImpactFieldOfView) * ((m_fElapsedTime - m_fImpactTime) / fPostHitDuration);
        }
        else
        {
            fFOV = m_fFinalFOV;
        }
    }
    return fFOV;
}




// match: 0x017881F0
void Sniper2_BulletCam_HitPhase_ExplosiveXRay::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);

    if (pxMainBlueprint)
    {

        m_fMaxXRayRadius = pxMainBlueprint->GetParameterAsFloat(0x701CF342, 0.0f);

        m_uMinDamagedBodyParts = pxMainBlueprint->GetParameterAsInt(0xF486D62D, 0);

        m_uMaxDamagedBodyParts = pxMainBlueprint->GetParameterAsInt(0xF486D53F, 0);

        m_fMaxDamageRadius = pxMainBlueprint->GetParameterAsFloat(0xD76FDF46, 0.0f);

        m_fDamageRadiusLag = pxMainBlueprint->GetParameterAsFloat(0xD723280F, 0.0f);

        m_fImpactCameraOffset = pxMainBlueprint->GetParameterAsFloat(0x72B5DBF8, 0.0f);

        m_fImpactFieldOfView = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(0x764C3927, fDEFAULT_FOV_DEG));

        m_uContainerAttachment = pxMainBlueprint->GetParameterAsHash(0x0E42D112, 0);

        m_uAttachmentMarker = pxMainBlueprint->GetParameterAsHash(0x8AF9F9E7, 0);
    }


    ASURA_ASSERTF(m_uMaxDamagedBodyParts <= uSNIPER2_MAX_DAMAGED_BODY_PARTS, "Maximum parts to damage too high, reducing to limit (%d).", uSNIPER2_MAX_DAMAGED_BODY_PARTS);

    ASURA_ASSERT(m_uMinDamagedBodyParts <= m_uMaxDamagedBodyParts, "Minimum parts to damage greater than maximum, reducing to match.");

    m_uMaxDamagedBodyParts = Asura_Maths::Min<unsigned int>(m_uMaxDamagedBodyParts, uSNIPER2_MAX_DAMAGED_BODY_PARTS);
    m_uMinDamagedBodyParts = Asura_Maths::Min<unsigned int>(m_uMinDamagedBodyParts, m_uMaxDamagedBodyParts);
}
// guess: ExplodablePartsSearchData: placed in the gap above its only user
// pdbx: 0x106DF, 20 bytes
struct ExplodablePartsSearchData {
    /* 0x0000 */ unsigned int m_uBlueprintID;
    /* 0x0004 */ Asura_Vector_3 m_xPosition;
    /* 0x0010 */ float m_fDistanceFromSource;
};
// match: 0x017884D0
void Sniper2_BulletCam_HitPhase_ExplosiveXRay::SetupBodyPartDamage()
{
    float fPostHitDuration = m_fDuration - m_fImpactTime;
    if (m_bUseXRay && (fPostHitDuration > fEPSILON) && (m_fMaxXRayRadius > fEPSILON))
    {
        const Sniper2_ClientEntity_Actor *pxVictim = Sniper2_ClientEntity_Actor::FindEntity(m_xOwner.GetCurrentVictimGuid());
        if (pxVictim)
        {
            unsigned int uNumPartsToDamage = Asura_Random::GetIntU(m_uMinDamagedBodyParts, m_uMaxDamagedBodyParts);
            int iNumberOfDamageableBodyParts = Asura_Blueprint_System::GetNumChildBlueprints(0xF6388455, 0x0585A9F5, false);
            Asura_PrimeSearch xSearch(iNumberOfDamageableBodyParts);
            float fMaxDistSquared = m_fMaxDamageRadius * m_fMaxDamageRadius;
            unsigned int uNumSelectedParts = 0;
            ExplodablePartsSearchData axSelectedParts[uSNIPER2_MAX_DAMAGED_BODY_PARTS];
            while ((uNumSelectedParts < uNumPartsToDamage) && !xSearch.Done())
            {
                int iEntry = xSearch.GetNext();
                const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetChildBlueprint(0xF6388455, 0x0585A9F5, false, iEntry);
                if (pxBP && (Asura_Blueprint_System::GetNumChildBlueprints(0xF6388455, pxBP->GetHashID(), false) == 0))
                {
                    Asura_OBB xOBB;
                    if (m_xOwner.FillDamagedBodyPartOBB(xOBB, *pxBP, *pxVictim))
                    {
                        Asura_Vector_3 xCentre(xOBB.GetCentre());
                        float fOffsetSquared = (xCentre - m_xImpactPosition).MagnitudeSquared();
                        if (fOffsetSquared <= fMaxDistSquared)
                        {
                            float fOffset = Asura_Maths::Sqrt(fOffsetSquared);
                            unsigned int uInsertionPoint = 0;
                            while ((uInsertionPoint < uNumSelectedParts) && (fOffset > axSelectedParts[uInsertionPoint].m_fDistanceFromSource))
                            {
                                uInsertionPoint++;
                            }
                            for (unsigned int u = uNumSelectedParts; u > uInsertionPoint; u--)
                            {
                                axSelectedParts[u] = axSelectedParts[u - 1];
                            }
                            axSelectedParts[uInsertionPoint].m_uBlueprintID = pxBP->GetHashID();
                            axSelectedParts[uInsertionPoint].m_xPosition = xCentre;
                            axSelectedParts[uInsertionPoint].m_fDistanceFromSource = fOffset;
                            uNumSelectedParts++;
                        }
                    }
                }
            }
            for (unsigned int u = 0; u < uNumSelectedParts; u++)
            {
                m_xOwner.AddBodyPartToDamage(axSelectedParts[u].m_uBlueprintID, axSelectedParts[u].m_xPosition);
                m_afBodyPartDamageTimes[u] = (axSelectedParts[u].m_fDistanceFromSource + m_fDamageRadiusLag) / m_fMaxXRayRadius * fPostHitDuration + m_fImpactTime;
            }
        }
        else
        {
            for (unsigned int u = 0; u < m_xOwner.GetNumDamagedBodyParts(); u++)
            {
                m_afBodyPartDamageTimes[u] = m_fImpactTime;
            }
        }
    }
    for (unsigned int u = 0; u < m_xOwner.GetNumCurrentVictimEffects(); u++)
    {
        m_afExternalDamageTimes[u] = m_fImpactTime;
    }
}






















// match: 0x01788BB0
Sniper2_BulletCam_HitPhase_MultipleKill::Sniper2_BulletCam_HitPhase_MultipleKill()
: m_uNumVictims(0)
, m_uCurrentVictim(0)
, m_fXRayFade(1.0f)
{
}
// match: 0x01788E40
void Sniper2_BulletCam_HitPhase_MultipleKill::BeginPhase()
{
    m_fImpactTime = m_axVictimDefinitions[0].m_fImpactTime;
    m_fExitTime = m_axVictimDefinitions[0].m_fExitTime;
    GenerateBulletPathThroughDamage();
    PARENT::BeginPhase();
    m_axVictimDefinitions[0].m_fExitTime = m_fExitTime;
    if (m_axVictimDefinitions[0].m_bLookAtBullet)
    {
        m_axVictimStates[0].m_xInitialCameraBasePos = m_xOwner.GetBulletPos();
    }
    else
    {
        m_axVictimStates[0].m_xInitialCameraBasePos = m_xOwner.GetCurrentSplineEndPos();
    }
    m_xBulletDirection = m_xOwner.GetBulletDirection();
}








// match: 0x01788F50
bool Sniper2_BulletCam_HitPhase_MultipleKill::Update(float &fRemainingTimeslice)
{
    if ((m_uCurrentVictim < m_uNumVictims - 1) && (m_fElapsedTime + fRemainingTimeslice > m_axVictimStates[m_uCurrentVictim + 1].m_fStartTime))
    {
        m_uCurrentVictim++;
        m_xOwner.UpdateCurrentVictim();
        m_fImpactTime = m_axVictimStates[m_uCurrentVictim].m_fStartTime + m_axVictimDefinitions[m_uCurrentVictim].m_fImpactTime;
        m_fExitTime = m_axVictimStates[m_uCurrentVictim].m_fStartTime + m_axVictimDefinitions[m_uCurrentVictim].m_fExitTime;
        m_bHandledImpact = false;
        m_uVictimPathIndex = m_xOwner.GetCurrentVictimPathIndex();
        Asura_Vector_3 xExitPos;
        if (!m_xOwner.GetVictimExitWoundPosition(m_uVictimPathIndex, xExitPos))
        {
            m_fExitPositionImpactOffset = 0.0f;
            m_fExitTime = m_fImpactTime;
            m_axVictimDefinitions[m_uCurrentVictim].m_fExitTime = m_axVictimDefinitions[m_uCurrentVictim].m_fImpactTime;
        }
        else
        {
            m_fExitPositionImpactOffset = (xExitPos - m_xOwner.GetCurrentSplineEndPos()).Magnitude();
        }
        if (m_axVictimDefinitions[m_uCurrentVictim].m_bInheritPreviousCamera && m_axVictimDefinitions[m_uCurrentVictim].m_bLookAtBullet)
        {
            m_axVictimStates[m_uCurrentVictim].m_xInitialCameraBasePos = m_axVictimStates[m_uCurrentVictim - 1].m_xInitialCameraBasePos;
        }
        else
        {
            if (m_axVictimDefinitions[m_uCurrentVictim].m_bLookAtBullet)
            {
                m_axVictimStates[m_uCurrentVictim].m_xInitialCameraBasePos = m_xOwner.GetBulletPos();
            }
            else
            {
                m_axVictimStates[m_uCurrentVictim].m_xInitialCameraBasePos = xExitPos;
            }
            if (m_bUseXRay)
            {
                m_xOwner.ShutdownXRay();
                m_bUseXRay = false;
            }
        }
    }
    if (m_uCurrentVictim != 0)
    {
        if (Asura_Timers::GetGameTimeScale() > 0.0f)
        {
            m_fXRayFade -= Asura_Timers::GetFrameTime();
            m_fXRayFade = Asura_Maths::Max<float>(m_fXRayFade, 0.0f);
        }
    }
    return PARENT::Update(fRemainingTimeslice);
}


















// match: 0x01789380
void Sniper2_BulletCam_HitPhase_MultipleKill::OnSplineChange()
{
    PARENT::OnSplineChange();


    if (m_uCurrentVictim == 0)
    {

        m_xFirstExitPosition = Sniper2_Tracking_Camera_Path::GetPosition(false, m_axVictimStates[0].m_fBulletFinalImpactOffset);
    }
}

// match: 0x01789420
void Sniper2_BulletCam_HitPhase_MultipleKill::UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri)
{
    bool bBulletVisible = m_xOwner.IsBulletVisible();
    float fBlockElapsed = m_fElapsedTime - m_axVictimStates[m_uCurrentVictim].m_fStartTime;
    if (!bBulletVisible)
    {
        xBulletPos = m_xOwner.GetBulletPos();
    }
    else if (fBlockElapsed < m_axVictimDefinitions[m_uCurrentVictim].m_fImpactTime)
    {
        float fEndDist = m_xOwner.GetTotalDist();
        if (m_axVictimDefinitions[m_uCurrentVictim].m_fImpactTime > fEPSILON)
        {
            float fDist = m_axVictimStates[m_uCurrentVictim].m_fBulletInitialImpactOffset * (1.0f - fBlockElapsed / m_axVictimDefinitions[m_uCurrentVictim].m_fImpactTime) + fEndDist;
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fDist);
        }
        else
        {
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fEndDist);
        }
    }
    else if (fBlockElapsed < m_axVictimDefinitions[m_uCurrentVictim].m_fExitTime)
    {
        float fInternalTime = m_axVictimDefinitions[m_uCurrentVictim].m_fExitTime - m_axVictimDefinitions[m_uCurrentVictim].m_fImpactTime;
        if (fInternalTime > fEPSILON)
        {
            float fInternalElapsed = fBlockElapsed - m_axVictimDefinitions[m_uCurrentVictim].m_fImpactTime;
            float fDist = fInternalElapsed / fInternalTime * m_fExitPositionImpactOffset;
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fDist);
        }
        else
        {
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, 0.0f);
        }
    }
    else
    {
        float fPostExitTime = m_axVictimDefinitions[m_uCurrentVictim].m_fDuration - m_axVictimDefinitions[m_uCurrentVictim].m_fExitTime;
        if (fPostExitTime > fEPSILON)
        {
            float fPostExitElapsed = fBlockElapsed - m_axVictimDefinitions[m_uCurrentVictim].m_fExitTime;
            float fDist = (m_axVictimStates[m_uCurrentVictim].m_fBulletFinalImpactOffset - m_fExitPositionImpactOffset) * (fPostExitElapsed / fPostExitTime) + m_fExitPositionImpactOffset;
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fDist);
        }
        else
        {
            xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, m_axVictimStates[m_uCurrentVictim].m_fBulletFinalImpactOffset);
        }
    }
    float fCurrentAngle = m_axVictimDefinitions[m_uCurrentVictim].m_fInitialAngleFromShot;
    float fCurrentOffset = m_axVictimDefinitions[m_uCurrentVictim].m_fInitialOffset;
    if (m_axVictimDefinitions[m_uCurrentVictim].m_fDuration > fEPSILON)
    {
        float fProportion = fBlockElapsed / m_axVictimDefinitions[m_uCurrentVictim].m_fDuration;
        fCurrentAngle += (m_axVictimDefinitions[m_uCurrentVictim].m_fFinalAngleFromShot - fCurrentAngle) * fProportion;
        fCurrentOffset += (m_axVictimDefinitions[m_uCurrentVictim].m_fFinalOffset - fCurrentOffset) * fProportion;
    }
    Asura_Matrix_3x3 xBulletMatrix;
    Asura_Maths::OrientationFromDirection(xBulletMatrix, m_xBulletDirection);
    float fSin, fCos;
    Asura_Maths::SinCos(fCurrentAngle, fSin, fCos);
    Asura_Vector_3 xBaseDir(fSin, 0.0f, fCos);
    xBaseDir = -xBaseDir * xBulletMatrix;
    Asura_Vector_3 xBasePos(m_axVictimStates[m_uCurrentVictim].m_xInitialCameraBasePos);
    if (m_axVictimDefinitions[m_uCurrentVictim].m_bTrackBulletMovement)
    {
        xBasePos = xBulletPos;
    }
    xCameraPos = xBasePos + xBaseDir * fCurrentOffset;
    Asura_Vector_3 xCamDir;
    if (m_axVictimDefinitions[m_uCurrentVictim].m_bLookAtBullet)
    {
        xCamDir = xBulletPos - xCameraPos;
    }
    else
    {
        xCamDir = m_axVictimStates[m_uCurrentVictim].m_xInitialCameraBasePos - xCameraPos;
    }
    Asura_Maths::OrientationFromDirection(xCameraOri, xCamDir);
}
































// match: 0x0178B7C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
static bool MultipleKillSingleStepMovementQuery(const Asura_Vector_3 &xLastCameraPosition, const Asura_Matrix_3x3 &xBulletMatrix, const Asura_Vector_3 &xBasePos, const Asura_OBB &xOBB, float fCurrentAngle, float fCurrentCamOffset, unsigned short usFlagsToIgnore, int iHandleToIgnore, Asura_Vector_3 &xCameraPos)
{
    float fSin, fCos;
    Asura_Maths::SinCos(fCurrentAngle, fSin, fCos);
    Asura_Vector_3 xBaseDir(fSin, 0.0f, fCos);

    xBaseDir = -xBaseDir * xBulletMatrix;

    xCameraPos = xBasePos + xBaseDir * fCurrentCamOffset;

    Asura_AVector3 xDisplacement(xCameraPos - xLastCameraPosition);



    Asura_Physics_MovementQuery xMoveQuery(Asura_AVector3(xLastCameraPosition), xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, usFlagsToIgnore, true, true, true, true, true, true, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetAllowCollisionsWithRenderMesh(true);
    xMoveQuery.SetHandleToIgnore(iHandleToIgnore);
    Asura_Physics_MovementQuery_Results xResults(xMoveQuery);

    Asura_AVector3 xAllowedDisplacement = xResults.GetAllowedDisplacement();

    return xAllowedDisplacement.ApproximatelyEquals(xDisplacement);
}

// match: 0x01789C60
bool Sniper2_BulletCam_HitPhase_MultipleKill::Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync)
{
    unsigned int auVictimNodes[MAX_VICTIMS];
    for (unsigned int u = uFirstRelevantNode + 1; (u <= uLastRelevantNode) && (m_uNumVictims < MAX_VICTIMS); u++)
    {
        if ((pxNodes[u].m_eType == Sniper2_BulletPathNode::HITENT) && (pxNodes[u].m_bBCFatalHit || (m_uNumVictims > 0)))
        {
            if (Sniper2_ClientEntity_PhysicalObject::FindEntity(pxNodes[u].m_uEntity, true))
            {
                auVictimNodes[m_uNumVictims] = u;
                m_uNumVictims++;
            }
        }
    }
    if (m_uNumVictims == 0)
    {
        return false;
    }
    m_fDuration = 0.0f;
    for (unsigned int u = 0; u < m_uNumVictims; u++)
    {
        m_axVictimStates[u].m_fStartTime = m_fDuration;
        m_fDuration += m_axVictimDefinitions[u].m_fDuration;
    }
    if (!PARENT::Validate(pxNodes, uFirstRelevantNode, uLastRelevantNode, bMPSync))
    {
        return false;
    }
    bool bFirstCamStartsRightOfLine = (m_axVictimDefinitions[0].m_fInitialAngleFromShot < 0.0f) || ((m_axVictimDefinitions[0].m_fInitialAngleFromShot == 0.0f) && (m_axVictimDefinitions[0].m_fFinalAngleFromShot < 0.0f));
    if (m_xOwner.GetImpactCamIsRightOfLine() != bFirstCamStartsRightOfLine)
    {
        for (unsigned int u = 0; u < MAX_VICTIMS; u++)
        {
            m_axVictimDefinitions[u].m_fInitialAngleFromShot = -m_axVictimDefinitions[u].m_fInitialAngleFromShot;
            m_axVictimDefinitions[u].m_fFinalAngleFromShot = -m_axVictimDefinitions[u].m_fFinalAngleFromShot;
        }
    }
    m_axVictimStates[0].m_fBulletInitialImpactOffset = m_fBulletInitialImpactOffset;
    m_axVictimStates[0].m_fBulletFinalImpactOffset = m_fBulletFinalImpactOffset;
    float fDefinedOffsetDist = m_fBulletFinalImpactOffset - m_fBulletInitialImpactOffset;
    for (unsigned int u = 1; u < m_uNumVictims; u++)
    {
        float fOffset = (pxNodes[auVictimNodes[u]].m_xPos - pxNodes[auVictimNodes[u - 1]].m_xPos).Magnitude();
        if (fOffset < fDefinedOffsetDist)
        {
            float fPrevProportion = m_axVictimStates[u - 1].m_fBulletFinalImpactOffset / fDefinedOffsetDist;
            m_axVictimStates[u - 1].m_fBulletFinalImpactOffset = fPrevProportion * fOffset;
            m_axVictimStates[u].m_fBulletInitialImpactOffset = m_axVictimStates[u - 1].m_fBulletFinalImpactOffset - fOffset;
        }
        else
        {
            m_axVictimStates[u].m_fBulletInitialImpactOffset = m_axVictimStates[u - 1].m_fBulletFinalImpactOffset - fOffset;
        }
        m_axVictimStates[u].m_fBulletFinalImpactOffset = m_fBulletFinalImpactOffset;
        if ((m_axVictimStates[u].m_fBulletInitialImpactOffset >= -fEPSILON) || (m_axVictimStates[u].m_fBulletFinalImpactOffset <= fEPSILON))
        {
            return false;
        }
    }
    Asura_Vector_3 xFullDir = pxNodes[uLastRelevantNode].m_xPos - pxNodes[uFirstRelevantNode].m_xPos;
    xFullDir.Normalise();
    Asura_Matrix_3x3 xBulletMatrix;
    Asura_Maths::OrientationFromDirection(xBulletMatrix, xFullDir);
    Asura_OBB xOBB(dbg_fCameraRadius);
    unsigned short usFlagsToIgnore = 2;
    unsigned int uLastVictimPathSet = m_uNumVictims;
    float fSplineDistance = 0.0f;
    Asura_Vector_3 xDir;
    Asura_Spline<Asura_Vector_3> xSpline;
    for (unsigned int u = 0; u < m_uNumVictims; u++)
    {
        if (m_axVictimDefinitions[u].m_bTrackBulletMovement)
        {
            Asura_Vector_3 xTargetPos(pxNodes[auVictimNodes[u]].m_xPos);
            if (uLastVictimPathSet != u)
            {
                unsigned int uFirstNode = (u == 0) ? uFirstRelevantNode : auVictimNodes[u - 1];
                fSplineDistance = SetupTemporaryTrackingPath(pxNodes, uFirstNode, auVictimNodes[u], xDir, xSpline);
                uLastVictimPathSet = u;
            }
            Asura_Vector_3 xFirstBulletPosition = Sniper2_Tracking_Camera_Path::GetPosition(false, fSplineDistance + m_axVictimStates[u].m_fBulletInitialImpactOffset);
            float fSin, fCos;
            Asura_Maths::SinCos(m_axVictimDefinitions[u].m_fInitialAngleFromShot, fSin, fCos);
            Asura_Vector_3 xInitialBaseDir(fSin, 0.0f, fCos);
            xInitialBaseDir = -xInitialBaseDir * xBulletMatrix;
            Asura_Vector_3 xLastCameraPosition = xFirstBulletPosition + xInitialBaseDir * m_axVictimDefinitions[u].m_fInitialOffset;
            bool bFailed = false;
            Asura_Vector_3 xTestDir = xTargetPos - xLastCameraPosition;
            float fTestDistance = xTestDir.Normalise();
            Asura_LOS_InputData xInput(xLastCameraPosition, xTestDir, pxNodes[auVictimNodes[u]].m_uEntity, fTestDistance, false);
            const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
            bFailed = pxOutput->m_bHitEnvironment || (pxOutput->m_uHitEntity != 0);
            xInput.m_xOrigin = xTargetPos;
            xInput.m_xDirection = -xTestDir;
            pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
            bFailed |= pxOutput->m_bHitEnvironment || (pxOutput->m_uHitEntity != 0);
            const Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxNodes[auVictimNodes[u]].m_uEntity, true);
            int iHandleToIgnore = pxVictim ? pxVictim->GetPhysicsObjectHandle() : -1;
            if (iHandleToIgnore == -1)
            {
                const Sniper2_ServerEntity_PhysicalObject *pxServerVictim = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxNodes[auVictimNodes[u]].m_uEntity);
                iHandleToIgnore = pxServerVictim ? pxServerVictim->GetPhysicsObjectHandle() : -1;
            }
            Asura_Vector_3 xBulletPos;
            Asura_Vector_3 xCameraPos;
            float fAngleChange = m_axVictimDefinitions[u].m_fFinalAngleFromShot - m_axVictimDefinitions[u].m_fInitialAngleFromShot;
            float fOffsetChange = m_axVictimDefinitions[u].m_fFinalOffset - m_axVictimDefinitions[u].m_fInitialOffset;
            float fTotalDistance = m_axVictimStates[u].m_fBulletFinalImpactOffset - m_axVictimStates[u].m_fBulletInitialImpactOffset;
            float fStep = fTotalDistance * dbg_fChasePathMovementQueryProportionalStep;
            float fTimeStep = fStep / -m_axVictimStates[u].m_fBulletInitialImpactOffset * m_axVictimDefinitions[u].m_fImpactTime;
            float fCurrentOffset = fStep;
            float fCurrentTime = fTimeStep;
            while (!bFailed && (fCurrentOffset < -m_axVictimStates[u].m_fBulletInitialImpactOffset))
            {
                xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fSplineDistance + m_axVictimStates[u].m_fBulletInitialImpactOffset + fCurrentOffset);
                float fTimeProportion = (m_axVictimDefinitions[u].m_fDuration > fEPSILON) ? fCurrentTime / m_axVictimDefinitions[u].m_fDuration : 0.0f;
                float fCurrentAngle = m_axVictimDefinitions[u].m_fInitialAngleFromShot + fAngleChange * fTimeProportion;
                float fCurrentCamOffset = m_axVictimDefinitions[u].m_fInitialOffset + fOffsetChange * fTimeProportion;
                bFailed |= !MultipleKillSingleStepMovementQuery(xLastCameraPosition, xBulletMatrix, xBulletPos, xOBB, fCurrentAngle, fCurrentCamOffset, usFlagsToIgnore, iHandleToIgnore, xCameraPos);
                fCurrentOffset += fStep;
                fCurrentTime += fTimeStep;
                xLastCameraPosition = xCameraPos;
            }
            xBulletPos = pxNodes[auVictimNodes[u]].m_xPos;
            float fImpactProportion = (m_axVictimDefinitions[u].m_fDuration > fEPSILON) ? m_axVictimDefinitions[u].m_fImpactTime / m_axVictimDefinitions[u].m_fDuration : 0.0f;
            float fAngle = m_axVictimDefinitions[u].m_fInitialAngleFromShot + fAngleChange * fImpactProportion;
            float fCamOffset = m_axVictimDefinitions[u].m_fInitialOffset + fOffsetChange * fImpactProportion;
            bFailed |= !MultipleKillSingleStepMovementQuery(xLastCameraPosition, xBulletMatrix, xBulletPos, xOBB, fAngle, fCamOffset, usFlagsToIgnore, iHandleToIgnore, xCameraPos);
            xLastCameraPosition = xCameraPos;
            unsigned int uLastNode = (u == m_uNumVictims - 1) ? uLastRelevantNode : auVictimNodes[u + 1];
            if (uLastNode == auVictimNodes[u])
            { // RULE-EXCEPTION: R17, the target jumps over the else from an empty then-branch
                // The bullet stops in this victim, there is no path after the impact to test.
            }
            else
            {
                fSplineDistance = SetupTemporaryTrackingPath(pxNodes, auVictimNodes[u], uLastNode, xDir, xSpline);
                uLastVictimPathSet = u + 1;
                float fPostHitTime = m_axVictimDefinitions[u].m_fDuration - m_axVictimDefinitions[u].m_fImpactTime;
                if (fPostHitTime > fEPSILON)
                {
                    fCurrentTime = (fCurrentOffset + m_axVictimStates[u].m_fBulletInitialImpactOffset) / m_axVictimStates[u].m_fBulletFinalImpactOffset * fPostHitTime;
                    fTimeStep = fStep / m_axVictimStates[u].m_fBulletFinalImpactOffset * fPostHitTime;
                }
                else
                {
                    fCurrentTime = m_axVictimDefinitions[u].m_fDuration;
                }
                while (!bFailed && (fCurrentOffset < -m_axVictimStates[u].m_fBulletInitialImpactOffset))
                {
                    xBulletPos = Sniper2_Tracking_Camera_Path::GetPosition(false, fCurrentOffset);
                    float fTimeProportion = (m_axVictimDefinitions[u].m_fDuration > fEPSILON) ? fCurrentTime / m_axVictimDefinitions[u].m_fDuration : 0.0f;
                    float fCurrentAngle = m_axVictimDefinitions[u].m_fInitialAngleFromShot + fAngleChange * fTimeProportion;
                    float fCurrentCamOffset = m_axVictimDefinitions[u].m_fInitialOffset + fOffsetChange * fTimeProportion;
                    bFailed |= !MultipleKillSingleStepMovementQuery(xLastCameraPosition, xBulletMatrix, xBulletPos, xOBB, fCurrentAngle, fCurrentCamOffset, usFlagsToIgnore, iHandleToIgnore, xCameraPos);
                    fCurrentOffset += fStep;
                    fCurrentTime += fTimeStep;
                    xLastCameraPosition = xCameraPos;
                }
            }
            if (bFailed)
            {
                m_axVictimDefinitions[u].m_bTrackBulletMovement = false;
                m_axVictimDefinitions[u].m_bInheritPreviousCamera = false;
            }
        }
    }
    for (unsigned int u = 0; u < m_uNumVictims; u++)
    {
        if (!m_axVictimDefinitions[u].m_bTrackBulletMovement)
        {
            float fSin, fCos;
            Asura_Maths::SinCos(m_axVictimDefinitions[u].m_fInitialAngleFromShot, fSin, fCos);
            Asura_Vector_3 xInitialBaseDir(fSin, 0.0f, fCos);
            xInitialBaseDir = -xInitialBaseDir * xBulletMatrix;
            float fRotationRange = m_axVictimDefinitions[u].m_fFinalAngleFromShot - m_axVictimDefinitions[u].m_fInitialAngleFromShot;
            bool bClockwiseRotation = fRotationRange > 0.0f;
            Sniper2_Rotating_Camera_Analyser::Analyse(pxNodes[auVictimNodes[u]].m_xPos, xInitialBaseDir, Asura_Maths::Abs(fRotationRange), m_axVictimDefinitions[u].m_fInitialOffset, m_axVictimDefinitions[u].m_fFinalOffset, pxNodes[auVictimNodes[u]].m_uEntity, bClockwiseRotation, !bClockwiseRotation);
            const Sniper2_Rotating_Camera_Range *pxBestRange = Sniper2_Rotating_Camera_Analyser::GetGreatestValidRange();
            if (!pxBestRange)
            {
                Sniper2_Rotating_Camera_Analyser::Shutdown();
                return false;
            }
            m_axVictimDefinitions[u].m_fFinalAngleFromShot = m_axVictimDefinitions[u].m_fInitialAngleFromShot + pxBestRange->m_fAngleEnd;
            m_axVictimDefinitions[u].m_fInitialAngleFromShot += pxBestRange->m_fAngleStart;
            if (Asura_Maths::Abs(fRotationRange) > fEPSILON)
            {
                float fOffsetDifference = m_axVictimDefinitions[u].m_fFinalOffset - m_axVictimDefinitions[u].m_fInitialOffset;
                float fProportion = pxBestRange->m_fAngleEnd / fRotationRange;
                m_axVictimDefinitions[u].m_fFinalOffset = m_axVictimDefinitions[u].m_fInitialOffset + fOffsetDifference * fProportion;
                fProportion = pxBestRange->m_fAngleStart / fRotationRange;
                m_axVictimDefinitions[u].m_fInitialOffset = m_axVictimDefinitions[u].m_fInitialOffset + fOffsetDifference * fProportion;
            }
            Sniper2_Rotating_Camera_Analyser::Shutdown();
        }
    }
    return true;
}
















































































































// match: 0x0178BAD0
void Sniper2_BulletCam_HitPhase_MultipleKill::GetXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const
{
    xOri = m_xOwner.GetBulletOriMatrix();
    fRadius = dbg_fDefaultXRayRadius * m_fXRayFade;
    if ((m_uCurrentVictim != 0) || (m_fElapsedTime >= m_fExitTime))
    {
        xPos = m_xFirstExitPosition;
    }
    else
    {
        xPos = m_xOwner.GetBulletPos();
    }
}

// match: 0x0178BBB0
void Sniper2_BulletCam_HitPhase_MultipleKill::GetInnerXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const
{
    xOri = m_xOwner.GetBulletOriMatrix();
    if (m_xOwner.GetNumDamagedBodyParts() == 0)
    {
        xPos = m_xOwner.GetBulletPos();
        fRadius = 0.0f;
    }
    else
    {
        xPos = m_xOwner.GetDamagedBodyPartCentre(0);
        if (m_uCurrentVictim != 0)
        {
            fRadius = dbg_fDefaultInnerXRayRadius;
        }
        else
        {
            float fInternalTime = m_fExitTime - m_fImpactTime;
            if ((fInternalTime < fEPSILON) || (m_fElapsedTime <= m_fImpactTime))
            {
                fRadius = 0.0f;
            }
            else
            {
                float fInternalElapsed = m_fElapsedTime - m_fImpactTime;
                float fInternalFadeEnd = fInternalTime * dbg_fDefaultInnerXRayExpandTimeProportion;
                if (fInternalElapsed >= fInternalFadeEnd)
                {
                    fRadius = dbg_fDefaultInnerXRayRadius;
                }
                else
                {
                    fRadius = fInternalElapsed / fInternalFadeEnd * dbg_fDefaultInnerXRayRadius;
                }
            }
        }
    }
    fRadius *= m_fXRayFade;
}


// match: 0x0178BD90
bool Sniper2_BulletCam_HitPhase_MultipleKill::GetXRayOriginLocked() const
{
    return (m_uCurrentVictim != 0) || (m_fElapsedTime >= m_fImpactTime);
}
// match: 0x0178BE10
float Sniper2_BulletCam_HitPhase_MultipleKill::GetGameTimeScale() const
{
    float fBlockElapsed = m_fElapsedTime - m_axVictimStates[m_uCurrentVictim].m_fStartTime;
    if (fBlockElapsed < m_axVictimDefinitions[m_uCurrentVictim].m_fImpactTime)
    {
        return m_axVictimDefinitions[m_uCurrentVictim].m_fPreHitTimeScale;
    }
    else if (fBlockElapsed < m_axVictimDefinitions[m_uCurrentVictim].m_fExitTime)
    {
        return m_axVictimDefinitions[m_uCurrentVictim].m_fInternalTimeScale;
    }
    else
    {
        return m_axVictimDefinitions[m_uCurrentVictim].m_fPostExitTimeScale;
    }
}

// match: 0x0178BF20
float Sniper2_BulletCam_HitPhase_MultipleKill::GetFieldOfView() const
{

    float fBlockElapsed = m_fElapsedTime - m_axVictimStates[m_uCurrentVictim].m_fStartTime;
    float fProportion = fBlockElapsed / m_axVictimDefinitions[m_uCurrentVictim].m_fDuration;

    float fFOVChange = m_axVictimDefinitions[m_uCurrentVictim].m_fFinalFOV - m_axVictimDefinitions[m_uCurrentVictim].m_fInitialFOV;

    return m_axVictimDefinitions[m_uCurrentVictim].m_fInitialFOV + fFOVChange * fProportion;
}
// match: 0x0178C020
void Sniper2_BulletCam_HitPhase_MultipleKill::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);
    if (pxMainBlueprint)
    {
        for (unsigned int u = 0; u < MAX_VICTIMS; u++)
        {
            char acBuffer[4];
            Asura_PrintfToBfr(acBuffer, "%02d.", 4, true, u + 1);
            unsigned int uBase = Asura_ConcatenateHashID(0x1AF592A6, acBuffer);
            m_axVictimDefinitions[u].m_bInheritPreviousCamera = pxMainBlueprint->GetParameterAsBool(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA), u > 0);
            m_axVictimDefinitions[u].m_bInheritPreviousTimeScale = pxMainBlueprint->GetParameterAsBool(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE), u > 0);
            m_axVictimDefinitions[u].m_bInheritPreviousDuration = pxMainBlueprint->GetParameterAsBool(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION), u > 0);
            if ((u > 0) && m_axVictimDefinitions[u].m_bInheritPreviousCamera)
            {
                m_axVictimDefinitions[u].m_fInitialAngleFromShot = m_axVictimDefinitions[u - 1].m_fFinalAngleFromShot;
                m_axVictimDefinitions[u].m_fFinalAngleFromShot = m_axVictimDefinitions[u - 1].m_fFinalAngleFromShot;
                m_axVictimDefinitions[u].m_fInitialOffset = m_axVictimDefinitions[u - 1].m_fFinalOffset;
                m_axVictimDefinitions[u].m_fFinalOffset = m_axVictimDefinitions[u - 1].m_fFinalOffset;
                m_axVictimDefinitions[u].m_fInitialFOV = m_axVictimDefinitions[u - 1].m_fFinalFOV;
                m_axVictimDefinitions[u].m_fFinalFOV = m_axVictimDefinitions[u - 1].m_fFinalFOV;
                m_axVictimDefinitions[u].m_bLookAtBullet = m_axVictimDefinitions[u - 1].m_bLookAtBullet;
                m_axVictimDefinitions[u].m_bTrackBulletMovement = m_axVictimDefinitions[u - 1].m_bTrackBulletMovement;
            }
            else
            {
                m_axVictimDefinitions[u].m_fInitialAngleFromShot = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL), 0.0f));
                m_axVictimDefinitions[u].m_fFinalAngleFromShot = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL), 0.0f));
                m_axVictimDefinitions[u].m_fInitialOffset = pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL), 0.0f);
                m_axVictimDefinitions[u].m_fFinalOffset = pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL), 0.0f);
                m_axVictimDefinitions[u].m_fInitialFOV = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL), fDEFAULT_FOV_DEG));
                m_axVictimDefinitions[u].m_fFinalFOV = Asura_Maths::DegToRad(pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL), fDEFAULT_FOV_DEG));
                m_axVictimDefinitions[u].m_bLookAtBullet = pxMainBlueprint->GetParameterAsBool(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET), true);
                m_axVictimDefinitions[u].m_bTrackBulletMovement = pxMainBlueprint->GetParameterAsBool(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET), true);
            }
            if ((u > 0) && m_axVictimDefinitions[u].m_bInheritPreviousTimeScale)
            {
                m_axVictimDefinitions[u].m_fPreHitTimeScale = m_axVictimDefinitions[u - 1].m_fPreHitTimeScale;
                m_axVictimDefinitions[u].m_fInternalTimeScale = m_axVictimDefinitions[u - 1].m_fInternalTimeScale;
                m_axVictimDefinitions[u].m_fPostExitTimeScale = m_axVictimDefinitions[u - 1].m_fPostExitTimeScale;
            }
            else
            {
                m_axVictimDefinitions[u].m_fPreHitTimeScale = pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT), 0.0f);
                m_axVictimDefinitions[u].m_fInternalTimeScale = pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL), 0.0f);
                m_axVictimDefinitions[u].m_fPostExitTimeScale = pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT), 0.0f);
            }
            if ((u > 0) && m_axVictimDefinitions[u].m_bInheritPreviousDuration)
            {
                m_axVictimDefinitions[u].m_fDuration = m_axVictimDefinitions[u - 1].m_fDuration;
                m_axVictimDefinitions[u].m_fImpactTime = m_axVictimDefinitions[u - 1].m_fImpactTime;
                m_axVictimDefinitions[u].m_fExitTime = m_axVictimDefinitions[u - 1].m_fExitTime;
            }
            else
            {
                m_axVictimDefinitions[u].m_fDuration = pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION), 0.0f);
                m_axVictimDefinitions[u].m_fImpactTime = pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME), 0.0f);
                m_axVictimDefinitions[u].m_fExitTime = pxMainBlueprint->GetParameterAsFloat(Asura_ConcatenateHashID(uBase, szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME), 0.0f);
            }
        }
    }
}




































// match: 0x0178C880
Sniper2_BulletCam_HitPhase_Cutscene::Sniper2_BulletCam_HitPhase_Cutscene()
: m_uCutsceneHash(0)
, m_uCutsceneController(ASURA_GUID_UNREGISTERED)
{
}
// match: 0x0178CA50
void Sniper2_BulletCam_HitPhase_Cutscene::BeginPhase()
{

    Sniper2_BulletCam_Phase::BeginPhase();


    if (m_uCutsceneController != ASURA_GUID_UNREGISTERED)
    {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ACTIVATE, 0, 0, NULL);
        if (pxMessage)
        {
            pxMessage->To = m_uCutsceneController;
            pxMessage->From = ASURA_GUID_UNREGISTERED;
            pxMessage->UseGuaranteedDelivery();

            Asura_Network::Send(pxMessage, true, true);
        }
    }
}
// match: 0x0178CB10
bool Sniper2_BulletCam_HitPhase_Cutscene::Update(float &fRemainingTimeslice)
{

    return Sniper2_BulletCam_Phase::Update(fRemainingTimeslice);
}

// match: 0x0178CB70
void Sniper2_BulletCam_HitPhase_Cutscene::UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri)
{
    xBulletPos = m_xOwner.GetBulletPos();
    xCameraPos = m_xOwner.GetCameraPosition();
    xCameraOri = m_xOwner.GetCameraOrientation();
}

// match: 0x0178CC10
bool Sniper2_BulletCam_HitPhase_Cutscene::Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync)
{
    if (!PARENT::Validate(pxNodes, uFirstRelevantNode, uLastRelevantNode, bMPSync))
    {
        return false;
    }
    Asura_Hashed_List_ConstIt<Asura_ServerEntity_CutsceneController> xIt(Asura_ServerEntity_CutsceneController::GetList(), true);
    while (!xIt.Done())
    {
        const Asura_ServerEntity_CutsceneController *pxCurrent = xIt.GetCurrent();
        xIt.Next();
        if (pxCurrent && pxCurrent->GetCutsceneName() && (pxCurrent->GetCutsceneName()->GetHash() == m_uCutsceneHash))
        {
            m_uCutsceneController = pxCurrent->GetGuid();
            const Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCutsceneByHash(m_uCutsceneHash);
            return pxCutscene && pxCutscene->ControlsCamera();
        }
    }
    return !Sniper2_Settings::GetIsServer() && bMPSync;
}











// match: 0x0178CE30
void Sniper2_BulletCam_HitPhase_Cutscene::InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint)
{
    PARENT::InitialiseFromMainBlueprint(pxMainBlueprint);
    if (pxMainBlueprint)
    {
        m_uCutsceneHash = pxMainBlueprint->GetParameterAsHash(0x1E9F5515, 0);
    }
}
