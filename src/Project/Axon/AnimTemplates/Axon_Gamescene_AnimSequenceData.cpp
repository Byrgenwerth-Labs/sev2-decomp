#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"

#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Hierarchy.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Timers.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"

// data: 0x01A3AE80
static float dbg_fAxon_Gamescene_AnimSequenceDataPositionChangeThreshold = 0.01f;
// data: 0x01A3AE84
static float dbg_fAxon_Gamescene_AnimSequenceDataOrientationChangeThreshold = 0.01f;
// data: 0x01A3AE88
static unsigned int dbg_uAxon_Gamescene_AnimSequenceData_GamesceneAnimPriority = 8192u;
// data: 0x01A3AE8C
static unsigned int dbg_uAxon_Gamescene_AnimSequenceData_FidgetAnimPriority = 4096u;











// match: 0x017DB320
// Axon_Gamescene_AnimSequenceData::Axon_Gamescene_AnimSequenceData
Axon_Gamescene_AnimSequenceData::Axon_Gamescene_AnimSequenceData()
    : m_fStartTimer(-LargeFloat), m_uAnimTemplateSequenceID(0xFFFFFFFF), m_xPosition(Asura_Maths::ZeroVector3), m_xOrientQ(Asura_Maths::IdentityQuat), m_uFlags(0u)
{
}








// match: 0x017DB3F0
// Axon_Gamescene_AnimSequenceData::RegisterFields
void Axon_Gamescene_AnimSequenceData::RegisterFields(Asura_NetMsg *pxNetMsg, int iByteOffset)
{
    pxNetMsg->SetBaseOffset(iByteOffset);
    Axon_Gamescene_AnimSequenceData xDummy;

    pxNetMsg->RegisterField("m_fStartTimer", Asura_FieldType_float, static_cast<char *>(static_cast<void *>(&xDummy.m_fStartTimer)) - static_cast<char *>(static_cast<void *>(&xDummy)), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uAnimTemplateSequenceID", Asura_FieldType_uint, static_cast<char *>(static_cast<void *>(&xDummy.m_uAnimTemplateSequenceID)) - static_cast<char *>(static_cast<void *>(&xDummy)), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_xPosition", Asura_FieldType_CompressedPosition, static_cast<char *>(static_cast<void *>(&xDummy.m_xPosition)) - static_cast<char *>(static_cast<void *>(&xDummy)), 96u, 1, Asura_Threshold_AnyChange, dbg_fAxon_Gamescene_AnimSequenceDataPositionChangeThreshold);
    pxNetMsg->RegisterField("m_xOrientQ", Asura_FieldType_CompressedQuat, static_cast<char *>(static_cast<void *>(&xDummy.m_xOrientQ)) - static_cast<char *>(static_cast<void *>(&xDummy)), 128u, 1, Asura_Threshold_AnyChange, dbg_fAxon_Gamescene_AnimSequenceDataOrientationChangeThreshold);
    pxNetMsg->RegisterBitfieldFieldBits("m_uFlags", Asura_FieldType_uint_Bitfield, static_cast<char *>(static_cast<void *>(&xDummy.m_uFlags)) - static_cast<char *>(static_cast<void *>(&xDummy)), 32u, 3u, 0, Asura_Threshold_AnyChange, NULL);
    pxNetMsg->SetBaseOffset(0u);
}



































// match: 0x017DB580
// Axon_GS2_AnimSequenceData_Handler::Axon_GS2_AnimSequenceData_Handler
Axon_GS2_AnimSequenceData_Handler::Axon_GS2_AnimSequenceData_Handler()
    : m_bReceivedNewData(false), m_bAnimTemplateChangedThisUpdate(false), m_bAnimChangedThisUpdate(false), m_pxAnimTemplate(NULL), m_pxAnimTemplateEntry(NULL), m_uAnimHashID(0u), m_fAnimPST(0.0f), m_fTemplateStartTime(0.0f), m_uAnimFlags(0u), m_pxParentAnim(NULL), m_uAnimControllerHashID(0u), m_uParentGroupHashID(0u), m_uGroupHashID(0u), m_uGroupPriority(0u), m_bUseDestructiveTweeningIn(false), m_bDestroyAnimsWhenFinished(true), m_bAllowAnimDestructionFromTweenOverGroup(true), m_bDestroyGroupWhenEmpty(false), m_bFidgetsHaveSamePriority(false), m_bPlayInParentGroup(false), m_uMainAnimPriority(dbg_uAxon_Gamescene_AnimSequenceData_GamesceneAnimPriority), m_uFidgetAnimPriority(dbg_uAxon_Gamescene_AnimSequenceData_FidgetAnimPriority), m_pxOwnerPhyObj(NULL), m_bNewAnimRequired(false)
{
}
// match: 0x017DB870
// Axon_GS2_AnimSequenceData_Handler::~Axon_GS2_AnimSequenceData_Handler
Axon_GS2_AnimSequenceData_Handler::~Axon_GS2_AnimSequenceData_Handler()
{
    for (unsigned int u = 0u; u < m_xFidgetControlVars.GetSize(); ++u) {
        ShutdownFidgetControlVars(u);
    }
}
// match: 0x017DB930
// Axon_GS2_AnimSequenceData_Handler::HandleMessage
bool Axon_GS2_AnimSequenceData_Handler::HandleMessage(const Asura_MetaTag_Query &xMetaTagContext, const Asura_Message *pxMessage)
{
    if (pxMessage->GetMsgID() == 61) {
        const Axon_Gamescene_AnimSequenceData *pxData = static_cast<const Axon_Gamescene_AnimSequenceData *>(pxMessage->GetData());
        HandleData(xMetaTagContext, *pxData);
        return true;
    } else {
        return false;
    }
}

