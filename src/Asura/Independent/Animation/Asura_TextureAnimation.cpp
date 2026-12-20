#include "Animation/Asura_TextureAnimation.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Timers.h"
#include "Core/Resources/Asura_ResourceSet.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Network/Asura_Message.h"

// data: 0x01A42268
static bool g_bCachedReturnValue = false;
// data: 0x01A42269
Asura_TextureAnimation_Handler Asura_TextureAnimation_System::s_xHandler;
// data: 0x01A4226C
static unsigned int g_uCachedFrameStamp = 0;
// data: 0x01A42270
static Asura_TextureAnimationOutputComplete g_xCachedOutput;
// data: 0x01A42280
static const Asura_TextureAnimationController *g_pxCachedAnimController = NULL;
// data: 0x01A42284
static unsigned int g_uCachedAnimHash = 0;
// data: 0x01A42290
Asura_ResourceSet<Asura_TextureAnimation, unsigned int, 10> Asura_TextureAnimation_Handler::s_xAnimSet("TextureAnimSet");




























// match: 0x00BC8E70
void Asura_TextureAnimation_Handler::Update()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::SetName(15, "SpecialFX - Texture Animation");
        Asura_CPUProfile_Renderer::StartProfile(15);
    }
    Asura_ResourceSet_Iterator<Asura_TextureAnimation, unsigned int, 10> xItr(s_xAnimSet);
    while (!xItr.Done()) {
        Asura_TextureAnimation *pxTexAnim = xItr.GetCurrent();
        if (pxTexAnim != NULL) {
            UpdateAnimationControllersCallback(xItr.GetCurrentHash(), pxTexAnim);
        }
        xItr.Next();
    }
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::StopProfile(15);
    }
}
// match: 0x00BC8FE0
void Asura_TextureAnimation_Handler::UpdateAnimationControllersCallback(unsigned int, Asura_TextureAnimation *pxAnim)
{
    pxAnim->UpdateGlobalControllerTimer();
}










