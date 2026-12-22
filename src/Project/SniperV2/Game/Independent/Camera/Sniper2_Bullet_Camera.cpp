









#include "Camera/Sniper2_Bullet_Camera.h"
#include "Animation/Asura_Animation.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Sniper2_Animation_ProjectData.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Sniper2_BulletCam_Phase.h"
#include "Camera/Sniper2_Rotating_Camera_Analyser.h"
#include "Camera/Sniper2_Tracking_Camera_Path.h"
#include "Core/Sniper2_Game_Core.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/Sniper2_Messages.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "Network/Sniper2_Message_Compression.h"
#include "Shakes/Asura_Shake_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Sniper2_SkinEffect.h"
#include "SpecialFX/Sniper2_CollisionFX_System.h"
#include "SpecialFX/Sniper2_MeshRenderEffect_XRay.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Teleport/Asura_Teleport_Messages.h"
#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Core/Asura_Spline.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Maths.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_DebugText.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "FSFX/Asura_FSFX_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Sniper2_AmmoStore.h"
#include "Network/Sniper2_Player.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
const float fSNIPER2_BULLETCAM_MIN_TIMESCALE = 1.0e-5f;
// data: 0x01E68210
static bool dvs_bProjectRenderPFXEnabled = false;
// data: 0x01A3A160
static bool dvs_bProjectRenderPFXUseFullBB = true;
// data: 0x01E68211
static bool dvs_bDisableAllFSFX = false;
// data: 0x01A3A161
static bool dvs_bUseNewFX = true;
// data: 0x01E68212
static bool dvs_bRenderLastSequence = false;
// data: 0x01E68213
static bool dvs_bRenderLastRotatingCameraAnalysis = false;
// data: 0x01E68214
static bool dvs_bUseForcedSequence = false;
// data: 0x01E68238
static float dbg_fBulletCamRotationAngle = Pi * 2.0f;
// data: 0x01E6823C
Asura_Plane Sniper2_Bullet_Camera::s_xVictimPlane;
Asura_Plane Sniper2_Bullet_Camera::s_xCameraPlane;
// data: 0x01A3A164
float Sniper2_Bullet_Camera::s_fBulletCamTimeScale = 1.0f;
// data: 0x01A3A168
static unsigned int dvs_uLastVictimGuid = 999;
// data: 0x01A3A16C
static unsigned int dvs_uLastSequenceIndex = 1;
// data: 0x01A3A170
static unsigned int dvs_uLastStartIndex = 1;
// data: 0x01A3A174
static unsigned int dvs_uLastTravelIndex = 1;
// data: 0x01A3A178
static unsigned int dvs_uLastHitIndex = 1;
// data: 0x01A3A17C
static unsigned int dvs_uForceSequenceIndex = 1;
// data: 0x01A3A180
static unsigned int dvs_uForceStartIndex = 1;
// data: 0x01A3A184
static unsigned int dvs_uForceTravelIndex = 1;
// data: 0x01A3A188
static unsigned int dvs_uForceHitIndex = 1;
// data: 0x01A3A18C
static float dvs_fRetryScoreAdjustment = 0.5f;
// data: 0x01A3A190
static unsigned int dbg_uBulletCamSyncBitPackerBufferSize = 1024;
// data: 0x01A3A194
static float dbg_fComplexEffectMinDistance = 45.0f;
// data: 0x01A3A198
static float dbg_fTumbleProportionOfSpinRate = -0.8f;
// data: 0x01A3A19C
static float dbg_fTumbleTiltProportion = 0.85f;

// match: 0x0176E440
void Sniper2_Msg_SynchronisedBulletCam::Send(const Sniper2_SynchronisedBulletCam_Data &xData, const unsigned int uFromGuid)
{
    Sniper2_Msg_SynchronisedBulletCam xMessageInstance(NULL);
    bool bPackedSuccessfully = xMessageInstance.Pack(xData);

    if (!bPackedSuccessfully)



    {
        return;
    }


    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_SYNCHRONISED_BULLETCAM, xMessageInstance.GetPackedDataSize(), 0, xMessageInstance.GetPackedData());

    if (pxMessage == NULL)
    {
        ASURA_ASSERT(false, "Failed to create network message");
        return;
    }

    pxMessage->SetFromGuid(uFromGuid);
    pxMessage->SetToGuid(0);
    pxMessage->UseGuaranteedDelivery();
    Asura_Network::Send(pxMessage, true, true);
}
// match: 0x0176E630
void Sniper2_Msg_SynchronisedBulletCam::Receive(Sniper2_SynchronisedBulletCam_Data &xData, const void *pData)
{
    Sniper2_Msg_SynchronisedBulletCam xMessageInstance(pData);
    xMessageInstance.Unpack(xData);
}





// match: 0x0176E6E0
Sniper2_Msg_SynchronisedBulletCam::Sniper2_Msg_SynchronisedBulletCam(const void *pData)
    : m_xBitPacker(dbg_uBulletCamSyncBitPackerBufferSize), m_xBitUnpacker(pData, dbg_uBulletCamSyncBitPackerBufferSize)
{
}


// match: 0x0176E760
bool Sniper2_Msg_SynchronisedBulletCam::Pack(const Sniper2_SynchronisedBulletCam_Data &xData)
{
    Sniper2_Compression::PackGuid(m_xBitPacker, xData.m_uFirerGuid);

    Sniper2_Compression::PackUIntBits(m_xBitPacker, xData.m_uNumPaths, 5);
    for (unsigned int u = 0; u < xData.m_uNumPaths; u++)
    {
        Sniper2_Compression::PackBulletPath(m_xBitPacker, xData.m_axPaths[u]);
    }

    if (m_xBitPacker.HasOverflowed()) { return false; }

    Sniper2_Compression::PackFloat(m_xBitPacker, xData.m_fScore);

    Sniper2_Compression::PackHashID(m_xBitPacker, xData.m_uVictimBCBlueprintHash);

    Sniper2_Compression::PackUIntBits(m_xBitPacker, xData.m_uSequenceBlueprintIndex, 6);

    Sniper2_Compression::PackUIntBits(m_xBitPacker, xData.m_uStartupPhaseBlueprintIndex, 6);

    Sniper2_Compression::PackUIntBits(m_xBitPacker, xData.m_uTravelPhaseBlueprintIndex, 6);

    Sniper2_Compression::PackUIntBits(m_xBitPacker, xData.m_uHitPhaseBlueprintIndex, 6);
    Sniper2_Compression::PackBool(m_xBitPacker, xData.m_bDropFirstPhase);

    Sniper2_Compression::PackUIntBits(m_xBitPacker, xData.m_uNumDamagedBodyParts, 4);
    for (unsigned int u = 0; u < xData.m_uNumDamagedBodyParts; u++)
    {
        Sniper2_Compression::PackHashID(m_xBitPacker, xData.m_auBPDBlueprints[u]);
    }

    if (m_xBitPacker.HasOverflowed()) { return false; }

    Sniper2_Compression::PackUIntBits(m_xBitPacker, xData.m_uNumStoredAnimStatuses, 3);
    for (unsigned int u = 0; u < xData.m_uNumStoredAnimStatuses; u++)
    {
        bool bSuccess = xData.m_axActorKillAnimationStatuses[u].Pack(m_xBitPacker);

        if (!bSuccess) { return false; }
    }

    return true;
}
// match: 0x0176EA10
void Sniper2_Msg_SynchronisedBulletCam::Unpack(Sniper2_SynchronisedBulletCam_Data &xData)
{
    Sniper2_Compression::UnpackGuid(m_xBitUnpacker, xData.m_uFirerGuid);

    Sniper2_Compression::UnpackUIntBits(m_xBitUnpacker, xData.m_uNumPaths, 5);
    for (unsigned int u = 0; u < xData.m_uNumPaths; u++)
    {
        Sniper2_Compression::UnpackBulletPath(m_xBitUnpacker, xData.m_axPaths[u]);
    }

    Sniper2_Compression::UnpackFloat(m_xBitUnpacker, xData.m_fScore);

    Sniper2_Compression::UnpackHashID(m_xBitUnpacker, xData.m_uVictimBCBlueprintHash);

    Sniper2_Compression::UnpackUIntBits(m_xBitUnpacker, xData.m_uSequenceBlueprintIndex, 6);

    Sniper2_Compression::UnpackUIntBits(m_xBitUnpacker, xData.m_uStartupPhaseBlueprintIndex, 6);

    Sniper2_Compression::UnpackUIntBits(m_xBitUnpacker, xData.m_uTravelPhaseBlueprintIndex, 6);

    Sniper2_Compression::UnpackUIntBits(m_xBitUnpacker, xData.m_uHitPhaseBlueprintIndex, 6);
    Sniper2_Compression::UnpackBool(m_xBitUnpacker, xData.m_bDropFirstPhase);

    Sniper2_Compression::UnpackUIntBits(m_xBitUnpacker, xData.m_uNumDamagedBodyParts, 4);
    for (unsigned int u = 0; u < xData.m_uNumDamagedBodyParts; u++)
    {
        Sniper2_Compression::UnpackHashID(m_xBitUnpacker, xData.m_auBPDBlueprints[u]);
    }

    Sniper2_Compression::UnpackUIntBits(m_xBitUnpacker, xData.m_uNumStoredAnimStatuses, 3);
    for (unsigned int u = 0; u < xData.m_uNumStoredAnimStatuses; u++)
    {
        xData.m_axActorKillAnimationStatuses[u].Unpack(m_xBitUnpacker);
    }
}
// match: 0x0176ECA0
unsigned int Sniper2_Msg_SynchronisedBulletCam::GetPackedDataSize() const
{
    unsigned int uLen;
    m_xBitPacker.GetResult(uLen);
    return uLen;
}
// match: 0x0176ED30
const void *Sniper2_Msg_SynchronisedBulletCam::GetPackedData() const
{
    unsigned int uLen;
    return m_xBitPacker.GetResult(uLen);
}
// match: 0x0176EDC0
Sniper2_Bullet_Camera::Sniper2_Bullet_Camera(unsigned int uOwnerGuid)
    : Sniper2_Actor_Camera(uOwnerGuid)
    , m_uFirerGuid(999)
    , m_uCurrentBlueprintHash(0)
    , m_uStartupPhaseBlueprintHash(0)
    , m_uTravelPhaseBlueprintHash(0)
    , m_uHitPhaseBlueprintHash(0)
    , m_fTotalDist(0.0f)
    , m_fSpinAngle(0.0f)
    , m_fTumbleAngle(0.0f)
    , m_uNumPhases(0)
    , m_uCurrentPhase(0)
    , m_uFSFXTemplateHashID(0)
    , m_fFSFXIntensity(0.0f)
    , m_fFSFXFadeOutTime(0.0f)
    , m_fFSFXFadeTime(0.0f)
    , m_uBulletSkinHash(0)
    , m_uBulletSkinActorImpactHash(0)
    , m_uBulletSkinPFXAttachmentHash(0)
    , m_uBulletSkinActorImpactPFXAttachmentHash(0)
    , m_pxBulletSkin(NULL)
    , m_uTrailPFXID(0)
    , m_uMuzzleFlashOverridePFXEffect(0)
    , m_uNumPaths(0)
    , m_uCurrentSpline(0)
    , m_uRicochetCount(0)
    , m_uLastEndPoint(0)
    , m_uShotTicket(0)
    , m_uLastCompletedPath(0)
    , m_bFirstImpactPassed(false)
    , m_bFirstActorHitPassed(false)
    , m_pxBulletPathSpline(NULL)
    , m_iInFlightSoundHandle(-1)
    , m_iCrescendoSoundHandle(-1)
    , m_iImpactSoundHandle(-1)
    , m_iOutroSoundHandle(-1)
    , m_fOutroSoundTriggerTime(0.0f)
    , m_uOutroSoundEvent(0)
    , m_bPresetQueued(false)
    , m_uNumDamagedBodyParts(0)
    , m_bMajorBodyPartHit(false)
    , m_bHasAttachImmediatePart(false)
    , m_bBodyPartRewardsPermitted(true)
    , m_uXRayTarget(999)
    , m_uCurrentVictimGuid(999)
    , m_uNumCurrentVictimEffects(0)
    , m_uNextExpectedVictimEffect(0)
    , m_bIsSynchronisedSequence(false)
{
    for (unsigned int u = 0; u < MAX_PHASES; u++)
    {
        m_apxPhases[u] = NULL;
    }

    for (unsigned int u = 0; u < uSNIPER2_MAX_DAMAGED_BODY_PARTS; u++)
    {
        m_auBPDBlueprints[u] = 0;
        m_axBPDPositions[u].Zero();
        m_apxBPDContainerAttachments[u] = NULL;
    }
}
// match: 0x0176F380
Sniper2_Bullet_Camera::~Sniper2_Bullet_Camera()
{
    Shutdown(false);


    Sniper2_Rotating_Camera_Analyser::ClearDebugInfo();

}
// match: 0x0176F450
void Sniper2_Bullet_Camera::Setup(unsigned int uOwnerGuid)
{
    s_fBulletCamTimeScale = 1.0f;
    m_uOwnerGuid = uOwnerGuid;
    m_uFSFXTemplateHashID = 0;
    m_fFSFXIntensity = 0.0f;
    m_fFSFXFadeOutTime = 0.0f;
    m_fFSFXFadeTime = 0.0f;

    m_uBulletSkinHash = 0;
    m_uBulletSkinActorImpactHash = 0;
}
// match: 0x0176F520
void Sniper2_Bullet_Camera::Setup(const Sniper2_Actor_Camera &xExistingCam)
{
    s_fBulletCamTimeScale = 1.0f;
    Sniper2_Actor_Camera::Initialise(xExistingCam);
    m_uFSFXTemplateHashID = 0;
    m_fFSFXIntensity = 0.0f;
    m_fFSFXFadeOutTime = 0.0f;
    m_fFSFXFadeTime = 0.0f;
}
// match: 0x0176F5F0
bool Sniper2_Bullet_Camera::RequestNextSpline()
{
    m_uCurrentSpline++;

    bool bSuccess = SetupSpline();

    if (bSuccess && m_uCurrentPhase < m_uNumPhases)
    {
        m_apxPhases[m_uCurrentPhase]->OnSplineChange();
    }
    else


    {
        delete m_pxBulletSkin;
        m_pxBulletSkin = NULL;
        if (m_uTrailPFXID != 0)
        {
            Asura_PFX_System::StopEffect(m_uTrailPFXID, false);
        }
    }

    return bSuccess;
}



