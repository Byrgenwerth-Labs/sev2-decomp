#include "Sound/Asura_Sound_Mixer.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Debug.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_CommandLine.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Time_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Core/Asura_MemoryManagement_DebugOn.h"

#define ASURA_SOUND_MIXER_LIST_SIZE 10

static const unsigned int uMIXER_HASHID_DEFAULT = 0x5C13D641u;
static const unsigned int uMIXER_HASHID_MASTER = 0xBF8D2A62u;

// data: 0x01A30400
static const char *szCMDLINE_OPTION_MUTE = "-mute";

// data: 0x01BEC01C
static bool g_bShuttingDown = false;

#define wszCMD_QUEUE L"Audio.Mixer.Queue"
#define wszCMD_UNQUEUE L"Audio.Mixer.Unqueue"

// data: 0x01BEC058
static Asura_TemplateHashTree<Asura_Sound_Mixer_Channel *> g_xMixerChannelTree;
// data: 0x01BEC078
static Asura_TemplateHashTree<Asura_Sound_Mixer_Preset *> g_xMixerPresetTree;

// data: 0x01BEC018
Asura_Sound_Mixer *Asura_Sound_Mixer_System::s_pxInstance = NULL;
// data: 0x01A30404
Asura_Sound_Mixer_System::PresetListItem *Asura_Sound_Mixer_System::s_pxTopPreset = &Asura_Sound_Mixer_System::s_axPresetList[0];
// data: 0x01BEC020
Asura_Sound_Mixer_Channel **Asura_Sound_Mixer_System::s_ppxChannelList = NULL;
// data: 0x01BEC024
unsigned int Asura_Sound_Mixer_System::s_uChannelListSize = 0;
// data: 0x01BEC01D
bool Asura_Sound_Mixer_System::s_bMuteMaster = false;
// data: 0x01BEC01E
bool Asura_Sound_Mixer_System::s_bMixerChangedThisFrame = false;
// data: 0x01A30408
bool Asura_Sound_Mixer_System::s_bUnMuteOnFocus = true;
// data: 0x01BEC028
unsigned int Asura_Sound_Mixer_System::s_uDefaultCutsceneChannel = 0;
// data: 0x01BEC02C
unsigned int Asura_Sound_Mixer_System::s_uDefaultMusicChannel = 0;
// data: 0x01BEC030
unsigned int Asura_Sound_Mixer_System::s_uDefaultStreamingSoundChannel = 0;

// data: 0x01BEC098
Asura_DSP_Params_Compressor Asura_Sound_Mixer_System::s_xCompressorParams;

// data: 0x01BEC0B8
Asura_Sound_Mixer_System::PresetListItem Asura_Sound_Mixer_System::s_axPresetList[ASURA_SOUND_MIXER_LIST_SIZE];




















// match: 0x011C3420
static bool ConsoleCmd_MixerQueuePreset(const char *szPreset, bool bInterrogate, bool bHelp)
{
    bool bResult = true;
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Usage: %S [PresetName]", wszCMD_QUEUE);
        Asura_CommandConsole::Printf("Adds the supplied mixer preset to the priority list");
    } else {
        unsigned int uHashID = Asura_GetHashID(szPreset);
        bResult = Asura_Sound_Mixer_System::QueuePreset(uHashID, -1.0f);
        if (!bResult) {
            Asura_CommandConsole::Printf("Error queuing preset, see assert for details");
        }
    }
    return bResult;
}



// match: 0x011C34F0
static bool ConsoleCmd_MixerUnqueuePreset(const char *szPreset, bool bInterrogate, bool bHelp)
{
    bool bResult = true;
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Usage: %S [PresetName]", wszCMD_UNQUEUE);
        Asura_CommandConsole::Printf("Removes the supplied mixer preset from the priority list");
    } else {
        unsigned int uHashID = Asura_GetHashID(szPreset);
        bResult = Asura_Sound_Mixer_System::UnqueuePreset(uHashID, -1.0f);
        if (!bResult) {
            Asura_CommandConsole::Printf("Error unqueuing preset, see assert for details");
        }
    }
    return bResult;
}





// match: 0x011C35C0
static bool ConsoleCmd_Mute(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Mute: mutes / unmutes all sound and music, independently of game options settings");
    } else {
        if (Asura_Sound_Mixer_System::IsMasterMuted()) {
            Asura_Sound_Mixer_System::SetUnMuteOnFocus(true);
            Asura_Sound_Mixer_System::UnmuteMaster();
        } else {
            Asura_Sound_Mixer_System::SetUnMuteOnFocus(false);
            Asura_Sound_Mixer_System::MuteMaster();
        }
        Asura_CommandConsole::Printf(L"Mute %s", Asura_Sound_Mixer_System::IsMasterMuted() ? L"on" : L"off");
    }
    return true;
}








// match: 0x011C31F0
// Asura_Sound_Mixer_System::Initialise
void Asura_Sound_Mixer_System::Initialise()
{
    ASURA_ASSERT(!s_pxInstance, "already initialised");
    if (!s_pxInstance) {

        s_pxInstance = new Asura_Sound_Mixer();
        Reset();
        if (Asura_CommandLine::GetBoolArgument(szCMDLINE_OPTION_MUTE)) {
            SetUnMuteOnFocus(false);
            MuteMaster();
        }
        Asura_CommandConsole::AddCmd(wszCMD_QUEUE, ConsoleCmd_MixerQueuePreset);
        Asura_CommandConsole::AddCmd(wszCMD_UNQUEUE, ConsoleCmd_MixerUnqueuePreset);
        Asura_CommandConsole_Restrictions xAllowAlways(0xFFFFFFFFu);
        Asura_CommandConsole::AddCmd(L"Mute", ConsoleCmd_Mute);
    }
}














// match: 0x011C36E0
// Asura_Sound_Mixer_System::Update
void Asura_Sound_Mixer_System::Update()
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    s_bMixerChangedThisFrame = false;
    if (s_pxInstance) {
        for (unsigned int u = 1; u < ASURA_SOUND_MIXER_LIST_SIZE; ++u) {
            if (s_axPresetList[u].m_fExpiryTime > 0.0f && Asura_Timers::GetLocalScaledTime() > s_axPresetList[u].m_fExpiryTime) {
                UnqueuePreset(s_axPresetList[u].m_uHashID, -1.0f);
            }
        }
        s_pxInstance->Update();
        s_bMixerChangedThisFrame = s_pxInstance->MixerChangedThisFrame();
    }
}