// match: 0x00BC9030
bool Asura_TextureAnimation_Handler::NewAnimation(const char *pszName, Asura_TextureAnimation *&pxOutputAnim)
{
    unsigned int uHash = Asura_GetHashID(pszName);
    pxOutputAnim = s_xAnimSet.GetResource(uHash);
    if (pxOutputAnim == NULL)
    {

        pxOutputAnim = new Asura_TextureAnimation;
        pxOutputAnim->Initialise(pszName);
        s_xAnimSet.AddResource(uHash, *pxOutputAnim, true);
        return true;
    }
    return false;
}
// match: 0x00BC9150
Asura_TextureAnimation *Asura_TextureAnimation_Handler::GetAnimationByHash(unsigned int uHash)
{
    return s_xAnimSet.GetResource(uHash);
}
// match: 0x00BC91B0
int Asura_TextureAnimation_Handler::GetNumberOfAnimations()
{
    return s_xAnimSet.GetNumResources();
}
// match: 0x00BC9210
bool Asura_TextureAnimation_Handler::GetAnimationState(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, Asura_TextureAnimationOutput *pxOutput)
{
    if (uAnimHash == 0) {
        return false;
    }
    if (UpdateCachedAnimationState(uAnimHash, pxController)) {
        pxOutput->m_fUOffset = g_xCachedOutput.m_fUOffset;
        pxOutput->m_fVOffset = g_xCachedOutput.m_fVOffset;
        return true;
    }
    return false;
}
// match: 0x00BC92B0
unsigned int Asura_TextureAnimation_Handler::GetMaterialFlags(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, unsigned int uInitialFlags)
{
    if (uAnimHash != 0) {
        if (UpdateCachedAnimationState(uAnimHash, pxController)) {
            return (uInitialFlags | g_xCachedOutput.m_uAddedMaterialFlags) & ~g_xCachedOutput.m_uRemovedMaterialFlags;
        }
    }
    return uInitialFlags;
}
// match: 0x00BC9340
bool Asura_TextureAnimation_Handler::GetChangedMaterialFlags(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, unsigned int *puOutputAddedFlags, unsigned int *puOutputRemovedFlags)
{
    if (uAnimHash != 0) {
        if (UpdateCachedAnimationState(uAnimHash, pxController)) {
            if (puOutputAddedFlags != NULL) {
                *puOutputAddedFlags = g_xCachedOutput.m_uAddedMaterialFlags;
            }
            if (puOutputRemovedFlags != NULL) {
                *puOutputRemovedFlags = g_xCachedOutput.m_uRemovedMaterialFlags;
            }
            return true;
        }
    }
    return false;
}
// match: 0x00BC93E0
void Asura_TextureAnimation_Handler::Update(const Asura_Message_EnvironmentTextureAnimation *pxData)
{
    if (pxData == NULL) {
        return;
    }
    Asura_TextureAnimation *pxAnim = GetAnimationByHash(pxData->m_uAnimHash);
    if (pxAnim != NULL) {
        pxAnim->SetSequence(pxData->m_ucSequence);
        pxAnim->SetSpeed(static_cast<float>(pxData->m_sSpeed) / 100.0f);
    }
}
// match: 0x00BC95A0
bool Asura_TextureAnimation_Handler::UpdateCachedAnimationState(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController)
{
    unsigned int uFrameNumber = Asura_Timers::GetFrameNumber();
    if (uAnimHash == g_uCachedAnimHash && g_pxCachedAnimController == pxController && uFrameNumber == g_uCachedFrameStamp) {
        return g_bCachedReturnValue;
    }
    const Asura_TextureAnimation *pxAnim = GetAnimationByHash(uAnimHash);
    if (pxAnim != NULL) {
        g_bCachedReturnValue = pxAnim->GetAnimationState(pxController, &g_xCachedOutput);
    } else {
        g_bCachedReturnValue = false;
    }
    g_uCachedAnimHash = uAnimHash;
    g_pxCachedAnimController = pxController;
    g_uCachedFrameStamp = uFrameNumber;
    return g_bCachedReturnValue;
}
// match: 0x00BC9690
void Asura_TextureAnimation_Handler::ResetAnimationControllers()
{
    Asura_ResourceSet_Iterator<Asura_TextureAnimation, unsigned int, 10> xItr(s_xAnimSet);
    while (!xItr.Done()) {
        Asura_TextureAnimation *pxTexAnim = xItr.GetCurrent();
        if (pxTexAnim != NULL) {
            ResetAnimationControllersCallback(xItr.GetCurrentHash(), pxTexAnim);
        }
        xItr.Next();
    }
}
// match: 0x00BC9770
void Asura_TextureAnimation_Handler::ResetAnimationControllersCallback(unsigned int, Asura_TextureAnimation *pxAnim)
{
    pxAnim->ResetAnimationController();
}
// match: 0x00BC9820
void Asura_TextureAnimation_System::Initialise()
{
}
// match: 0x00BC9850
void Asura_TextureAnimation_System::Shutdown()
{
}
// match: 0x00BC9880
void Asura_TextureAnimation_System::Reset()
{
}
// match: 0x00BC98B0
Asura_TextureAnimation::Asura_TextureAnimation()
{
    m_uNumberOfSequences = 0;
    m_pxSequences = NULL;
}
// match: 0x00BC9930
Asura_TextureAnimation::~Asura_TextureAnimation()
{
    delete[] m_pxSequences;
    m_pxSequences = NULL;
}
// match: 0x00BC9AB0
void Asura_TextureAnimation::Initialise(const char *pszName)
{
    m_xName = pszName;
}




























































































