// match: 0x0176F770
bool Sniper2_Bullet_Camera::SetupSpline()
{
    if (m_uLastEndPoint < m_uNumPaths - 1)
    {
        unsigned int uStartPoint = m_uLastEndPoint;
        do
        {
            m_uLastEndPoint++;
        }



        while (m_uLastEndPoint < m_uNumPaths - 1 && (m_axPaths[m_uLastEndPoint].m_eType != Sniper2_BulletPathNode::HITENT || (!m_axPaths[m_uLastEndPoint].m_bBCFatalHit && uStartPoint == 0)));


        m_xStartPos = m_axPaths[uStartPoint].m_xPos;
        m_xEndPos = m_axPaths[m_uLastEndPoint].m_xPos;

        if (m_pxBulletPathSpline != NULL)
        {
            delete m_pxBulletPathSpline;
            m_pxBulletPathSpline = NULL;
        }







        Asura_Vector_3 axPoints[20];
        unsigned int uNumSplinePoints = 0;

        for (unsigned int u = uStartPoint; u <= m_uLastEndPoint; u++)





        {
            if ((m_axPaths[u].m_eType != Sniper2_BulletPathNode::EXITENT || (u == m_uLastEndPoint && u == uStartPoint + 1)) && (u != m_uLastEndPoint - 1 || u == uStartPoint))
            {
                axPoints[uNumSplinePoints++] = m_axPaths[u].m_xPos;
            }
        }

        if (uNumSplinePoints <= 1)

        {
            return false;
        }

        m_pxBulletPathSpline = new Asura_Spline<Asura_Vector_3>();
        m_pxBulletPathSpline->SetPointPositions(uNumSplinePoints, axPoints);








        m_xDirection = m_xEndPos - m_xStartPos;
        m_xDirection.Normalise();

        const float fSplineLenth = m_pxBulletPathSpline->GetTotalLength();







        m_fTotalDist = fSplineLenth;

        return Sniper2_Tracking_Camera_Path::SetupPath(m_pxBulletPathSpline, m_xStartPos, m_xDirection, m_fTotalDist);
    }
    return false;
}
// match: 0x0176FCD0
void Sniper2_Bullet_Camera::UpdateCurrentVictim()
{

    if (m_axPaths[m_uLastEndPoint].m_eType == Sniper2_BulletPathNode::HITENT && m_axPaths[m_uLastEndPoint].m_bBCFatalHit)
    {
        SetCurrentVictimGuid(m_axPaths[m_uLastEndPoint].m_uEntity);

        return;
    }
    SetCurrentVictimGuid(999);

}
// match: 0x0176FDA0
void Sniper2_Bullet_Camera::TriggerVictimHit(unsigned int uPathIndex)
{

    ASURA_ASSERT(m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::HITENT, "Triggering a victim hit on a path index which didn't hit an entity.");


    Sniper2_MessageBuffer::TriggerMessagesForPath(uPathIndex, m_uShotTicket);

    if (m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::HITENT)

    {
        if (GetNumDamagedBodyParts() == 0 && m_iImpactSoundHandle == -1)

        {
            PlayMainImpactSound();
        }
        else

        {
            PlayEntryWoundSound();
        }


        Sniper2_ClientEntity_Actor *pxVictim = Sniper2_ClientEntity_Actor::FindEntity(m_axPaths[uPathIndex].m_uEntity);
        if (pxVictim != NULL)
        {
            ActivateActorHitEffects(*pxVictim, m_uLastEndPoint);
        }
    }

    Asura_Shake_System::StartShake(0xB5115ADA, m_xCurrentBulletPos);
}
// match: 0x0176FFD0
void Sniper2_Bullet_Camera::TriggerVictimExit(unsigned int uPathIndex)
{


    ASURA_ASSERT((m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::HITENT) || (m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::EXITENT), "Triggering a victim exit on a path index which didn't hit or exit an entity.");

    if (m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::HITENT)

    {
        for (unsigned int u = uPathIndex + 1; u < m_uNumPaths; u++)

        {
            if (m_axPaths[u].m_eType == Sniper2_BulletPathNode::EXITENT && m_axPaths[u].m_uEntity == m_axPaths[uPathIndex].m_uEntity)
            {
                uPathIndex = u;
                break;
            }
        }
    }

    if (m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::EXITENT)
    {
        if (m_axPaths[uPathIndex].m_uEntity == m_uCurrentVictimGuid)

        {
            TriggerExternalDamageEffects(m_uNumCurrentVictimEffects);
        }


        PlayExitWoundSound();
    }
}
// match: 0x01770210
void Sniper2_Bullet_Camera::TriggerExternalDamageEffects(unsigned int uMaxEffectIndex)
{
    if (uMaxEffectIndex >= m_uNextExpectedVictimEffect)

    {
        const Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uCurrentVictimGuid, true);

        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uHitPhaseBlueprintHash);
        if (pxBlueprint == NULL)

        {
            pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uTravelPhaseBlueprintHash);
        }
        if (pxVictim != NULL && pxBlueprint != NULL)
        {
            Asura_Animation *pxAnim = pxVictim->GetAnimation();

            for (unsigned int u = m_uNextExpectedVictimEffect; u <= uMaxEffectIndex && u < m_uNumCurrentVictimEffects; u++)
            {
                if (m_axCurrentVictimEffects[u].m_iAttachmentID != -1)











                {
                    Sniper2_CollisionFX_System::RegisterEntityEffectFromLOSTest(m_axCurrentVictimEffects[u].m_xPosition, m_xDirection, m_axCurrentVictimEffects[u].m_xNormal, m_axCurrentVictimEffects[u].m_bIsExit ? m_uCurrentVictimExitCollisionType : m_uCurrentVictimImpactCollisionType, m_uFirerGuid, m_uCurrentVictimGuid, m_axCurrentVictimEffects[u].m_iBoneID, m_axCurrentVictimEffects[u].m_iAttachmentID);
                }

                else

                {
                    Asura_Vector_3 xDirectionToUse(m_axCurrentVictimEffects[u].m_bIsExit ? m_xDirection : -m_xDirection);


                    unsigned int uWoundSkin = m_axCurrentVictimEffects[u].m_bIsExit ? pxVictim->GetExitWoundFromBoneID(m_axCurrentVictimEffects[u].m_iBoneID) : pxVictim->GetEntryWoundFromBoneID(m_axCurrentVictimEffects[u].m_iBoneID);




                    unsigned int uContainer = pxBlueprint->GetParameterAsHash(m_axCurrentVictimEffects[u].m_bIsExit ? 0x70DC7299 : 0xF0BDD07D, 0);

                    if (uContainer != 0 || uWoundSkin != 0)

                    {
                        if (m_axCurrentVictimEffects[u].m_iBoneID != -1 && pxAnim != NULL)

                        {
                            Asura_Matrix_3x3 xWSNormalOri;
                            Asura_Maths::OrientationFromDirection(xWSNormalOri, m_axCurrentVictimEffects[u].m_xNormal);
                            Asura_Matrix_3x3 xWSDirectionOri;
                            Asura_Maths::OrientationFromDirection(xWSDirectionOri, xDirectionToUse);
                            Asura_Quat xInvVictimOri = pxAnim->GetOrientQuat();
                            xInvVictimOri.Invert();

                            Asura_Quat xOSNormalQuat(xWSNormalOri);
                            xOSNormalQuat = xInvVictimOri * xOSNormalQuat;
                            Asura_Quat xOSDirQuat(xWSDirectionOri);
                            xOSDirQuat = xInvVictimOri * xOSDirQuat;

                            Asura_Vector_3 xOSPos = xInvVictimOri.RotateVector(m_axCurrentVictimEffects[u].m_xPosition - pxAnim->GetPosition());


                            Asura_Vector_3 xBRPos;
                            Asura_Quat xBRQuat;



                            if (pxAnim->GetBoneRelativePositionAndOrientation(xOSPos, xOSNormalQuat, m_axCurrentVictimEffects[u].m_iBoneID, xBRPos, xBRQuat))
                            {
                                if (uWoundSkin != 0)
                                {
                                    Asura_Animation *pxWound = new Asura_Animation(uWoundSkin);

                                    Asura_AnimationAttachment_BoneRelativeAnimation *pxAttachment = new Asura_AnimationAttachment_BoneRelativeAnimation(pxWound, true, false);

                                    pxAttachment->LinkAttachment_BoneRelative(pxAnim, xBRPos, xBRQuat, m_axCurrentVictimEffects[u].m_iBoneID, true);
                                }
                            }


                            if (pxAnim->GetBoneRelativePositionAndOrientation(xOSPos, xOSDirQuat, m_axCurrentVictimEffects[u].m_iBoneID, xBRPos, xBRQuat))
                            {
                                if (uContainer != 0)

                                {
                                    Asura_AnimationAttachment_BoneRelativeClientContainerInstance *pxAttachment = new
                                        Asura_AnimationAttachment_BoneRelativeClientContainerInstance(uContainer, Asura_Container_InputState::On(), m_uCurrentVictimGuid);

                                    pxAttachment->LinkAttachment_BoneRelative(pxAnim, xBRPos, xBRQuat, m_axCurrentVictimEffects[u].m_iBoneID, true);
                                }
                            }
                        }
                    }
                }
            }

            m_uNextExpectedVictimEffect = uMaxEffectIndex + 1;
        }
    }
}
// match: 0x01770BB0
void Sniper2_Bullet_Camera::ActivateVictimAnimation(unsigned int uPathIndex)
{


    ASURA_ASSERT((m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::HITENT) || (m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::EXITENT), "Trying to activate animation on a point that doesn't reference an entity.");


    if (m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::HITENT || m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::EXITENT)
    {
        Sniper2_ClientEntity_Actor *pxVictim = Sniper2_ClientEntity_Actor::FindEntity(m_axPaths[uPathIndex].m_uEntity);
        if (pxVictim != NULL)





        {
            pxVictim->ActivateBulletCamAnimUpdates();
        }
    }
}
// match: 0x01770D00
bool Sniper2_Bullet_Camera::GetVictimExitWoundPosition(unsigned int uPathIndex, Asura_Vector_3 &xPosition) const
{


    ASURA_ASSERT((m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::HITENT) || (m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::EXITENT), "Trying to find a victim exit on a path index which didn't hit or exit an entity.");

    if (m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::HITENT)

    {
        for (unsigned int u = uPathIndex + 1; u < m_uNumPaths; u++)

        {
            if (m_axPaths[u].m_eType == Sniper2_BulletPathNode::EXITENT && m_axPaths[u].m_uEntity == m_axPaths[uPathIndex].m_uEntity)
            {
                uPathIndex = u;
                break;
            }
        }
    }

    if (m_axPaths[uPathIndex].m_eType == Sniper2_BulletPathNode::EXITENT)
    {
        xPosition = m_axPaths[uPathIndex].m_xPos;
        return true;
    }

    return false;
}
// match: 0x01770EC0
void Sniper2_Bullet_Camera::FillPaths(const Sniper2_BulletPathNode *pxPoints, const unsigned int uNumPoints)
{
    m_uNumPaths = uNumPoints;
    unsigned int uCount = 0;
    for (unsigned int u = 0; u < uNumPoints; u++)
    {
        if (ShouldIncludePoint(pxPoints[u]))
        {
            m_axPaths[uCount++] = pxPoints[u];
        }
        else
        {
            m_uNumPaths--;
            Sniper2_MessageBuffer::OnPathRemoved(uCount, m_uShotTicket);
        }
    }
}
// match: 0x01771150
bool Sniper2_Bullet_Camera::ShouldIncludePoint(const Sniper2_BulletPathNode &xPoint) const
{

    return true;
}















// match: 0x01773CE0
Sniper2_Blueprint_ParameterEnumerator_PhaseSelector::Sniper2_Blueprint_ParameterEnumerator_PhaseSelector(unsigned int uSequenceBlueprintHash, float fScore, bool bAllowXRayPhases)
    : m_uBlueprintHash(uSequenceBlueprintHash), m_fScore(fScore), m_bAllowXRayPhases(bAllowXRayPhases), m_fTotalWeight(0.0f), m_uNumValidPhases(0), m_pxBlueprint(NULL), m_uSelectedPhase(0)
{
}


// match: 0x01773DB0
void Sniper2_Blueprint_ParameterEnumerator_PhaseSelector::EndEnumeration(const bool bSuccess) {}

// match: 0x01773DF0
unsigned int Sniper2_Blueprint_ParameterEnumerator_PhaseSelector::GetSelectedPhaseIndex() { return m_axPhaseData[m_uSelectedPhase].m_uIndex; }


























// match: 0x01771190
void Sniper2_Blueprint_ParameterEnumerator_PhaseSelector::BeginEnumeration()
{
    m_fTotalWeight = 0.0f;
    m_uNumValidPhases = 0;
    m_pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x4B4DE38D, m_uBlueprintHash);
    m_uSelectedPhase = 0;
}

// match: 0x01771230
bool Sniper2_Blueprint_ParameterEnumerator_PhaseSelector::Enumerate(const unsigned int uIndex, const unsigned int uNameHash, const Asura_Value &xValue)
{
    if (m_pxBlueprint == NULL) { return false; }

    unsigned int uExtendedParam = Asura_ConcatenateHashID(uNameHash, szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE);
    float fMinScore = m_pxBlueprint->GetParameterAsFloat(uExtendedParam, 0.0f);
    uExtendedParam = Asura_ConcatenateHashID(uNameHash, szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE);
    float fMaxScore = m_pxBlueprint->GetParameterAsFloat(uExtendedParam, Asura_Maths::LargeFloat);

    if (m_fScore >= fMinScore && m_fScore <= fMaxScore)
    {
        if (m_uNumValidPhases >= MAX_VALID_PHASES)
        {
            ASURA_ASSERT(false, "Too many valid phases for this score.");
        }
        else
        {
            unsigned int uPhaseBPHash = xValue.GetHashIDValue();
            if (!m_bAllowXRayPhases && uPhaseBPHash != 0)

            {
                const Asura_Blueprint *pxPhaseBP = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, uPhaseBPHash);


                if (pxPhaseBP != NULL && pxPhaseBP->GetParameterAsBool(0x92BD37C1, false) && !pxPhaseBP->GetParameterAsBool(0xCA8F4683, false))

                {
                    return true;
                }
            }


            uExtendedParam = Asura_ConcatenateHashID(uNameHash, szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT);
            float fWeight = m_pxBlueprint->GetParameterAsFloat(uExtendedParam, 1.0f);

            m_fTotalWeight += fWeight;
            m_axPhaseData[m_uNumValidPhases].m_uIndex = uIndex + 1;
            m_axPhaseData[m_uNumValidPhases].m_uBlueprintHash = uPhaseBPHash;
            m_axPhaseData[m_uNumValidPhases].m_fWeight = fWeight;
            m_uNumValidPhases++;
        }
    }

    return true;
}
// match: 0x01771500
unsigned int Sniper2_Blueprint_ParameterEnumerator_PhaseSelector::SelectPhase() const
{
    if (m_uNumValidPhases == 0 || m_fTotalWeight <= 0.0f)
    {
        return 0;
    }
    else
    {
        float fValue = Asura_Random::GetFloat(0.0f, m_fTotalWeight);
        unsigned int uCurrentSlot = 0;
        while (fValue > m_axPhaseData[uCurrentSlot].m_fWeight && uCurrentSlot < m_uNumValidPhases)
        {
            fValue -= m_axPhaseData[uCurrentSlot].m_fWeight;
            uCurrentSlot++;
        }

        if (uCurrentSlot >= m_uNumValidPhases)
        {
            return 0;
        }
        else
        {
            m_uSelectedPhase = uCurrentSlot;
            return m_axPhaseData[uCurrentSlot].m_uBlueprintHash;
        }
    }
}


