#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Voice.h"
#include "Sound/Asura_Audio_Debug.h"
#include "Camera/Asura_Camera.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Deprecated/Asura_FixedArray.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_MultiThread.h"
#include "Core/Memory/Asura_Mem.h"
#include "Core/Resources/Asura_ResourceSet.h"
#include "Core/Threads/Asura_ProducerConsumerQueue.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_DebugText.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Primitive_Render.h"
#include <math.h>

// data: 0x0199AC94
static const float fASURA_AUDIO_REVERB_TRANSITION_UNSET = -1.0f;
// data: 0x0199AC98
static const float fASURA_AUDIO_REVERB_TRANSITION_SPEED = 0.5f;

// data: 0x01A300C0
static float g_fDistanceFilterRangeMax = 150.0f;
// data: 0x01A300C4
static float g_fDistanceFilterRangeMin = 50.0f;
// data: 0x01A300C8
static bool g_bDVSOcclusionEnabled = true;
// data: 0x01BE5D60
static float g_sOcclusionUseHistory[64];

// data: 0x01BE5EC0
bool Asura_Audio_System::s_bPlatformInitialisedOK = false;
// data: 0x01BE5EC4
unsigned int Asura_Audio_System::s_uActiveSpeakers = 0u;
// data: 0x01BE5EC8
int Asura_Audio_System::s_iNumActiveSpeakers = 0;
// data: 0x01BE5ECC
float (__cdecl *Asura_Audio_System::s_pfnGetEntityOcclusionFactor)(const Asura_LOS_OutputData *) = NULL;
// data: 0x01BE5ED0
float (__cdecl *Asura_Audio_System::s_pfnGetEnvironmentOcclusionFactor)(const Asura_LOS_OutputData *) = NULL;
// data: 0x01A300C9
bool Asura_Audio_System::s_bShouldUpdateOcclusion = true;
// data: 0x01A300CC
float Asura_Audio_System::s_fOcclusionCPUTimePerFrame = 0.001f;




// data: 0x01BE5F08
static Asura_Vector_2 g_axSPEAKER_ANGLES[8] = {
    Asura_Vector_2(-0.5f, 0.866f),
    Asura_Vector_2(0.5f, 0.866f),
    Asura_Vector_2(0.0f, 1.0f),
    Asura_Vector_2(0.0f, 1.0f),
    Asura_Vector_2(-0.5f, -0.866f),
    Asura_Vector_2(0.5f, -0.866f),
    Asura_Vector_2(-0.985f, -0.174f),
    Asura_Vector_2(0.985f, -0.174f)
};

// data: 0x01BE5ED4
float Asura_Audio_System::s_fCurrReverbAmount = 0.0f;
// data: 0x01BE5EB8
float Asura_Audio_System::s_fReverbAmountBuffers[2];
// data: 0x01BE5ED8
int Asura_Audio_System::s_iCurrentReverbBuffer = 0;
// data: 0x01BE5E98
Asura_DSP_Params_Limiter::Params Asura_Audio_System::s_xLimiterParams[2];
// data: 0x01BE5EDC
int Asura_Audio_System::s_iCurrentLimiter = 0;
// data: 0x01A300D0
float Asura_Audio_System::s_fLimiterCrossFade = 1.0f;
// data: 0x01A300D4
float Asura_Audio_System::s_fLimiterCrossFadeTime = 1.0f;
// data: 0x01BE5E60
Asura_DSP_Params_Compressor::Params Asura_Audio_System::s_xCompressorParams[2];
// data: 0x01BE5EE0
int Asura_Audio_System::s_iCurrentCompressor = 0;
// data: 0x01A300D8
float Asura_Audio_System::s_fCompressorCrossFade = 1.0f;
// data: 0x01A300DC
float Asura_Audio_System::s_fCompressorCrossFadeTime = 1.0f;
// data: 0x01A300E0
unsigned int Asura_Audio_System::s_uNumListeners = 1u;
// data: 0x01A300E4
bool Asura_Audio_System::s_abListenerActive[4] = { true, false, false, false };
// data: 0x01A300E8
bool Asura_Audio_System::s_abListenerUsesCurrentCamera[4] = { true, false, false, false };
// data: 0x01A300EC
int Asura_Audio_System::s_aiListenerCameraIndex[4] = { -1, -1, -1, -1 };

// data: 0x01BE5F48
Asura_FixedArray<unsigned int, 4> Asura_Audio_System::s_auOcclusionGUIDsToIgnore;



// data: 0x01BE5F58
Asura_TemplateHashTree<Asura_Audio_DSPChain> Asura_Audio_System::s_xDSPChains;
// data: 0x01BE5F78
Asura_ResourceSet<Asura_Audio_StreamInfo, unsigned int, 8> Asura_Audio_System::s_xStreamInfoSet("AudioStreamInfo");
// data: 0x01BE63C8
Asura_ResourceSet<Asura_Audio_Reverb, unsigned int, 6> Asura_Audio_System::s_xReverbs("AudioReverb");
// data: 0x01BE638C
Asura_Audio_Reverb Asura_Audio_System::s_xCurrReverb;
// data: 0x01BE64E0
Asura_Audio_Reverb Asura_Audio_System::s_xReverbBuffers[2];
// data: 0x01BE64DC
float Asura_Audio_System::s_fReverbTransition = fASURA_AUDIO_REVERB_TRANSITION_UNSET;
// data: 0x01BE6558
Asura_Vector_3 Asura_Audio_System::s_axListenerPosition[4];
// data: 0x01BE6588
Asura_Matrix_3x3 Asura_Audio_System::s_axListenerOrientation[4];
// data: 0x01BE6618
Asura_ProducerConsumerQueue Asura_Audio_Buffer::s_xBufferLoadQueue(8u, 1u, ASURA_MULTITHREAD_STACK_SIZE_SMALL, "Dynamic audio buffers");





