// match: 0x00BC9B10
// stop: 2-byte xor eax, eax before cmp/sete al at +0x23; remaining 1563 bytes exact
bool Asura_TextureAnimation::GetAnimationState(const Asura_TextureAnimationController *pxController, Asura_TextureAnimationOutputComplete *pxOutput) const
{
    bool bInternalController = (pxController == NULL);
    if (pxController == NULL) {
        pxController = &m_xAnimController;
    }
    unsigned int uSeq = pxController->GetSequence();
    if (uSeq >= m_uNumberOfSequences) {





        ASURA_ASSERTF(0, "Invalid sequence index %d being used for texture animation '%s'", uSeq, m_xName.GetString());
        return false;
    }
    const Asura_TextureAnimationSequence *pxSeq = &m_pxSequences[uSeq];
    float fDuration = pxSeq->GetDuration();
    float fTimer = pxController->m_fTimer;
    float fModifiedDuration = pxSeq->m_bLoopBackAndForth ? (fDuration * 2.0f) : fDuration;
    if (pxController->m_fTimer > fModifiedDuration) {
        if (pxSeq->m_bLoop || pxSeq->m_bLoopBackAndForth) {
            if (fModifiedDuration != 0.0f) {
                fTimer -= static_cast<float>(Asura_Maths::FloatToInt_Chop(fTimer / fModifiedDuration)) * fModifiedDuration;
                fTimer = Asura_Maths::ClampToRange<float>(fTimer, 0.0f, fModifiedDuration);
            } else {
                fTimer = 0.0f;
            }
        } else {
            fTimer = fModifiedDuration;
        }
    } else if (0.0f > fTimer) {
        if (pxSeq->m_bLoop || pxSeq->m_bLoopBackAndForth) {
            if (fModifiedDuration != 0.0f) {
                fTimer -= static_cast<float>(Asura_Maths::FloatToInt_Chop(fTimer / fModifiedDuration) - 1) * fModifiedDuration;
                fTimer = Asura_Maths::ClampToRange<float>(fTimer, 0.0f, fModifiedDuration);
            } else {
                fTimer = 0.0f;
            }
        } else {
            fTimer = 0.0f;
        }
    }
    if (bInternalController) {
        pxController->m_fTimer = fTimer;
    }
    if (pxSeq->m_bLoopBackAndForth && fTimer > fDuration) {
        fTimer = fModifiedDuration - fTimer;
        fTimer = Asura_Maths::ClampToRange<float>(fTimer, 0.0f, fDuration);
    }




















































    ASURA_ASSERT(fDuration, "");
    float fProportionalTime = fTimer / fDuration;
    unsigned int uFrame = pxSeq->m_uNumberOfFrames - 1;
    for (; uFrame != 0; uFrame--) {
        if (fProportionalTime >= pxSeq->m_pxFrames[uFrame].m_fTime) {
            break;
        }
    }
    const Asura_TextureAnimationFrame *pxFrame = &pxSeq->m_pxFrames[uFrame];
    if (pxSeq->m_bRandom) {
        pxOutput->m_fUOffset = Asura_Random::GetFloat(0.0f, pxFrame->m_fU);
        pxOutput->m_fVOffset = Asura_Random::GetFloat(0.0f, pxFrame->m_fV);
    } else if (pxSeq->m_bInterpolate) {
        if (uFrame != pxSeq->m_uNumberOfFrames - 1) {
            const Asura_TextureAnimationFrame *pxNextFrame = pxFrame + 1;
            float fFrameDuration = pxNextFrame->m_fTime - pxFrame->m_fTime;













            ASURA_ASSERT(fFrameDuration>=0, "");
            float fLerp = (fProportionalTime - pxFrame->m_fTime) / fFrameDuration;
            fLerp = Asura_Maths::ClampToRange<float>(fLerp, 0.0f, 1.0f);
            pxOutput->m_fUOffset = (pxNextFrame->m_fU - pxFrame->m_fU) * fLerp + pxFrame->m_fU;
            pxOutput->m_fVOffset = (pxNextFrame->m_fV - pxFrame->m_fV) * fLerp + pxFrame->m_fV;
        } else {
            pxOutput->m_fUOffset = pxFrame->m_fU;
            pxOutput->m_fVOffset = pxFrame->m_fV;
        }
    } else {
        pxOutput->m_fUOffset = pxFrame->m_fU;
        pxOutput->m_fVOffset = pxFrame->m_fV;
    }
    pxOutput->m_uAddedMaterialFlags = pxFrame->m_uAddedMaterialFlags;
    pxOutput->m_uRemovedMaterialFlags = pxFrame->m_uRemovedMaterialFlags;
    return true;
}