// match: 0x01771640
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Bullet_Camera::Initialise(const Sniper2_BulletPathNode *pxPoints, const unsigned int uNumPoints, const unsigned int uFirerGuid, const unsigned int uShotTicket, const Asura_Blueprint &xBlueprint, const float fScore, const bool bMPSync, const Sniper2_SynchronisedBulletCam_Data *pxSynchronisationData)
{
    Sniper2_Actor_HUDHandler::SetHUDEnabled(false, GUIMENU_ID_MAX);

    m_uShotTicket = uShotTicket;


    FillPaths(pxPoints, uNumPoints);











    m_uCurrentSpline = 0;
    m_uRicochetCount = 0;
    m_uLastEndPoint = 0;
    m_uLastCompletedPath = 0;


    m_uFirerGuid = uFirerGuid;
    Sniper2_ClientEntity_Actor *pxClientFirer = Sniper2_ClientEntity_Actor::FindEntity(uFirerGuid);


    if (pxClientFirer != NULL)

    {
        pxClientFirer->RegisterControlledByBulletCam(pxClientFirer->GetCurrentPosition(), pxClientFirer->GetCurrentOrientation(), false, true, false);
    }

    m_fSpinAngle = 0.0f;
    m_fTumbleAngle = 0.0f;
    m_bFirstImpactPassed = false;
    m_bFirstActorHitPassed = false;

    m_xBulletOriMatrix.Identity();

    unsigned int uFirstImpactFocusPath = m_uNumPaths;
    unsigned int uNumAnimStatusesUsed = 0;

    for (unsigned int u = 1; u < m_uNumPaths; u++)

    {
        if (m_axPaths[u].m_eType == Sniper2_BulletPathNode::HITENT)
        {
            Sniper2_ClientEntity_Actor *pxVictimActor = Sniper2_ClientEntity_Actor::FindEntity(m_axPaths[u].m_uEntity);
            if (pxVictimActor != NULL)
            {
                const Asura_Matrix_3x3 &xOri = pxVictimActor->GetCurrentOrientation();

                const Asura_Vector_3 &xPos = m_axPaths[u].m_pxDetailedEntityHit ? m_axPaths[u].m_pxDetailedEntityHit->m_xPredictedEntityPos : pxVictimActor->GetCurrentPosition();
                pxVictimActor->RegisterControlledByBulletCam(xPos, xOri, m_axPaths[u].m_bActorKill, false, false);

                if (pxSynchronisationData == NULL)

                {
                    Asura_Message *pxTeleportMessage = Asura_Network::CreateMessage(ASURA_MSGID_TELEPORT, sizeof(Asura_Message_Teleport), 0, NULL);
                    if (pxTeleportMessage != NULL)

                    {
                        Asura_Message_Teleport *pxData = static_cast<Asura_Message_Teleport *>(pxTeleportMessage->GetData());
                        pxData->SetPosition(xPos);
                        pxData->SetOrientation(xOri);

                        pxTeleportMessage->SetToGuid(m_axPaths[u].m_uEntity);
                        pxTeleportMessage->SetFromGuid(uFirerGuid);
                        pxTeleportMessage->UseGuaranteedDelivery();

                        Asura_Network::Send(pxTeleportMessage, true, true);
                    }

                }
                else if (m_axPaths[u].m_bActorKill && m_axPaths[u].m_bBCFatalHit && pxSynchronisationData->m_uNumStoredAnimStatuses < 4)

                {
                    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxVictimActor->GetAnimationHandler();
                    if (pxAnimHandler != NULL)

                    {
                        pxSynchronisationData->m_axActorKillAnimationStatuses[uNumAnimStatusesUsed++].RecreateStatus(pxAnimHandler);
                    }
                }
            }
            else


            {
                Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(m_axPaths[u].m_uEntity);
                if (pxVehicle != NULL)
                {
                    const Asura_Matrix_3x3 &xOri = pxVehicle->GetCurrentOrientation();

                    const Asura_Vector_3 &xPos = m_axPaths[u].m_pxDetailedEntityHit ? m_axPaths[u].m_pxDetailedEntityHit->m_xPredictedEntityPos : pxVehicle->GetCurrentPosition();
                    pxVehicle->RegisterControlledByBulletCam(xPos, xOri, m_axPaths[u].m_bBCFatalHit, false, false);
                }
            }

            if (uFirstImpactFocusPath == m_uNumPaths && m_axPaths[u].m_bBCFatalHit && u > 0)
            {
                uFirstImpactFocusPath = u;
            }
        }
    }

    if (uFirstImpactFocusPath == m_uNumPaths)

    {
        Shutdown(false);
        return;
    }


    m_xCurrentBulletPos = m_axPaths[0].m_xPos;

    Asura_Vector_3 xShotDirection = m_axPaths[uFirstImpactFocusPath].m_xPos - m_axPaths[uFirstImpactFocusPath - 1].m_xPos;
    xShotDirection.Normalise();
    m_xCurrentVictimPreferredDirection = -xShotDirection;


    SetCurrentVictimGuid(m_axPaths[uFirstImpactFocusPath].m_uEntity);


    const Sniper2_ClientEntity_PhysicalObject *pxCurrentVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uCurrentVictimGuid, true);
    if (pxCurrentVictim != NULL)

    {
        pxCurrentVictim->GetBulletImpactCamPreferredInitialDirection(m_xCurrentVictimPreferredDirection, m_axPaths[uFirstImpactFocusPath].m_xPos);
    }
    else

    {
        const Sniper2_ClientEntity_Container *pxContVictim = Sniper2_ClientEntity_Container::FindEntity(m_uCurrentVictimGuid);
        if (pxContVictim != NULL)

        {
            pxContVictim->GetBulletImpactCamPreferredInitialDirection(m_xCurrentVictimPreferredDirection, m_axPaths[uFirstImpactFocusPath].m_xPos);
        }
    }


    const Asura_Blueprint *pxBodyPartOverrideBlueprint = SetupBodyPartDamage(pxSynchronisationData);


    const Asura_Blueprint &xSelectedBlueprint = pxBodyPartOverrideBlueprint ? *pxBodyPartOverrideBlueprint : xBlueprint;

    const Asura_Blueprint *pxLocalOnlyOverrideBlueprint = NULL;
    if (Sniper2_Settings::IsMultiPlayer() && !bMPSync && pxSynchronisationData == NULL)


    {
        pxLocalOnlyOverrideBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x4B4DE38D, xSelectedBlueprint.GetParameterAsHash(0x17144888, 0));
    }


    const Asura_Blueprint &xFinalBlueprint = pxLocalOnlyOverrideBlueprint ? *pxLocalOnlyOverrideBlueprint : xSelectedBlueprint;

    m_uCurrentBlueprintHash = xFinalBlueprint.GetHashID();


    Asura_Vector_3 xCamDir;
    GetOverallPreferredCamDirection(xCamDir);

    m_bImpactCamIsRightOfLine = (xCamDir ^ xShotDirection).y < 0.0f;



    char acBuffer[3];
    unsigned int uNumSequences = xFinalBlueprint.CountEnumeratedParameters(0xBD9E808D, 2);
    if (uNumSequences == 0)
    {
        Shutdown(false);
        return;
    }

    m_uNumPhases = 0;
    m_uCurrentPhase = 0;

    bool bFixedSequence = pxSynchronisationData != NULL || dvs_bUseForcedSequence;

    bool bSequenceValid = false;

    unsigned int uRemainingAttempts = bFixedSequence ? 1 : 3;
    bool bMirrorAttempt = false;
    bool bDropFirstPhase = false;
    unsigned int uSequenceIndex = 1;
    unsigned int uStartIndex = 1;
    unsigned int uTravelIndex = 1;
    unsigned int uHitIndex = 1;
    const Asura_Blueprint *pxStartBlueprint = NULL;
    const Asura_Blueprint *pxTravelBlueprint = NULL;
    const Asura_Blueprint *pxHitBlueprint = NULL;

    Asura_Matrix_3x3 xShotOri;
    Asura_Maths::OrientationFromDirection(xShotOri, xShotDirection);

    float fAdjustedScore = fScore;

    while (!bSequenceValid && (uRemainingAttempts > 0 || bMirrorAttempt))

    {
        Asura_AbstractClassFactory<Sniper2_BulletCam_Phase> &xPhaseFactory = Sniper2_BulletCam_Phase::GetClassFactory();
        for (unsigned int u = 0; u < m_uNumPhases; u++)
        {
            xPhaseFactory.Destroy(m_apxPhases[u]);
        }
        m_uNumPhases = 0;

        if (!bMirrorAttempt)
        {
            uRemainingAttempts--;

            uStartIndex = 1;
            uTravelIndex = 1;
            uHitIndex = 1;
            pxStartBlueprint = NULL;
            pxTravelBlueprint = NULL;
            pxHitBlueprint = NULL;

            uSequenceIndex = Asura_Random::GetIntU(1, uNumSequences);
            if (pxSynchronisationData != NULL)
            {
                uSequenceIndex = pxSynchronisationData->m_uSequenceBlueprintIndex;
            }
            else if (dvs_bUseForcedSequence)
            {
                uSequenceIndex = Asura_Maths::ClampToRange<unsigned int>(dvs_uForceSequenceIndex, 1, uNumSequences);
            }
            Asura_PrintfToBfr(acBuffer, "%02d", 3, true, uSequenceIndex);
            unsigned int uSequenceParam = Asura_ConcatenateHashID(0xBD9E808D, acBuffer);

            unsigned int uSequenceHash = xFinalBlueprint.GetParameterAsHash(uSequenceParam, 0);

            const Asura_Blueprint *pxSequenceBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x4B4DE38D, uSequenceHash);
            if (pxSequenceBlueprint == NULL)

            {
                continue;
            }

            if (bFixedSequence)
            {
                if (pxSynchronisationData != NULL)
                {
                    uStartIndex = pxSynchronisationData->m_uStartupPhaseBlueprintIndex;
                    uTravelIndex = pxSynchronisationData->m_uTravelPhaseBlueprintIndex;
                    uHitIndex = pxSynchronisationData->m_uHitPhaseBlueprintIndex;
                }
                else
                {
                    uStartIndex = dvs_uForceStartIndex;
                    uTravelIndex = dvs_uForceTravelIndex;
                    uHitIndex = dvs_uForceHitIndex;
                }

                Asura_PrintfToBfr(acBuffer, "%02d", 3, true, uStartIndex);

                m_uStartupPhaseBlueprintHash = pxSequenceBlueprint->GetParameterAsHash(Asura_ConcatenateHashID(0x4E7D0D51, acBuffer), 0);

                pxStartBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uStartupPhaseBlueprintHash);
                if (pxStartBlueprint == NULL)
                {
                    m_uStartupPhaseBlueprintHash = 0;
                }

                Asura_PrintfToBfr(acBuffer, "%02d", 3, true, uTravelIndex);

                m_uTravelPhaseBlueprintHash = pxSequenceBlueprint->GetParameterAsHash(Asura_ConcatenateHashID(0xC0696454, acBuffer), 0);

                pxTravelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uTravelPhaseBlueprintHash);
                if (pxTravelBlueprint == NULL)
                {
                    m_uTravelPhaseBlueprintHash = 0;
                }

                Asura_PrintfToBfr(acBuffer, "%02d", 3, true, uHitIndex);

                m_uHitPhaseBlueprintHash = pxSequenceBlueprint->GetParameterAsHash(Asura_ConcatenateHashID(0x0030DEFB, acBuffer), 0);

                pxHitBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uHitPhaseBlueprintHash);
                if (pxHitBlueprint == NULL)
                {
                    m_uHitPhaseBlueprintHash = 0;
                }
            }
            else


            {
                Sniper2_Blueprint_ParameterEnumerator_PhaseSelector xSelector(uSequenceHash, fAdjustedScore, m_uNumDamagedBodyParts > 0);


                pxSequenceBlueprint->EnumerateParameters(0x4E7D0D51, 2, xSelector);
                m_uStartupPhaseBlueprintHash = xSelector.SelectPhase();
                uStartIndex = xSelector.GetSelectedPhaseIndex();

                if (m_uStartupPhaseBlueprintHash == 0)
                {
                    pxStartBlueprint = NULL;
                }
                else

                {
                    pxStartBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uStartupPhaseBlueprintHash);
                }


                pxSequenceBlueprint->EnumerateParameters(0xC0696454, 2, xSelector);
                m_uTravelPhaseBlueprintHash = xSelector.SelectPhase();
                uTravelIndex = xSelector.GetSelectedPhaseIndex();

                if (m_uTravelPhaseBlueprintHash == 0)
                {
                    pxTravelBlueprint = NULL;
                }
                else

                {
                    pxTravelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uTravelPhaseBlueprintHash);
                }


                pxSequenceBlueprint->EnumerateParameters(0x0030DEFB, 2, xSelector);
                m_uHitPhaseBlueprintHash = xSelector.SelectPhase();
                uHitIndex = xSelector.GetSelectedPhaseIndex();

                if (m_uHitPhaseBlueprintHash == 0)
                {
                    pxHitBlueprint = NULL;
                }
                else

                {
                    pxHitBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uHitPhaseBlueprintHash);
                }
            }
        }








        bDropFirstPhase = pxSynchronisationData != NULL && pxSynchronisationData->m_bDropFirstPhase;

        m_uMuzzleFlashOverridePFXEffect = 0;
        Sniper2_BulletCam_Phase *pxNewPhase;
        if (pxStartBlueprint != NULL)
        {
            if (Sniper2_BulletCam_Phase::CreatePhaseFromBlueprint(pxStartBlueprint, pxNewPhase))
            {
                pxNewPhase->InitialiseFromBlueprints(pxStartBlueprint, pxTravelBlueprint, pxHitBlueprint);
                m_apxPhases[m_uNumPhases++] = pxNewPhase;


                m_uMuzzleFlashOverridePFXEffect = pxStartBlueprint->GetParameterAsHash(0x4800EFDF, 0);
            }
            else
            {
                pxStartBlueprint = NULL;
                m_uStartupPhaseBlueprintHash = 0;
            }
        }

        if (pxTravelBlueprint != NULL)
        {
            if (Sniper2_BulletCam_Phase::CreatePhaseFromBlueprint(pxTravelBlueprint, pxNewPhase))
            {
                pxNewPhase->InitialiseFromBlueprints(pxStartBlueprint, pxTravelBlueprint, pxHitBlueprint);
                m_apxPhases[m_uNumPhases++] = pxNewPhase;



                m_fOutroSoundTriggerTime = pxTravelBlueprint->GetParameterAsFloat(0x54792F53, 0.0f);

                m_uOutroSoundEvent = pxTravelBlueprint->GetParameterAsHash(0x335D906C, 0);

                if (pxTravelBlueprint->GetParameterAsBool(0x8AEA992F, false))

                {
                    pxHitBlueprint = NULL;
                    m_uHitPhaseBlueprintHash = 0;
                }
            }
            else
            {
                pxTravelBlueprint = NULL;
                m_uTravelPhaseBlueprintHash = 0;
            }
        }

        if (pxHitBlueprint != NULL)
        {
            if (Sniper2_BulletCam_Phase::CreatePhaseFromBlueprint(pxHitBlueprint, pxNewPhase))
            {
                pxNewPhase->InitialiseFromBlueprints(pxStartBlueprint, pxTravelBlueprint, pxHitBlueprint);
                m_apxPhases[m_uNumPhases++] = pxNewPhase;


                m_fOutroSoundTriggerTime = pxHitBlueprint->GetParameterAsFloat(0x54792F53, 0.0f);

                m_uOutroSoundEvent = pxHitBlueprint->GetParameterAsHash(0x335D906C, 0);
            }
            else
            {
                pxHitBlueprint = NULL;
                m_uHitPhaseBlueprintHash = 0;
            }
        }

        if (m_uNumPhases == 0)
        {
            bSequenceValid = false;
        }
        else
        {
            for (unsigned int u = 0; u < m_uNumPhases; u++)
            {
                const Sniper2_BulletCam_Phase *pxPredecessor = (u == 0) ? NULL : m_apxPhases[u - 1];
                const Sniper2_BulletCam_Phase *pxSuccessor = (u == m_uNumPhases - 1) ? NULL : m_apxPhases[u + 1];
                m_apxPhases[u]->InitialiseFromSequence(pxPredecessor, pxSuccessor);
            }

            bSequenceValid = true;
            for (unsigned int u = 0; u < m_uNumPhases; u++)


            {
                bSequenceValid &= m_apxPhases[u]->Validate(m_axPaths, 0, m_uNumPaths - 1, bMPSync);



                if (u == 0 && !bSequenceValid && pxStartBlueprint != NULL && m_uNumPhases > 1)
                {
                    bDropFirstPhase = true;
                    bSequenceValid = true;
                }
            }
        }

        if (!bSequenceValid)
        {
            bMirrorAttempt = bMirrorAttempt == false;


            if (!bMirrorAttempt)
            {
                fAdjustedScore *= dvs_fRetryScoreAdjustment;
            }


            m_xCurrentVictimPreferredDirection = xShotOri.ApplyTranspose(m_xCurrentVictimPreferredDirection);
            m_xCurrentVictimPreferredDirection.x = -m_xCurrentVictimPreferredDirection.x;
            m_xCurrentVictimPreferredDirection = m_xCurrentVictimPreferredDirection * xShotOri;

            for (unsigned int u = 0; u < m_uNumDamagedBodyParts; u++)
            {
                m_axBPDPreferredDirections[u] = xShotOri.ApplyTranspose(m_axBPDPreferredDirections[u]);
                m_axBPDPreferredDirections[u].x = -m_axBPDPreferredDirections[u].x;
                m_axBPDPreferredDirections[u] = m_axBPDPreferredDirections[u] * xShotOri;
            }

            m_bImpactCamIsRightOfLine = m_bImpactCamIsRightOfLine == false;
        }
        else if (bDropFirstPhase)
        {
            xPhaseFactory.Destroy(m_apxPhases[0]);
            for (unsigned int u = 1; u < m_uNumPhases; u++)
            {
                m_apxPhases[u - 1] = m_apxPhases[u];
            }
            m_apxPhases[--m_uNumPhases] = NULL;
        }
    }

    if (!bSequenceValid)
    {
        Shutdown(false);
        return;
    }

    if (m_uNumDamagedBodyParts > 0)
    {
        bool bHandleDamagedBodyParts = false;
        for (unsigned int u = 0; u < m_uNumPhases; u++)
        {
            bHandleDamagedBodyParts |= m_apxPhases[u]->GetHandlesBodyPartDamage();
        }

        if (!bHandleDamagedBodyParts)

        {
            m_uNumDamagedBodyParts = 0;
        }
    }


    Asura_Value xValue;



    m_uFSFXTemplateHashID = xFinalBlueprint.GetParameterAsHash(0x7A1617D9, 0);
    m_fFSFXIntensity = xFinalBlueprint.GetParameterAsFloat(0x705138B4, 0.0f);
    m_fFSFXFadeOutTime = xFinalBlueprint.GetParameterAsFloat(0x6F20D560, 0.0f);
    m_fFSFXFadeTime = xFinalBlueprint.GetParameterAsFloat(0xE839D6A8, 0.0f);



    m_uBulletSkinHash = xFinalBlueprint.GetParameterAsHash(0xB6827FD3, 0);

    m_uBulletSkinActorImpactHash = xFinalBlueprint.GetParameterAsHash(0xA76292CF, 0);

    m_uBulletSkinPFXAttachmentHash = xFinalBlueprint.GetParameterAsHash(0x6AB0ED0A, 0);


    m_uBulletSkinActorImpactPFXAttachmentHash = xFinalBlueprint.GetParameterAsHash(0x35061706, 0);

    if (m_uFSFXTemplateHashID != 0 && !dvs_bDisableAllFSFX)
    {
        Sniper2_Core::SetFSFXValue(m_uFSFXTemplateHashID, m_fFSFXIntensity, m_fFSFXFadeTime);
    }


    if (!SetupSpline())

    {
        Shutdown(false);
    }
    else {

        if (m_pxBulletSkin == NULL)
        {
            m_pxBulletSkin = new Asura_Animation(m_uBulletSkinHash);
        }

        if (m_pxBulletSkin != NULL && m_uBulletSkinPFXAttachmentHash != 0)
        {
            m_pxBulletSkin->DestroyAllAttachments();


            m_uTrailPFXID = Asura_PFX_Effect::Create(m_axPaths[0].m_xPos, -xShotDirection, m_uBulletSkinPFXAttachmentHash, NULL, 15, 999, NULL);
        }

        if (m_uMuzzleFlashOverridePFXEffect != 0)

        {
            Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxClientFirer ? pxClientFirer->GetCurrentWeapon() : NULL;
            if (pxWeapon != NULL)
            {
                pxWeapon->PlayEffectAsMuzzleFlash(m_uMuzzleFlashOverridePFXEffect);
            }
        }

        m_apxPhases[0]->BeginPhase();



        m_fCameraFOV = m_apxPhases[0]->GetFieldOfView();

        ApplyTimeScale(m_apxPhases[0]->GetGameTimeScale());


        const Asura_Blueprint *pxBlueprint = pxStartBlueprint;
        if (pxBlueprint == NULL)
        {
            pxBlueprint = pxTravelBlueprint;
        }
        if (pxBlueprint != NULL)

        {
            unsigned int uSoundEvent = pxBlueprint->GetParameterAsHash(0xFFCE51DF, 0);
            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEvent);
            if (pxEvent != NULL)
            {
                Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999, 1.0f);
            }
        }

        InitialiseSounds(xBlueprint);

        Sniper2_Player *pxLocalPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxLocalPlayer != NULL)
        {
            pxLocalPlayer->SetBulletCamThreshold(fAdjustedScore);
        }


        dvs_uLastVictimGuid = m_uCurrentVictimGuid;
        dvs_uLastSequenceIndex = uSequenceIndex;
        dvs_uLastStartIndex = uStartIndex;
        dvs_uLastTravelIndex = uTravelIndex;
        dvs_uLastHitIndex = uHitIndex;



        m_bIsSynchronisedSequence = bMPSync;
        if (pxSynchronisationData == NULL && Sniper2_Settings::IsMultiPlayer() && bMPSync && pxClientFirer != NULL)
        {
            Sniper2_SynchronisedBulletCam_Data xData;
            xData.m_uFirerGuid = m_uFirerGuid;

            xData.m_uNumPaths = uNumPoints;

            xData.m_uNumStoredAnimStatuses = 0;

            for (unsigned int u = 0; u < uNumPoints; u++)
            {
                xData.m_axPaths[u] = pxPoints[u];



                if (pxPoints[u].m_eType == Sniper2_BulletPathNode::HITENT && pxPoints[u].m_bActorKill && pxPoints[u].m_bBCFatalHit && xData.m_uNumStoredAnimStatuses < 4)


                {
                    const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxPoints[u].m_uEntity);

                    const Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxActor ? pxActor->GetAnimationHandler() : NULL;
                    if (pxAnimHandler != NULL)

                    {
                        xData.m_axActorKillAnimationStatuses[xData.m_uNumStoredAnimStatuses++].StoreStatus(pxAnimHandler);
                    }
                }
            }

            xData.m_fScore = fAdjustedScore;

            xData.m_uVictimBCBlueprintHash = m_uCurrentBlueprintHash;
            xData.m_uSequenceBlueprintIndex = uSequenceIndex;
            xData.m_uStartupPhaseBlueprintIndex = uStartIndex;
            xData.m_uTravelPhaseBlueprintIndex = uTravelIndex;
            xData.m_uHitPhaseBlueprintIndex = uHitIndex;
            xData.m_bDropFirstPhase = bDropFirstPhase;

            xData.m_uNumDamagedBodyParts = m_uNumDamagedBodyParts;
            for (unsigned int u = 0; u < m_uNumDamagedBodyParts; u++)
            {
                xData.m_auBPDBlueprints[u] = m_auBPDBlueprints[u];
            }

            Sniper2_Msg_SynchronisedBulletCam::Send(xData, pxClientFirer->GetPlayerInfoGuid());
        }
        else if (Sniper2_Settings::IsMultiPlayer() && !bMPSync)

        {
            Sniper2_MessageBuffer::TriggerLocalOnlyBulletcamInitialMessages(uShotTicket);


            if (!Sniper2_Settings::GetIsServer())

            {
                Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_REMOTELOCAL_BULLETCAM, sizeof(Sniper2_Msg_RemoteLocalBulletCam), 0, NULL);
                if (pxMessage != NULL)

                {
                    Sniper2_Msg_RemoteLocalBulletCam *pxData = static_cast<Sniper2_Msg_RemoteLocalBulletCam *>(pxMessage->GetData());

                    pxData->m_fDuration = GetTimeRemaining();

                    pxMessage->SetFromGuid(uFirerGuid);
                    pxMessage->SetToGuid(uFirerGuid);
                    pxMessage->UseGuaranteedDelivery();

                    Asura_Network::Send(pxMessage, true, true);
                }
            }
        }
    }
}
// match: 0x01774000
void Sniper2_Bullet_Camera::Shutdown(bool bCompletedSuccessfully)
{
    if (bCompletedSuccessfully && Sniper2_Settings::GetIsServer())

    {
        if (Sniper2_Game_Core::GetPlayer())

        {
            Sniper2_ServerEntity_Actor *pxLocal = Sniper2_ServerEntity_Actor::FindEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
            if (pxLocal != NULL)
            {
                pxLocal->ActivateBulletCamInvulnerability();
            }
        }

        if (m_bIsSynchronisedSequence)

        {
            const Sniper2_ServerEntity_PlayerInfo *pxOtherPlayer = Sniper2_ServerEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::FindOtherPlayerGuid());

            Sniper2_ServerEntity_Actor *pxOther = pxOtherPlayer ? Sniper2_ServerEntity_Actor::FindEntity(pxOtherPlayer->GetPuppetGuid()) : NULL;
            if (pxOther != NULL)
            {
                pxOther->ActivateBulletCamInvulnerability();
            }
        }
    }

    if (m_uFSFXTemplateHashID != 0)
    {
        Sniper2_Core::SetFSFXValue(m_uFSFXTemplateHashID, 0.0f, m_fFSFXFadeOutTime);
    }

    if (m_pxBulletPathSpline != NULL)
    {
        delete m_pxBulletPathSpline;
        m_pxBulletPathSpline = NULL;
    }

    if (m_pxBulletSkin != NULL)
    {
        delete m_pxBulletSkin;
        m_pxBulletSkin = NULL;
    }
    if (m_uTrailPFXID != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uTrailPFXID);
    }

    Asura_AbstractClassFactory<Sniper2_BulletCam_Phase> &xPhaseFactory = Sniper2_BulletCam_Phase::GetClassFactory();
    for (unsigned int u = 0; u < m_uNumPhases; u++)
    {
        xPhaseFactory.Destroy(m_apxPhases[u]);
    }
    m_uNumPhases = 0;
    m_uCurrentPhase = 0;

    ShutdownSounds();



    Asura_PFX_Effect::InvalidateProjectCallback();

    m_bMajorBodyPartHit = false;
    m_bHasAttachImmediatePart = false;

    ShutdownXRay();


    Asura_FSFX_System::DisableAllOverrideMaps();



    for (unsigned int u = 0; u < m_uNumPaths; u++)
    {
        if (m_axPaths[u].m_eType == Sniper2_BulletPathNode::HITENT)

        {
            Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_axPaths[u].m_uEntity);
            if (pxActor != NULL)
            {
                pxActor->UnregisterControlledByBulletCam();
            }
            else

            {
                Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(m_axPaths[u].m_uEntity);
                if (pxVehicle != NULL)
                {
                    pxVehicle->UnregisterControlledByBulletCam();
                }
            }
        }


        delete m_axPaths[u].m_pxDetailedEntityHit;
        m_axPaths[u].m_pxDetailedEntityHit = NULL;
    }
    m_uNumPaths = 0;

    Sniper2_ClientEntity_Actor *pxFirer = Sniper2_ClientEntity_Actor::FindEntity(m_uFirerGuid);
    if (pxFirer != NULL)
    {
        pxFirer->UnregisterControlledByBulletCam();
    }
    m_uFirerGuid = 999;


    Sniper2_MessageBuffer::TriggerMessagesForPath(0xFFFFFFFF, m_uShotTicket);

    SetCurrentVictimGuid(999);

    RestoreTimeScale();

    Sniper2_Rotating_Camera_Analyser::Shutdown();

    Sniper2_Actor_HUDHandler::SetHUDEnabled(true, GUIMENU_ID_HUD);

    if (Sniper2_Game_Core::GetPlayer() && Sniper2_Game_Core::GetPlayer()->GetInputHandler())
    {
        Sniper2_Game_Core::GetPlayer()->GetInputHandler()->PopControlsIfNecessary();
    }

    m_bIsSynchronisedSequence = false;
}