// match: 0x011C3870
// Asura_Sound_Mixer_System::Reset
void Asura_Sound_Mixer_System::Reset()
{
    for (int i = 0; i < ASURA_SOUND_MIXER_LIST_SIZE; ++i) {
        s_axPresetList[i].Reset();
    }
    s_axPresetList[0].m_uHashID = uMIXER_HASHID_DEFAULT;
    s_pxTopPreset = &s_axPresetList[0];
    SetPresetInternal(s_pxTopPreset->m_uHashID, 0.0f);
    delete[] s_ppxChannelList;
    s_ppxChannelList = NULL;
    s_uChannelListSize = 0;
}













// match: 0x011C39B0
// Asura_Sound_Mixer_System::Shutdown
void Asura_Sound_Mixer_System::Shutdown()
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    if (s_pxInstance) {
        g_bShuttingDown = true;
        g_xMixerPresetTree.Traverse(DeletePreset);
        g_xMixerPresetTree.Reset();
        g_xMixerChannelTree.Traverse(DeleteChannel);
        g_xMixerChannelTree.Reset();
        g_bShuttingDown = false;
        delete s_pxInstance;
        s_pxInstance = NULL;
        if (s_ppxChannelList) {
            delete[] s_ppxChannelList;
            s_ppxChannelList = NULL;
        }
        s_uChannelListSize = 0;
        Reset();
        Asura_CommandConsole::RemoveCmd(wszCMD_QUEUE);
        Asura_CommandConsole::RemoveCmd(wszCMD_UNQUEUE);
    }
}












// match: 0x011C3C40
// Asura_Sound_Mixer_System::DeleteChannel
void Asura_Sound_Mixer_System::DeleteChannel(unsigned int, Asura_Sound_Mixer_Channel **ppxChannel)
{
    delete *ppxChannel;
}
// match: 0x011C3D40
// Asura_Sound_Mixer_System::DeletePreset
void Asura_Sound_Mixer_System::DeletePreset(unsigned int, Asura_Sound_Mixer_Preset **ppxPreset)
{
    delete *ppxPreset;
}
// match: 0x011C3E40
// Asura_Sound_Mixer_System::FindChannelInternal
Asura_Sound_Mixer_Channel *Asura_Sound_Mixer_System::FindChannelInternal(unsigned int uHashID)
{
    Asura_Sound_Mixer_Channel **pxResult = g_xMixerChannelTree.GetDataByHash(uHashID, true);
    if (pxResult) {
        return *pxResult;
    }
    return NULL;
}
// match: 0x011C3EB0
// Asura_Sound_Mixer_System::FindPresetInternal
Asura_Sound_Mixer_Preset *Asura_Sound_Mixer_System::FindPresetInternal(unsigned int uHashID)
{
    Asura_Sound_Mixer_Preset **pxResult = g_xMixerPresetTree.GetDataByHash(uHashID, true);
    if (pxResult) {
        return *pxResult;
    }
    return NULL;
}
// match: 0x011C3F20
// Asura_Sound_Mixer_System::SetPresetInternal
bool Asura_Sound_Mixer_System::SetPresetInternal(unsigned int uHashID, float fFadeTime)
{
    Asura_Sound_Mixer_Preset *pxPreset = FindPresetInternal(uHashID);
    if (pxPreset) {
        for (unsigned int u = 0; u < pxPreset->GetNumChannels(); ++u) {
            const Asura_Sound_Mixer_ChannelPreset *pxChannelPreset = pxPreset->GetChannel(u);
            Asura_Sound_Mixer_Channel *pxChannel = FindChannelInternal(pxChannelPreset->GetChannelHashID());
            if (pxChannel && !pxChannel->IsCodeMixer()) {
                pxChannel->Set(pxChannelPreset->GetSettings(), fFadeTime);
            }
        }
        if (pxPreset->GetUseSidechain()) {
            Asura_Audio_System::SetMasterCompressor(s_xCompressorParams.m_xParams, fFadeTime);
        } else {
            Asura_DSP_Params_Compressor::Params xDefaultParams;
            Asura_DSP_Params_Compressor::GetDefaultParams(xDefaultParams);
            Asura_Audio_System::SetMasterCompressor(xDefaultParams, fFadeTime);
        }
        Asura_Audio_System::SetMasterDSP(pxPreset->GetDSPChain(), fFadeTime);
        return true;
    }
    return false;
}










// match: 0x011C42C0
bool Asura_Sound_Mixer_System::IsIgnoreGameSpeedPitch(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    return s_pxInstance->IsIgnoreGameSpeedPitch(pxChannel); }

// match: 0x011C4380
float Asura_Sound_Mixer_System::GetMixerReverbSendLevel(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    return s_pxInstance->GetReverbSendLevel(pxChannel); }

// match: 0x011C4440
bool Asura_Sound_Mixer_System::GetMixerUseDistanceFilter(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    return s_pxInstance->GetUseDistanceFilter(pxChannel); }

// match: 0x011C4500
bool Asura_Sound_Mixer_System::GetMixerUseDoppler(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    return s_pxInstance->GetUseDoppler(pxChannel); }

// match: 0x011C45C0
bool Asura_Sound_Mixer_System::GetMixerUseOcclusion(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    return s_pxInstance->GetUseOcclusion(pxChannel); }

// match: 0x011C4680
float Asura_Sound_Mixer_System::GetMixerMasterDSPWetDryMix(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    return s_pxInstance->GetMasterDSPWetDryMix(pxChannel); }


// match: 0x011C4740
float Asura_Sound_Mixer_System::GetMixerVolume(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    return s_pxInstance->GetMixerVolume(pxChannel); }

// match: 0x011C4800
bool Asura_Sound_Mixer_System::GetMixerUseSidechainCompression()
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    const Asura_Sound_Mixer_Preset *pxTopPreset = FindPresetInternal(GetTopPresetHash());
    if (pxTopPreset) {
        return pxTopPreset->GetUseSidechain();
    }
    return false;
}