// match: 0x00BCA3A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_TextureAnimationSequence &Asura_TextureAnimationSequence::operator=(const Asura_TextureAnimationSequence &xSeq)
{
    if (this != &xSeq) {
        delete[] m_pxFrames;
        m_uNumberOfFrames = xSeq.m_uNumberOfFrames;


        m_pxFrames = (m_uNumberOfFrames > 0) ? new Asura_TextureAnimationFrame[m_uNumberOfFrames] : NULL;
        for (unsigned int i = 0; i < m_uNumberOfFrames; i++) {
            m_pxFrames[i] = xSeq.m_pxFrames[i];
        }
        m_fDuration = xSeq.m_fDuration;
        m_uFlags = xSeq.m_uFlags;
    }
    return *this;
}





































































// match: 0x00BCA530
void Asura_TextureAnimation::UpdateGlobalControllerTimer()
{
    m_xAnimController.UpdateTimer(Asura_Timers::GetGameTimeSlice());
}

// match: 0x00BCA590
void Asura_TextureAnimation_System::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case 176:
        {
            const Asura_Message_EnvironmentTextureAnimation *pxData = static_cast<const Asura_Message_EnvironmentTextureAnimation *>(pxMessage->GetData());
            s_xHandler.Update(pxData);
            return;
        }
    default:
        {



            ASURA_ASSERT(0, "Unexpected message sent to Asura_TextureAnimation::HandleMessage()");
            break;
        }
    }
}
// match: 0x00BCA700
Asura_TextureAnimationSequence::Asura_TextureAnimationSequence()
{
    m_uNumberOfFrames = 0;
    m_pxFrames = NULL;
    m_fDuration = 0.0f;
    m_uFlags = 0;
    m_bLoop = 1;
}
// match: 0x00BCA790
Asura_TextureAnimationSequence::~Asura_TextureAnimationSequence()
{
    delete[] m_pxFrames;
    m_pxFrames = NULL;
}
// match: 0x00BCA810
Asura_TextureAnimationController::Asura_TextureAnimationController()
    : m_pxSelfIllumination(NULL)
{
    Reset();
}
// match: 0x00BCA870
Asura_TextureAnimationController::~Asura_TextureAnimationController()
{
    DeleteSelfIllumination();
}
// match: 0x00BCA8C0
void Asura_TextureAnimationController::Reset()
{
    m_fTimer = 0.0f;
    m_uFrameStamp = 0xFFFFFFFF;
    m_uSequence = 0;
    m_fSpeed = 1.0f;
    DeleteSelfIllumination();
}
// match: 0x00BCA950
void Asura_TextureAnimationController::SetSequence(unsigned int uSequence)
{
    if (uSequence != m_uSequence) {
        m_uSequence = uSequence;
        m_fTimer = 0.0f;
    }
}
// match: 0x00BCA9C0
void Asura_TextureAnimationController::DeleteSelfIllumination()
{
    if (m_pxSelfIllumination != NULL) {
        delete m_pxSelfIllumination;
        m_pxSelfIllumination = NULL;
    }
}





































































































































// match: 0x00BCAAC0
void Asura_TextureAnimationController::SetSelfIllumination(float fContribution, float fColourise, const Asura_RGBA &xColour)
{
    if (m_pxSelfIllumination == NULL)
    {
        m_pxSelfIllumination = new Asura_TextureAnimationController_SelfIllumination;
    }
    m_pxSelfIllumination->Set(fContribution, fColourise, xColour);
}
// match: 0x00BCAC30
void Asura_TextureAnimationController::SetSelfIlluminationEnable(bool bEnable)
{
    if (m_pxSelfIllumination != NULL) {
        m_pxSelfIllumination->SetEnabled(bEnable);
    }
}
// match: 0x00BCACF0
Asura_TextureAnimationController_SelfIllumination::Asura_TextureAnimationController_SelfIllumination()
{
    m_fContribution = 0.0f;
    m_fColourise = 0.0f;
    m_xColour.m_fR = 0.0f;
    m_xColour.m_fG = 0.0f;
    m_xColour.m_fB = 0.0f;
    m_xColour.m_fA = 1.0f;
    m_bEnabled = false;
}