// match: 0x01774670
void Sniper2_Bullet_Camera::SetupAndInitialiseByMessage(const Sniper2_Actor_Camera &xExistingCam, const Asura_Message &xMessage)
{






    if (IsActive())
    {
        if (m_bIsSynchronisedSequence && Sniper2_Settings::GetIsServer())
        {
            return;
        }
        else
        {
            Shutdown(false);
        }
    }

    Sniper2_SynchronisedBulletCam_Data xData;

    Sniper2_Msg_SynchronisedBulletCam::Receive(xData, xMessage.GetData());


    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x4B4DE38D, xData.m_uVictimBCBlueprintHash);
    if (pxBlueprint != NULL)
    {
        Setup(xExistingCam);

        Initialise(xData.m_axPaths, xData.m_uNumPaths, xData.m_uFirerGuid, 0, *pxBlueprint, xData.m_fScore, true, &xData);
    }
}
// match: 0x01774800
void Sniper2_Bullet_Camera::ApplyTimeScale(float fTimeScale)
{

    s_fBulletCamTimeScale = Asura_Maths::Max(fTimeScale, fSNIPER2_BULLETCAM_MIN_TIMESCALE);
}
// match: 0x017748E0
void Sniper2_Bullet_Camera::RestoreTimeScale()
{
    s_fBulletCamTimeScale = 1.0f;
}