// match: 0x0117A960
void Asura_Audio_System::Initialise()
{
    Asura_CommandConsole::AddVar(L"Audio.Distance_Filter.MinRange", &g_fDistanceFilterRangeMin, 0.0f, 200.0f);
    Asura_CommandConsole::AddVar(L"Audio.Distance_Filter.MaxRange", &g_fDistanceFilterRangeMax, 0.0f, 400.0f);
    Asura_CommandConsole::AddVar(L"Audio.Occlusion.Enable", &g_bDVSOcclusionEnabled);

    for (int iCam = 0; iCam < 4; iCam++) {
        s_auOcclusionGUIDsToIgnore[iCam] = 0u;
    }
    for (int iMasterFX = 0; iMasterFX < 2; iMasterFX++) {
        Asura_DSP_Params_Limiter::GetDefaultParams(s_xLimiterParams[iMasterFX]);
        Asura_DSP_Params_Compressor::GetDefaultParams(s_xCompressorParams[iMasterFX]);
    }

    s_bPlatformInitialisedOK = Platform_Initialise();
}



















// match: 0x0117AAB0
void Asura_Audio_System::Reset()
{
    Platform_Reset();
    Asura_Audio_Reverb *pxReverb;
    pxReverb = &s_xReverbBuffers[0];
    pxReverb->m_xName.MakeNull();
    pxReverb = &s_xReverbBuffers[1];
    pxReverb->m_xName.MakeNull();
    pxReverb = &s_xCurrReverb;
    pxReverb->m_xName.MakeNull();
}














// match: 0x0117AB30
void Asura_Audio_System::Shutdown()
{
    Platform_Shutdown();
    s_xReverbs.Reset();
    s_xDSPChains.Reset();
    s_xStreamInfoSet.Reset();
}









// match: 0x0117ABA0
void Asura_Audio_System::Update()
{
    Asura_Audio_Voice::PreUpdate();

    if (s_fReverbTransition != fASURA_AUDIO_REVERB_TRANSITION_UNSET) {
        s_fReverbTransition += Asura_Timers::GetFrameTime() * fASURA_AUDIO_REVERB_TRANSITION_SPEED;
        if (s_fReverbTransition >= 1.0f) {
            s_xCurrReverb = s_xReverbBuffers[s_iCurrentReverbBuffer];
            s_fCurrReverbAmount = s_fReverbAmountBuffers[s_iCurrentReverbBuffer];
            s_fReverbTransition = fASURA_AUDIO_REVERB_TRANSITION_UNSET;
        } else {
            Asura_Audio_Reverb *pxDestReverb = &s_xReverbBuffers[s_iCurrentReverbBuffer];
            Asura_Audio_Reverb *pxSourceReverb = &s_xReverbBuffers[s_iCurrentReverbBuffer == 0 ? 1 : 0];
            s_xCurrReverb = Asura_Audio_Reverb(pxSourceReverb, pxDestReverb, s_fReverbTransition);
            s_fCurrReverbAmount = Asura_Maths::Lerp(s_fReverbAmountBuffers[s_iCurrentReverbBuffer == 0 ? 1 : 0], s_fReverbAmountBuffers[s_iCurrentReverbBuffer], s_fReverbTransition);
        }





































        ASURA_ASSERTF(( s_xCurrReverb.m_iRoom >= -10000 ) && ( s_xCurrReverb.m_iRoom <= 0 ), "Reverb parameter 'm_iRoom' is invalid (%d)", s_xCurrReverb.m_iRoom);
        ASURA_ASSERTF(( s_xCurrReverb.m_iRoomHF >= -10000 ) && ( s_xCurrReverb.m_iRoomHF <= 0 ), "Reverb parameter 'm_iRoomHF' is invalid (%d)", s_xCurrReverb.m_iRoomHF);
        ASURA_ASSERTF(( s_xCurrReverb.m_fRoomRolloffFactor >= 0.0f ) && ( s_xCurrReverb.m_fRoomRolloffFactor <= 10.0f ), "Reverb parameter 'm_fRoomRolloffFactor' is invalid (%f)", s_xCurrReverb.m_fRoomRolloffFactor);
        ASURA_ASSERTF(( s_xCurrReverb.m_fDecayTime >= 0.1f ) && ( s_xCurrReverb.m_fDecayTime <= 20.0f ), "Reverb parameter 'm_fDecayTime' is invalid (%f)", s_xCurrReverb.m_fDecayTime);
        ASURA_ASSERTF(( s_xCurrReverb.m_fDecayHFRatio >= 0.1f ) && ( s_xCurrReverb.m_fDecayHFRatio <= 2.0f ), "Reverb parameter 'm_fDecayHFRatio' is invalid (%f)", s_xCurrReverb.m_fDecayHFRatio);
        ASURA_ASSERTF(( s_xCurrReverb.m_iReflections >= -10000 ) && ( s_xCurrReverb.m_iReflections <= 1000 ), "Reverb parameter 'm_iReflections' is invalid (%d)", s_xCurrReverb.m_iReflections);
        ASURA_ASSERTF(( s_xCurrReverb.m_fReflectionsDelay >= 0.0f ) && ( s_xCurrReverb.m_fReflectionsDelay <= 0.3f ), "Reverb parameter 'm_fReflectionsDelay' is invalid (%f)", s_xCurrReverb.m_fReflectionsDelay);
        ASURA_ASSERTF(( s_xCurrReverb.m_iReverb >= -10000 ) && ( s_xCurrReverb.m_iReverb <= 2000 ), "Reverb parameter 'm_iReverb' is invalid (%d)", s_xCurrReverb.m_iReverb);
        ASURA_ASSERTF(( s_xCurrReverb.m_fReverbDelay >= 0.0f ) && ( s_xCurrReverb.m_fReverbDelay <= 0.1f ), "Reverb parameter 'm_fReverbDelay' is invalid (%f)", s_xCurrReverb.m_fReverbDelay);
        ASURA_ASSERTF(( s_xCurrReverb.m_fDiffusion >= 0.0f ) && ( s_xCurrReverb.m_fDiffusion <= 100.0f ), "Reverb parameter 'm_fDiffusion' is invalid (%f)", s_xCurrReverb.m_fDiffusion);
        ASURA_ASSERTF(( s_xCurrReverb.m_fDensity >= 0.0f ) && ( s_xCurrReverb.m_fDensity <= 100.0f ), "Reverb parameter 'm_fDensity' is invalid (%f)", s_xCurrReverb.m_fDensity);
        ASURA_ASSERTF(( s_xCurrReverb.m_fHFReference >= 20.0f ) && ( s_xCurrReverb.m_fHFReference <= 20000.0f ), "Reverb parameter 'm_fHFReference' is invalid (%f)", s_xCurrReverb.m_fHFReference);
    }

    s_fLimiterCrossFade += Asura_Timers::GetGameTimeSlice();
    if (s_fLimiterCrossFade > s_fLimiterCrossFadeTime) {
        s_fLimiterCrossFade = s_fLimiterCrossFadeTime;
    }

    s_fCompressorCrossFade += Asura_Timers::GetGameTimeSlice();
    if (s_fCompressorCrossFade > s_fCompressorCrossFadeTime) {
        s_fCompressorCrossFade = s_fCompressorCrossFadeTime;
    }

    Platform_Update();
    Asura_Audio_Voice::PostUpdate();
}