// match: 0x011C48D0
void Asura_Sound_Mixer_System::WriteToStream(Asura_Chunk_Stream &xStream)
{
    for (unsigned int u = 0; u < ASURA_SOUND_MIXER_LIST_SIZE; ++u) {
        unsigned int uMixer = s_axPresetList[u].m_uHashID;
        xStream << uMixer;
    }
}

// match: 0x011C4950
void Asura_Sound_Mixer_System::ReadFromStream(Asura_Chunk_Stream &xStream)
{
    Reset();
    for (unsigned int u = 0; u < ASURA_SOUND_MIXER_LIST_SIZE; ++u) {
        unsigned int uMixer = 0;
        xStream >> uMixer;
        if (uMixer != 0 && uMixer != uMIXER_HASHID_DEFAULT) {
            QueuePreset(uMixer, -1.0f);
        }
    }
}





// match: 0x011C4A40
void Asura_Sound_Mixer_System::AddSolo()
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    s_pxInstance->AddSolo(); }

// match: 0x011C4AF0
void Asura_Sound_Mixer_System::RemoveSolo()
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    s_pxInstance->RemoveSolo(); }

// match: 0x011C4BA0
void Asura_Sound_Mixer_System::AddChannelToTree(Asura_Sound_Mixer_Channel &xChannel)
{
    ASURA_ASSERT(!FindChannel(xChannel.GetHashID()), "mixer channel already exists in tree");
    g_xMixerChannelTree.AddNode(xChannel.GetHashID(), &xChannel);
}








// match: 0x011C4CC0
void Asura_Sound_Mixer_System::RemoveChannelFromTree(Asura_Sound_Mixer_Channel &xChannel)
{
    if (g_bShuttingDown)
        return;

    bool bOK = g_xMixerChannelTree.DeleteNodeByHash(xChannel.GetHashID());



    ASURA_ASSERT(bOK, "failed to delete node from hash tree");
}





// match: 0x011C4D90
void Asura_Sound_Mixer_System::SetChanged()
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    s_pxInstance->SetChanged(); }









































































// match: 0x011C4E80
// Asura_Sound_Mixer_System::MuteMaster
void Asura_Sound_Mixer_System::MuteMaster()
{
    s_bMuteMaster = true;
    if (s_pxInstance) {
        s_pxInstance->SetChanged();
    }
}