// match: 0x01774930
void Sniper2_Bullet_Camera::InitialiseSounds(const Asura_Blueprint &xBlueprint)
{
    if (!m_bPresetQueued)
    {
        Asura_Sound_Mixer_System::QueuePreset(0x1E6CC312, -1.0f);
        m_bPresetQueued = true;
    }
    else
    {
        ASURA_ASSERT(false, "Sniper2_Bullet_Camera::InitialiseSounds() - Preset alreay queued .. hmmmm");
    }
}




// match: 0x01774A20
void Sniper2_Bullet_Camera::ShutdownSounds()
{

    if (m_iInFlightSoundHandle != -1)
    {
        Asura_Sound_Event_System::Stop(m_iInFlightSoundHandle, -1.0f, true);
        m_iInFlightSoundHandle = -1;
    }
    if (m_iCrescendoSoundHandle != -1)
    {
        Asura_Sound_Event_System::Stop(m_iCrescendoSoundHandle, -1.0f, true);
        m_iCrescendoSoundHandle = -1;
    }
    if (m_iImpactSoundHandle != -1)
    {
        Asura_Sound_Event_System::Stop(m_iImpactSoundHandle, -1.0f, true);
        m_iImpactSoundHandle = -1;
    }
    if (m_iOutroSoundHandle != -1)
    {
        Asura_Sound_Event_System::Stop(m_iOutroSoundHandle, -1.0f, true);
        m_iOutroSoundHandle = -1;
    }

    if (m_bPresetQueued)
    {
        Asura_Sound_Mixer_System::UnqueuePreset(0x1E6CC312, -1.0f);
        m_bPresetQueued = false;
    }
}
// match: 0x01774BB0
void Sniper2_Bullet_Camera::UpdatePhase(float &fRemainingTimeslice)
{
    Sniper2_BulletCam_Phase *pxCurrentPhase = m_apxPhases[m_uCurrentPhase];



    const Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL)
    {
        const Sniper2_Actor_InputHandler *pxInputHandler = pxPlayer->GetInputHandler();
        if (pxInputHandler != NULL)
        {
            if (pxInputHandler->GetControlMapValue(Sniper2_Actor_InputHandler::SKIP_CUTSCENE) != 0.0f)
            {
                pxCurrentPhase = NULL;
                m_uCurrentPhase = m_uNumPhases;
                fRemainingTimeslice = 0.0f;
            }
        }
    }


    if (pxCurrentPhase != NULL)
    {
        bool bPhaseChange = pxCurrentPhase->Update(fRemainingTimeslice) == false;

        if (bPhaseChange)
        {
            HandlePhaseChange();
        }
    }
    else {

        Shutdown(true);
    }
}
// match: 0x01774CF0
void Sniper2_Bullet_Camera::HandlePhaseChange()
{
    m_apxPhases[m_uCurrentPhase++]->EndPhase();
    if (m_uCurrentPhase < m_uNumPhases)
    {
        m_apxPhases[m_uCurrentPhase]->BeginPhase();
    }
    else {

        Shutdown(true);
    }
}