// match: 0x017DB9C0
// Axon_GS2_AnimSequenceData_Handler::HandleData
void Axon_GS2_AnimSequenceData_Handler::HandleData(const Asura_MetaTag_Query &xMetaTagContext, const Axon_Gamescene_AnimSequenceData &xAnimSequenceData)
{
    if (xAnimSequenceData.m_fStartTimer > Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() ||
        m_xNewAnimSequenceData.m_uAnimTemplateSequenceID != xAnimSequenceData.m_uAnimTemplateSequenceID ||
        m_xNewAnimSequenceData.m_fStartTimer != xAnimSequenceData.m_fStartTimer) {
        m_xNewAnimSequenceData = xAnimSequenceData;
        m_bReceivedNewData = true;
        UpdateAnimSequence(xMetaTagContext);
    }
}

// match: 0x017DBA70
// Axon_GS2_AnimSequenceData_Handler::SetGamesceneAnimGroupData
void Axon_GS2_AnimSequenceData_Handler::SetGamesceneAnimGroupData(unsigned int uParentControllerGroup, unsigned int uPriority)
{
    m_uParentGroupHashID = uParentControllerGroup;
    m_uGroupPriority = uPriority;
}
// match: 0x017DBAD0
Asura_AnimationController_Group *Axon_GS2_AnimSequenceData_Handler::GetGamesceneAnimGroup(const bool bCreateIfNecessary)
{
    static const unsigned int uGAMESCENE_GROUP = 0xEB66B2B9;
    if (m_pxParentAnim == NULL) {
        return NULL;
    }
    if (ShouldPlayInParentGroup()) {
        Asura_AnimationController_Group *pxGamesceneGroup = m_pxParentAnim->GetControllerGroupFromHash(m_uParentGroupHashID);
        if (pxGamesceneGroup != NULL) {
            return pxGamesceneGroup;
        } else {
            if (m_uParentGroupHashID == 0u) {
                return &m_pxParentAnim->GetRootControllerGroup();
            } else {
                return NULL;
            }
        }
    }
    if (m_uGroupHashID != 0u) {
        Asura_AnimationController_Group *pxGamesceneGroup = m_pxParentAnim->GetControllerGroupFromHash(m_uGroupHashID);
        if (pxGamesceneGroup != NULL) {
            return pxGamesceneGroup;
        } else {
            m_uGroupHashID = 0u;
        }
    }
    Asura_AnimationController_Group *pxGamesceneGroup = m_pxParentAnim->GetControllerGroupFromHash(uGAMESCENE_GROUP);
    if (pxGamesceneGroup != NULL) {
        m_uGroupHashID = uGAMESCENE_GROUP;
        return pxGamesceneGroup;
    }
    if (m_uGroupHashID == 0u && bCreateIfNecessary) {
        Asura_AnimationController_Group *pxGamesceneGroup = NULL;
        Asura_AnimationController_Group *pxParentGroup = m_pxParentAnim->GetControllerGroupFromHash(m_uParentGroupHashID);
        Asura_AnimationBlend *pxGamesceneGroupBlend = NULL;
        unsigned int uGroupFlags = 0x40005;
        if (m_bDestroyGroupWhenEmpty) {
            uGroupFlags |= 2;
        }
        if (!m_bAllowAnimDestructionFromTweenOverGroup) {
            uGroupFlags |= 0x10000;
        }
        const float fBlendTime = GetAnimTweenInTime();
        if (m_bUseDestructiveTweeningIn) {


























            pxGamesceneGroupBlend = new Asura_AnimationBlend_AnimatedTween(fBlendTime, fBlendTime, false);
        } else {


            pxGamesceneGroupBlend = new Asura_AnimationBlend_Secondary(1.0f, fBlendTime, fBlendTime);
        }
        pxGamesceneGroupBlend->SetDeltasUseBlends(true);
        pxGamesceneGroup = m_pxParentAnim->CreateControllerGroup(uGAMESCENE_GROUP, uGroupFlags, m_uGroupPriority, pxGamesceneGroupBlend, pxParentGroup);
        pxGamesceneGroup->SetName("Gamescene Group");
        m_uGroupHashID = pxGamesceneGroup->GetControllerHash();

        if (!ShouldDestroyGroupWhenEmpty()) {







            Asura_AnimationBlend *pxAnimBlend = new Asura_AnimationBlend_Tween(0.0f, false);
            const unsigned int uAnimFlags = 1u;
            Asura_AnimationController_Animation *pxAACA = m_pxParentAnim->CreateControllerAnimation(uAnimFlags, 0xFFFFFFFFu, 0u, pxAnimBlend, pxGamesceneGroup);
            pxAACA->SetEmptyAnimationAsDelta();
        }
        return pxGamesceneGroup;
    }
    return NULL;
}