// match: 0x011C4EE0
// Asura_Sound_Mixer_System::UnmuteMaster
void Asura_Sound_Mixer_System::UnmuteMaster()
{
    ASURA_ASSERT(s_pxInstance, "not initialised");
    s_bMuteMaster = false;
    if (s_pxInstance) {
        s_pxInstance->SetChanged();
    }
}
// match: 0x011C4FA0
// stop: CRC: 100% byte-identical, internal ucIgnore scope numbering across 6 asserts differs (reloc CRC 0x303DA40A vs 0x1843754E)
// Asura_Sound_Mixer_System::QueuePreset
bool Asura_Sound_Mixer_System::QueuePreset(unsigned int uPreset, float fFadeInTimeOverride)
{
    if (!s_pxInstance) {

        ASURA_ASSERTF(s_pxInstance, "Preset 0x%x activate requested while SS2_Mixer inactive", uPreset);
        return false;
    }
    if (uPreset == uMIXER_HASHID_DEFAULT) {



        ASURA_ASSERT(uPreset != uMIXER_HASHID_DEFAULT, "Trying to queue default preset in mixer - illegal");
        return false;
    }
    const Asura_Sound_Mixer_Preset *pxNewPreset = FindPresetInternal(uPreset);
    if (!pxNewPreset) {



        ASURA_ASSERTF(pxNewPreset, "Couldn't find preset 0x%x in mixer system to queue", uPreset);
        return false;
    }
    unsigned int uOldTopPresetHash = s_pxTopPreset->m_uHashID;
    bool bSpaceInList = (&s_axPresetList[ASURA_SOUND_MIXER_LIST_SIZE - 1] != s_pxTopPreset);
    bool bReplace = false;
    unsigned int uInsertSpace = 0;
    while (uInsertSpace < ASURA_SOUND_MIXER_LIST_SIZE) {
        if (s_axPresetList[uInsertSpace].m_uHashID == 0) {
            break;
        }
        const Asura_Sound_Mixer_Preset *pxPreset = FindPresetInternal(s_axPresetList[uInsertSpace].m_uHashID);
        if (pxPreset) {
            if (pxPreset->GetPriority() > pxNewPreset->GetPriority() && bSpaceInList) {
                break;
            }
            if (pxPreset->GetLifeTime() != 0.0f && pxNewPreset->GetLifeTime() != 0.0f) {
                bReplace = true;
                break;
            }
        } else {












            ASURA_ASSERTF(false, "Couldn't find queued preset 0x%x in sound mixer, deleting reference from queue", s_axPresetList[uInsertSpace].m_uHashID);
            UnqueuePreset(s_axPresetList[uInsertSpace].m_uHashID, 0.0f);
        }
        ++uInsertSpace;
        if (uInsertSpace >= ASURA_SOUND_MIXER_LIST_SIZE) {




            ASURA_ASSERTF(false, "Out of mixer stack space! Preset 0x%x will not be applied. Consider increasing ASURA_SOUND_MIXER_LIST_SIZE.", uPreset);
            return false;
        }
    }
    unsigned int uTopPresetPosition = ASURA_SOUND_MIXER_LIST_SIZE - 1;
    while (s_axPresetList[uTopPresetPosition].m_uHashID == 0) {
        --uTopPresetPosition;
    }
    if (!bReplace) {
        for (int i = uTopPresetPosition; i >= static_cast<int>(uInsertSpace); --i) {
            if (i < ASURA_SOUND_MIXER_LIST_SIZE - 1) {
                s_axPresetList[i + 1] = s_axPresetList[i];
            }
        }
        ++uTopPresetPosition;
    }
    s_axPresetList[uInsertSpace].m_uHashID = uPreset;
    s_axPresetList[uInsertSpace].m_fExpiryTime = pxNewPreset->GetLifeTime();
    if (s_axPresetList[uInsertSpace].m_fExpiryTime > 0.0f) {
        if (pxNewPreset->GetFadeInTime() > 0.0f) {
            s_axPresetList[uInsertSpace].m_fExpiryTime += pxNewPreset->GetFadeInTime();
        }
        s_axPresetList[uInsertSpace].m_fExpiryTime += Asura_Timers::GetLocalScaledTime();
    }
    s_pxTopPreset = &s_axPresetList[uTopPresetPosition];
    if (uOldTopPresetHash != s_pxTopPreset->m_uHashID) {
        float fFadeInTime = (fFadeInTimeOverride >= 0.0f) ? fFadeInTimeOverride : pxNewPreset->GetFadeInTime();
        bool bResult = SetPresetInternal(uPreset, fFadeInTime);
        if (!bResult) {


















            ASURA_ASSERT(false, "Couldn't apply preset or preset doesn't exist");
            return false;
        }
    }
    return true;
}
// match: 0x011C5690
// stop: CRC: 100% byte-identical, internal ucIgnore scope numbering across 6 asserts differs (reloc CRC 0xB44417FF vs 0x3D0C846B)
bool Asura_Sound_Mixer_System::UnqueuePreset(unsigned int uPreset, float fFadeOutTimeOverride)
{
    if (!s_pxInstance) {

        ASURA_ASSERTF(s_pxInstance, "Attempt to unqueue preset 0x%x while Asura_Sound_Mixer_System inactive", uPreset);
        return false;
    }
    if (uPreset == uMIXER_HASHID_DEFAULT) {



        ASURA_ASSERT(uPreset == uMIXER_HASHID_DEFAULT, "Trying to unqueue default preset in mixer - illegal");
        return false;
    }
    Asura_Sound_Mixer_Preset *pxPreset = FindPresetInternal(uPreset);


    ASURA_ASSERTF(pxPreset, "Can't find preset 0x%x in mixer system to unqueue", uPreset);
    if (!pxPreset) {
        return false;
    }
    unsigned int uOldTopPresetHash = s_pxTopPreset->m_uHashID;
    bool bFoundUnexpiredPreset = false;
    unsigned int uRemovalLoop = 0;
    while (uRemovalLoop < ASURA_SOUND_MIXER_LIST_SIZE) {
        if (s_axPresetList[uRemovalLoop].m_uHashID == uPreset) {
            if (s_axPresetList[uRemovalLoop].m_fExpiryTime > Asura_Timers::GetLocalScaledTime()) {
                bFoundUnexpiredPreset = true;
            } else {
                s_axPresetList[uRemovalLoop].Reset();
                break;
            }
        }
        ++uRemovalLoop;
        if (uRemovalLoop >= ASURA_SOUND_MIXER_LIST_SIZE) {













            ASURA_ASSERTF(!bFoundUnexpiredPreset, "Trying to unqueue timed preset - illegal", uPreset);
            return false;
        }
    }
    while (uRemovalLoop + 1 < ASURA_SOUND_MIXER_LIST_SIZE && s_axPresetList[uRemovalLoop + 1].m_uHashID != 0) {
        s_axPresetList[uRemovalLoop] = s_axPresetList[uRemovalLoop + 1];
        s_axPresetList[uRemovalLoop + 1].Reset();
        ++uRemovalLoop;
    }
    s_pxTopPreset = &s_axPresetList[uRemovalLoop - 1];
    if (s_pxTopPreset->m_uHashID != uOldTopPresetHash) {
        float fFadeOutTime = (fFadeOutTimeOverride >= 0.0f) ? fFadeOutTimeOverride : 1.0f;
        if (fFadeOutTimeOverride < 0.0f) {
            Asura_Sound_Mixer_Preset *pxOldPreset = FindPresetInternal(uOldTopPresetHash);











            ASURA_ASSERT(pxOldPreset, "Couldn't find old top preset");
            if (pxOldPreset) {
                fFadeOutTime = pxOldPreset->GetFadeOutTime();
            }
        }
        unsigned int uPresetToApply = 0;
        while (uPresetToApply < ASURA_SOUND_MIXER_LIST_SIZE && s_axPresetList[uPresetToApply].m_uHashID != 0) {
            bool bResult = SetPresetInternal(s_axPresetList[uPresetToApply].m_uHashID, fFadeOutTime);




            ASURA_ASSERT(bResult, "Preset applied in DeactivatePreset not found, this should be impossible");
            ++uPresetToApply;
        }
    }
    return true;
}


// match: 0x011C5BF0
// Asura_Sound_Mixer_System::IsPresetQueued
bool Asura_Sound_Mixer_System::IsPresetQueued(unsigned int uPreset)
{
    if (!s_pxInstance) {
        return false;
    }
    if (uPreset == uMIXER_HASHID_DEFAULT) {




        ASURA_ASSERT(uPreset == uMIXER_HASHID_DEFAULT, "Trying to find out whether default preset is queued - illegal");
        return false;
    }
    Asura_Sound_Mixer_Preset *pxPreset = FindPresetInternal(uPreset);
    if (!pxPreset) {
        return false;
    }
    for (unsigned int u = 0; u < ASURA_SOUND_MIXER_LIST_SIZE; ++u) {
        if (s_axPresetList[u].m_uHashID == uPreset) {
            return true;
        }
    }
    return false;
}






// match: 0x011C5D10
// Asura_Sound_Mixer_System::GetTopPresetHash
unsigned int Asura_Sound_Mixer_System::GetTopPresetHash()
{
    if (s_pxTopPreset) {
        return s_pxTopPreset->m_uHashID;
    }
    return 0;
}
// match: 0x011C5D60
// Asura_Sound_Mixer_System::GetCutsceneChannel
unsigned int Asura_Sound_Mixer_System::GetCutsceneChannel()
{
    if (s_uDefaultCutsceneChannel == 0) {
        return 0x25C2AF8Au;
    }
    return s_uDefaultCutsceneChannel;
}
// match: 0x011C5DB0
// Asura_Sound_Mixer_System::GetMusicChannel
unsigned int Asura_Sound_Mixer_System::GetMusicChannel()
{
    if (s_uDefaultMusicChannel == 0) {
        return 0x0636EE25u;
    }
    return s_uDefaultMusicChannel;
}
// match: 0x011C5E00
// Asura_Sound_Mixer_System::GetStreamingSoundChannel
unsigned int Asura_Sound_Mixer_System::GetStreamingSoundChannel()
{
    if (s_uDefaultStreamingSoundChannel == 0) {
        return 0x248FD6C2u;
    }
    return s_uDefaultStreamingSoundChannel;
}