// match: 0x01774E00
void Sniper2_Bullet_Camera::GetRotationCameraPosAndOri(float fCirclingTargetElapsedTime, const Asura_Vector_3 &xHitPosition, const Asura_Vector_3 &xStartCirclingPosition, Asura_Vector_3 &xCameraPosition, Asura_Vector_3 &xCameraLookAtVector)
{
    Asura_Vector_3 xTranslatedPosition = xStartCirclingPosition - xHitPosition;


    Asura_Euler_3 xRotationAngle(0.0f, fCirclingTargetElapsedTime, 0.0f);
    Asura_Matrix_3x3 xRotationMatrix;
    xRotationAngle.ToMatrix(xRotationMatrix);


    xTranslatedPosition = xTranslatedPosition * xRotationMatrix;


    xTranslatedPosition += xHitPosition;


    xCameraPosition = xTranslatedPosition;
    xCameraLookAtVector = xHitPosition - xTranslatedPosition;
}
// match: 0x01774FF0
void Sniper2_Bullet_Camera::UpdateCompletedPaths()
{




    unsigned int uMax = m_uLastCompletedPath;
    for (unsigned int u = m_uLastCompletedPath + 1; u < m_uNumPaths; u++)
    {
        const Asura_Vector_3 xBulletToPoint = m_xCurrentBulletPos - m_axPaths[u].m_xPos;
        const Asura_Vector_3 xPointToPrevious = m_axPaths[u].m_xPos - m_axPaths[u - 1].m_xPos;

        if (xBulletToPoint * xPointToPrevious >= 0.0f)
        {
            uMax = u;
        }
        else

        {
            break;
        }
    }

    if (uMax != m_uLastCompletedPath)

    {
        Sniper2_MessageBuffer::TriggerMessagesForPath(uMax, m_uShotTicket);



        for (unsigned int u = m_uLastCompletedPath + 1; u <= uMax; u++)



        {
            if (m_axPaths[u].m_eType == Sniper2_BulletPathNode::HITENT && m_axPaths[u].m_uEntity != GetCurrentVictimGuid())

            {
                Sniper2_ClientEntity_Actor *pxVictim = Sniper2_ClientEntity_Actor::FindEntity(m_axPaths[u].m_uEntity);
                if (pxVictim != NULL)
                {
                    pxVictim->ActivateBulletCamAnimUpdates();
                    ActivateActorHitEffects(*pxVictim, u);
                    TriggerVictimExit(u);
                    ActivateVictimAnimation(u);
                }
            }
        }
        m_uLastCompletedPath = uMax;


        if (m_axPaths[uMax].m_eType == Sniper2_BulletPathNode::EXITENT || m_axPaths[uMax].m_eType == Sniper2_BulletPathNode::HITENV)
        {
            m_bFirstImpactPassed = true;


            if (m_axPaths[uMax].m_eType == Sniper2_BulletPathNode::EXITENT)
            {
                ProcessFirstActorHit();
            }
        }
    }
}
// match: 0x01775340
void Sniper2_Bullet_Camera::ActivateActorHitEffects(Sniper2_ClientEntity_Actor &xVictim, const unsigned int uPathNode)
{
    ASURA_ASSERT(uPathNode > 0, "Hit entity should never be at the zeroth path node.");

    Asura_Vector_3 xHitDirection = m_axPaths[uPathNode].m_xPos - m_axPaths[uPathNode - 1].m_xPos;
    xHitDirection.Normalise();




    int iBoneIndex = m_axPaths[uPathNode].m_uHitBoneID < Sniper2_Animation_BodyRig::MAX_BONES_IDS ? m_axPaths[uPathNode].m_uHitBoneID : -1;






    Sniper2_EntityDamage_ApplyToEntity xDamage(0, 0, 0.0f, GetOwnerGuid(), Asura_Timers::GetServerAbsoluteTime(), m_axPaths[uPathNode].m_xPos, xHitDirection, m_axPaths[uPathNode].m_xNormal, m_axPaths[uPathNode].m_uEntity, 0.0f, 0.0f, 0, 0, 0.0f, false, iBoneIndex, 0, 0, 999, -1, false, false, -1, 0);

    if (!xVictim.IsRagdoll())

    {
        if (m_axPaths[uPathNode].m_bActorKill || xVictim.IsDead())
        {
            xVictim.PlayDeathAnimFromBulletCam(xDamage);
        }
        else {

            xVictim.PlayFlinch(xDamage, false);


            xVictim.AllowNormalDeathAnimInBulletCam();
        }
    }


    if (m_axPaths[uPathNode].m_uEntity == m_uCurrentVictimGuid)
    {
        TriggerExternalDamageEffects(0);
    }
}
// match: 0x017756D0
void Sniper2_Bullet_Camera::SetCurrentVictimGuid(const unsigned int uGuid)
{

    if (m_uCurrentVictimGuid != 999)
    {
        Sniper2_ClientEntity_Actor *pxOldVictimActor = Sniper2_ClientEntity_Actor::FindEntity(m_uCurrentVictimGuid);
        if (pxOldVictimActor != NULL)
        {
            pxOldVictimActor->SetSuppressDamageEffectMessages(false);
        }
    }

    m_uCurrentVictimGuid = uGuid;
    m_uNextExpectedVictimEffect = 0;
    m_uCurrentVictimImpactCollisionType = 0;
    m_uCurrentVictimExitCollisionType = 0;

    if (uGuid == 999)

    {
        m_uNumCurrentVictimEffects = 0;
    }
    else

    {
        Sniper2_ClientEntity_Actor *pxVictimActor = Sniper2_ClientEntity_Actor::FindEntity(m_uCurrentVictimGuid);
        if (pxVictimActor != NULL)
        {
            pxVictimActor->SetSuppressDamageEffectMessages(true);
        }




        unsigned int uImpactPathNode = m_uNumPaths;
        for (unsigned int u = 0; u < m_uNumPaths; u++)
        {
            if (m_axPaths[u].m_uEntity == uGuid && m_axPaths[u].m_eType == Sniper2_BulletPathNode::HITENT)
            {
                uImpactPathNode = u;
                break;
            }
        }

        if (uImpactPathNode == m_uNumPaths)

        {
            m_uNumCurrentVictimEffects = 0;
        }
        else

        {
            m_axCurrentVictimEffects[0].m_xPosition = m_axPaths[uImpactPathNode].m_xPos;
            m_axCurrentVictimEffects[0].m_xNormal = m_axPaths[uImpactPathNode].m_xNormal;


            m_axCurrentVictimEffects[0].m_iBoneID = m_axPaths[uImpactPathNode].m_uHitBoneID < Sniper2_Animation_BodyRig::MAX_BONES_IDS ? m_axPaths[uImpactPathNode].m_uHitBoneID : -1;
            m_axCurrentVictimEffects[0].m_iAttachmentID = -1;
            m_axCurrentVictimEffects[0].m_bIsExit = false;
            m_uNumCurrentVictimEffects = 1;


            unsigned int uExitPathNode = m_uNumPaths;
            for (unsigned int u = uImpactPathNode + 1; u < m_uNumPaths; u++)
            {
                if (m_axPaths[u].m_uEntity == uGuid && m_axPaths[u].m_eType == Sniper2_BulletPathNode::EXITENT)
                {
                    uExitPathNode = u;
                    break;
                }
            }

            if (uExitPathNode == m_uNumPaths)



            { // RULE-EXCEPTION: R17, the target jumps over the rest from an empty block
            }
            else


            {
                if (m_axPaths[uImpactPathNode].m_pxDetailedEntityHit == NULL)


                {
                    m_axCurrentVictimEffects[1].m_xPosition = m_axPaths[uExitPathNode].m_xPos;
                    m_axCurrentVictimEffects[1].m_xNormal = m_axPaths[uExitPathNode].m_xNormal;


                    m_axCurrentVictimEffects[1].m_iBoneID = m_axPaths[uExitPathNode].m_uHitBoneID < Sniper2_Animation_BodyRig::MAX_BONES_IDS ? m_axPaths[uExitPathNode].m_uHitBoneID : -1;
                    m_axCurrentVictimEffects[1].m_iAttachmentID = -1;
                    m_axCurrentVictimEffects[1].m_bIsExit = true;
                    m_uNumCurrentVictimEffects = 2;
                }
                else

                {
                    m_uCurrentVictimImpactCollisionType = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_uImpactCollisionType;

                    m_uCurrentVictimExitCollisionType = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_uExitCollisionType;


                    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>, Sniper2_DetailedLOS_BoneSurfaceIntersection *, Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->BeginBoneIntersectionIteration();



                    if (xIterator.IsDone())


                    {
                        m_axCurrentVictimEffects[0].m_iBoneID = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_uImpactSurface;

                        m_axCurrentVictimEffects[0].m_iAttachmentID = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_iImpactAttachID;

                        m_axCurrentVictimEffects[1].m_xPosition = m_axPaths[uExitPathNode].m_xPos;
                        m_axCurrentVictimEffects[1].m_xNormal = m_axPaths[uExitPathNode].m_xNormal;

                        m_axCurrentVictimEffects[1].m_uSurface = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_uExitSurface;

                        m_axCurrentVictimEffects[1].m_iAttachmentID = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_iExitAttachID;
                        m_axCurrentVictimEffects[1].m_bIsExit = true;
                        m_uNumCurrentVictimEffects = 2;
                    }
                    else

                    {
                        const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxFirstIntersection = xIterator.GetData();

                        if (pxFirstIntersection == NULL || !pxFirstIntersection->m_xPosition.ApproximatelyEquals(m_axPaths[uImpactPathNode].m_xPos))


                        {
                            m_axCurrentVictimEffects[0].m_uSurface = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_uImpactSurface;

                            m_axCurrentVictimEffects[0].m_iAttachmentID = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_iImpactAttachID;
                        }
                        else

                        {
                            xIterator.Next();
                        }

                        while (!xIterator.IsDone())
                        {
                            const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxIntersection = xIterator.GetData();

                            if (pxIntersection != NULL && m_uNumCurrentVictimEffects < 8)

                            {
                                m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_xPosition = pxIntersection->m_xPosition;

                                m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_xNormal = pxIntersection->m_xNormal;

                                m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_iBoneID = pxIntersection->m_iBoneID;

                                m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_iAttachmentID = -1;

                                m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_bIsExit = pxIntersection->m_bIsExit;
                                m_uNumCurrentVictimEffects++;
                            }
                            xIterator.Next();
                        }



                        const Sniper2_DetailedLOS_BoneSurfaceIntersection *pxLastIntersection = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->GetLastBoneExit();


                        if (m_uNumCurrentVictimEffects < 8 && (pxLastIntersection == NULL || !pxLastIntersection->m_xPosition.ApproximatelyEquals(m_axPaths[uExitPathNode].m_xPos)))

                        {
                            m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_xPosition = m_axPaths[uExitPathNode].m_xPos;

                            m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_xNormal = m_axPaths[uExitPathNode].m_xNormal;

                            m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_uSurface = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_uExitSurface;

                            m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_iAttachmentID = m_axPaths[uImpactPathNode].m_pxDetailedEntityHit->m_iExitAttachID;
                            m_axCurrentVictimEffects[m_uNumCurrentVictimEffects].m_bIsExit = true;
                            m_uNumCurrentVictimEffects++;
                        }
                    }
                }
            }
        }
    }
}
// match: 0x01776080
void Sniper2_Bullet_Camera::InitialiseXRay(unsigned int uTarget)
{

    if (m_uXRayTarget != 999)
    {
        ShutdownXRay();
    }


    Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(uTarget, true);
    if (pxVictim != NULL && pxVictim->IsXRaySupported())

    {
        if (!dvs_bDisableAllFSFX) Asura_FSFX_System::EnableOverrideMap(0xD58C1FB1, true);



        Asura_Animation *pxAnim = pxVictim->GetAnimation();
        if (pxAnim != NULL)
        {
            if (dvs_bUseNewFX)

            {
                Sniper2_Animation_ProjectData &xProjectData = pxVictim->GetAnimProjectData();

                Sniper2_MeshRenderEffect *pxMeshRenderEffect = xProjectData.GetMeshRenderEffect();

                if (pxMeshRenderEffect == NULL)
                {
                    pxMeshRenderEffect = Sniper2_MeshRenderEffect::Create(SNIPER2_MESHRENDEREFFECT_XRAY);
                    xProjectData.SetMeshRenderEffect(pxMeshRenderEffect);
                }
                pxMeshRenderEffect->SetEnabled(true);


                Sniper2_MeshRenderEffect_XRay *pxEffectXRay = static_cast<Sniper2_MeshRenderEffect_XRay *>(pxMeshRenderEffect);
                pxEffectXRay->SetBulletOrigin(GetBulletPos());




                if (!m_bHasAttachImmediatePart)
                {
                    pxEffectXRay->SetInnerSphereScaleFactor(0.0f);
                }
            }
            else {

                pxAnim->SetRespectMaterialOverrides(true, true);
            }


            Sniper2_ClientEntity_Actor *pxActorVictim = Sniper2_ClientEntity_Actor::FindEntity(uTarget);
            if (pxActorVictim != NULL)

            {
                ASURA_ASSERT(pxAnim->GetSkin(SNIPER_SKIN_SLOT_TEMPORARY) == NULL, "Temporary skin slot already in use, can't be safely used for internals skin");

                pxAnim->SetSkin(pxActorVictim->GetSkinHashIDByIndex(2), SNIPER_SKIN_SLOT_TEMPORARY);
            }


            Asura_Container_InputState xInput;
            xInput.SetSingleInputState(0x0688A6AB);
            for (unsigned int u = 0; u < m_uNumDamagedBodyParts; u++)

            {
                const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0xF6388455, m_auBPDBlueprints[u]);
                if (pxBP != NULL)
                {
                    if (pxBP->GetParameterAsBool(0xF7CFB16C, false)) {

                        AttachBodyPartContainer(u, pxBP, pxAnim, xInput);
                    }
                    // vtable: 0x01A0C3DC
                    class UnhideImmediateSkinElementEnumerator : public Asura_Blueprint_ParameterEnumerator_ByHash {
                    public:
                        // match: 0x01776710
                        UnhideImmediateSkinElementEnumerator(Asura_Animation &xAnim) : m_xAnim(xAnim) {}
                        // match: 0x01776780
                        virtual void BeginEnumeration() {}

                        // match: 0x017767C0
                        virtual bool Enumerate(const unsigned int uIndex, const unsigned int uNameHash, const Asura_Value &xValue) {
                            int iElement = xValue.GetIntValue();
                            if (iElement >= 0) {

                                m_xAnim.SetSkinElementVisibility(iElement, true); }

                            return true; }
                        // match: 0x01776840
                        virtual void EndEnumeration(const bool bSuccess) {}
                    private:
                        Asura_Animation &m_xAnim;
                    };
                    UnhideImmediateSkinElementEnumerator xEnumerator(*pxAnim);

                    pxBP->EnumerateParameters(0x54C49B67, 2, xEnumerator);
                }
            }

            m_uXRayTarget = uTarget;
        }
    }
}
// match: 0x01776940
void Sniper2_Bullet_Camera::ShutdownXRay()
{

    for (unsigned int u = 0; u < m_uNumDamagedBodyParts; u++)
    {
        m_auBPDBlueprints[u] = 0;
        if (m_apxBPDContainerAttachments[u] != NULL)
        {
            if (m_apxBPDContainerAttachments[u]->IsLinked())
            {
                m_apxBPDContainerAttachments[u]->UnlinkAttachment(true);
            }
            else {

                delete m_apxBPDContainerAttachments[u];
            }

            m_apxBPDContainerAttachments[u] = NULL;
        }
    }
    m_uNumDamagedBodyParts = 0;


    Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uXRayTarget, true);
    if (pxVictim != NULL && pxVictim->GetAnimation() != NULL)
    {
        pxVictim->GetAnimation()->SetRespectMaterialOverrides(false, true);
        Sniper2_Animation_ProjectData &xProjectData = pxVictim->GetAnimProjectData();
        if (xProjectData.GetMeshRenderEffect() && xProjectData.GetMeshRenderEffect()->GetType() == SNIPER2_MESHRENDEREFFECT_XRAY)
        {
            xProjectData.SetMeshRenderEffect(NULL);
        }



        Sniper2_ClientEntity_Actor *pxActorVictim = Sniper2_ClientEntity_Actor::FindEntity(m_uXRayTarget);
        if (pxActorVictim != NULL)
        {
            pxActorVictim->GetAnimation()->SetSkin(0, SNIPER_SKIN_SLOT_TEMPORARY);
        }
    }

    m_uXRayTarget = 999;
}
// match: 0x01776C50
void Sniper2_Bullet_Camera::PlayBulletTravelEvent(unsigned int uEventHash)
{
    if (m_iInFlightSoundHandle == -1)
    {
        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uEventHash);
        if (pxEvent != NULL)

        {
            Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iInFlightSoundHandle, &m_xCurrentBulletPos, 1.0f, 999, 1.0f);
        }
    }
}
// match: 0x01776D00
void Sniper2_Bullet_Camera::PlayCrescendoEvent(unsigned int uEventHash)
{
    if (m_iCrescendoSoundHandle == -1)
    {
        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uEventHash);
        if (pxEvent != NULL)
        {
            Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iCrescendoSoundHandle, NULL, 1.0f, 999, 1.0f);
        }
    }
}
// match: 0x01776DB0
float Sniper2_Bullet_Camera::GetTimeElapsed() const
{
    if (m_uCurrentPhase >= m_uNumPhases) { return 0.0f; }

    float fTimeElapsed = 0.0f;
    for (unsigned int u = 0; u < m_uCurrentPhase; u++)
    {
        fTimeElapsed += m_apxPhases[u]->GetDuration();
    }
    if (m_apxPhases[m_uCurrentPhase] != NULL)
    {
        fTimeElapsed += m_apxPhases[m_uCurrentPhase]->GetTimeElapsed();
    }

    return fTimeElapsed;
}
// match: 0x01776F30
float Sniper2_Bullet_Camera::GetTimeRemaining() const
{
    if (m_uCurrentPhase >= m_uNumPhases) { return 0.0f; }

    float fTimeRemaining = 0.0f;
    if (m_apxPhases[m_uCurrentPhase] != NULL)
    {
        fTimeRemaining += m_apxPhases[m_uCurrentPhase]->GetTimeRemaining();
    }
    for (unsigned int u = m_uCurrentPhase + 1; u < m_uNumPhases; u++)
    {
        fTimeRemaining += m_apxPhases[u]->GetDuration();
    }

    return fTimeRemaining;
}
// match: 0x01777090
float Sniper2_Bullet_Camera::GetTimeIncrement() const
{
    if (Asura_Timers::GetGameTimeScale() == 0.0f)

    {
        return 0.0f;
    }

    return Asura_Timers::GetFrameTime();
}