// match: 0x017DBFB0
// Axon_GS2_AnimSequenceData_Handler::PlayAnimation
unsigned int Axon_GS2_AnimSequenceData_Handler::PlayAnimation(const unsigned int uAnimFlags, const unsigned int uPriority, unsigned int uAnimHashID, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, float fParametricStartTime) const
{
    if (m_pxParentAnim == NULL) {
        return 0u;
    }
    Asura_AnimationController_Animation *pxAACA = m_pxParentAnim->CreateControllerAnimation(uAnimFlags, uPriority, uAnimHashID, pxBlend, pxParentGroup);
    if (pxAACA != NULL) {
        const Asura_Hierarchy_Anim *pxHierarchyAnim = pxAACA->GetAnimation();
        if (pxHierarchyAnim != NULL) {
            pxAACA->SetName(pxHierarchyAnim->GetName());
            while (fParametricStartTime > 1.0f) {
                fParametricStartTime -= 1.0f;
            }
            pxAACA->SetParametricTimer(fParametricStartTime, true);
            return pxAACA->GetControllerHash();
        } else {
            m_pxParentAnim->DestroyController(pxAACA->GetControllerHash());
            return 0u;
        }
    } else {










        ASURA_ASSERTF(false, "Unable to create animation with hash ID 0x%08X", uAnimHashID);
        return 0u;
    }
}
// match: 0x017DC170
void Axon_GS2_AnimSequenceData_Handler::UpdateAnimSequence(const Asura_MetaTag_Query &xMetaTagContext)
{
    m_bAnimTemplateChangedThisUpdate = false;
    m_bAnimChangedThisUpdate = false;
    for (unsigned int u = 0u; u < m_xFidgetAnimChangedThisUpdate.GetSize(); ++u) {
        m_xFidgetAnimChangedThisUpdate[u] = false;
    }
    if (m_bReceivedNewData && Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() >= m_xNewAnimSequenceData.m_fStartTimer) {
        m_bReceivedNewData = false;
        m_bAnimTemplateChangedThisUpdate = true;
        const Axon_Gamescene_AnimTemplate *pxNextAnimTemplate = Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(m_xNewAnimSequenceData.m_uAnimTemplateSequenceID);
        if (m_pxAnimTemplate != NULL && m_pxAnimTemplate->GetExitEntry() && pxNextAnimTemplate == NULL) {
            if (CanPlayExitAnim()) {
                PlayExitAnim(xMetaTagContext, *m_pxAnimTemplate->GetExitEntry());
            }
        }
        if (m_xFidgetAnimControllerHashIDs.GetSize()) {
            RequestDestroyFidgets(0.0f);
        }
        ResetCurrentData();
        m_xAnimSequenceData = m_xNewAnimSequenceData;
        m_pxAnimTemplate = pxNextAnimTemplate;
        if (m_pxAnimTemplate != NULL) {
            const unsigned int uNumFidgets = m_pxAnimTemplate->GetNumFidgetTemplates();
            m_xFidgetAnimChangedThisUpdate.Clear();
            m_xFidgetAnimChangedThisUpdate.Reserve(uNumFidgets);
            m_xFidgetControlVars.Clear();
            m_xFidgetControlVars.Reserve(uNumFidgets);
            m_xFidgetAnimControllerHashIDs.Clear();
            m_xFidgetAnimControllerHashIDs.Reserve(uNumFidgets);
            for (unsigned int u = 0u; u < uNumFidgets; ++u) {
                m_xFidgetAnimChangedThisUpdate.PushBack(false);
                m_xFidgetControlVars.PushBack(FidgetControlVars());
                m_xFidgetAnimControllerHashIDs.PushBack(0u);
                InitialiseFidgetControlVars(u, *m_pxAnimTemplate, xMetaTagContext);
            }
        }
    }
    if (m_pxAnimTemplate != NULL) {
        const float fTimeInTemplate = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - m_xAnimSequenceData.m_fStartTimer;
        float fAnimTimeRemainder = 0.0f;
        const Axon_Gamescene_AnimTemplate_Entry *pxCurrentEntry = m_pxAnimTemplate->GetCurrentEntry(fTimeInTemplate, xMetaTagContext, fAnimTimeRemainder);
        if (pxCurrentEntry != NULL && pxCurrentEntry != m_pxAnimTemplateEntry) {
            m_bAnimChangedThisUpdate = true;
            m_pxAnimTemplateEntry = pxCurrentEntry;
            m_uAnimHashID = m_pxAnimTemplateEntry->CalcAnimHashIDToPlay(xMetaTagContext, m_pxOwnerPhyObj != NULL ? m_pxOwnerPhyObj->GetGuid() : 999u);
            m_fTemplateStartTime = fTimeInTemplate;
            m_uAnimFlags = 0u;
            if (m_pxAnimTemplateEntry->ShouldCalculateMovement()) {
                m_uAnimFlags |= 0xFC00000;
            }
            if (m_pxAnimTemplateEntry->ShouldLoop()) {
                m_uAnimFlags |= 0x10000;
            }
            if (m_pxAnimTemplateEntry->ShouldPlayBackwards()) {
                m_uAnimFlags |= 0x20000;
            }
            if (m_pxAnimTemplateEntry->ShouldPlayMirrored()) {
                m_uAnimFlags |= 0x40000;
            }
        }
        const Asura_Hierarchy_Anim *pxHierAnim = Asura_Animation_System::GetAnimByHash(m_uAnimHashID);
        if (pxHierAnim != NULL && pxHierAnim->GetDuration() > 0.0f) {
            m_fAnimPST = fAnimTimeRemainder / pxHierAnim->GetDuration();
        }
        const unsigned int uNumFidgets = m_pxAnimTemplate->GetNumFidgetTemplates();
        for (unsigned int u = 0u; u < uNumFidgets; ++u) {
            UpdateFidgetControlVars(u, xMetaTagContext);
        }
    }
    UpdateAnimations();
    UpdateFromAnimFlags();
}





























// match: 0x017DC810
// Axon_GS2_AnimSequenceData_Handler::RequestDestroyFidgets
void Axon_GS2_AnimSequenceData_Handler::RequestDestroyFidgets(const float fMainAnimTweenOutDuration)
{
    if (ShouldDestroyAnimsWhenFinished()) {
        for (unsigned int uIndex = 0u; uIndex < m_xFidgetAnimControllerHashIDs.GetSize(); ++uIndex) {
            StopFidget(uIndex);
        }
    }
}