// match: 0x011C5E50
// Asura_Sound_Mixer_System::Debug_GetActivePreset
void Asura_Sound_Mixer_System::Debug_GetActivePreset(char *const szPresetName, unsigned int uBufferSize)
{
    const Asura_Sound_Mixer_Preset *pxPreset = FindPresetInternal(s_pxTopPreset->m_uHashID);
    if (pxPreset) {
        Asura_StringUtil::Copy(szPresetName, pxPreset->GetName(), uBufferSize);
        return;
    }
    Asura_StringUtil::Copy(szPresetName, "Unknown", uBufferSize);
}



// match: 0x011C5F50
bool Asura_Sound_Mixer_System::ChannelTreeCallback(unsigned int, Asura_Sound_Mixer_Channel **ppxChannel, void *pUserData)
{
    unsigned int *uUserData = static_cast<unsigned int *>(pUserData);
    ASURA_ASSERT(*uUserData < s_uChannelListSize, "Too many channels in tree");
    s_ppxChannelList[*uUserData] = *ppxChannel;
    ++(*uUserData);
    return true;
}
// match: 0x011C6030
// stop: CRC: 100% byte-identical, internal static/label numbering differs (reloc CRC 0xCAD8E378 vs 0x1E91DAF6)
void Asura_Sound_Mixer_System::Debug_RenderInfo(const Asura_Vector_2 xTopLeft, const Asura_Vector_2 xBottomRight)
{
    if (!s_pxInstance) {
        return;
    }
    const int iStackNameMaxCharacters = 24;
    const unsigned int uMajorCol = Asura_Audio_Debug::GetColour1(1.0f);
    const unsigned int uMinorCol = Asura_Audio_Debug::GetColour2(1.0f);
    const float fDivStartX = xTopLeft.x;
    const float fDivEndX = xBottomRight.x - (Asura_Primitive_Render::GetDebugFontWidth() * 2.0f);
    Asura_Vector_2 xPos(xTopLeft);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Preset Queue");
    float fDivY = xPos.y + Asura_Primitive_Render::GetDebugFontHeight() * 1.2f;
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uMinorCol);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    const int iFull = ASURA_SOUND_MIXER_LIST_SIZE - static_cast<int>((s_pxTopPreset - &s_axPresetList[0]) / (&s_axPresetList[1] - &s_axPresetList[0])) - 1;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "%d of %d slots free", iFull, ASURA_SOUND_MIXER_LIST_SIZE);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    unsigned int uDupCount = 0;
    for (int i = ASURA_SOUND_MIXER_LIST_SIZE - 1; i >= 0; --i) {
        static char acPresetName[30];
        static char acPresetPriority[16];
        char acPresetTime[5];
        char acPresetDupCount[5];
        Asura_Mem::Set(acPresetTime, 0, sizeof(acPresetTime));
        Asura_Mem::Set(acPresetDupCount, 0, sizeof(acPresetDupCount));
        if (s_axPresetList[i].m_uHashID != 0) {
            const Asura_Sound_Mixer_Preset *pxPreset = FindPresetInternal(s_axPresetList[i].m_uHashID);
            if (pxPreset) {
                if (pxPreset->GetLifeTime() > 0.0f) {
                    Asura_PrintfToBfr(acPresetTime, "%.1fs", sizeof(acPresetTime), true, Asura_Maths::FtoD(s_axPresetList[i].m_fExpiryTime - Asura_Timers::GetLocalScaledTime()));
                } else {
                    if (i > 0 && s_axPresetList[i].m_uHashID == s_axPresetList[i - 1].m_uHashID) {
                        ++uDupCount;
                        continue;
                    } else if (uDupCount > 1) {
                        Asura_PrintfToBfr(acPresetDupCount, "x%d", sizeof(acPresetDupCount), true, uDupCount);
                        uDupCount = 1;
                    }
                }
                Asura_PrintfToBfr(acPresetPriority, "(Priority %d)", sizeof(acPresetPriority), true, pxPreset->GetPriority());
                Asura_PrintfToBfr(acPresetName, "%s", Asura_Maths::Min<int>(sizeof(acPresetName), iStackNameMaxCharacters), true, pxPreset->GetName());
                int iNameLength = static_cast<int>(strlen(pxPreset->GetName()));
                if (iNameLength >= iStackNameMaxCharacters) {
                    Asura_PrintfToBfr(acPresetName, "%s..", sizeof(acPresetName), true, acPresetName);
                }
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "%s %s %s %s", acPresetName, acPresetDupCount, acPresetPriority, acPresetTime);
            }
            xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
        }
    }
    xPos.y = xTopLeft.y + Asura_Primitive_Render::GetDebugFontHeight() * 11.0f;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Mixer Channels");
    fDivY = xPos.y + Asura_Primitive_Render::GetDebugFontHeight() * 1.2f;
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uMinorCol);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    char szBuffer[32];
    const unsigned int uMaxNameChars = 12;
    const unsigned int uVolChars = 8;
    const float fStartY = xPos.y;
    unsigned int uRow = 0;
    const unsigned int uMaxRow = static_cast<unsigned int>((xBottomRight.y - fStartY) / Asura_Primitive_Render::GetDebugFontHeight());
    const Asura_Sound_Mixer_Preset *pxPreset = FindPresetInternal(s_pxTopPreset->m_uHashID);
    if (s_uChannelListSize != static_cast<unsigned int>(g_xMixerChannelTree.GetNumberOfNodes())) {
        if (s_ppxChannelList) {
            delete[] s_ppxChannelList;
            s_ppxChannelList = NULL;
        }
        s_uChannelListSize = g_xMixerChannelTree.GetNumberOfNodes();
        if (s_uChannelListSize > 0) {






































            s_ppxChannelList = new Asura_Sound_Mixer_Channel *[s_uChannelListSize];
        }
    }
    unsigned int uChannelCount = 0;
    g_xMixerChannelTree.Traverse(ChannelTreeCallback, &uChannelCount);
    for (unsigned int u = 0; u < uChannelCount; ++u) {
        const Asura_Sound_Mixer_Channel *pxChannel = s_ppxChannelList[u];
        if (pxChannel) {
            unsigned int uCol = uMinorCol;
            for (unsigned int m = 0; m < pxPreset->GetNumChannels(); ++m) {
                if (pxPreset->GetChannel(m)) {
                    if (pxPreset->GetChannel(m)->GetChannelHashID() == pxChannel->GetHashID()) {
                        uCol = uMajorCol;
                        break;
                    }
                }
            }
            Asura_PrintfToBfr(szBuffer, "%s", uMaxNameChars, true, pxChannel->GetName());
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uCol, szBuffer);
            const float fVolMaxWidth = Asura_Primitive_Render::GetDebugFontWidth() * static_cast<float>(uVolChars);
            const float fVolMarkWidth = Asura_Primitive_Render::GetDebugFontWidth() * static_cast<float>(uVolChars) * 0.75f;
            const float fVolWidth = pxChannel->GetCurrentVolume() * fVolMaxWidth * 0.75f;
            const float fVolOffset = Asura_Primitive_Render::GetDebugFontWidth() * static_cast<float>(uMaxNameChars + 1);
            Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x + fVolOffset, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fVolOffset + fVolMarkWidth, xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() - 2.0f)), uMinorCol);
            Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x + fVolOffset + fVolMarkWidth + 1.0f, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fVolOffset + fVolMaxWidth, xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() - 2.0f)), uMinorCol);
            Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x + fVolOffset, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fVolOffset + fVolWidth, xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() - 2.0f)), uMajorCol);
            ++uRow;
            if (uRow == uMaxRow) {
                if (xPos.x > xBottomRight.x + 1.0f) {
                    return;
                }
                uRow = 0;
                xPos.y = fStartY;
                xPos.x = xBottomRight.x - Asura_Primitive_Render::GetDebugFontWidth() * 23.0f;
            } else {
                xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
            }
        }
    }
}























