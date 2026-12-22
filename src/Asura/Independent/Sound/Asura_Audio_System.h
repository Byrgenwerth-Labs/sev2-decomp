#pragma once
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Sound/Asura_Audio_DSP.h"
#include "Core/Threads/Asura_ProducerConsumerQueue.h"
#include "Core/Resources/Asura_ResourceSet.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
class Asura_Chunk_Stream;
class Asura_Audio_DSPChain;
class Asura_Audio_Voice;
class Asura_Audio_Buffer;
class Asura_LOS_OutputData;
class Asura_Audio_StreamInfo {
    Asura_Audio_StreamInfo(const Asura_Audio_StreamInfo &);
public:
    Asura_Audio_StreamInfo();
    ~Asura_Audio_StreamInfo();
    /* 0x0000 */ const char *m_szFilename;
    /* 0x0004 */ const char *m_szPackage;
    /* 0x0008 */ unsigned int m_uLocation;
    /* 0x000C */ bool m_bLooping;
    /* 0x0010 */ unsigned int m_uDLCHash;
private:
    Asura_Audio_StreamInfo &operator=(const Asura_Audio_StreamInfo &);
};
class Asura_Audio_Reverb {
public:
    Asura_Audio_Reverb(const Asura_Audio_Reverb *pxA, const Asura_Audio_Reverb *pxB, const float fLerp);
    Asura_Audio_Reverb();
    bool operator==(const Asura_Audio_Reverb &xReverb);
    Asura_String m_xName;
    int m_iRoom;
    int m_iRoomHF;
    float m_fRoomRolloffFactor;
    float m_fDecayTime;
    float m_fDecayHFRatio;
    int m_iReflections;
    float m_fReflectionsDelay;
    int m_iReverb;
    float m_fReverbDelay;
    float m_fDiffusion;
    float m_fDensity;
    float m_fHFReference;
};

template<typename T> class Asura_TemplateHashTree;
template<typename T, typename TKey, int N> class Asura_ResourceSet;
template<typename T, unsigned int N> class Asura_FixedArray;

class Asura_Audio_System {
    typedef Asura_ResourceSet<Asura_Audio_StreamInfo, unsigned int, 8> StreamInfoResourceSet;
    typedef Asura_ResourceSet<Asura_Audio_Reverb, unsigned int, 6> AudioReverbResourceSet;

public:
    enum Speakers {
        ASURA_SPEAKER_FRONT_LEFT = 0,
        ASURA_SPEAKER_FRONT_RIGHT = 1,
        ASURA_SPEAKER_FRONT_CENTRE = 2,
        ASURA_SPEAKER_LOW_FREQ = 3,
        ASURA_SPEAKER_REAR_LEFT = 4,
        ASURA_SPEAKER_REAR_RIGHT = 5,
        ASURA_SPEAKER_SURROUND_LEFT = 6,
        ASURA_SPEAKER_SURROUND_RIGHT = 7,
        ASURA_NUM_SPEAKERS = 8,
        ASURA_SPEAKER_UNSUPPORTED = 8
    };

    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();

    // match: 0x011BA220
    // Asura_Audio_System::InitialisedOK
    static bool InitialisedOK() { return s_bPlatformInitialisedOK; }

    static float CalcVolFalloff(const float fDist, const float fMin, const float fMax);
    static float CalcVolFalloff(const Asura_Vector_3 &vPos, const Asura_Vector_3 &vListenerPos, const Asura_Vector_3 &vParams);
    static bool LoadWave(Asura_Chunk_Stream &xStream, const unsigned int uFileSize, const unsigned int uSubType, const unsigned int uFlags, const char *const szFilename);
    static const char *GetWaveFilename(const unsigned int uWave);
    static void AddDSPChain(const unsigned int uHash, const Asura_Audio_DSPChain *pxChain);
    static void RemoveDSPChain(const unsigned int uHash);
    static int GetNumDSPChains();
    static Asura_Audio_DSPChain *GetDSPChainByHash(const unsigned int uHash);
    static void SetMasterDSP(const unsigned int uDSPChain, const float fFadeTime);
    static int CreateVoice(const unsigned int uWave, const bool bFilter, const bool bMusic, const unsigned int uDSPChain);
    static int CreateStreamingVoice(const unsigned int uStreamHash, const bool bMusic, const bool bFilter, const float fTimeOffset, const unsigned int uDSPChain);
    static int CreateSubmixVoice(const bool bFilter, const bool bMusic, const unsigned int uDSPChain);
    static void DestroyVoice(int &iVoiceHandle);
    static Asura_Audio_Voice *GetVoice(const int iVoiceHandle);
    static bool IsSpeakerActive(Asura_Audio_System::Speakers eSpeaker);
    static void SetSpeakerActive(Asura_Audio_System::Speakers eSpeaker);