// match: 0x017DC8B0
// Axon_GS2_AnimSequenceData_Handler::InitialiseFidgetControlVars
void Axon_GS2_AnimSequenceData_Handler::InitialiseFidgetControlVars(const unsigned int uIndex, const Axon_Gamescene_AnimTemplate &xTemplate, const Asura_MetaTag_Query &xMetaTagContext)
{
    FidgetControlVars &xFCV = m_xFidgetControlVars[uIndex];
    xFCV.Initialise();
    const unsigned int uFidgetBehaviour = xTemplate.GetFidgetTemplateID(uIndex, xMetaTagContext, m_pxOwnerPhyObj != NULL ? m_pxOwnerPhyObj->GetGuid() : 999u);
    xFCV.m_pxFidgetAnimTemplate = static_cast<const Axon_Gamescene_FidgetAnimTemplate *>(Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(uFidgetBehaviour));
    if (xFCV.m_pxFidgetAnimTemplate != NULL) {
        if (xFCV.m_pxFidgetAnimTemplate->GetType() == Axon_Gamescene_AnimTemplate::TT_FIDGET) {
            xFCV.m_pxFidgetAnimTemplate->InitialiseSelectionData(xFCV.m_xFidgetSelectionData);
            xFCV.m_fFidgetDelayTimer = Asura_Random::GetFloat(xFCV.m_pxFidgetAnimTemplate->GetMinFidgetDelay(), xFCV.m_pxFidgetAnimTemplate->GetMaxFidgetDelay());
            xFCV.m_fFidgetAnimTimer = 0.0f;
        } else {
            xFCV.m_pxFidgetAnimTemplate = NULL;
        }
    }
}






















// match: 0x017DCB00
// Axon_GS2_AnimSequenceData_Handler::UpdateFidgetControlVars
void Axon_GS2_AnimSequenceData_Handler::UpdateFidgetControlVars(const unsigned int uIndex, const Asura_MetaTag_Query &xMetaTagContext)
{
    FidgetControlVars &xFCV = m_xFidgetControlVars[uIndex];
    if (xFCV.m_pxFidgetAnimTemplate != NULL) {
        if (xFCV.m_fFidgetAnimTimer > 0.0f) {
            xFCV.m_fFidgetAnimTimer -= Asura_Timers::GetGameTimeSlice();
            if (xFCV.m_fFidgetAnimTimer <= 0.0f) {
                StopFidget(uIndex);
                m_xFidgetAnimChangedThisUpdate[uIndex] = true;
                xFCV.m_pxCurrentEntry = NULL;
                xFCV.m_uFidgetAnimHashID = 0u;
                xFCV.m_uFidgetAnimFlags = 0u;
            }
        }
        if (xFCV.m_fFidgetAnimTimer <= 0.0f) {
            const unsigned int uNewFidgetBehaviour = m_pxAnimTemplate->GetFidgetTemplateID(uIndex, xMetaTagContext, m_pxOwnerPhyObj != NULL ? m_pxOwnerPhyObj->GetGuid() : 999u);
            const Axon_Gamescene_FidgetAnimTemplate *pxNewFidgetAnimTemplate = static_cast<const Axon_Gamescene_FidgetAnimTemplate *>(Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(uNewFidgetBehaviour));
            if (pxNewFidgetAnimTemplate != xFCV.m_pxFidgetAnimTemplate) {
                ShutdownFidgetControlVars(uIndex);
                InitialiseFidgetControlVars(uIndex, *m_pxAnimTemplate, xMetaTagContext);
            }
            const float fScaledDist = m_pxParentAnim != NULL ? (m_pxParentAnim->GetPosition() - *Asura_Camera::GetPosition()).Magnitude() * Asura_Camera::GetVerticalFieldOfView() : LargeFloat;
            if (fScaledDist <= xFCV.m_pxFidgetAnimTemplate->GetFarLODFOVScaledDistance()) {
                xFCV.m_fFidgetDelayTimer -= Asura_Timers::GetGameTimeSlice();
                if (xFCV.m_fFidgetDelayTimer < 0.0f) {
                    xFCV.m_pxCurrentEntry = xFCV.m_pxFidgetAnimTemplate->ChooseFidget(xFCV.m_xFidgetSelectionData);
                    if (xFCV.m_pxCurrentEntry != NULL) {
                        xFCV.m_uFidgetAnimHashID = xFCV.m_pxCurrentEntry->CalcAnimHashIDToPlay(xMetaTagContext, m_pxOwnerPhyObj != NULL ? m_pxOwnerPhyObj->GetGuid() : 999u);
                        xFCV.m_uFidgetAnimFlags = 0u;
                        if (xFCV.m_pxCurrentEntry->ShouldCalculateMovement()) {
                            xFCV.m_uFidgetAnimFlags |= 0x1C00000;
                        }
                        if (xFCV.m_pxCurrentEntry->ShouldLoop()) {
                            xFCV.m_uFidgetAnimFlags |= 0x10000;
                        }
                        if (xFCV.m_pxCurrentEntry->ShouldPlayBackwards()) {
                            xFCV.m_uFidgetAnimFlags |= 0x20000;
                        }
                        if (xFCV.m_pxCurrentEntry->ShouldPlayMirrored()) {
                            xFCV.m_uFidgetAnimFlags |= 0x40000;
                        }
                        const Asura_Hierarchy_Anim *pxHierAnim = Asura_Animation_System::GetAnimByHash(xFCV.m_uFidgetAnimHashID);
                        if (pxHierAnim != NULL) {
                            m_xFidgetAnimChangedThisUpdate[uIndex] = true;
                            if (pxHierAnim->GetDuration() > 0.0f) {
                                xFCV.m_fFidgetAnimTimer = pxHierAnim->GetDuration();
                            } else if (xFCV.m_pxCurrentEntry->ShouldLoop()) {
                                if (xFCV.m_pxCurrentEntry->ShouldLoopForever()) {
                                    xFCV.m_fFidgetAnimTimer = LargeFloat;
                                } else if (xFCV.m_pxCurrentEntry->IsTimedNotCountedLoop()) {
                                    xFCV.m_fFidgetAnimTimer = xFCV.m_pxCurrentEntry->GetLoopTime();
                                } else {
                                    xFCV.m_fFidgetAnimTimer = 0.0f;
                                }
                            } else {
                                xFCV.m_fFidgetAnimTimer = pxHierAnim->GetDuration();
                            }
                        } else {
                            xFCV.m_uFidgetAnimHashID = 0u;
                            xFCV.m_uFidgetAnimFlags = 0u;
                            xFCV.m_fFidgetAnimTimer = 0.0f;
                        }
                    }
                    xFCV.m_fFidgetDelayTimer = Asura_Random::GetFloat(xFCV.m_pxFidgetAnimTemplate->GetMinFidgetDelay(), xFCV.m_pxFidgetAnimTemplate->GetMaxFidgetDelay());
                }
            }
        }
    } else {
        const unsigned int uNewFidgetBehaviour = m_pxAnimTemplate->GetFidgetTemplateID(uIndex, xMetaTagContext, m_pxOwnerPhyObj != NULL ? m_pxOwnerPhyObj->GetGuid() : 999u);
        const Axon_Gamescene_FidgetAnimTemplate *pxNewFidgetAnimTemplate = static_cast<const Axon_Gamescene_FidgetAnimTemplate *>(Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(uNewFidgetBehaviour));
        if (pxNewFidgetAnimTemplate != NULL) {
            ShutdownFidgetControlVars(uIndex);
            InitialiseFidgetControlVars(uIndex, *m_pxAnimTemplate, xMetaTagContext);
        }
    }
}












