// match: 0x011C6D20
// Asura_Sound_Mixer::Asura_Sound_Mixer
Asura_Sound_Mixer::Asura_Sound_Mixer()
{
    m_fMasterVolume = 1.0f;
    m_uNumSolo = 0;
    m_uUpdateFrameStamp = 0;
    m_bChanged = true;
}
// match: 0x011C6DB0
// Asura_Sound_Mixer::Update
void Asura_Sound_Mixer::Update()
{
    m_bMixerUpdatedThisFrame = false;
    if (!m_bChanged) {
        return;
    }
    m_bChanged = false;
    float fNonSoloScale = 1.0f;
    for (unsigned int u = 0; u < m_xChannelsArray.Size(); ++u) {
        m_xChannelsArray[u]->UpdateFade();
        if (m_xChannelsArray[u]->m_fSoloFadeTimer < fNonSoloScale) {
            fNonSoloScale = m_xChannelsArray[u]->m_fSoloFadeTimer;
        }
    }
    ++m_uUpdateFrameStamp;
    for (unsigned int u = 0; u < m_xChannelsArray.Size(); ++u) {
        m_xChannelsArray[u]->Update(fNonSoloScale, m_uUpdateFrameStamp);
        if (Asura_Sound_Mixer_System::IsMasterMuted()) {
            m_xChannelsArray[u]->m_fCurrentVolume = 0.0f;
        } else {
            m_xChannelsArray[u]->m_fCurrentVolume *= m_fMasterVolume;
        }
    }
    m_bMixerUpdatedThisFrame = true;
}










// match: 0x011C6FA0
// Asura_Sound_Mixer::Reset
void Asura_Sound_Mixer::Reset()
{
}
// match: 0x011C6FE0
void Asura_Sound_Mixer::AddSolo()
{ ++m_uNumSolo; m_bChanged = true; }


// match: 0x011C7030
void Asura_Sound_Mixer::RemoveSolo()
{
    ASURA_ASSERT(m_uNumSolo, "error: no channels are solo");
    --m_uNumSolo;
    m_bChanged = true;
}

// match: 0x011C70F0
// Asura_Sound_Mixer::IsIgnoreGameSpeedPitch
bool Asura_Sound_Mixer::IsIgnoreGameSpeedPitch(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    if (pxChannel) {
        return pxChannel->IsIgnoreGameSpeedPitch();
    }
    return false;
}
// match: 0x011C7200
// Asura_Sound_Mixer::GetUseDistanceFilter
bool Asura_Sound_Mixer::GetUseDistanceFilter(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    if (pxChannel) {
        return pxChannel->GetUseDistanceFilter();
    }
    return true;
}
// match: 0x011C7310
// Asura_Sound_Mixer::GetReverbSendLevel
float Asura_Sound_Mixer::GetReverbSendLevel(const Asura_Sound_Mixer_Channel *const pxChannel) const
{
    if (pxChannel) {
        return pxChannel->GetReverbSendLevel();
    }
    return 0.0f;
}
// match: 0x011C73E0
// Asura_Sound_Mixer::GetUseDoppler
bool Asura_Sound_Mixer::GetUseDoppler(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    if (pxChannel) {
        return pxChannel->GetUseDoppler();
    }
    return true;
}
// match: 0x011C74F0
// Asura_Sound_Mixer::GetUseOcclusion
bool Asura_Sound_Mixer::GetUseOcclusion(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    if (pxChannel) {
        return pxChannel->GetUseOcclusion();
    }
    return true;
}
// match: 0x011C7600
// Asura_Sound_Mixer::GetMasterDSPWetDryMix
float Asura_Sound_Mixer::GetMasterDSPWetDryMix(const Asura_Sound_Mixer_Channel *const pxChannel) const
{
    if (pxChannel) {
        return pxChannel->GetMasterDSPWetDryMix();
    }
    return 0.0f;
}