// match: 0x01777100
void Sniper2_Bullet_Camera::Update()
{
    const float fPreviousTimeRemaining = GetTimeRemaining();

    const float fTimeIncrement = GetTimeIncrement();
    float fRemainingTimeIncrement = fTimeIncrement;
    while (fRemainingTimeIncrement > 0.0f && m_uCurrentPhase < m_uNumPhases)
    {
        UpdatePhase(fRemainingTimeIncrement);
    }

    if (m_uCurrentPhase < m_uNumPhases)
    {
        Sniper2_BulletCam_Phase *pxCurrentPhase = m_apxPhases[m_uCurrentPhase];

        ApplyTimeScale(pxCurrentPhase->GetGameTimeScale());

        Asura_Vector_3 xCamPos;
        Asura_Matrix_3x3 xCamOri;
        pxCurrentPhase->UpdatePositions(m_xCurrentBulletPos, xCamPos, xCamOri);

        SetCameraPosition(xCamPos);
        SetCameraOrientation(xCamOri);
        m_xCameraEuler.FromMatrix(m_xCameraOrientation);

        m_fCameraFOV = pxCurrentPhase->GetFieldOfView();

        m_fSpinAngle += pxCurrentPhase->GetBulletSpinRate() * fTimeIncrement;
        if (m_bFirstImpactPassed)
        {
            m_fTumbleAngle += pxCurrentPhase->GetBulletSpinRate() * dbg_fTumbleProportionOfSpinRate * fTimeIncrement;
        }


        if (m_iInFlightSoundHandle != -1)
        {
            if (Asura_Sound_Event_System::IsPlaying(m_iInFlightSoundHandle))
            {
                Asura_Sound_Event_System::UpdatePosition(m_iInFlightSoundHandle, m_xCurrentBulletPos);
            }
        }


        const float fNewTimeRemaining = GetTimeRemaining();
        if (fPreviousTimeRemaining > m_fOutroSoundTriggerTime && m_fOutroSoundTriggerTime >= fNewTimeRemaining)
        {
            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(m_uOutroSoundEvent);
            if (pxEvent != NULL)
            {
                Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iOutroSoundHandle, &m_xCurrentBulletPos, 1.0f, 999, 1.0f);
            }
        }

        UpdateCompletedPaths();


        for (unsigned int u = 0; u < m_uNumDamagedBodyParts; u++)


        {
            if (m_apxBPDContainerAttachments[u] != NULL && !m_apxBPDContainerAttachments[u]->IsLinked())
            {
                delete m_apxBPDContainerAttachments[u];
                m_apxBPDContainerAttachments[u] = NULL;
            }
        }
    }
}
// match: 0x01777750
Sniper2_ClientEntity_Actor *Sniper2_Bullet_Camera::GetFirer() const
{
    return Sniper2_ClientEntity_Actor::FindEntity(m_uFirerGuid);
}
// match: 0x017777B0
void Sniper2_Bullet_Camera::Render()
{
    if (IsActive())
    {
        Sniper2_BulletCam_Phase *pxCurrentPhase = m_apxPhases[m_uCurrentPhase];

        Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uXRayTarget, true);
        if (pxCurrentPhase != NULL && pxVictim != NULL && pxVictim->GetAnimation() != NULL)
        {
            Sniper2_Animation_ProjectData &xProjectData = pxVictim->GetAnimProjectData();
            Sniper2_MeshRenderEffect *pxMeshRenderEffect = xProjectData.GetMeshRenderEffect();

            if (pxMeshRenderEffect != NULL && pxMeshRenderEffect->GetType() == SNIPER2_MESHRENDEREFFECT_XRAY)
            {
                Sniper2_MeshRenderEffect_XRay *pxEffectXRay = static_cast<Sniper2_MeshRenderEffect_XRay *>(pxMeshRenderEffect);

                pxEffectXRay->SetBulletAnimation(m_pxBulletSkin);

                Asura_Vector_3 xXRayPosition;
                Asura_Matrix_3x3 xXRayOrientation;
                float fXRayRadius;
                pxCurrentPhase->GetXRayPosition(xXRayPosition, xXRayOrientation, fXRayRadius);

                if (!pxCurrentPhase->GetXRayOriginLocked())
                {
                    pxEffectXRay->SetBulletOrigin(xXRayPosition);
                }
                pxEffectXRay->SetBulletPosition(xXRayPosition, xXRayOrientation);
                pxEffectXRay->SetSphereScaleFactor(fXRayRadius);

                if (m_bHasAttachImmediatePart)
                {
                    pxCurrentPhase->GetInnerXRayPosition(xXRayPosition, xXRayOrientation, fXRayRadius);

                    pxEffectXRay->SetInnerOrigin(xXRayPosition);
                    pxEffectXRay->SetInnerPosition(xXRayPosition, xXRayOrientation);
                    pxEffectXRay->SetInnerSphereScaleFactor(fXRayRadius);
                }
            }
        }

        if (pxCurrentPhase != NULL)
        {
            pxCurrentPhase->Render();
        }
    }


    if (dvs_bRenderLastSequence && dvs_uLastVictimGuid != 999)
    {
        unsigned int uX = 5;
        unsigned int uY = 10;
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Victim: %d", dvs_uLastVictimGuid);
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Sequence ID: %d", dvs_uLastSequenceIndex);
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Start phase ID: %d", dvs_uLastStartIndex);
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Travel phase ID: %d", dvs_uLastTravelIndex);
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Hit phase ID: %d", dvs_uLastHitIndex);
    }



    if (dvs_bRenderLastRotatingCameraAnalysis)
    {
        Sniper2_Rotating_Camera_Analyser::RenderDebugInfo();
    }

}
// match: 0x01777E60
void Sniper2_Bullet_Camera::Render_Deferred()
{
    if (IsActive())
    {
        if (m_pxBulletSkin != NULL)


        {
            Asura_Euler_3 xSpinAndTumbleEuler(m_fTumbleAngle * dbg_fTumbleTiltProportion, (1.0f - dbg_fTumbleTiltProportion) * m_fTumbleAngle, m_fSpinAngle);
            Asura_Matrix_3x3 xSpinAndTumbleMatrix;
            xSpinAndTumbleEuler.ToMatrix(xSpinAndTumbleMatrix);

            Asura_Maths::OrientationFromDirection(m_xBulletOriMatrix, m_xDirection);
            m_xBulletOriMatrix = m_xBulletOriMatrix * xSpinAndTumbleMatrix;

            m_pxBulletSkin->SetPositionAndOrientation(m_xCurrentBulletPos, m_xBulletOriMatrix);
            m_pxBulletSkin->Update(-1.0f, true);
            m_pxBulletSkin->Render(0x10000000, 0xFFFFFFFF);


            if (!m_bFirstActorHitPassed && m_uTrailPFXID != 0)
            {
                Asura_Vector_3 xPFXPos;
                Asura_Matrix_3x3 xPFXOri;
                if (m_pxBulletSkin->GetMarkerLocationFromHash(0xBA632778, &xPFXPos, &xPFXOri, true, -1))
                {
                    Asura_PFX_System::SetEffectPosition(m_uTrailPFXID, xPFXPos, xPFXOri, false);
                }
            }
        }
    }
}
// match: 0x01778140
bool Sniper2_Bullet_Camera::GetCameraNearClipOverride(float *pfNearClip) const
{
    return false;
}
// match: 0x01778180
bool Sniper2_Bullet_Camera::IsHandlingMuzzleFlash(unsigned int uFirerGuid) const
{

    if (uFirerGuid == m_uFirerGuid && m_uMuzzleFlashOverridePFXEffect != 0)
    {
        return true;
    }

    return false;
}
// match: 0x017781E0
bool Sniper2_Bullet_Camera::UpdateCustomPFX(const Asura_PFX_Effect *pxSourceEffect)
{






    if (!dvs_bProjectRenderPFXEnabled)
    {
        return false;
    }

    if (pxSourceEffect != NULL)




    {
        if (dvs_bProjectRenderPFXUseFullBB)

        {
            const Asura_Bounding_Box &xBB = pxSourceEffect->GetBoundingBox();
            Asura_Vector_3 xMax = xBB.GetMax();
            Asura_Vector_3 xMin = xBB.GetMin();


            if (s_xVictimPlane.CalculateClosestDistance(xMax) > 0.0f && s_xVictimPlane.CalculateClosestDistance(xMin) > 0.0f)

            {
                return false;
            }


            if (s_xCameraPlane.CalculateClosestDistance(xMax) < 0.0f && s_xCameraPlane.CalculateClosestDistance(xMin) < 0.0f)


            {
                return false;
            }
        }
        else

        {
            const Asura_Vector_3 &xPFXPos = pxSourceEffect->GetPosition();

            if (s_xVictimPlane.CalculateClosestDistance(xPFXPos) > 0.0f)

            {
                return false;
            }

            if (s_xCameraPlane.CalculateClosestDistance(xPFXPos) < 0.0f)


            {
                return false;
            }
        }



        return true;
    }


    return false;
}
// match: 0x017784E0
void Sniper2_Bullet_Camera::SetupPFXProjectRenderPlanes(const Asura_Vector_3 &xVictimPosition)
{

    Asura_Vector_3 xCameraPos(GetCameraPosition());
    Asura_Vector_3 xLookAt = xVictimPosition - xCameraPos;
    xLookAt.Normalise();

    Asura_Plane xTempVictimPlane(xVictimPosition, xLookAt);
    s_xVictimPlane = xTempVictimPlane;

    Asura_Plane xTempCameraPlane(xCameraPos, xLookAt);
    s_xCameraPlane = xTempCameraPlane;
}

// match: 0x01778960
static bool ConsoleCmd_SetTimeScaleToPoint03(bool bHelp)
{
    if (bHelp)

    {
        Asura_CommandConsole::Printf(L"Set the timescale to 0.03, making it less awkward to get the correct bullet cam testing conditions set in Tools.");
    }
    else
    {
        Asura_Timers::SetGameTimeScale(0.03f);
    }
    return true;
}


// match: 0x01778720
void Sniper2_Bullet_Camera::AddConsoleCmdsAndVars()
{

    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.ProjectPFXRenderEnabled", &dvs_bProjectRenderPFXEnabled);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.ProjectPFXCheckFullBB", &dvs_bProjectRenderPFXUseFullBB);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.DisableAllFSFX", &dvs_bDisableAllFSFX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.UseNewFX", &dvs_bUseNewFX);

    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.LastSequence.Render", &dvs_bRenderLastSequence);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.LastSequence.Victim", &dvs_uLastVictimGuid, 0, 0x7FFFFFFF).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.LastSequence.SequenceID", &dvs_uLastSequenceIndex, 1, 16).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.LastSequence.StartPhaseID", &dvs_uLastStartIndex, 1, 16).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.LastSequence.TravelPhaseID", &dvs_uLastTravelIndex, 1, 16).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.LastSequence.HitPhaseID", &dvs_uLastHitIndex, 1, 16).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.LastSequence.RenderRotatingCameraAnalysis", &dvs_bRenderLastRotatingCameraAnalysis);

    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.ForceSequence.Active", &dvs_bUseForcedSequence);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.ForceSequence.SequenceID", &dvs_uForceSequenceIndex, 1, 16);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.ForceSequence.StartPhaseID", &dvs_uForceStartIndex, 1, 16);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.ForceSequence.TravelPhaseID", &dvs_uForceTravelIndex, 1, 16);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.ForceSequence.HitPhaseID", &dvs_uForceHitIndex, 1, 16);

    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.RetryScoreAdjustment", &dvs_fRetryScoreAdjustment, 0.0f, 1.0f);

    Asura_CommandConsole::AddCmd(L"SetTimeScaleToPoint03", ConsoleCmd_SetTimeScaleToPoint03);

}
// match: 0x017789E0
bool Sniper2_Bullet_Camera::IsPathValid(const Sniper2_BulletPathNode *pxPoints, unsigned int uNumPoints)
{




    return true;
}
// match: 0x01778A10
const Asura_Vector_3 &Sniper2_Bullet_Camera::GetDamagedBodyPartCentre(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_uNumDamagedBodyParts, "Damaged body part index out of range.");
    return m_axBPDPositions[uIndex];
}
// match: 0x01778AE0
const Asura_Vector_3 &Sniper2_Bullet_Camera::GetVictimEffectPosition(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_uNumCurrentVictimEffects, "Victim effect index out of range.");
    return m_axCurrentVictimEffects[uIndex].m_xPosition;
}
// match: 0x01778BB0
void Sniper2_Bullet_Camera::AddBodyPartToDamage(unsigned int uBlueprintID, const Asura_Vector_3 &xPosition)
{
    if (m_uNumDamagedBodyParts < uSNIPER2_MAX_DAMAGED_BODY_PARTS)
    {
        m_auBPDBlueprints[m_uNumDamagedBodyParts] = uBlueprintID;
        m_axBPDPositions[m_uNumDamagedBodyParts] = xPosition;
        m_uNumDamagedBodyParts++;



        m_bBodyPartRewardsPermitted = false;
    }
}
// match: 0x01778C70
void Sniper2_Bullet_Camera::TriggerInternalDamageEffect(unsigned int uPartIndex)
{
    if (uPartIndex < m_uNumDamagedBodyParts && m_auBPDBlueprints[uPartIndex] != 0)

    {
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0xF6388455, m_auBPDBlueprints[uPartIndex]);

        Asura_Container_InputState xInput;
        xInput.SetSingleInputState(0x766B9619);
        if (m_apxBPDContainerAttachments[uPartIndex] != NULL)

        {
            m_apxBPDContainerAttachments[uPartIndex]->ChangeState(xInput);
        }
        else


        {
            Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uCurrentVictimGuid, true);
            Asura_Animation *pxAnim = pxVictim ? pxVictim->GetAnimation() : NULL;

            AttachBodyPartContainer(uPartIndex, pxBP, pxAnim, xInput);
        }


        if (uPartIndex == 0 && m_iImpactSoundHandle == -1)

        {
            PlayMainImpactSound();
        }
        else

        {
            PlayBodyPartDestructionSound();
        }

        m_bFirstImpactPassed = true;


        ProcessFirstActorHit();


        if (m_bBodyPartRewardsPermitted && pxBP != NULL)

        {
            unsigned int uEventHash = pxBP->GetParameterAsHash(0x35E448CB, 0);
            if (uEventHash != 0)
            {
                Sniper2_Rewards_System::HandleEvent(uEventHash, 0);
            }
        }
    }
}


// match: 0x01778F30
void Sniper2_Bullet_Camera::AttachBodyPartContainer(unsigned int uPartIndex, const Asura_Blueprint *pxBP, Asura_Animation *pxAnim, const Asura_Container_InputState &xInputState)
{
    if (pxAnim != NULL && pxBP != NULL)

    {
        int iDBPSkinElementOff = pxBP->GetParameterAsInt(0x0F7091E0, -1);
        if (iDBPSkinElementOff >= 0)
        {
            pxAnim->SetSkinElementVisibility(iDBPSkinElementOff, false);
        }
        int iDBPSkinElementOff2 = pxBP->GetParameterAsInt(0xF5939FA4, -1);
        if (iDBPSkinElementOff2 >= 0)
        {
            pxAnim->SetSkinElementVisibility(iDBPSkinElementOff2, false);
        }
        int iDBPSkinElementOn = pxBP->GetParameterAsInt(0x6BDA574E, -1);
        if (iDBPSkinElementOn >= 0)
        {
            pxAnim->SetSkinElementVisibility(iDBPSkinElementOn, true);
        }

        unsigned int uMarker = pxBP->GetParameterAsHash(0x714F9FB5, 0);
        if (uMarker != 0)


        {
            unsigned int uContainer = pxBP->GetParameterAsHash(0xE7814C81, 0);
            if (uContainer != 0)

            {
                m_apxBPDContainerAttachments[uPartIndex] = new
                    Asura_AnimationAttachment_ClientContainerInstance(uContainer, xInputState, m_uCurrentVictimGuid);

                if (m_apxBPDContainerAttachments[uPartIndex] != NULL && m_apxBPDContainerAttachments[uPartIndex]->LinkAttachment(pxAnim, uMarker, false))


                {
                    m_apxBPDContainerAttachments[uPartIndex]->SetID(0xC01A3A6A + uPartIndex);

                    return;
                }

                delete m_apxBPDContainerAttachments[uPartIndex];
                m_apxBPDContainerAttachments[uPartIndex] = NULL;
            }
        }
    }

}
// match: 0x01779200
const Asura_Vector_3 &Sniper2_Bullet_Camera::GetDamagedBodyPartPreferredCamDirection(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_uNumDamagedBodyParts, "Damaged body part index out of range.");
    return m_axBPDPreferredDirections[uIndex];
}
// match: 0x017792D0
void Sniper2_Bullet_Camera::GetOverallPreferredCamDirection(Asura_Vector_3 &xDirection) const
{

    if (m_uNumDamagedBodyParts > 0)
    {
        xDirection = GetDamagedBodyPartPreferredCamDirection(0);

        return;
    }
    xDirection = GetVictimPreferredCamDirection();

}