// match: 0x0117B840
float Asura_Audio_System::CalcVolFalloff(const float fInnerRadius, const float fOuterRadius, const float fDistance)
{
    const float fRange = fOuterRadius - fInnerRadius;
    const float fProportion = (fOuterRadius - fDistance) / fRange;
    return Asura_Maths::ClampToRange<float>(fProportion, 0.0f, 1.0f);
}










// match: 0x0117B930
float Asura_Audio_System::CalcVolFalloff(const Asura_Vector_3 &xInnerRange, const Asura_Vector_3 &xOuterRange, const Asura_Vector_3 &xPos)
{
    float afFalloff[3];
    for (unsigned int u = 0u; u < 3u; u++) {
        const float fInner = xInnerRange.GetElement(u);
        const float fOuter = xOuterRange.GetElement(u);
        const float fAbsDist = Asura_Maths::Abs(xPos.GetElement(u));
        if (fAbsDist > fOuter) {
            return 0.0f;
        }
        afFalloff[u] = CalcVolFalloff(fInner, fOuter, fAbsDist);
    }
    return Asura_Maths::Min<float>(Asura_Maths::Min<float>(afFalloff[0], afFalloff[1]), afFalloff[2]);
}












// match: 0x0117BAF0
bool Asura_Audio_System::LoadWave(Asura_Chunk_Stream &xStream, const unsigned int uFileSize, const unsigned int uSubType, const unsigned int uFlags, const char *const szFilename)
{
    return Platform_LoadWave(xStream, uFileSize, uSubType, uFlags, szFilename);
}




















































































// match: 0x0117BB60
const char *Asura_Audio_System::GetWaveFilename(const unsigned int uWave)
{
    return Platform_GetWaveFilename(uWave);
}










// match: 0x0117BBB0
void Asura_Audio_System::AddDSPChain(const unsigned int uHash, const Asura_Audio_DSPChain *pxChain)
{
    Asura_Audio_DSPChain *pxNewChain = s_xDSPChains.AddNode(uHash);
    *pxNewChain = *pxChain;
}









// match: 0x0117BC20
void Asura_Audio_System::RemoveDSPChain(const unsigned int uHash)
{
    s_xDSPChains.DeleteNodeByHash(uHash);
}






// match: 0x0117BC70
int Asura_Audio_System::GetNumDSPChains()
{
    return s_xDSPChains.GetNumberOfNodes();
}





















// match: 0x0117BCC0
Asura_Audio_DSPChain *Asura_Audio_System::GetDSPChainByHash(const unsigned int uHash)
{
    return s_xDSPChains.GetDataByHash(uHash, true);
}








// match: 0x0117BD20
void Asura_Audio_System::SetMasterDSP(const unsigned int uDSPChain, const float fFadeTime)
{
    Platform_SetMasterDSP(uDSPChain, fFadeTime);
}










// match: 0x0117BD80
int Asura_Audio_System::CreateVoice(const unsigned int uWave, const bool bFilter, const bool bMusic, const unsigned int uDSPChain)
{
    return Platform_CreateVoice(uWave, bFilter, bMusic, uDSPChain);
}










// match: 0x0117BDE0
int Asura_Audio_System::CreateStreamingVoice(const unsigned int uStreamHash, const bool bFilter, const bool bMusic, const float fTimeOffset, const unsigned int uDSPChain)
{
    return Platform_CreateStreamingVoice(uStreamHash, bFilter, bMusic, fTimeOffset, uDSPChain);
}






// match: 0x0117BE50
int Asura_Audio_System::CreateSubmixVoice(const bool bFilter, const bool bMusic, const unsigned int uDSPChain)
{
    return Platform_CreateSubmixVoice(bFilter, bMusic, uDSPChain);
}








// match: 0x0117BEB0
void Asura_Audio_System::DestroyVoice(int &iVoiceHandle)
{
    if (iVoiceHandle == -1) {
        return;
    }
    Platform_DestroyVoice(iVoiceHandle);
    iVoiceHandle = -1;
}










// match: 0x0117BF20
Asura_Audio_Voice *Asura_Audio_System::GetVoice(const int iVoiceHandle)
{
    return (iVoiceHandle == -1) ? NULL : Platform_GetVoice(iVoiceHandle);
}








// match: 0x0117BFA0
void Asura_Audio_System::SetSpeakerActive(Asura_Audio_System::Speakers eSpeaker)
{
    ASURA_ASSERT(eSpeaker != ASURA_NUM_SPEAKERS, "Invalid speaker");
    s_uActiveSpeakers |= (1 << eSpeaker);
    s_iNumActiveSpeakers++;
}










// match: 0x0117C070
Asura_Vector_2 Asura_Audio_System::GetSpeakerPosition(const Asura_Audio_System::Speakers eSpeaker)
{
    ASURA_ASSERT(eSpeaker != ASURA_NUM_SPEAKERS, "Invalid speaker");
    if (IsMono()) {
        return g_axSPEAKER_ANGLES[ASURA_SPEAKER_FRONT_CENTRE];
    } else if (IsStereo()) {
        if (eSpeaker == ASURA_SPEAKER_FRONT_LEFT) {
            return Asura_Vector_2(-0.939f, 0.342f);
        }
        if (eSpeaker == ASURA_SPEAKER_FRONT_RIGHT) {
            return Asura_Vector_2(0.939f, 0.342f);
        }







        ASURA_ASSERT(false, "Expected FL/FR in stereo configuration");
    }
    return g_axSPEAKER_ANGLES[eSpeaker];
}







// match: 0x0117C330
float Asura_Audio_System::GetSpeakerBleed(const Asura_Audio_System::Speakers eSpeaker)
{
    if (IsMono()) {
        return Pi * 2.4f;
    } else if (IsStereo()) {
        return Pi * 0.9f;
    } else {
        return Pi * 0.6f;
    }
}