// match: 0x011C7660
// Asura_Sound_Mixer::GetMixerVolume
float Asura_Sound_Mixer::GetMixerVolume(const Asura_Sound_Mixer_Channel *const pxChannel)
{
    if (pxChannel) {
        return pxChannel->GetCurrentVolume();
    }
    if (Asura_Sound_Mixer_System::IsMasterMuted()) {
        return 0.0f;
    }
    return m_fMasterVolume;
}































































// match: 0x011C76E0
// Asura_Sound_Mixer_Channel_Settings::Asura_Sound_Mixer_Channel_Settings
Asura_Sound_Mixer_Channel_Settings::Asura_Sound_Mixer_Channel_Settings()
    : m_fVolume(1.0f)
{
    m_fMasterDSPWetDryMix = 1.0f;
    m_fReverbSendLevel = 1.0f;
    m_bPanOverride = false;
    m_bMute = false;
    m_bSolo = false;
    m_bIgnoreGameSpeedPitch = false;
    m_bUseDistanceFilter = true;
    m_bUseDoppler = true;
    m_bUseOcclusion = true;
}
// match: 0x011C77B0
// Asura_Sound_Mixer_Channel::Asura_Sound_Mixer_Channel
Asura_Sound_Mixer_Channel::Asura_Sound_Mixer_Channel(const char *szName)
    : m_pxOutput(NULL),
      m_bCodeMixer(false),
      m_fCurrentVolume(1.0f),
      m_uUpdateFrameStamp(0),
      m_bFadeToSolo(false),
      m_bFadeToMute(false),
      m_fSoloFadeTimer(1.0f),
      m_fMuteFadeTimer(1.0f),
      m_fFadeStartVolume(1.0f),
      m_fFadeEndVolume(1.0f),
      m_fFadeStartMasterDSPWetDry(1.0f),
      m_fFadeEndMasterDSPWetDry(1.0f),
      m_fFadeStartReverbSendLevel(1.0f),
      m_fFadeEndReverbSendLevel(1.0f),
      m_fFadeTimer(1.0f),
      m_fFadeDuration(0.0f),
      m_xName(szName),
      m_xOutputMixer("Master")
{
    m_uHashID = Asura_GetHashID(szName);
    Asura_Sound_Mixer_System::AddChannelToTree(*this);
}
// match: 0x011C7960
// Asura_Sound_Mixer_Channel::~Asura_Sound_Mixer_Channel
Asura_Sound_Mixer_Channel::~Asura_Sound_Mixer_Channel()
{
    Asura_Sound_Mixer_System::RemoveChannelFromTree(*this);
}
// match: 0x011C79D0
// Asura_Sound_Mixer_Channel::UpdateFade
void Asura_Sound_Mixer_Channel::UpdateFade()
{
    if (m_fFadeDuration == 0.0f) {
        return;
    }
    const float fTime = (Asura_Timers::GetFrameTime() <= 0.0f) ? 0.0f : (Asura_Timers::GetFrameTime() / m_fFadeDuration);
    bool bChanged = false;
    if (m_bFadeToSolo) {
        if (m_fSoloFadeTimer != 0.0f) {
            m_fSoloFadeTimer -= fTime;
            if (m_fSoloFadeTimer <= 0.0f) {
                m_fSoloFadeTimer = 0.0f;
                if (!m_xSettings.m_bSolo) {
                    m_xSettings.m_bSolo = true;
                    Asura_Sound_Mixer_System::AddSolo();
                }
            }
            bChanged = true;
        }
    } else {
        if (m_fSoloFadeTimer != 1.0f) {
            m_fSoloFadeTimer += fTime;
            if (m_fSoloFadeTimer > 1.0f) {
                m_fSoloFadeTimer = 1.0f;
            }
            if (m_xSettings.m_bSolo && m_fSoloFadeTimer > 0.0f) {
                m_xSettings.m_bSolo = false;
                Asura_Sound_Mixer_System::RemoveSolo();
            }
            bChanged = true;
        }
    }
    if (m_bFadeToMute) {
        if (m_fMuteFadeTimer != 0.0f) {
            m_fMuteFadeTimer -= fTime;
            if (m_fMuteFadeTimer <= 0.0f) {
                m_fMuteFadeTimer = 0.0f;
                if (!m_xSettings.m_bMute) {
                    m_xSettings.m_bMute = true;
                }
            }
            bChanged = true;
        }
    } else {
        if (m_fMuteFadeTimer != 1.0f) {
            m_fMuteFadeTimer += fTime;
            if (m_fMuteFadeTimer > 1.0f) {
                m_fMuteFadeTimer = 1.0f;
            }
            if (m_xSettings.m_bMute && m_fMuteFadeTimer > 0.0f) {
                m_xSettings.m_bMute = false;
            }
            bChanged = true;
        }
    }
    if (m_fFadeTimer != 1.0f) {
        m_fFadeTimer += fTime;
        if (m_fFadeTimer > 1.0f) {
            m_fFadeTimer = 1.0f;
        }
        m_xSettings.m_fVolume = m_fFadeStartVolume * (1.0f - m_fFadeTimer) + m_fFadeEndVolume * m_fFadeTimer;
        m_xSettings.m_fMasterDSPWetDryMix = m_fFadeStartMasterDSPWetDry * (1.0f - m_fFadeTimer) + m_fFadeEndMasterDSPWetDry * m_fFadeTimer;
        m_xSettings.m_fReverbSendLevel = m_fFadeStartReverbSendLevel * (1.0f - m_fFadeTimer) + m_fFadeEndReverbSendLevel * m_fFadeTimer;
        bChanged = true;
    }
    if (bChanged) {
        Asura_Sound_Mixer_System::SetChanged();
        return;
    }
    m_fFadeDuration = 0.0f;
}



























// match: 0x011C7E20
// Asura_Sound_Mixer_Channel::Update
void Asura_Sound_Mixer_Channel::Update(float fNonSoloScale, unsigned int uFrameStamp)
{
    if (m_uUpdateFrameStamp == uFrameStamp) {
        return;
    }
    m_uUpdateFrameStamp = uFrameStamp;
    if (IsMute()) {
        m_fCurrentVolume = 0.0f;
        return;
    }
    m_fCurrentVolume = m_xSettings.m_fVolume;
    if (m_pxOutput) {
        m_pxOutput->Update(fNonSoloScale, uFrameStamp);
        m_fCurrentVolume *= m_pxOutput->m_fCurrentVolume;
    }
    m_fCurrentVolume *= m_fMuteFadeTimer;
    float fSoloScale = (1.0f - m_fSoloFadeTimer) + fNonSoloScale;
    m_fCurrentVolume *= fSoloScale;
}