    // match: 0x0117C290
    // Asura_Audio_System::GetNumActiveSpeakers
    static int GetNumActiveSpeakers() { return s_iNumActiveSpeakers; }

    static Asura_Vector_2 GetSpeakerPosition(const Asura_Audio_System::Speakers eSpeaker);
    static float GetSpeakerBleed(const Asura_Audio_System::Speakers eSpeaker);

    // match: 0x0117C230
    // Asura_Audio_System::IsMono
    static bool IsMono() { return GetNumActiveSpeakers() == 1; }

    // match: 0x0117C2D0
    // Asura_Audio_System::IsStereo
    static bool IsStereo() { return GetNumActiveSpeakers() == 2; }

    static Asura_Audio_StreamInfo *AddStreamInfo(const char *const szFilename, const char *const szPackage, const unsigned int uLocation, const bool bLooping, const unsigned int uDLCHash);
    static StreamInfoResourceSet &GetStreamInfoSet();
    static Asura_Audio_StreamInfo *GetStreamInfo(const unsigned int uHash);
    static bool DoesStreamInfoExist(const unsigned int uHash);
    static float GetDistanceFilterMinRange();
    static float GetDistanceFilterMaxRange();

    // match: 0x014E6230
    // Asura_Audio_System::SetEntityOcclusionFactorCallback
    static void SetEntityOcclusionFactorCallback(float (__cdecl *pfnCallback)(const Asura_LOS_OutputData *)) { s_pfnGetEntityOcclusionFactor = pfnCallback; }

    // match: 0x014E6270
    // Asura_Audio_System::SetEnvironmentOcclusionFactorCallback
    static void SetEnvironmentOcclusionFactorCallback(float (__cdecl *pfnCallback)(const Asura_LOS_OutputData *)) { s_pfnGetEnvironmentOcclusionFactor = pfnCallback; }



    // match: 0x0118A2D0
    // Asura_Audio_System::GetEntityOcclusionFactorCallback
    static float (__cdecl *GetEntityOcclusionFactorCallback())(const Asura_LOS_OutputData *) { return s_pfnGetEntityOcclusionFactor; }

    // match: 0x0118A310
    // Asura_Audio_System::GetEnvironmentOcclusionFactorCallback
    static float (__cdecl *GetEnvironmentOcclusionFactorCallback())(const Asura_LOS_OutputData *) { return s_pfnGetEnvironmentOcclusionFactor; }

    // match: 0x014E62B0
    // Asura_Audio_System::SetOcclusionCPUTimePerFrame
    static void SetOcclusionCPUTimePerFrame(const float fSeconds) { s_fOcclusionCPUTimePerFrame = fSeconds; }

    // match: 0x01189AF0
    // Asura_Audio_System::GetOcclusionCPUTimePerFrame
    static float GetOcclusionCPUTimePerFrame() { return s_fOcclusionCPUTimePerFrame; }

    static void SetGUIDToIgnoreForOcclusion(const unsigned int uIndex, const unsigned int uGUID);
    static unsigned int GetGUIDToIgnoreForOcclusion(const unsigned int uIndex);

    // match: 0x01185360
    // Asura_Audio_System::SetShouldUpdateOcclusion
    static void SetShouldUpdateOcclusion(const bool bUpdate) { s_bShouldUpdateOcclusion = bUpdate; }

