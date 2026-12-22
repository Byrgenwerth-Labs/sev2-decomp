#include "Camera/Sniper2_BulletCam_Phase.h"
#include "Animation/Asura_Animation.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PC_VectorMaths.h"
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
#include "Cutscene/Asura_Cutscene_System.h"
#include "Entity/Cutscene/Asura_ServerEntity_CutsceneController.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Network/Sniper2_Player.h"

static float dbg_fCameraRadius = 0.08f; // data: 0x01A3A260
static float dbg_fDefaultXRayRadius = 0.2f; // data: 0x01A3A264
static float dbg_fDefaultInnerXRayRadius = 0.15f; // data: 0x01A3A268
static float dbg_fDefaultInnerXRayExpandTimeProportion = 0.3f; // data: 0x01A3A26C
static float dbg_fChasePathMovementQueryProportionalStep = 0.05f; // data: 0x01A3A270

const float fEPSILON = 1.0e-5f;
const float fDEFAULT_FOV_DEG = 46.7f;













static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_StartPhase_ViewFirer> g_xAsura_AbstractClassFactory_Registration47; // data: 0x01E682BC
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_TravelPhase_Chase> g_xAsura_AbstractClassFactory_Registration48; // data: 0x01E682C0
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_TravelPhase_ViewBoth> g_xAsura_AbstractClassFactory_Registration49; // data: 0x01E682C4
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_HitPhase_CircleImpact> g_xAsura_AbstractClassFactory_Registration50; // data: 0x01E682C8
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_HitPhase_ExplosiveXRay> g_xAsura_AbstractClassFactory_Registration51; // data: 0x01E682CC
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_HitPhase_MultipleKill> g_xAsura_AbstractClassFactory_Registration52; // data: 0x01E682D0
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_BulletCam_HitPhase_Cutscene> g_xAsura_AbstractClassFactory_Registration53; // data: 0x01E682D4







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
void Sniper2_BulletCam_HitPhase::GenerateBulletPathThroughDamage()
{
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