// match: 0x017DD300
// Axon_GS2_AnimSequenceData_Handler::ShutdownFidgetControlVars
void Axon_GS2_AnimSequenceData_Handler::ShutdownFidgetControlVars(const unsigned int uIndex)
{
    m_xFidgetControlVars[uIndex].Shutdown();
}
// match: 0x017DD370
void Axon_GS2_AnimSequenceData_Handler::UpdateAnimations()
{
    if (m_pxParentAnim == NULL) {
        return;
    }
    Asura_Movement_System *pxOwnerMovementSystem = m_pxOwnerPhyObj != NULL ? m_pxOwnerPhyObj->GetMovementSystem() : NULL;
    const Asura_Move *pxMove = pxOwnerMovementSystem != NULL ? pxOwnerMovementSystem->GetCurrentMove() : NULL;
    bool bPlayingAnimTemplateMove = pxMove != NULL && pxMove->GetHash() == 0x591CE83D;
    UpdateMainAnim(bPlayingAnimTemplateMove);
    const bool bFinishedPlayingMainAnim = !bPlayingAnimTemplateMove && m_uAnimControllerHashID == 0u;
    bool bFinishedPlayingFidgets = true;
    for (unsigned int u = 0u; u < m_xFidgetAnimControllerHashIDs.GetSize(); ++u) {
        UpdateFidgetAnim(u);
        bFinishedPlayingFidgets &= (m_xFidgetAnimControllerHashIDs[u] == 0u);
    }
    if (bFinishedPlayingMainAnim && bFinishedPlayingFidgets && m_bDestroyAnimsWhenFinished && m_bDestroyGroupWhenEmpty) {
        Asura_AnimationController_Group *pxGamesceneGroup = GetGamesceneAnimGroup(false);
        if (pxGamesceneGroup != NULL) {
            unsigned int uFlags = pxGamesceneGroup->GetControllerFlags();
            uFlags |= 8;
            uFlags &= 0xFFFEFFFF;
            pxGamesceneGroup->SetControllerFlags(uFlags);












            Asura_AnimationBlend_TweenOut *pxTween = new Asura_AnimationBlend_TweenOut(0.2f);
            if (pxTween != NULL) pxTween->SetTweenOutImmediately();
            pxGamesceneGroup->ReplaceBlendToPreviousController(pxTween);
            m_uGroupHashID = 0u;
        }
    }
}