// match: 0x0117C3D0
bool Asura_Audio_System::IsSpeakerActive(Asura_Audio_System::Speakers eSpeaker)
{
    ASURA_ASSERT(eSpeaker != ASURA_NUM_SPEAKERS, "Invalid speaker");
    return (s_uActiveSpeakers & (1 << eSpeaker)) != 0;
}
















// match: 0x0117C490
Asura_Audio_StreamInfo *Asura_Audio_System::AddStreamInfo(const char *const szFilename, const char *const szPackage, const unsigned int uLocation, const bool bLooping, const unsigned int uDLCHash)
{
    const unsigned int uFilenameHash = Asura_GetHashID(szFilename);
    Asura_Audio_StreamInfo *pxInfo = s_xStreamInfoSet.GetResource(uFilenameHash);
    if (pxInfo != NULL) {
        s_xStreamInfoSet.AddResource(uFilenameHash, *pxInfo, false);
    } else {








        pxInfo = new Asura_Audio_StreamInfo;
        if (pxInfo != NULL) {
            pxInfo->m_szFilename = Asura_StringUtil::Duplicate(szFilename);
            pxInfo->m_szPackage = Asura_StringUtil::Duplicate(szPackage);
            pxInfo->m_uLocation = uLocation;
            pxInfo->m_bLooping = bLooping;
            pxInfo->m_uDLCHash = uDLCHash;
            s_xStreamInfoSet.AddResource(uFilenameHash, *pxInfo, true);
        }
    }
    return pxInfo;
}


































// match: 0x0117C600
Asura_Audio_System::StreamInfoResourceSet &Asura_Audio_System::GetStreamInfoSet()
{
    return s_xStreamInfoSet;
}








// match: 0x0117C640
Asura_Audio_StreamInfo *Asura_Audio_System::GetStreamInfo(const unsigned int uHash)
{
    Asura_Audio_StreamInfo *const pxStreamInfo = s_xStreamInfoSet.GetResource(uHash);
    ASURA_ASSERTF(pxStreamInfo, "Failed to get stream info for hash 0x%X. This means a sound is being referenced which was not found in the streaming sounds list (or a piece of missing streaming dialogue)", uHash);
    return pxStreamInfo;
}







// match: 0x0117C710
bool Asura_Audio_System::DoesStreamInfoExist(const unsigned int uHash)
{
    Asura_Audio_StreamInfo *const pxStreamInfo = s_xStreamInfoSet.GetResource(uHash);
    return pxStreamInfo != NULL;
}






// match: 0x0117C770
float Asura_Audio_System::GetDistanceFilterMinRange()
{
    return g_fDistanceFilterRangeMin;
}






// match: 0x0117C7B0
float Asura_Audio_System::GetDistanceFilterMaxRange()
{
    return g_fDistanceFilterRangeMax;
}






// match: 0x0117C7F0
void Asura_Audio_System::SetGUIDToIgnoreForOcclusion(const unsigned int uIgnore, const unsigned int uListener)
{
    if (uListener < s_uNumListeners) {
        s_auOcclusionGUIDsToIgnore[uListener] = uIgnore;
    }
}


// match: 0x0117C860
unsigned int Asura_Audio_System::GetGUIDToIgnoreForOcclusion(const unsigned int uListener)
{
    if (uListener < s_uNumListeners) {
        return s_auOcclusionGUIDsToIgnore[uListener];
    }
    return 0u;
}









// match: 0x0117C8D0
Asura_Audio_Reverb *Asura_Audio_System::AddReverb(const char *szName, bool &bAlreadyExists)
{
    unsigned int uNameHash = Asura_GetHashID(szName);
    Asura_Audio_Reverb *pxReverb = s_xReverbs.GetResource(uNameHash);
    if (pxReverb != NULL) {
        bAlreadyExists = true;
        s_xReverbs.AddResource(uNameHash, *pxReverb, false);
    } else {
        bAlreadyExists = false;








        pxReverb = new Asura_Audio_Reverb;

        ASURA_ASSERTF(pxReverb, "Failed to allocate memory for reverb '%s'.", szName);
        if (pxReverb == NULL) {
            return NULL;
        }
        pxReverb->m_xName = szName;
        s_xReverbs.AddResource(uNameHash, *pxReverb, true);
    }
    return pxReverb;
}













// match: 0x0117CA80
Asura_Audio_Reverb *Asura_Audio_System::GetReverb(const unsigned int uHash, const bool bAssertOnFail)
{
    Asura_Audio_Reverb *const pxReverb = s_xReverbs.GetResource(uHash);
    ASURA_ASSERTF(pxReverb || !bAssertOnFail, "Invalid reverb hash 0x%X.", uHash);
    return pxReverb;
}









// match: 0x0117CB60
void Asura_Audio_System::SetCurrentReverb(const unsigned int uHash, const float fAmount)
{
    float fDesiredReverbAmount = 0.0f;
    Asura_Audio_Reverb xDesiredReverb;
    if (uHash != 0u) {
        const Asura_Audio_Reverb *const pxReverb = GetReverb(uHash, true);
        if (pxReverb != NULL) {
            xDesiredReverb = *pxReverb;
            fDesiredReverbAmount = fAmount;
        }
    }
    if (xDesiredReverb == s_xReverbBuffers[s_iCurrentReverbBuffer] && fDesiredReverbAmount == s_fReverbAmountBuffers[s_iCurrentReverbBuffer]) {
        return;
    }
    if (s_fReverbTransition != fASURA_AUDIO_REVERB_TRANSITION_UNSET) {
        if (xDesiredReverb == s_xReverbBuffers[s_iCurrentReverbBuffer == 0 ? 1 : 0] && fDesiredReverbAmount == s_fReverbAmountBuffers[s_iCurrentReverbBuffer == 0 ? 1 : 0]) {
            s_iCurrentReverbBuffer = (s_iCurrentReverbBuffer == 0) ? 1 : 0;
            s_fReverbTransition = 1.0f - s_fReverbTransition;
        } else {
            s_xReverbBuffers[s_iCurrentReverbBuffer] = xDesiredReverb;
            s_fReverbAmountBuffers[s_iCurrentReverbBuffer] = fDesiredReverbAmount;
            s_xReverbBuffers[s_iCurrentReverbBuffer == 0 ? 1 : 0] = s_xCurrReverb;
            s_fReverbAmountBuffers[s_iCurrentReverbBuffer == 0 ? 1 : 0] = s_fCurrReverbAmount;
            s_fReverbTransition = 0.0f;
        }
    } else {
        s_iCurrentReverbBuffer = (s_iCurrentReverbBuffer == 0) ? 1 : 0;
        s_xReverbBuffers[s_iCurrentReverbBuffer] = xDesiredReverb;
        s_fReverbAmountBuffers[s_iCurrentReverbBuffer] = fDesiredReverbAmount;
        s_fReverbTransition = 0.0f;
    }
}



