    static bool IsOcclusionUpdateEnabled();
    static Asura_Audio_Reverb *AddReverb(const char *szName, bool &bNew);
    static Asura_Audio_Reverb *GetReverb(const unsigned int uHash, const bool bFallback);
    static void SetCurrentReverb(const unsigned int uHash, const float fTransition);
    static void GetCurrentReverb(Asura_Audio_Reverb &xReverb, float &fAmount);
    static void ResetListeners();
    static void SetNumberOfListeners(const unsigned int uNumListeners);
    static void SetListenerActive(const bool bActive, const unsigned int uListener);
    static void SetListenerUsesCurrentCamera(const unsigned int uListener);
    static void SetListenerUsesCamera(const int iCamera, const unsigned int uListener);
    static void SetListenerPosition(const Asura_Vector_3 &vPos, const Asura_Matrix_3x3 &mOrient, const unsigned int uListener);

    // match: 0x01186BB0
    // Asura_Audio_System::GetNumberOfListeners
    static unsigned int GetNumberOfListeners() { return s_uNumListeners; }

    static bool GetListenerUsesCurrentCamera(const unsigned int uListener);
    static void GetListenerPosition(Asura_Vector_3 *pvPos, Asura_Matrix_3x3 *pmOrient, const unsigned int uListener);
    static bool IsListenerActive(const unsigned int uListener);
    static void SetMasterLimiter(const Asura_DSP_Params_Limiter::Params &xParams, float fFadeTime);
    static void GetCurrentMasterLimiterParams(Asura_DSP_Params_Limiter::Params &xParams);
    static void SetMasterCompressor(const Asura_DSP_Params_Compressor::Params &xParams, float fFadeTime);
    static void GetCurrentMasterCompressorParams(Asura_DSP_Params_Compressor::Params &xParams);
    static void FixDolbySpeakerConfig();
    static Asura_Audio_Buffer *GetAudioBuffer(const unsigned int uWave);

    // match: 0x01173190
    // Asura_Audio_System::Debug_GetSummary
    static void Debug_GetSummary(unsigned int &uChannels, unsigned int &uActiveVoices, unsigned int &uActiveStreams, unsigned int &uMaxVoices, char *const szAPIName, unsigned int uAPINameBufferSize)
    {
        Platform_GetDebugInfo(uChannels, uActiveVoices, uActiveStreams, uMaxVoices, szAPIName, uAPINameBufferSize);
    }

    // match: 0x01174710
    // Asura_Audio_System::GetDebugStreamFileNameByIndex
    static bool GetDebugStreamFileNameByIndex(unsigned int uIndex, char *const szName, unsigned int uBufferSize)
    {
        return Platform_GetDebugStreamFileNameByIndex(uIndex, szName, uBufferSize);
    }

    static void Debug_Occlusion(const Asura_Vector_2 &vPos, const Asura_Vector_2 &vSize);

protected:
    static bool Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static void Platform_Update();
    static bool Platform_LoadWave(Asura_Chunk_Stream &xStream, const unsigned int uFileSize, const unsigned int uSubType, const unsigned int uFlags, const char *const szFilename);
    static const char *Platform_GetWaveFilename(const unsigned int uWave);
    static int Platform_CreateVoice(const unsigned int uWave, const bool bFilter, const bool bMusic, const unsigned int uDSPChain);
    static int Platform_CreateStreamingVoice(const unsigned int uStreamHash, const bool bMusic, const bool bFilter, const float fTimeOffset, const unsigned int uDSPChain);
    static int Platform_CreateSubmixVoice(const bool bFilter, const bool bMusic, const unsigned int uDSPChain);
    static void Platform_DestroyVoice(const int iVoiceHandle);
    static Asura_Audio_Voice *Platform_GetVoice(const int iVoiceHandle);
    static void Platform_SetMasterDSP(const unsigned int uDSPChain, const float fFadeTime);
    static void Platform_GetDebugInfo(unsigned int &uChannels, unsigned int &uActiveVoices, unsigned int &uActiveStreams, unsigned int &uMaxVoices, char *const szAPIName, unsigned int uAPIBufferSize);
    static bool Platform_GetDebugStreamFileNameByIndex(unsigned int uIndex, char *const szName, unsigned int uBufferSize);
    static void Platform_DebugRenderOccludedVoices(unsigned int &uNumOccluded);
    static Asura_Audio_Buffer *Platform_GetAudioBuffer(const unsigned int uWave);

private:
    static void LerpLimiterParams(const Asura_DSP_Params_Limiter::Params &xA, const Asura_DSP_Params_Limiter::Params &xB, float fT, Asura_DSP_Params_Limiter::Params &xOut);