// match: 0x017DD6D0
void Axon_GS2_AnimSequenceData_Handler::UpdateMainAnim(bool &bPlayingAnimTemplateMove)
{
    bool bChangeMainAnim = false;
    if (m_bAnimChangedThisUpdate) {
        bChangeMainAnim = !bPlayingAnimTemplateMove;
    }
    if (m_bAnimTemplateChangedThisUpdate) {
        bChangeMainAnim = true;
    }
    m_bNewAnimRequired = m_uAnimHashID != 0u;
    if (bChangeMainAnim) {
        if (bPlayingAnimTemplateMove) {
            Asura_Message *pxMoveMessage = Asura_Network::CreateMessage(187, sizeof(Asura_Msg_Move), 0, NULL);
            if (pxMoveMessage != NULL) {
                Asura_Msg_Move *pxData = static_cast<Asura_Msg_Move *>(pxMoveMessage->GetData());
                pxData->ClearFlags();
                pxData->SetMoveID(0x591CE83D);
                pxMoveMessage->SetToGuid(m_pxOwnerPhyObj->GetGuid());
                pxMoveMessage->SetFromGuid(m_pxOwnerPhyObj->GetGuid());
                m_pxOwnerPhyObj->HandleMessage(pxMoveMessage);
                Asura_Network::DestroyMessage(pxMoveMessage);
            }
        } else if (!m_bNewAnimRequired && m_bDestroyAnimsWhenFinished) {

            Asura_AnimationController_Animation *pxAACA = m_pxParentAnim->GetControllerAnimationFromHash(m_uAnimControllerHashID);
            if (pxAACA != NULL) {
                const float fTweenOutTime = m_pxAnimTemplateEntry != NULL ? m_pxAnimTemplateEntry->GetTweenOutTime() : 0.2f;
                Asura_AnimationBlend *pxPreviousBlend = pxAACA->GetBlendToPreviousController();
                if (fTweenOutTime > 0.0f && pxPreviousBlend != NULL) {


















                    Asura_AnimationBlend_TweenOut *pxTweenOut = new Asura_AnimationBlend_TweenOut(fTweenOutTime);
                    pxTweenOut->SetWeight(pxPreviousBlend->GetWeight());
                    pxTweenOut->SetTweenOutImmediately();
                    pxAACA->ReplaceBlendToPreviousController(pxTweenOut);
                    pxAACA->SetControllerFlags((pxAACA->GetControllerFlags() | 8) & 0xFFFEFFFD);
                } else {
                    pxAACA->SetLooped(false);
                    pxAACA->SetControllerFlags(pxAACA->GetControllerFlags() | 2);
                    pxAACA->Stop();
                }
            }
            m_uAnimControllerHashID = 0u;
        }

        if (m_bNewAnimRequired && m_pxAnimTemplateEntry != NULL) {
            bool bShouldCreateAnim = true;
            if (m_xAnimSequenceData.m_bNeedsMvmntTranslation) {










                ASURA_ASSERT(m_pxOwnerPhyObj, "Axon_GS2_AnimSequenceData_Handler::UpdateAnimations - owner phy obj not set");
                Asura_AnimationController_Group *pxGamesceneGroup = GetGamesceneAnimGroup(true);
                if (pxGamesceneGroup != NULL && m_pxOwnerPhyObj != NULL) {
                    Asura_Message *pxMoveMessage = Asura_Network::CreateMessage(186, sizeof(Asura_Msg_Move_Start_AnimTemplateAnim), 0, NULL);
                    if (pxMoveMessage != NULL) {
                        Asura_Msg_Move_Start_AnimTemplateAnim *pxMoveData = static_cast<Asura_Msg_Move_Start_AnimTemplateAnim *>(pxMoveMessage->GetData());
                        pxMoveMessage->SetFromGuid(m_pxOwnerPhyObj->GetGuid());
                        pxMoveMessage->SetToGuid(m_pxOwnerPhyObj->GetGuid());
                        pxMoveData->ClearFlags();
                        pxMoveData->SetMoveID(0x591CE83D);
                        pxMoveData->SetControllerGroupHash(pxGamesceneGroup->GetControllerHash());
                        pxMoveData->SetAnimTemplateUniqueID(m_xAnimSequenceData.m_uAnimTemplateSequenceID);
                        pxMoveData->SetAnimPriority(dbg_uAxon_Gamescene_AnimSequenceData_GamesceneAnimPriority);
                        pxMoveData->SetTemplateStartTime(m_fTemplateStartTime);
                        pxMoveData->SetOrientQ(m_xAnimSequenceData.m_xOrientQ);
                        pxMoveData->SetPosition(m_xAnimSequenceData.m_xPosition);
                        pxMoveData->SetIsStartNotDestPosOri(m_xAnimSequenceData.m_bIsStartNotDestPosOri);
                        pxMoveData->SetOwnerIsExternalControl(m_xAnimSequenceData.m_bOwnerIsExtControl);
                        m_pxOwnerPhyObj->HandleMessage(pxMoveMessage);
                        Asura_Network::DestroyMessage(pxMoveMessage);
                        bPlayingAnimTemplateMove = true;
                        bShouldCreateAnim = false;
                    }
                }
            }
            if (bShouldCreateAnim) {
                unsigned int uAnimFlags = m_uAnimFlags | 1 | 4 | 8;
                Asura_AnimationController_Group *pxGamesceneGroup = GetGamesceneAnimGroup(true);
                if (pxGamesceneGroup != NULL) {
                    Asura_AnimationBlend_Tween *pxBlend;
                    float fTweenInTime = m_pxAnimTemplateEntry->GetTweenInTime();
                    if (m_pxAnimTemplateEntry->GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_ANIMATED) {



















                        pxBlend = new Asura_AnimationBlend_AnimatedTween(fTweenInTime, 0.0f, false);
                    } else if (m_pxAnimTemplateEntry->GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_STANDARD) {





                        pxBlend = new Asura_AnimationBlend_Tween(fTweenInTime, 0.0f, false);
                        if (pxBlend != NULL) {
                            pxBlend->SetPlayOnStateIn(true);
                        }
                    } else if (m_pxAnimTemplateEntry->GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_SECONDARY) {






                        pxBlend = new Asura_AnimationBlend_Secondary(Asura_Random::GetFloat(m_pxAnimTemplateEntry->GetMinBlendWeight(), m_pxAnimTemplateEntry->GetMaxBlendWeight()), fTweenInTime, 0.0f);
                    } else {
                        fTweenInTime = 0.0f;








                        pxBlend = new Asura_AnimationBlend_Tween(fTweenInTime, false);
                        if (pxBlend != NULL) {
                            pxBlend->SetPlayOnStateIn(true);
                        }
                    }
                    if (pxBlend != NULL && fTweenInTime == 0.0f) {
                        pxBlend->SetWeight(1.0f);
                    }
                    pxBlend->SetTweenInCurveType(m_pxAnimTemplateEntry->GetTweenInCurve());
                    pxBlend->SetTweenOutCurveType(m_pxAnimTemplateEntry->GetTweenOutCurve());
                    m_uAnimControllerHashID = PlayAnimation(uAnimFlags, m_uMainAnimPriority, m_uAnimHashID, pxBlend, pxGamesceneGroup, m_fAnimPST);
                    Asura_AnimationController_Animation *pxAACA = m_pxParentAnim->GetControllerAnimationFromHash(m_uAnimControllerHashID);
                    if (pxAACA != NULL) {
                        Asura_AnimationBlend *pxBlendToPrevious = pxAACA->GetBlendToPreviousController();
                        if (pxBlendToPrevious != NULL) {
                            Asura_AnimationController *pxPreviousAAC = pxBlendToPrevious->GetPreviousController();
                            if (pxPreviousAAC != NULL) {
                                pxPreviousAAC->SetControllerFlags(pxPreviousAAC->GetControllerFlags() & 0xFE3FFFFF);
                            }
                        }
                    }
                }
            }
        }
    }
    m_bNewAnimRequired = false;
}





