// match: 0x0117CE40
void Asura_Audio_System::GetCurrentReverb(Asura_Audio_Reverb &xReverb, float &fAmount)
{
    xReverb = s_xCurrReverb;
    fAmount = s_fCurrReverbAmount;
}









































































// match: 0x0117CEB0
void Asura_Audio_System::ResetListeners()
{
    SetNumberOfListeners(1u);
    SetListenerActive(true, 0u);
    SetListenerUsesCurrentCamera(0u);
}

// match: 0x0117CF20
void Asura_Audio_System::SetNumberOfListeners(const unsigned int uNum)
{
    if (uNum > 4u) {

        ASURA_ASSERTF(false, "Invalid number of listeners set (%d), maximum is %d", uNum, 4);
        return;
    }
    s_uNumListeners = uNum;
}

// match: 0x0117D000
void Asura_Audio_System::SetListenerActive(const bool bActive, const unsigned int uListenerIdx)
{
    if (uListenerIdx >= s_uNumListeners) {

        ASURA_ASSERTF(false, "Listener index %d out of range", uListenerIdx);
        return;
    }
    s_abListenerActive[uListenerIdx] = bActive;
}

// match: 0x0117D0E0
void Asura_Audio_System::SetListenerUsesCurrentCamera(const unsigned int uListenerIdx)
{
    if (uListenerIdx >= s_uNumListeners) {

        ASURA_ASSERTF(false, "Listener index %d out of range", uListenerIdx);
        return;
    }
    s_abListenerUsesCurrentCamera[uListenerIdx] = true;
}


// match: 0x0117D1C0
bool Asura_Audio_System::GetListenerUsesCurrentCamera(const unsigned int uListenerIdx)
{
    if (uListenerIdx >= s_uNumListeners) {

        ASURA_ASSERTF(false, "Listener index %u out of range", uListenerIdx);
        return false;
    }
    return s_abListenerUsesCurrentCamera[uListenerIdx];
}


// match: 0x0117D2A0
void Asura_Audio_System::SetListenerUsesCamera(const int iCamera, const unsigned int uListenerIdx)
{
    if (uListenerIdx >= s_uNumListeners) {

        ASURA_ASSERTF(false, "Listener index %d out of range", uListenerIdx);
        return;
    }
    s_abListenerUsesCurrentCamera[uListenerIdx] = false;
    s_aiListenerCameraIndex[uListenerIdx] = iCamera;
}

// match: 0x0117D390
void Asura_Audio_System::SetListenerPosition(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, const unsigned int uListenerIdx)
{
    if (uListenerIdx >= s_uNumListeners) {

        ASURA_ASSERTF(false, "Listener index %d out of range", uListenerIdx);
        return;
    }
    s_abListenerActive[uListenerIdx] = true;
    s_abListenerUsesCurrentCamera[uListenerIdx] = false;
    s_aiListenerCameraIndex[uListenerIdx] = -1;
    s_axListenerPosition[uListenerIdx] = xPos;
    s_axListenerOrientation[uListenerIdx] = xOrient;
}

// match: 0x0117D4C0
bool Asura_Audio_System::IsListenerActive(const unsigned int uListenerIdx)
{
    if (uListenerIdx >= s_uNumListeners) {

        ASURA_ASSERTF(false, "Listener index %d out of range", uListenerIdx);
        return false;
    }
    if (s_abListenerUsesCurrentCamera[uListenerIdx]) {
        s_aiListenerCameraIndex[uListenerIdx] = Asura_Camera::GetCameraIndex();
    }
    if (s_aiListenerCameraIndex[uListenerIdx] >= 0 && s_aiListenerCameraIndex[uListenerIdx] < Asura_Camera::GetNumberOfCameras()) {
        s_abListenerActive[uListenerIdx] = Asura_Camera::IsCameraActive(s_aiListenerCameraIndex[uListenerIdx]);
    }
    return s_abListenerActive[uListenerIdx];
}



// match: 0x0117D660
void Asura_Audio_System::GetListenerPosition(Asura_Vector_3 *pxPos, Asura_Matrix_3x3 *pxOrient, const unsigned int uListenerIdx)
{
    if (uListenerIdx >= s_uNumListeners) {

        ASURA_ASSERTF(false, "Listener index %d out of range", uListenerIdx);
        return;
    }
    if (s_abListenerUsesCurrentCamera[uListenerIdx]) {
        s_aiListenerCameraIndex[uListenerIdx] = Asura_Camera::GetCameraIndex();
    }
    if (s_aiListenerCameraIndex[uListenerIdx] >= 0 && s_aiListenerCameraIndex[uListenerIdx] < Asura_Camera::GetNumberOfCameras()) {
        s_axListenerPosition[uListenerIdx] = Asura_Camera::GetCameraData(s_aiListenerCameraIndex[uListenerIdx]).m_xPosition;
        s_axListenerOrientation[uListenerIdx] = Asura_Camera::GetCameraData(s_aiListenerCameraIndex[uListenerIdx]).m_xOrientation;
    }
    if (pxPos != NULL) {
        *pxPos = s_axListenerPosition[uListenerIdx];
    }
    if (pxOrient != NULL) {
        *pxOrient = s_axListenerOrientation[uListenerIdx];
    }
}