// match: 0x017793A0
const Asura_Blueprint *Sniper2_Bullet_Camera::SetupBodyPartDamage(const Sniper2_SynchronisedBulletCam_Data *pxSynchronisationData)
{






    const Asura_Blueprint *pxOverrideBlueprint = NULL;

    m_bBodyPartRewardsPermitted = true;

    unsigned int uHitNode = 0;

    while (uHitNode < m_uNumPaths && !(m_axPaths[uHitNode].m_eType == Sniper2_BulletPathNode::HITENT && m_axPaths[uHitNode].m_bBCFatalHit && m_axPaths[uHitNode].m_uEntity == m_uCurrentVictimGuid))
    {
        uHitNode++;
    }


    const Sniper2_ClientEntity_PhysicalObject *pxVictim = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uCurrentVictimGuid, true);
    if (pxVictim == NULL || uHitNode == m_uNumPaths) { return pxOverrideBlueprint; }


    const Sniper2_ClientEntity_Actor *pxVictimActor = Sniper2_ClientEntity_Actor::FindEntity(m_uCurrentVictimGuid);
    if (pxSynchronisationData != NULL)
    {
        Asura_Animation *pxAnim = NULL;
        if (pxVictimActor != NULL)
        {
            pxAnim = pxVictimActor->GetAnimation();
        }
        if (pxAnim != NULL)


        {
            ASURA_ASSERT(pxAnim->GetSkin(SNIPER_SKIN_SLOT_TEMPORARY) == NULL, "Temporary skin slot already in use, can't be safely used for internals skin");

            pxAnim->SetSkin(pxVictimActor->GetSkinHashIDByIndex(2), SNIPER_SKIN_SLOT_TEMPORARY);
        }

        m_uNumDamagedBodyParts = pxSynchronisationData->m_uNumDamagedBodyParts;
        for (unsigned int u = 0; u < m_uNumDamagedBodyParts; u++)
        {
            m_auBPDBlueprints[u] = pxSynchronisationData->m_auBPDBlueprints[u];

            const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0xF6388455, m_auBPDBlueprints[u]);
            if (pxBP != NULL)
            {
                Asura_OBB xOBB;
                FillDamagedBodyPartOBB(xOBB, *pxBP, *pxVictim);
                m_axBPDPositions[u] = Asura_Vector_3(xOBB.GetCentre());
            }
        }

        if (pxAnim != NULL)
        {
            pxAnim->SetSkin(0, SNIPER_SKIN_SLOT_TEMPORARY);
        }


        m_bBodyPartRewardsPermitted = false;
    }
    else if (pxVictimActor != NULL)

    {
        Asura_Vector_3 xExitPos;
        bool bHasExit = GetVictimExitWoundPosition(uHitNode, xExitPos);

        if (bHasExit)
        {
            Asura_Vector_3 xDirection = xExitPos - m_axPaths[uHitNode].m_xPos;
            xDirection.Normalise();

            Asura_AVector3 xRayOrigin(m_axPaths[uHitNode].m_xPos);
            Asura_AVector3 xRayDirection(xDirection);

            FindBodyPartsToDamage(xRayOrigin, xRayDirection);
        }
    }
    else

    {
        const Sniper2_ClientEntity_Vehicle *pxVehicleVictim = Sniper2_ClientEntity_Vehicle::FindEntity(m_uCurrentVictimGuid);

        if (pxVehicleVictim != NULL && m_axPaths[uHitNode].m_pxDetailedEntityHit != NULL && m_axPaths[uHitNode].m_pxDetailedEntityHit->m_iImpactAttachID != -1)

        {
            const Asura_Animation *pxAnim = pxVehicleVictim->GetAnimation();
            if (pxAnim != NULL)

            {
                const Asura_AnimationAttachment *pxAttach = pxAnim->GetAttachmentByID(m_axPaths[uHitNode].m_pxDetailedEntityHit->m_iImpactAttachID);
                const Asura_Hierarchy_Skin *pxSkin = pxAnim->GetSkin(0);
                if (pxAttach != NULL && pxSkin != NULL)
                {
                    int iMarkerIndex = pxAttach->GetMarkerPointIndex();
                    unsigned int uMarkerHash = pxSkin->GetMarkerPointHashID(iMarkerIndex);

                    unsigned int uDBPHash = pxVehicleVictim->GetDamagedBodyPartFromMarker(uMarkerHash);
                    if (uDBPHash != 0)
                    {
                        m_auBPDBlueprints[0] = uDBPHash;
                        m_axBPDPositions[0] = m_axPaths[uHitNode].m_xPos;
                        m_uNumDamagedBodyParts = 1;
                        m_bMajorBodyPartHit = false;
                    }
                }
            }
        }
    }

    const Asura_Matrix_3x3 &xVictimOri = pxVictim->GetCurrentOrientation();
    Asura_Vector_3 xFacingDir(xVictimOri.e13, 0.0f, xVictimOri.e33);
    if (xFacingDir.ApproximatelyEquals(Asura_Maths::ZeroVector3))
    {
        xFacingDir.x = 0.0f;
        xFacingDir.z = 1.0f;
    }
    else {

        xFacingDir.Normalise();
    }
    Asura_Matrix_3x3 xFlatOri;
    Asura_Maths::OrientationFromDirection(xFlatOri, xFacingDir);
    m_bHasAttachImmediatePart = false;

    for (unsigned int u = 0; u < m_uNumDamagedBodyParts; u++)

    {
        const Asura_Blueprint *pxDBPBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xF6388455, m_auBPDBlueprints[u]);
        float fPreferredAngle = 0.0f;
        bool bUseActorDirection = true;

        if (pxDBPBlueprint != NULL)

        {
            if (u == 0 && pxSynchronisationData == NULL)

            {
                unsigned int uSequenceOverride = pxDBPBlueprint->GetParameterAsHash(0x3C3875A6, 0);
                if (uSequenceOverride != 0)

                {
                    pxOverrideBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x4B4DE38D, uSequenceOverride);
                }
            }


            fPreferredAngle = Asura_Maths::DegToRad(pxDBPBlueprint->GetParameterAsFloat(0x9C5414F2, 0.0f));

            bUseActorDirection = pxDBPBlueprint->GetParameterAsBool(0xFD5DD23B, false);

            m_bHasAttachImmediatePart |= pxDBPBlueprint->GetParameterAsBool(0xF7CFB16C, false);
        }

        if (bUseActorDirection)
        {
            m_axBPDPreferredDirections[u] = GetVictimPreferredCamDirection();
        }
        else

        {
            float fSin, fCos;
            Asura_Maths::SinCos(fPreferredAngle, fSin, fCos);
            Asura_Vector_3 xDirection(fSin, 0.0f, fCos);

            m_axBPDPreferredDirections[u] = xDirection * xFlatOri;
        }
    }

    return pxOverrideBlueprint;
}

// match: 0x01779FB0
void Sniper2_Bullet_Camera::FindBodyPartsToDamage(const Asura_AVector3 &xRayOrigin, const Asura_AVector3 &xRayDirection)
{

    Sniper2_ClientEntity_Actor *pxVictim = Sniper2_ClientEntity_Actor::FindEntity(m_uCurrentVictimGuid);
    if (pxVictim != NULL)
    {
        Asura_Animation *pxAnim = pxVictim->GetAnimation();
        if (pxAnim != NULL)


        {
            ASURA_ASSERT(pxAnim->GetSkin(SNIPER_SKIN_SLOT_TEMPORARY) == NULL, "Temporary skin slot already in use, can't be safely used for internals skin");

            pxAnim->SetSkin(pxVictim->GetSkinHashIDByIndex(2), SNIPER_SKIN_SLOT_TEMPORARY);





            unsigned int uNumberOfDamageableBodyParts = Asura_Blueprint_System::GetNumChildBlueprints(0xF6388455, 0x0585A9F5, false);
            float afMinSquaredDistsFromRay[uSNIPER2_MAX_DAMAGED_BODY_PARTS];
            for (unsigned int u = 0; u < uSNIPER2_MAX_DAMAGED_BODY_PARTS; u++)
            {
                afMinSquaredDistsFromRay[u] = LargeFloat;
            }
            Asura_Vector_3 xUAOrigin(xRayOrigin);
            Asura_Vector_3 xUADirection(xRayDirection);

            if (uNumberOfDamageableBodyParts > 0)
            {
                for (unsigned int u = 0; u < uNumberOfDamageableBodyParts; u++)


                {
                    const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetChildBlueprint(0xF6388455, 0x0585A9F5, false, u);
                    if (pxBP != NULL)


                    {
                        if (Asura_Blueprint_System::GetNumChildBlueprints(0xF6388455, pxBP->GetHashID(), false) == 0)
                        {
                            Asura_OBB xOBB;
                            if (FillDamagedBodyPartOBB(xOBB, *pxBP, *pxVictim))
                            {
                                if (Sniper2_Maths::RayIntersectsOBB(xRayOrigin, xRayDirection, xOBB, NULL, NULL, NULL, NULL))
                                {
                                    bool bMajorHit = pxBP->GetParameterAsBool(0x7CFA60AB, false);
                                    if (bMajorHit && !m_bMajorBodyPartHit)

                                    {
                                        for (unsigned int v = 0; v < m_uNumDamagedBodyParts; v++)
                                        {
                                            m_auBPDBlueprints[v] = 0;
                                        }
                                        m_uNumDamagedBodyParts = 0;
                                        m_bMajorBodyPartHit = true;
                                    }
                                    else if (!bMajorHit && m_bMajorBodyPartHit)

                                    {
                                        continue;
                                    }

                                    Asura_Vector_3 xCentre(xOBB.GetCentre());


                                    float fDistFromRay = Asura_Maths::GetMinDistSqdBetweenLineSegmentAndRay(xUAOrigin, xUADirection, xCentre, Asura_Maths::ZeroVector3);
                                    if (m_uNumDamagedBodyParts == 3)
                                    {
                                        float fGreatest = LargeFloat;
                                        unsigned int uGreatestIndex = 0;
                                        for (unsigned int v = 0; v < 3; v++)
                                        {
                                            if (fGreatest > afMinSquaredDistsFromRay[v])
                                            {
                                                fGreatest = afMinSquaredDistsFromRay[v];
                                                uGreatestIndex = v;
                                            }
                                        }

                                        if (fDistFromRay >= fGreatest)

                                        {
                                            continue;
                                        }


                                        for (unsigned int v = uGreatestIndex; v < 3 - 1; v++)
                                        {
                                            m_auBPDBlueprints[v] = m_auBPDBlueprints[v + 1];
                                            m_axBPDPositions[v] = m_axBPDPositions[v + 1];
                                            afMinSquaredDistsFromRay[v] = afMinSquaredDistsFromRay[v + 1];
                                        }
                                        m_uNumDamagedBodyParts--;
                                    }


                                    unsigned int uInsertionPoint = 0;

                                    while (uInsertionPoint < m_uNumDamagedBodyParts && (xCentre - m_axBPDPositions[uInsertionPoint]) * xUADirection > 0.0f)
                                    {
                                        uInsertionPoint++;
                                    }
                                    for (unsigned int v = m_uNumDamagedBodyParts; v > uInsertionPoint; v--)
                                    {
                                        m_auBPDBlueprints[v] = m_auBPDBlueprints[v - 1];
                                        m_axBPDPositions[v] = m_axBPDPositions[v - 1];
                                        afMinSquaredDistsFromRay[v] = afMinSquaredDistsFromRay[v - 1];
                                    }
                                    m_auBPDBlueprints[uInsertionPoint] = pxBP->GetHashID();
                                    m_axBPDPositions[uInsertionPoint] = xCentre;
                                    afMinSquaredDistsFromRay[uInsertionPoint] = fDistFromRay;
                                    m_uNumDamagedBodyParts++;
                                }
                            }
                        }
                    }
                }
            }


            pxAnim->SetSkin(0, SNIPER_SKIN_SLOT_TEMPORARY);
        }
    }
}
// match: 0x0177A7B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Bullet_Camera::FillDamagedBodyPartOBB(Asura_OBB &xOBB, const Asura_Blueprint &xBP, const Sniper2_ClientEntity_PhysicalObject &xVictim) const
{
    Asura_AVector3 xOBBExtents = Asura_Maths::ZeroAVector3;
    Asura_Value xValue;
    if (xBP.GetParameterValueByHashID(0xF1543DD3, xValue))
    {
        xOBBExtents.SetX(xValue.GetFloatValue());
    }
    if (xBP.GetParameterValueByHashID(0x263A7914, xValue))
    {
        xOBBExtents.SetY(xValue.GetFloatValue());
    }
    if (xBP.GetParameterValueByHashID(0x5B20B455, xValue))
    {
        xOBBExtents.SetZ(xValue.GetFloatValue());
    }


    xOBB.SetHalfExtents(xOBBExtents);


    unsigned int uMarker = 0;
    if (xBP.GetParameterValueByHashID(0x714F9FB5, xValue))
    {
        uMarker = xValue.GetHashIDValue();

        if (uMarker != 0)
        {
            Asura_Vector_3 xDamagedPartPosition;
            Asura_Matrix_3x3 xDamagedPartOrientation;


            if (xVictim.GetMarkerLocationFromHash(uMarker, &xDamagedPartPosition, &xDamagedPartOrientation, true, -1, false))
            {
                xOBB.SetCentre(Asura_AVector3(xDamagedPartPosition));
                xOBB.SetOrientation(Asura_AMatrix3x3(xDamagedPartOrientation));
                return true;
            }
        }
    }

    return false;
}
// match: 0x0177AAA0
void Sniper2_Bullet_Camera::PlayMainImpactSound()
{


    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uHitPhaseBlueprintHash);
    if (pxBlueprint == NULL)

    {
        pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uTravelPhaseBlueprintHash);
    }
    if (pxBlueprint != NULL)

    {
        unsigned int uSoundEvent = pxBlueprint->GetParameterAsHash(0x4347BF02, 0);

        bool bDestroyAtEnd = pxBlueprint->GetParameterAsBool(0x528DD77A, true);

        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEvent);
        if (pxEvent != NULL)
        {
            int *piHandleToStore = bDestroyAtEnd ? &m_iImpactSoundHandle : NULL;
            Asura_Sound_Event_System::PlayEvent(pxEvent, piHandleToStore, &m_xCurrentBulletPos, 1.0f, 999, 1.0f);
        }
    }


    StopTravelSounds();
}
// match: 0x0177AC00
void Sniper2_Bullet_Camera::PlayOtherImpactSound(const unsigned int uSoundParamHash)
{

    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uHitPhaseBlueprintHash);
    if (pxBlueprint == NULL)

    {
        pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x0FDE560E, m_uTravelPhaseBlueprintHash);
    }
    if (pxBlueprint != NULL)

    {
        unsigned int uSoundEvent = pxBlueprint->GetParameterAsHash(uSoundParamHash, 0);

        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEvent);
        if (pxEvent != NULL)
        {
            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, &m_xCurrentBulletPos, 1.0f, 999, 1.0f);
        }
    }


    StopTravelSounds();
}
// match: 0x0177AD10
void Sniper2_Bullet_Camera::StopTravelSounds()
{
    if (m_iCrescendoSoundHandle != -1)
    {
        Asura_Sound_Event_System::Stop(m_iCrescendoSoundHandle, -1.0f, true);
    }
    if (m_iInFlightSoundHandle != -1)
    {
        Asura_Sound_Event_System::Stop(m_iInFlightSoundHandle, -1.0f, true);
    }
}
// match: 0x0177ADC0
void Sniper2_Bullet_Camera::ProcessFirstActorHit()
{
    if (!m_bFirstActorHitPassed && m_pxBulletSkin != NULL)
    {
        if (m_uBulletSkinActorImpactHash != 0)
        {
            m_pxBulletSkin->SetSkin(m_uBulletSkinActorImpactHash, 0);
        }


        if (m_uTrailPFXID != 0)
        {
            Asura_PFX_System::StopEffect(m_uTrailPFXID, false);
        }


        if (m_uBulletSkinActorImpactPFXAttachmentHash != 0)
        {
            const unsigned short usPFXFlags = 15;

            Asura_AnimationAttachment_PFX *pxPFXAttach = new Asura_AnimationAttachment_PFX(m_uBulletSkinActorImpactPFXAttachmentHash, usPFXFlags, 999);
            if (pxPFXAttach != NULL)
            {
                pxPFXAttach->LinkAttachment(m_pxBulletSkin, 0xBA632778, true);
            }
        }
    }
    m_bFirstActorHitPassed = true;
}