// match: 0x017DE4D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Axon_GS2_AnimSequenceData_Handler::UpdateFidgetAnim
void Axon_GS2_AnimSequenceData_Handler::UpdateFidgetAnim(const unsigned int uIndex)
{
    const bool bUpdateFidgetAnim = m_xFidgetAnimChangedThisUpdate[uIndex] || m_bAnimTemplateChangedThisUpdate;
    if (bUpdateFidgetAnim) {
        FidgetControlVars &xFCV = m_xFidgetControlVars[uIndex];
        const bool bNewFidgetRequired = xFCV.m_uFidgetAnimHashID != 0u;
        if (m_bDestroyAnimsWhenFinished || bNewFidgetRequired) {
            StopFidget(uIndex);
        }
        if (!bNewFidgetRequired) {
            return;
        }
        Asura_AnimationController_Group *pxGamesceneGroup = GetGamesceneAnimGroup(true);
        if (pxGamesceneGroup == NULL || !pxGamesceneGroup->GetFirstChildController()) {
            xFCV.m_fFidgetAnimTimer = 0.0f;
            return;
        }
        {
            unsigned int uAnimFlags = xFCV.m_uFidgetAnimFlags | 1 | 4 | 8 | 0x80000;
            const float fTweenInTime = GetFidgetTweenInTime(uIndex);
            const float fTweenOutTime = GetFidgetTweenOutTime(uIndex);
            const float fBlendWeight = GetFidgetBlendWeight(uIndex);
            Axon_Gamescene_AnimTemplate_Entry::TweenType eType = GetFidgetTweenType(uIndex);
            if (fTweenOutTime == 0.0f) {
                uAnimFlags |= 2;
            }
            Asura_AnimationBlend_Tween *pxFidgetBlend;
            if (eType == Axon_Gamescene_AnimTemplate_Entry::TT_ANIMATED) {























                pxFidgetBlend = new Asura_AnimationBlend_AnimatedTween(fTweenInTime, fTweenOutTime, false);
            } else if (eType == Axon_Gamescene_AnimTemplate_Entry::TT_STANDARD) {





                pxFidgetBlend = new Asura_AnimationBlend_Tween(fTweenInTime, fTweenOutTime, false);
                if (pxFidgetBlend != NULL) {
                    pxFidgetBlend->SetPlayOnStateIn(true);
                }
            } else if (eType == Axon_Gamescene_AnimTemplate_Entry::TT_SECONDARY) {






                pxFidgetBlend = new Asura_AnimationBlend_Secondary(fBlendWeight, fTweenInTime, fTweenOutTime);
            } else {







                pxFidgetBlend = new Asura_AnimationBlend_Secondary(fBlendWeight, 0.0f, 0.0f);
            }
            if (pxFidgetBlend != NULL && (fTweenInTime == 0.0f || eType == Axon_Gamescene_AnimTemplate_Entry::TT_NONE)) {
                pxFidgetBlend->SetWeight(fBlendWeight);
            }
            if (pxFidgetBlend != NULL) {
                pxFidgetBlend->SetTweenInCurveType(GetFidgetTweenInCurve(uIndex));
                pxFidgetBlend->SetTweenOutCurveType(GetFidgetTweenOutCurve(uIndex));
            }
            if (pxFidgetBlend != NULL && xFCV.m_pxFidgetAnimTemplate != NULL) {
                pxFidgetBlend->SetLODRange(xFCV.m_pxFidgetAnimTemplate->GetNearLODFOVScaledDistance(), xFCV.m_pxFidgetAnimTemplate->GetFarLODFOVScaledDistance());
            }
            unsigned int uAnimPriority = m_uFidgetAnimPriority;
            if (!m_bFidgetsHaveSamePriority) {
                uAnimPriority += uIndex;
            }
            m_xFidgetAnimControllerHashIDs[uIndex] = PlayAnimation(uAnimFlags, uAnimPriority, xFCV.m_uFidgetAnimHashID, pxFidgetBlend, pxGamesceneGroup, 0.0f);
        }
    }
}



















// match: 0x017DEA80
// Axon_GS2_AnimSequenceData_Handler::StopFidget
void Axon_GS2_AnimSequenceData_Handler::StopFidget(unsigned int uIndex)
{
    Asura_AnimationController_Animation *pxAACA = m_pxParentAnim->GetControllerAnimationFromHash(m_xFidgetAnimControllerHashIDs[uIndex]);
    if (pxAACA != NULL) {
        const float fTweenOutTime = GetFidgetTweenOutTime(uIndex);
        Asura_AnimationBlend *pxPreviousBlend = pxAACA->GetBlendToPreviousController();
        if (fTweenOutTime > 0.0f && pxPreviousBlend != NULL) {
            const float fPrevWeight = pxPreviousBlend->GetWeight();



            Asura_AnimationBlend_TweenOut *pxTweenOut = new Asura_AnimationBlend_TweenOut(fTweenOutTime * fPrevWeight);
            pxTweenOut->SetWeight(fPrevWeight);
            pxTweenOut->SetTweenOutImmediately();
            pxAACA->ReplaceBlendToPreviousController(pxTweenOut);
            pxAACA->SetControllerFlags((pxAACA->GetControllerFlags() | 8) & 0xFFFEFFFD);
        } else {
            pxAACA->SetLooped(false);
            pxAACA->SetControllerFlags(pxAACA->GetControllerFlags() | 2);
            pxAACA->Stop();
        }
    }
    m_xFidgetAnimControllerHashIDs[uIndex] = 0u;
}