// match: 0x0117D820
bool Asura_Audio_System::IsOcclusionUpdateEnabled()
{
    return s_bShouldUpdateOcclusion && g_bDVSOcclusionEnabled;
}
// match: 0x0117D890
void Asura_Audio_System::SetMasterLimiter(const Asura_DSP_Params_Limiter::Params &xParams, float fTransitionTime)
{
    if (s_fLimiterCrossFade < s_fLimiterCrossFadeTime) {
        Asura_DSP_Params_Limiter::LerpParams(
            s_xLimiterParams[s_iCurrentLimiter == 0 ? 1 : 0],
            s_xLimiterParams[s_iCurrentLimiter],
            s_fLimiterCrossFadeTime > 0.0f ? s_fLimiterCrossFade / s_fLimiterCrossFadeTime : 0.0f,
            s_xLimiterParams[0]);
        s_iCurrentLimiter = 0;
    }
    s_iCurrentLimiter = (s_iCurrentLimiter == 0) ? 1 : 0;
    s_fLimiterCrossFadeTime = fTransitionTime;
    s_fLimiterCrossFade = 0.0f;
    s_xLimiterParams[s_iCurrentLimiter] = xParams;
}


// match: 0x0117DA00
void Asura_Audio_System::GetCurrentMasterLimiterParams(Asura_DSP_Params_Limiter::Params &xLimiterParams)
{
    Asura_Mem::Set(&xLimiterParams, 0, sizeof(xLimiterParams));
    Asura_DSP_Params_Limiter::LerpParams(
        s_xLimiterParams[s_iCurrentLimiter == 0 ? 1 : 0],
        s_xLimiterParams[s_iCurrentLimiter],
        s_fLimiterCrossFadeTime > 0.0f ? s_fLimiterCrossFade / s_fLimiterCrossFadeTime : 0.0f,
        xLimiterParams);
}
// match: 0x0117DAF0
void Asura_Audio_System::SetMasterCompressor(const Asura_DSP_Params_Compressor::Params &xParams, float fTransitionTime)
{
    if (s_fCompressorCrossFade < s_fCompressorCrossFadeTime) {
        Asura_DSP_Params_Compressor::LerpParams(
            s_xCompressorParams[s_iCurrentLimiter == 0 ? 1 : 0],
            s_xCompressorParams[s_iCurrentLimiter],
            s_fCompressorCrossFadeTime > 0.0f ? s_fCompressorCrossFade / s_fCompressorCrossFadeTime : 0.0f,
            s_xCompressorParams[0]);
        s_iCurrentCompressor = 0;
    }
    s_iCurrentCompressor = (s_iCurrentCompressor == 0) ? 1 : 0;
    s_fCompressorCrossFadeTime = fTransitionTime;
    s_fCompressorCrossFade = 0.0f;
    s_xCompressorParams[s_iCurrentCompressor] = xParams;
}
// match: 0x0117DC50
void Asura_Audio_System::GetCurrentMasterCompressorParams(Asura_DSP_Params_Compressor::Params &xCompressorParams)
{
    Asura_Mem::Set(&xCompressorParams, 0, sizeof(xCompressorParams));
    Asura_DSP_Params_Compressor::LerpParams(
        s_xCompressorParams[s_iCurrentCompressor == 0 ? 1 : 0],
        s_xCompressorParams[s_iCurrentCompressor],
        s_fCompressorCrossFadeTime > 0.0f ? s_fCompressorCrossFade / s_fCompressorCrossFadeTime : 0.0f,
        xCompressorParams);
}
// match: 0x0117DD40
void Asura_Audio_System::FixDolbySpeakerConfig()
{
    if (IsSpeakerActive(ASURA_SPEAKER_SURROUND_LEFT) &&
        IsSpeakerActive(ASURA_SPEAKER_SURROUND_RIGHT) &&
        (!IsSpeakerActive(ASURA_SPEAKER_REAR_LEFT) || !IsSpeakerActive(ASURA_SPEAKER_REAR_RIGHT))) {
        g_axSPEAKER_ANGLES[ASURA_SPEAKER_SURROUND_LEFT] = g_axSPEAKER_ANGLES[ASURA_SPEAKER_REAR_LEFT];
        g_axSPEAKER_ANGLES[ASURA_SPEAKER_SURROUND_RIGHT] = g_axSPEAKER_ANGLES[ASURA_SPEAKER_REAR_RIGHT];
    }
}
// match: 0x0117DE10
Asura_Audio_Buffer *Asura_Audio_System::GetAudioBuffer(const unsigned int uWave)
{
    return Platform_GetAudioBuffer(uWave);
}





// match: 0x0117DE60
void Asura_Audio_System::Debug_Occlusion(const Asura_Vector_2 &xTopLeft, const Asura_Vector_2 &xBottomRight)
{
    Asura_Vector_2 xPos(xTopLeft);
    char szBuffer[128];
    const unsigned int uMinorCol = Asura_Audio_Debug::GetColour2(1.0f);
    const unsigned int uMajorCol = Asura_Audio_Debug::GetColour1(1.0f);
    if (IsOcclusionUpdateEnabled()) {
        Asura_StringUtil::Copy(szBuffer, "Occlusion updates enabled", sizeof(szBuffer));
    } else {
        Asura_StringUtil::Copy(szBuffer, "Occlusion updates DISABLED", sizeof(szBuffer));
    }
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_PrintfToBfr(szBuffer, "Ignored GUID: %u", sizeof(szBuffer), true, s_auOcclusionGUIDsToIgnore[0]);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    const float fAllowed = s_fOcclusionCPUTimePerFrame * 1000.0f;
    const float fUsed = Asura_Timers::TicksToSeconds(Asura_Audio_Voice::s_uTicksSpentOnOcclusion) * 1000.0f;
    Asura_Mem::Move(&g_sOcclusionUseHistory[1], &g_sOcclusionUseHistory[0], sizeof(float) * 63);
    g_sOcclusionUseHistory[0] = fUsed;
    float fPeakUsage = 0.0f;
    for (unsigned int uFrame = 0u; uFrame < 64u; uFrame++) {
        fPeakUsage = Asura_Maths::Max<float>(fPeakUsage, g_sOcclusionUseHistory[uFrame]);
    }
    Asura_PrintfToBfr(szBuffer, "Quota : %.2f ms", sizeof(szBuffer), true, fAllowed);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_PrintfToBfr(szBuffer, "Usage : %.2f ms (%d%%)", sizeof(szBuffer), true, fPeakUsage, static_cast<int>((100.0f / fAllowed) * fPeakUsage));
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    const unsigned int uProgressChars = 16u;
    const float fProgMaxWidth = Asura_Primitive_Render::GetDebugFontWidth() * static_cast<float>(uProgressChars);
    const float fProgWidth = Asura_Maths::Min<float>(fPeakUsage / fAllowed * fProgMaxWidth, fProgMaxWidth);
    Asura_Primitive_Render::DrawRectangleScreen(
        Asura_Vector_2(xPos.x, xPos.y + 1.0f),
        Asura_Vector_2(xPos.x + fProgMaxWidth, xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() - 2.0f)),
        uMinorCol);
    Asura_Primitive_Render::DrawRectangleScreen(
        Asura_Vector_2(xPos.x, xPos.y + 1.0f),
        Asura_Vector_2(xPos.x + fProgWidth, xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() - 2.0f)),
        uMajorCol);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    unsigned int uOccludedVoices = 0u;
    Platform_DebugRenderOccludedVoices(uOccludedVoices);
    Asura_PrintfToBfr(szBuffer, "Total occluded voices: %u", sizeof(szBuffer), true, uOccludedVoices);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szBuffer);
}

