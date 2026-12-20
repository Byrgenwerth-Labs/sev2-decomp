#include "Sound/Asura_Sound_Event.h"
#include "Core/Asura_PrimeSearch.h"
#include "Sound/Asura_Audio_Graph.h"































































// match: 0x011B2C50
// Asura_Sound_Event::Asura_Sound_Event
Asura_Sound_Event::Asura_Sound_Event(const char *szName, unsigned int uHashID)
    : m_uHashID(uHashID), m_ePlaybackType(ASURA_PT_CDPLAYERRANDOM), m_pxPrimeSearch(NULL), m_uLastPlayedItem(0),
      m_fLastPlayTime(0.0f), m_eSpeakerMapping(ASURA_ASM_SPATIAL), m_eSpatialSource(ASURA_SS_POSITION), m_eUpmix(ASURA_AU_STEREO),
      m_fMinVol(1.0f), m_fMaxVol(1.0f), m_fMinPitch(1.0f), m_fMaxPitch(1.0f), m_fMinDelay(0.0f), m_fMaxDelay(0.0f),
      m_fMinDuration(0.0f), m_fMaxDuration(0.0f), m_fFadeInDuration(0.0f), m_fFadeOutDuration(0.1f),
      m_pxMixingChannel(NULL), m_pxVariableParams(NULL), m_uIntroEvent(0), m_uOutroEvent(0), m_uMixerPresetToQueue(0),
      m_fMP_FadeInOverride(0.0f), m_fInnerRadius(5.0f), m_fOuterRadius(30.0f), m_fMaxOuterRadius(LargeFloat),
      m_pxAxDGraph(NULL), m_uMaxInstances(0), m_uInstanceGroupID(0), m_eCappingBehaviour(ASURA_SOUND_CAPPING_NEWEST),
      m_fReplayDelay(0.0f), m_uMappingCount(0), m_uSoundType(0), m_uDSPChainHash(0), m_ucPlayProbability(100),
      m_bIsMetaEvent(false), m_bEndlessPlayback(false), m_uFlags(0)
{
    m_bGlobalSound = false;
    m_xEventName = szName;
    m_xEventType = "Default";
    m_xEventSubType = "Default";
    m_xMixerChannelName = "Master";
    m_xFilename = "Default";
    m_bUseDistanceFilter = 1;
    m_bUseEnvironmentalReverb = 1;
    m_bUseMasterDSP = 1;
    m_bSpatialiseInner = 1;
}

// match: 0x011B3330
Asura_Sound_Event::~Asura_Sound_Event()
{





    ASURA_ASSERT(!m_uMappingCount, "Event should have all entries in sound storage system removed before being deleted");
    delete m_pxAxDGraph;
    delete m_pxPrimeSearch;
    delete m_pxVariableParams;
}

// match: 0x011B3500
// Asura_Sound_Event::FillInPlayParams
void Asura_Sound_Event::FillInPlayParams(Asura_Sound_PlayParams &xParams) const
{
    xParams.m_fVolume *= Asura_Random::GetFloat(m_fMinVol, m_fMaxVol);
    xParams.m_fPitch *= Asura_Random::GetFloat(m_fMinPitch, m_fMaxPitch);
    xParams.m_fDelay += Asura_Random::GetFloat(m_fMinDelay, m_fMaxDelay);

    xParams.m_bUseOcclusion = xParams.m_bUseOcclusion && m_bUseOcclusion;
    xParams.m_bUseDistanceFilter = xParams.m_bUseDistanceFilter && m_bUseDistanceFilter;
    xParams.m_bUseDoppler = xParams.m_bUseDoppler && m_bUseDoppler;
    xParams.m_bUseEnvReverb = xParams.m_bUseEnvReverb && m_bUseEnvironmentalReverb;
    xParams.m_bUseMasterDSP = xParams.m_bUseMasterDSP && m_bUseMasterDSP;
    xParams.m_bIsSideChainSource = xParams.m_bIsSideChainSource && m_bSideChainSource;
    xParams.m_bSpatialiseInner = xParams.m_bSpatialiseInner && m_bSpatialiseInner;

    if (xParams.m_pxMixingChannel == NULL) {
        xParams.m_pxMixingChannel = m_pxMixingChannel;
    }

    xParams.m_pxAxDGraph = m_bUseAmpXDistGraph ? m_pxAxDGraph : NULL;
    xParams.m_xSurroundPan = m_xSurroundPan;
}