// match: 0x011C7FB0
// Asura_Sound_Mixer_Channel::Set
void Asura_Sound_Mixer_Channel::Set(const Asura_Sound_Mixer_Channel_Settings &xSettings, float fFadeTime)
{
    m_xSettings.m_xSurroundPan = xSettings.m_xSurroundPan;
    m_xSettings.m_bPanOverride = xSettings.m_bPanOverride;
    m_xSettings.m_bIgnoreGameSpeedPitch = xSettings.m_bIgnoreGameSpeedPitch;
    m_xSettings.m_bUseDistanceFilter = xSettings.m_bUseDistanceFilter;
    m_xSettings.m_bUseDoppler = xSettings.m_bUseDoppler;
    m_xSettings.m_bUseOcclusion = xSettings.m_bUseOcclusion;
    m_fFadeDuration = fFadeTime;
    if (fFadeTime != 0.0f) {
        m_bFadeToSolo = xSettings.m_bSolo;
        m_bFadeToMute = xSettings.m_bMute;
        m_fFadeStartVolume = m_xSettings.m_fVolume;
        m_fFadeEndVolume = xSettings.m_fVolume;
        m_fFadeStartMasterDSPWetDry = m_xSettings.m_fMasterDSPWetDryMix;
        m_fFadeEndMasterDSPWetDry = xSettings.m_fMasterDSPWetDryMix;
        m_fFadeStartReverbSendLevel = m_xSettings.m_fReverbSendLevel;
        m_fFadeEndReverbSendLevel = xSettings.m_fReverbSendLevel;
        m_fFadeTimer = 0.0f;
    } else {
        SetSolo(xSettings.m_bSolo);
        SetMute(xSettings.m_bMute);
        SetVolume(xSettings.m_fVolume);
        SetMasterDSPWetDry(xSettings.m_fMasterDSPWetDryMix);
        SetReverbSendLevel(xSettings.m_fReverbSendLevel);
    }
    Asura_Sound_Mixer_System::SetChanged();
}













// match: 0x011C8390
// Asura_Sound_Mixer_Channel::SetSolo
void Asura_Sound_Mixer_Channel::SetSolo(bool bIsSolo)
{
    if (m_xSettings.m_bSolo == bIsSolo) {
        return;
    }
    m_xSettings.m_bSolo = bIsSolo;
    if (bIsSolo) {
        Asura_Sound_Mixer_System::AddSolo();
    } else {
        Asura_Sound_Mixer_System::RemoveSolo();
    }
    m_bFadeToSolo = bIsSolo;
    m_fSoloFadeTimer = bIsSolo ? 0.0f : 1.0f;
}





// match: 0x011C8470
// Asura_Sound_Mixer_Channel::SetOutputMixerName
void Asura_Sound_Mixer_Channel::SetOutputMixerName(const char *szOutputMixer)
{
    unsigned int uHash = Asura_GetHashID(szOutputMixer);
    m_pxOutput = Asura_Sound_Mixer_System::FindChannelInternal(uHash);
    Asura_Sound_Mixer_System::SetChanged();

    ASURA_ASSERTF(m_pxOutput || uHash == uMIXER_HASHID_MASTER, "Failed to found output mixer channel '%s'", szOutputMixer);
    m_xOutputMixer = szOutputMixer;
}






// match: 0x011C8590
// Asura_Sound_Mixer_ChannelPreset::Asura_Sound_Mixer_ChannelPreset
Asura_Sound_Mixer_ChannelPreset::Asura_Sound_Mixer_ChannelPreset(const Asura_Sound_Mixer_Channel_Settings &xSettings, const char *szChannelName)
    : m_xChannelName(szChannelName)
{
    m_xSettings = xSettings;
    m_uChannelHashID = Asura_GetHashID(szChannelName);
}



















// match: 0x011C8620
// stop: CRC: 100% byte-identical, internal ucIgnore scope numbering differs (scope 3 vs 4; reloc CRC 0x106C5772 vs 0x267F0EA6)
// Asura_Sound_Mixer_Preset::Asura_Sound_Mixer_Preset
Asura_Sound_Mixer_Preset::Asura_Sound_Mixer_Preset(const char *szName)
    : m_fMasterVolume(0.0f), m_xName(szName)











{
    m_fFadeInTime = 1.0f; m_fFadeOutTime = 1.0f;
    m_fLifeTime = 0.0f;
    m_uDSPChain = 0;
    m_bUseSidechain = true;
    m_uHashID = Asura_GetHashID(szName);
    ASURA_ASSERT(!g_xMixerPresetTree.GetDataByHash(m_uHashID), "duplicate mixer preset entry");
    g_xMixerPresetTree.AddNode(m_uHashID, this);
    m_ucPriority = (m_uHashID == uMIXER_HASHID_DEFAULT) ? 0 : 1;
}
// match: 0x011C87C0
// stop: CRC: 100% byte-identical, internal ucIgnore scope numbering differs (reloc CRC 0x5C0F458F vs 0x333272F8)
Asura_Sound_Mixer_Preset::~Asura_Sound_Mixer_Preset()
{
    Reset();







    ASURA_ASSERT(g_xMixerPresetTree.GetDataByHash(m_uHashID), "mixer preset not in tree");
    if (g_bShuttingDown)
        return;

    bool bOK = g_xMixerPresetTree.DeleteNodeByHash(m_uHashID);




    ASURA_ASSERT(bOK, "failed to delete node from hash tree");
}
// match: 0x011C8920
// Asura_Sound_Mixer_Preset::Reset
void Asura_Sound_Mixer_Preset::Reset()
{
    for (unsigned int u = 0; u < m_xChannelsArray.Size(); ++u) {
        delete m_xChannelsArray[u];
    }
    m_xChannelsArray.Clear();
}