// data: 0x01BE6688
Asura_Collection_HashTable<unsigned int, Asura_Audio_Buffer::SourceFileReference, Asura_Default_Hash<unsigned int> > Asura_Audio_Buffer::s_xSourceFiles(4u, false);






















// match: 0x0117E470
Asura_Audio_Buffer::Asura_Audio_Buffer()
    : m_uSourceFileHash(0u), m_uSourceFileOffset(0u), m_uReferenceCount(0u)
{ }
// match: 0x0117E550
Asura_Audio_Buffer::~Asura_Audio_Buffer()
{ RemoveSourceFile(m_uSourceFileHash); }


// match: 0x0117E5C0
bool Asura_Audio_Buffer::IsFlaggedForDynamicLoad() const
{ return m_uSourceFileHash != 0u; }


// match: 0x0117E610
void Asura_Audio_Buffer::WaitToBeUnloaded(float fTimeout)
{
    while (m_uReferenceCount > 0u && IsLoaded()) {
        const float fWaitDuration = 0.05f;
        Asura_Thread_System::DelayCurrentThread(fWaitDuration, true);
        fTimeout -= fWaitDuration;
        if (fTimeout < 0.0f) {




            ASURA_ASSERT(false, "Timed out waiting for audio buffer to be unloaded, something not calling DynamicUnload() ?");
            return;
        }
    }
}
// match: 0x0117E750
void Asura_Audio_Buffer::IncrementReferenceCount()
{
    ASURA_ASSERT(IsFlaggedForDynamicLoad(), "Should not be loading/unloading buffers not flagged as dynamic");
    if (m_uReferenceCount == 0u) {
        if (!s_xBufferLoadQueue.TryToAddToQueue(Threaded_Load, this, 0u)) {



            ASURA_ASSERT(false, "Failed to queue load of dynamic audio buffer");
            return;
        }
    }
    m_uReferenceCount++; }

// match: 0x0117E8A0
void Asura_Audio_Buffer::DecrementReferenceCount()
{
    ASURA_ASSERT(IsFlaggedForDynamicLoad(), "Should not be loading/unloading buffers not flagged as dynamic");
    if (m_uReferenceCount > 0u) {
        m_uReferenceCount--;
        if (m_uReferenceCount == 0u) {
            bool bQueued = s_xBufferLoadQueue.TryToAddToQueue(Threaded_Unload, this, 0u);






            ASURA_ASSERT(bQueued, "Failed to queue unload of dynamic audio buffer");
        }
    } }

// match: 0x0117EA00
void Asura_Audio_Buffer::Threaded_Load(void *pBuffer, unsigned int uIgnore)
{
    Asura_Audio_Buffer *pxBuffer = static_cast<Asura_Audio_Buffer *>(pBuffer);
    ASURA_ASSERT(pxBuffer, "No buffer");
    pxBuffer->DynamicLoad_Internal();
}
// match: 0x0117EAC0
void Asura_Audio_Buffer::Threaded_Unload(void *pBuffer, unsigned int uIgnore)
{
    Asura_Audio_Buffer *pxBuffer = static_cast<Asura_Audio_Buffer *>(pBuffer);
    ASURA_ASSERT(pxBuffer, "No buffer");
    pxBuffer->DynamicUnload_Internal();
}
// match: 0x0117EB80
void Asura_Audio_Buffer::SetDynamicLoadSourceFile(const char *const szSourceFile, unsigned int uSourceFileOffset)
{
    m_uSourceFileHash = AddSourceFile(szSourceFile);
    m_uSourceFileOffset = uSourceFileOffset;
}
// match: 0x0117EBF0
const char *Asura_Audio_Buffer::GetSourceFile() const
{
    SourceFileReference *pxRef = s_xSourceFiles.Find(m_uSourceFileHash);
    if (pxRef != NULL) {
        return pxRef->m_xFilename.GetString();
    }
    return NULL;
}

// match: 0x0117EC70
unsigned int Asura_Audio_Buffer::GetSourceFileOffset() const
{
    return m_uSourceFileOffset;
}
// match: 0x0117ECB0
unsigned int Asura_Audio_Buffer::AddSourceFile(const char *const szSourceFile)
{
    const unsigned int uHash = Asura_GetHashID(szSourceFile);
    SourceFileReference *pxRef = s_xSourceFiles.Find(uHash);
    if (pxRef != NULL) {
        pxRef->m_uReferenceCount++;
        return uHash;
    }
    SourceFileReference xNewRef;
    xNewRef.m_uReferenceCount = 1u;
    xNewRef.m_xFilename = szSourceFile;
    s_xSourceFiles.Insert(uHash, xNewRef);
    return uHash;
}







// match: 0x0117EE80
void Asura_Audio_Buffer::RemoveSourceFile(unsigned int uFileHash)
{
    SourceFileReference *pxRef = s_xSourceFiles.Find(uFileHash);
    if (pxRef != NULL) {
        pxRef->m_uReferenceCount--;
        if (pxRef->m_uReferenceCount == 0u) {
            s_xSourceFiles.Erase(uFileHash);
        }
    }
}




// match: 0x0117EF10
unsigned int Asura_Audio_Buffer::GetReferenceCount() const
{
    return m_uReferenceCount;
}

















// match: 0x0117EF50
Asura_Audio_StreamInfo::Asura_Audio_StreamInfo()
    : m_szPackage(NULL), m_uLocation(0u), m_bLooping(false), m_uDLCHash(0u)
{
    m_szFilename = NULL;
}