    static bool s_bPlatformInitialisedOK;
    static unsigned int s_uActiveSpeakers;
    static int s_iNumActiveSpeakers;
    static Asura_TemplateHashTree<Asura_Audio_DSPChain> s_xDSPChains;
    static StreamInfoResourceSet s_xStreamInfoSet;
    static AudioReverbResourceSet s_xReverbs;
    static Asura_Audio_Reverb s_xCurrReverb;
    static float s_fCurrReverbAmount;
    static Asura_Audio_Reverb s_xReverbBuffers[2];
    static float s_fReverbAmountBuffers[2];
    static float s_fReverbTransition;
    static int s_iCurrentReverbBuffer;
    static Asura_DSP_Params_Limiter::Params s_xLimiterParams[2];
    static int s_iCurrentLimiter;
    static float s_fLimiterCrossFade;
    static float s_fLimiterCrossFadeTime;
    static Asura_DSP_Params_Compressor::Params s_xCompressorParams[2];
    static int s_iCurrentCompressor;
    static float s_fCompressorCrossFade;
    static float s_fCompressorCrossFadeTime;
    static unsigned int s_uNumListeners;
    static bool s_abListenerActive[4];
    static bool s_abListenerUsesCurrentCamera[4];
    static int s_aiListenerCameraIndex[4];
    static Asura_Vector_3 s_axListenerPosition[4];
    static Asura_Matrix_3x3 s_axListenerOrientation[4];
    static float (__cdecl *s_pfnGetEntityOcclusionFactor)(const Asura_LOS_OutputData *);
    static float (__cdecl *s_pfnGetEnvironmentOcclusionFactor)(const Asura_LOS_OutputData *);
    static bool s_bShouldUpdateOcclusion;
    static float s_fOcclusionCPUTimePerFrame;
    static Asura_FixedArray<unsigned int, 4> s_auOcclusionGUIDsToIgnore;
};

class Asura_ProducerConsumerQueue;
template <typename T> struct Asura_Default_Hash;
template <typename TKey, typename TData, typename THash> class Asura_Collection_HashTable;
// vtable: 0x0199B87C
// pdbx: 0x24700, 16 bytes
class Asura_Audio_Buffer {
public:
    Asura_Audio_Buffer();
    virtual ~Asura_Audio_Buffer();
    bool IsFlaggedForDynamicLoad() const;
    virtual bool IsLoaded() const = 0;
    void IncrementReferenceCount();
    void DecrementReferenceCount();
protected:
    static Asura_ProducerConsumerQueue s_xBufferLoadQueue;
    virtual void DynamicLoad_Internal() = 0;
    virtual void DynamicUnload_Internal() = 0;
    unsigned int GetReferenceCount() const;
    void WaitToBeUnloaded(float fTime);
    void SetDynamicLoadSourceFile(const char *const szFilename, unsigned int uOffset);
    const char *GetSourceFile() const;
    unsigned int GetSourceFileOffset() const;
private:
    static unsigned int AddSourceFile(const char *const szFilename);
    static void RemoveSourceFile(unsigned int uHash);
    static void Threaded_Load(void *pvData, unsigned int uSize);
    static void Threaded_Unload(void *pvData, unsigned int uSize);
    struct SourceFileReference {
        /* 0x0000 */ Asura_String m_xFilename;
        /* 0x000C */ unsigned int m_uReferenceCount;
    };
    static Asura_Collection_HashTable<unsigned int, SourceFileReference, Asura_Default_Hash<unsigned int> > s_xSourceFiles;
    /* 0x0004 */ unsigned int m_uSourceFileHash;
    /* 0x0008 */ unsigned int m_uSourceFileOffset;
    /* 0x000C */ unsigned int m_uReferenceCount;
};