// match: 0x017DEC70
// Axon_GS2_AnimSequenceData_Handler::IsPlayingAnimSequence
bool Axon_GS2_AnimSequenceData_Handler::IsPlayingAnimSequence() const
{
    return m_xAnimSequenceData.m_uAnimTemplateSequenceID != 0xFFFFFFFF;
}
// match: 0x017DECC0
// Axon_GS2_AnimSequenceData_Handler::CanBeDestroyed
bool Axon_GS2_AnimSequenceData_Handler::CanBeDestroyed() const
{
    return !IsPlayingAnimSequence();
}
// match: 0x017DED20
// Axon_GS2_AnimSequenceData_Handler::GetAnimTweenInTime
float Axon_GS2_AnimSequenceData_Handler::GetAnimTweenInTime() const
{
    if (m_pxAnimTemplateEntry != NULL) {
        return m_pxAnimTemplateEntry->GetTweenInTime();
    } else {
        return 0.0f;
    }
}
// match: 0x017DED90
// Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenType
Axon_Gamescene_AnimTemplate_Entry::TweenType Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenType(const unsigned int uIndex) const
{
    const FidgetControlVars &xFCV = m_xFidgetControlVars[uIndex];
    if (xFCV.m_pxCurrentEntry != NULL) {
        return xFCV.m_pxCurrentEntry->GetTweenType();
    } else {
        return Axon_Gamescene_AnimTemplate_Entry::TT_SECONDARY;
    }
}


// match: 0x017DEE20
// Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenInCurve
Asura_Interpolate::CURVE_TYPE Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenInCurve(const unsigned int uIndex) const
{
    const FidgetControlVars &xFCV = m_xFidgetControlVars[uIndex];
    if (xFCV.m_pxCurrentEntry != NULL) {
        return xFCV.m_pxCurrentEntry->GetTweenInCurve();
    } else {
        return Asura_Interpolate::CURVE_NONE;
    }
}


// match: 0x017DEEB0
// Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenOutCurve
Asura_Interpolate::CURVE_TYPE Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenOutCurve(const unsigned int uIndex) const
{
    const FidgetControlVars &xFCV = m_xFidgetControlVars[uIndex];
    if (xFCV.m_pxCurrentEntry != NULL) {
        return xFCV.m_pxCurrentEntry->GetTweenOutCurve();
    } else {
        return Asura_Interpolate::CURVE_NONE;
    }
}


// match: 0x017DEF40
// Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenInTime
float Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenInTime(const unsigned int uIndex) const
{
    const FidgetControlVars &xFCV = m_xFidgetControlVars[uIndex];
    if (xFCV.m_pxCurrentEntry != NULL) {
        return xFCV.m_pxCurrentEntry->GetTweenInTime();
    } else {
        return 0.0f;
    }
}


// match: 0x017DEFD0
// Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenOutTime
float Axon_GS2_AnimSequenceData_Handler::GetFidgetTweenOutTime(const unsigned int uIndex) const
{
    const FidgetControlVars &xFCV = m_xFidgetControlVars[uIndex];
    if (xFCV.m_pxCurrentEntry != NULL) {
        return xFCV.m_pxCurrentEntry->GetTweenOutTime();
    } else {
        return 0.0f;
    }
}


// match: 0x017DF060
// Axon_GS2_AnimSequenceData_Handler::GetFidgetBlendWeight
float Axon_GS2_AnimSequenceData_Handler::GetFidgetBlendWeight(const unsigned int uIndex) const
{
    const FidgetControlVars &xFCV = m_xFidgetControlVars[uIndex];
    if (xFCV.m_pxCurrentEntry != NULL && xFCV.m_pxCurrentEntry->GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_SECONDARY) {
        return Asura_Random::GetFloat(xFCV.m_pxCurrentEntry->GetMinBlendWeight(), xFCV.m_pxCurrentEntry->GetMaxBlendWeight());
    } else {
        return 1.0f;
    }
}





// match: 0x017DF120
// Axon_GS2_AnimSequenceData_Handler::ResetCurrentData
void Axon_GS2_AnimSequenceData_Handler::ResetCurrentData()
{
    m_xAnimSequenceData.SetInvalid();
    m_pxAnimTemplate = NULL;
    m_pxAnimTemplateEntry = NULL;
    m_uAnimHashID = 0u;
    m_fAnimPST = 0.0f;
    m_fTemplateStartTime = 0.0f;
    m_uAnimFlags = 0u;
    for (unsigned int u = 0u; u < m_xFidgetControlVars.GetSize(); ++u) {
        ShutdownFidgetControlVars(u);
    }
}

// match: 0x017DF210
// Axon_GS2_AnimSequenceData_Handler::FidgetControlVars::Initialise
void Axon_GS2_AnimSequenceData_Handler::FidgetControlVars::Initialise()
{
    m_pxFidgetAnimTemplate = NULL;
    m_xFidgetSelectionData.Initialise();
    m_pxCurrentEntry = NULL;
    m_uFidgetAnimHashID = 0u;
    m_uFidgetAnimFlags = 0u;
    m_fFidgetDelayTimer = 0.0f;
    m_fFidgetAnimTimer = 0.0f;
}
// match: 0x017DF310
// Axon_GS2_AnimSequenceData_Handler::FidgetControlVars::Shutdown
void Axon_GS2_AnimSequenceData_Handler::FidgetControlVars::Shutdown()
{
    if (m_pxFidgetAnimTemplate != NULL) {
        m_pxFidgetAnimTemplate->ShutdownSelectionData(m_xFidgetSelectionData);
        m_pxFidgetAnimTemplate = NULL;
        m_pxCurrentEntry = NULL;
        m_uFidgetAnimHashID = 0u;
        m_uFidgetAnimFlags = 0u;
        m_fFidgetDelayTimer = 0.0f;
        m_fFidgetAnimTimer = 0.0f;
    }
}