// match: 0x0117EFD0
Asura_Audio_StreamInfo::~Asura_Audio_StreamInfo()
{
    delete[] m_szFilename;
    delete[] m_szPackage;
}
























// match: 0x0117F060
Asura_Audio_Reverb::Asura_Audio_Reverb()
    : m_iRoom(-10000), m_iRoomHF(0), m_fRoomRolloffFactor(0.0f), m_fDecayTime(1.0f),
      m_fDecayHFRatio(0.5f), m_iReflections(-10000), m_fReflectionsDelay(0.02f),
      m_iReverb(-10000), m_fReverbDelay(0.04f), m_fDiffusion(100.0f), m_fDensity(100.0f),
      m_fHFReference(5000.0f)
{
}
// match: 0x0117F530
static int InterpolateLog(const int iStart, const int iEnd, const float fFactor)
{
    if (iStart == iEnd) {
        return iStart;
    }
    float fStart = 0.0f;
    float fEnd = 0.0f;
    float fActualFactor = fFactor;
    bool bFlipSign = false;
    if (iEnd < iStart) {
        fStart = static_cast<float>(iEnd);
        fEnd = static_cast<float>(iStart);
        fActualFactor = 1.0f - fFactor;
    } else {
        fStart = static_cast<float>(iStart);
        fEnd = static_cast<float>(iEnd);
    }
    if (fStart < 0.0f && fEnd > 0.0f) {
        const float fRelativeZero = -fStart / (fEnd - fStart);
        if (fActualFactor > fRelativeZero) {
            const float fPrevLinearPoint = (fEnd - fStart) * fActualFactor + fStart;
            fActualFactor = fPrevLinearPoint / fEnd;
            fStart = 0.0f;
        } else {
            const float fPrevLinearPoint = (fEnd - fStart) * fActualFactor + fStart;
            fActualFactor = 1.0f - fPrevLinearPoint / fStart;
            fEnd = 0.0f;
        }
    }
    if (fStart <= 0.0f && fEnd <= 0.0f) {
        const float fTemp = fStart;
        fStart = -fEnd;
        fEnd = -fTemp;
        fActualFactor = 1.0f - fActualFactor;
        bFlipSign = true;
    }
    fStart += 1.0f;
    fEnd += 1.0f;
    const float fLogStart = log10f(fStart);
    const float fLogEnd = log10f(fEnd);
    const float fLerped = Asura_Maths::Lerp(fLogStart, fLogEnd, fActualFactor);
    int iResult = static_cast<int>(Asura_Maths::Power(10.0f, fLerped));
    iResult -= 1;
    if (bFlipSign) {
        iResult = -iResult;
    }
    return iResult;
}










































// match: 0x0117F190
Asura_Audio_Reverb::Asura_Audio_Reverb(const Asura_Audio_Reverb *pxReverb1, const Asura_Audio_Reverb *pxReverb2, const float fLerpFactor)
{
    if (pxReverb1 == NULL || pxReverb2 == NULL) {


        ASURA_ASSERT(false, "Did not provide required values to reverb constructor");
        return;
    }
    m_iRoom = InterpolateLog(pxReverb1->m_iRoom, pxReverb2->m_iRoom, fLerpFactor);
    m_iRoomHF = InterpolateLog(pxReverb1->m_iRoomHF, pxReverb2->m_iRoomHF, fLerpFactor);
    m_fRoomRolloffFactor = Asura_Maths::Lerp(pxReverb1->m_fRoomRolloffFactor, pxReverb2->m_fRoomRolloffFactor, fLerpFactor);
    m_fDecayTime = Asura_Maths::Lerp(pxReverb1->m_fDecayTime, pxReverb2->m_fDecayTime, fLerpFactor);
    m_fDecayHFRatio = Asura_Maths::Lerp(pxReverb1->m_fDecayHFRatio, pxReverb2->m_fDecayHFRatio, fLerpFactor);
    m_iReflections = InterpolateLog(pxReverb1->m_iReflections, pxReverb2->m_iReflections, fLerpFactor);
    m_fReflectionsDelay = Asura_Maths::Lerp(pxReverb1->m_fReflectionsDelay, pxReverb2->m_fReflectionsDelay, fLerpFactor);
    m_iReverb = Asura_Maths::Lerp(pxReverb1->m_iReverb, pxReverb2->m_iReverb, fLerpFactor);
    m_fReverbDelay = Asura_Maths::Lerp(pxReverb1->m_fReverbDelay, pxReverb2->m_fReverbDelay, fLerpFactor);
    m_fDiffusion = Asura_Maths::Lerp(pxReverb1->m_fDiffusion, pxReverb2->m_fDiffusion, fLerpFactor);
    m_fDensity = Asura_Maths::Lerp(pxReverb1->m_fDensity, pxReverb2->m_fDensity, fLerpFactor);
    m_fHFReference = Asura_Maths::Lerp(pxReverb1->m_fHFReference, pxReverb2->m_fHFReference, fLerpFactor);
}

// match: 0x0117F8C0
bool Asura_Audio_Reverb::operator==(const Asura_Audio_Reverb &xReverb)
{
    if (m_iRoom != xReverb.m_iRoom) {
        return false;
    }
    if (m_iRoomHF != xReverb.m_iRoomHF) {
        return false;
    }
    if (m_fRoomRolloffFactor != xReverb.m_fRoomRolloffFactor) {
        return false;
    }
    if (m_fDecayTime != xReverb.m_fDecayTime) {
        return false;
    }
    if (m_fDecayHFRatio != xReverb.m_fDecayHFRatio) {
        return false;
    }
    if (m_iReflections != xReverb.m_iReflections) {
        return false;
    }
    if (m_fReflectionsDelay != xReverb.m_fReflectionsDelay) {
        return false;
    }
    if (m_iReverb != xReverb.m_iReverb) {
        return false;
    }
    if (m_fReverbDelay != xReverb.m_fReverbDelay) {
        return false;
    }
    if (m_fDiffusion != xReverb.m_fDiffusion) {
        return false;
    }
    if (m_fDensity != xReverb.m_fDensity) {
        return false;
    }
    if (m_fHFReference != xReverb.m_fHFReference) {
        return false;
    }
    return true;
}