// match: 0x011B3940
// stop: CRC relocation CRC 0x19CD7F8C vs 0x34924400 (data CRC and all instructions/referents match; ucIgnore scope numbers across switch cases)
const Asura_Sound_Playable *Asura_Sound_Event::GetPlayableSound() const
{
    unsigned int uNumPlayables = m_xPlayableList.Size();




    ASURA_ASSERTF(uNumPlayables, "Sound event '%s': no items to play", GetName());
    if (uNumPlayables == 0) {
        return NULL;
    }

    switch (m_ePlaybackType) {
    case ASURA_PT_ALLSEQUENTIAL:
        m_uLastPlayedItem = 0;
        break;
    case ASURA_PT_ONEBYONE:
        m_uLastPlayedItem = (m_uLastPlayedItem + 1) % uNumPlayables;
        break;
    case ASURA_PT_RANDOM:
        m_uLastPlayedItem = Asura_Random::GetIntU(0, uNumPlayables - 1);
        break;
    case ASURA_PT_CDPLAYERRANDOM:
        {
















            ASURA_ASSERT(m_pxPrimeSearch, "no object to choose cdplayer-style random item");
            if (uNumPlayables == 1) {
                m_uLastPlayedItem = 0;
            }
            else {
                if (m_pxPrimeSearch->Done()) {
                    m_pxPrimeSearch->Regenerate();
                }
                unsigned int uNextItem = m_pxPrimeSearch->GetNext();
                if (m_uLastPlayedItem == uNextItem) {
                    uNextItem = m_pxPrimeSearch->GetNext();
                }
                m_uLastPlayedItem = uNextItem;
            }
        }
        break;
    default:









        ASURA_ASSERT(false, "function not valid for this playback type");
        m_uLastPlayedItem = 0;
        break;
    }

    return m_xPlayableList[m_uLastPlayedItem];
}

// match: 0x011B3C40
const Asura_Sound_Playable *Asura_Sound_Event::GetPlayableSound(unsigned int uIndex) const
{
    unsigned int uNumPlayables = m_xPlayableList.Size();
    ASURA_ASSERT(uIndex < uNumPlayables, "invalid playable sound index");
    if (uIndex >= uNumPlayables) {
        return NULL;
    }
    return m_xPlayableList[uIndex];
}

// match: 0x011B3D20
bool Asura_Sound_Event::CheckPlayProbability() const
{
    return (m_ucPlayProbability == 100) ? true : (Asura_Random::GetInt(1, 100) <= m_ucPlayProbability);
}
// match: 0x011B3DC0
void Asura_Sound_Event::SetPlaybackType(ASURA_SOUND_PLAYBACK_TYPE eType)
{
    if (m_ePlaybackType == eType) {
        return;
    }

    if (m_ePlaybackType == ASURA_PT_CDPLAYERRANDOM) {
        delete m_pxPrimeSearch;
        m_pxPrimeSearch = NULL;
    }
    else if (m_ePlaybackType == ASURA_PT_VARIABLE) {
        delete m_pxVariableParams;
        m_pxVariableParams = NULL;
    }








    if (eType == ASURA_PT_CDPLAYERRANDOM) {
        ASURA_ASSERT(!m_pxPrimeSearch, "overwriting random search object");
        if (GetNumPlayables()) {

            m_pxPrimeSearch = new Asura_PrimeSearch(GetNumPlayables());
        }
    }
    else if (eType == ASURA_PT_VARIABLE) {


        ASURA_ASSERT(!m_pxVariableParams, "");
        m_pxVariableParams = new Asura_Sound_VariableParams;
        m_pxVariableParams->Initialise();
    }

    m_ePlaybackType = eType;
}

// match: 0x011B4170
// Asura_Sound_Event::IsEndlessPlayback
bool Asura_Sound_Event::IsEndlessPlayback() const
{
    return m_bEndlessPlayback;
}

// match: 0x011B41B0
// Asura_Sound_Event::GetMaxOuterRadius
float Asura_Sound_Event::GetMaxOuterRadius() const
{
    return m_fMaxOuterRadius;
}







































































































































































































































































































































































































// match: 0x011B41F0
// Asura_Sound_Event::GetVariableParams
const Asura_Sound_VariableParams *Asura_Sound_Event::GetVariableParams() const
{
    ASURA_ASSERT(m_ePlaybackType == ASURA_PT_VARIABLE, "Only valid for variable playback type");
    return m_pxVariableParams;
}

// match: 0x011B42A0
// Asura_Sound_Sample::Asura_Sound_Sample
Asura_Sound_Sample::Asura_Sound_Sample(const char *szName)
    : m_uWave(0),
      m_fVolume(1.0f),
      m_fPitch(1.0f),
      m_fDuration(0.0f),
      m_bLooping(false),
      m_bStreaming(false)
{
    m_xSampleName = szName;
    m_xSoundType = "Default";
    m_xSoundSubType = "Default";
    m_uHashID = Asura_GetHashID(szName);
}

// match: 0x011B44E0
// Asura_Sound_Sample::FillInPlayParams
void Asura_Sound_Sample::FillInPlayParams(Asura_Sound_PlayParams &xParams) const
{
    xParams.m_fVolume *= m_fVolume;
    xParams.m_fPitch *= m_fPitch;
}

// match: 0x011B4560
// Asura_Sound_Sample::~Asura_Sound_Sample
Asura_Sound_Sample::~Asura_Sound_Sample()
{
}
