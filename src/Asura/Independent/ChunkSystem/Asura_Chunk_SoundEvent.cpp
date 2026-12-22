#include "ChunkSystem/Asura_Chunk_SoundEvent.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Asura_SaveBlock.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_ModificationInfo.h"
#include "Core/Asura_OrientedVolume.h"
#include "Sound/Asura_Audio_DSP.h"
#include "Sound/Asura_Audio_Graph.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Phonon.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Volume/Asura_VolumeGroup.h"
#include "Volume/Asura_Volume_Cuboid.h"

#include <string.h>






































// match: 0x00C57A70
bool Asura_Chunk_SoundEvent_Sample::Process(Asura_Chunk_Stream &xStream) const
{


    if (Version > 6) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for sound sample", Version);
        return false;
    }








    char acName[128];
    xStream.ReadString(acName, sizeof(acName));




    bool bSampleAlreadyExists;
    Asura_Sound_Sample *pxSample = Asura_Sound_Event_Storage::CreateSample(acName, bSampleAlreadyExists);
    ASURA_ASSERT(pxSample, "");


    if (bSampleAlreadyExists) {





        return false;
    }



    unsigned int uWavHash;
    xStream >> uWavHash;

    char szWavName[256];
    xStream.ReadString(szWavName, sizeof(szWavName));




    xStream >> pxSample->m_fVolume;
    xStream >> pxSample->m_fPitch;
    xStream >> pxSample->m_fVolume;
    xStream >> pxSample->m_bLooping;

    if (uWavHash != 0) {

        pxSample->m_uWave = uWavHash;
    }







    xStream >> pxSample->m_xSoundType;
    xStream >> pxSample->m_xFilename;






    if (Version >= 1) {














        int iNumPlatforms;
        xStream >> iNumPlatforms;

        const int iPlatformDataSize = 8;

        const int iSizeInBytes = iNumPlatforms * iPlatformDataSize;
        if (iSizeInBytes > 0) {

            xStream.Skip(iSizeInBytes);
        }
    }


    if (Version >= 2) {


        xStream >> pxSample->m_xSoundSubType;
    }




    if (Version >= 3 && Version < 5) {

        bool bJunk;
        xStream >> bJunk;
    }
    if (Version >= 4) {

        xStream >> pxSample->m_fDuration;
    }

    if (Version >= 6) {

        xStream >> pxSample->m_bStreaming;
    }

    return true;
}










































































































// match: 0x00C57EC0
bool Asura_Chunk_SoundEvent_Event::Process(Asura_Chunk_Stream &xStream) const
{


    if (Version > 22) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for sound event", Version);
        return false;
    }

    if (Version < 8) {

        ASURA_ASSERTF(false, "Sound event chunk  version %d is too old (oldest supported is 8)", Version);
        return false;
    }








    char acName[128];
    xStream.ReadString(acName, sizeof(acName));

    unsigned int uHashID;
    if (Version >= 15) {

        xStream >> uHashID;

    } else {

        uHashID = Asura_GetHashID(acName);
    }


    bool bEventAlreadyExists;
    Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::CreateEvent(acName, bEventAlreadyExists, uHashID);
    ASURA_ASSERT(pxEvent, "");


    if (bEventAlreadyExists) {




        return false;
    }

    xStream >> pxEvent->m_fMinVol;
    xStream >> pxEvent->m_fMaxVol;
    xStream >> pxEvent->m_fMinPitch;
    xStream >> pxEvent->m_fMaxPitch;
    xStream >> pxEvent->m_fMinDelay;
    xStream >> pxEvent->m_fMaxDelay;
    xStream >> pxEvent->m_xSurroundPan.m_fPan;
    xStream >> pxEvent->m_xSurroundPan.m_fFade;
    if (Version < 19) {

        float fJunk;
        xStream >> fJunk;
    }

    int iTemp;
    xStream >> iTemp;
    ASURA_SOUND_PLAYBACK_TYPE ePlaybackType = static_cast<ASURA_SOUND_PLAYBACK_TYPE>(iTemp);

    bool bOldFlag_PanOverride = false;
    bool bOldFlag_RearFill = false;

    unsigned int uFlags;
    xStream >> uFlags;
    if (Version < 20) {




        union OldFlagLayout {
            unsigned int uOldFlags;
            struct {
                unsigned int bEventLooping : 1;
                unsigned int bUseOcclusion : 1;
                unsigned int bUseDistanceFilter : 1;
                unsigned int bUseDoppler : 1;
                unsigned int bUseEnvironmentalReverb : 1;
                unsigned int bPanOverride : 1;
                unsigned int bUseMasterDSP : 1;
                unsigned int bPlayAfterIntro : 1;
                unsigned int bUseAmpXDistGraph : 1;
                unsigned int bUseRearFill : 1;
                unsigned int bUsePostitionDelay : 1;
                unsigned int bSideChainSource : 1;
            };
        };
        OldFlagLayout xTempLayout;
        xTempLayout.uOldFlags = uFlags;
        pxEvent->m_bEventLooping = xTempLayout.bEventLooping;
        pxEvent->m_bUseOcclusion = xTempLayout.bUseOcclusion;
        pxEvent->m_bUseDistanceFilter = xTempLayout.bUseDistanceFilter;
        pxEvent->m_bUseDoppler = xTempLayout.bUseDoppler;
        pxEvent->m_bUseEnvironmentalReverb = xTempLayout.bUseEnvironmentalReverb;
        pxEvent->m_bUseMasterDSP = xTempLayout.bUseMasterDSP;
        pxEvent->m_bPlayAfterIntro = xTempLayout.bPlayAfterIntro;
        pxEvent->m_bUseAmpXDistGraph = xTempLayout.bUseAmpXDistGraph;
        pxEvent->m_bUsePostitionDelay = xTempLayout.bUsePostitionDelay;
        pxEvent->m_bSideChainSource = xTempLayout.bSideChainSource;

        bOldFlag_PanOverride = xTempLayout.bPanOverride;
        bOldFlag_RearFill = xTempLayout.bUseRearFill;

    } else {

        pxEvent->m_uFlags = uFlags;
    }

    xStream >> pxEvent->m_bEndlessPlayback;

    if (Version < 20) {


        xStream >> iTemp;
        switch (iTemp) {

            case 0:
                {
                    pxEvent->m_eSpeakerMapping = ASURA_ASM_SPATIAL;
                    pxEvent->m_bSpatialiseInner = 1;
                    pxEvent->m_eSpatialSource = bOldFlag_PanOverride ? ASURA_SS_FIXED : ASURA_SS_POSITION;

                    break;
                }
            case 1:
                {
                    pxEvent->m_eSpeakerMapping = ASURA_ASM_SPATIAL;
                    pxEvent->m_bSpatialiseInner = 0;
                    pxEvent->m_eSpatialSource = bOldFlag_PanOverride ? ASURA_SS_FIXED : ASURA_SS_POSITION;

                    break;
                }
            case 2:
                {
                    pxEvent->m_eSpeakerMapping = ASURA_ASM_DIRECT;
                    pxEvent->m_eUpmix = bOldFlag_RearFill ? ASURA_AU_QUAD : ASURA_AU_STEREO;

                    break;
                }
            case 3:
                {
                    pxEvent->m_eSpeakerMapping = ASURA_ASM_DIRECT;
                    pxEvent->m_eUpmix = bOldFlag_RearFill ? ASURA_AU_QUAD : ASURA_AU_STEREO;

                    break;
                }
            case 4:
                {
                    pxEvent->m_eSpeakerMapping = ASURA_ASM_SPATIAL;
                    pxEvent->m_bSpatialiseInner = 1;
                    pxEvent->m_eSpatialSource = bOldFlag_PanOverride ? ASURA_SS_FIXED : ASURA_SS_POSITION;
                    break;
                }
        }
    }

    xStream >> pxEvent->m_fInnerRadius;
    xStream >> pxEvent->m_fOuterRadius;

    if (Version < 20) {



        if (pxEvent->GetSpeakerMapping() == ASURA_ASM_DIRECT) {

            pxEvent->m_fInnerRadius = Asura_Maths::Max(pxEvent->m_fOuterRadius - 0.5f, pxEvent->m_fInnerRadius);
        }
    }


    unsigned int uNumPlayable;
    xStream >> uNumPlayable;
    if (uNumPlayable != 0) {

















        pxEvent->m_xPlayableList.SetSize(uNumPlayable);

        unsigned int uIndex = 0;
        for (unsigned int i = 0; i < uNumPlayable; ++i) {

            Asura_Sound_PlayableID xID;
            xStream >> xID.m_uHashID;
            xStream >> iTemp;
            xID.m_eType = static_cast<ASURA_SOUND_PLAYABLE_TYPE>(iTemp);

            const Asura_Sound_Playable *pxPlayable = NULL;
            if (xID.m_eType == ASURA_SOUND_PLAYABLE_SAMPLE) {

                pxPlayable = Asura_Sound_Event_Storage::FindSample(xID.m_uHashID);

            } else {

                ASURA_ASSERT(xID.m_eType == ASURA_SOUND_PLAYABLE_EVENT, "");
                pxPlayable = Asura_Sound_Event_Storage::FindEvent(xID.m_uHashID);
            }
            ASURA_ASSERTF(pxPlayable, "Failed to find %s 0x%x for event %s", xID.m_eType == ASURA_SOUND_PLAYABLE_SAMPLE ? "sample" : "event", xID.m_uHashID, acName);
            if (pxPlayable != NULL) {

                pxEvent->m_xPlayableList[uIndex++] = pxPlayable;
            }
        }
        if (uIndex != uNumPlayable) {


            pxEvent->m_xPlayableList.Shrink(uIndex);
        }
    }




    pxEvent->SetPlaybackType(ASURA_PT_ONEBYONE);
    pxEvent->SetPlaybackType(ePlaybackType);

    if (pxEvent->m_ePlaybackType == ASURA_PT_VARIABLE) {

        xStream >> pxEvent->m_pxVariableParams->m_fMinInterval;
        xStream >> pxEvent->m_pxVariableParams->m_fMaxInterval;
        xStream >> pxEvent->m_pxVariableParams->m_fMinVolumeChangeTime;
        xStream >> pxEvent->m_pxVariableParams->m_fMaxVolumeChangeTime;
        xStream >> pxEvent->m_pxVariableParams->m_fMinPitchChangeTime;
        xStream >> pxEvent->m_pxVariableParams->m_fMaxPitchChangeTime;
    }


    char szMixerName[128];
    xStream.ReadString(szMixerName, sizeof(szMixerName));

    pxEvent->m_xMixerChannelName = szMixerName;


    unsigned int uMixerHash = Asura_GetHashID(szMixerName);
    if (uMixerHash != 0xBF8D2A62) {

        pxEvent->m_pxMixingChannel = Asura_Sound_Mixer_System::FindChannel(uMixerHash);
        ASURA_ASSERTF(pxEvent->m_pxMixingChannel, "Failed to get mixer %s for event %s", szMixerName, acName);
    }



    xStream >> pxEvent->m_xEventType;
    xStream >> pxEvent->m_xFilename;
    xStream >> pxEvent->m_bGlobalSound;












    {
        bool bJunk;
        xStream >> bJunk;
    }



    xStream >> pxEvent->m_xEventSubType;




    xStream >> pxEvent->m_fMaxOuterRadius;
    xStream >> pxEvent->m_uMaxInstances;
    if (Version < 19) {

        unsigned int uJunk;
        xStream >> uJunk;
    }
    xStream >> pxEvent->m_uInstanceGroupID;


    xStream >> pxEvent->m_xInstanceGroupName;




    xStream >> pxEvent->m_ucPlayProbability;

    xStream >> pxEvent->m_fMinDuration;
    xStream >> pxEvent->m_fMaxDuration;

    if (Version >= 9) {

        xStream >> pxEvent->m_uSoundType;
    }

    if (Version >= 10) {

        xStream >> pxEvent->m_uDSPChainHash;
    }

    if (Version < 11) {


        pxEvent->m_bUseMasterDSP = 1;
    }

    if (Version >= 12) {

        xStream >> pxEvent->m_fFadeInDuration;
        xStream >> pxEvent->m_fFadeOutDuration;
    }

    if (Version >= 13) {

        unsigned int uTemp;
        xStream >> uTemp;
        pxEvent->m_eCappingBehaviour = static_cast<ASURA_SOUND_CAPPING>(uTemp);
    }

    if (Version >= 14) {




        Asura_ModificationInfo::SkipInChunkStream(xStream);
    }


    if (Version >= 16) {

        xStream >> pxEvent->m_uIntroEvent;
        xStream >> pxEvent->m_uOutroEvent;
    }

    if (Version >= 17) {

        xStream >> pxEvent->m_uMixerPresetToQueue;

        pxEvent->m_fMP_FadeInOverride = -1.0f;
        if (pxEvent->m_uMixerPresetToQueue != 0) {

            xStream >> pxEvent->m_fMP_FadeInOverride;
        }
    }

    if (Version >= 18) {

        if (pxEvent->m_bUseAmpXDistGraph) {

            delete pxEvent->m_pxAxDGraph;

            if (Version < 21) {

                Asura_Graph<float> *pxOldGraph = new Asura_Graph<float>(xStream);
                pxEvent->m_pxAxDGraph = new Asura_Audio_Graph(pxOldGraph, pxEvent->m_fOuterRadius);
                delete pxOldGraph;

            } else {

                pxEvent->m_pxAxDGraph = new Asura_Audio_Graph(xStream);
            }
        }
    }

    if (Version >= 20) {

        int iEnum = 0;

        xStream >> iEnum;
        pxEvent->m_eSpeakerMapping = static_cast<ASURA_AUDIO_SPEAKER_MAPPING>(iEnum);

        xStream >> iEnum;
        pxEvent->m_eSpatialSource = static_cast<ASURA_AUDIO_SPATIAL_SOURCE>(iEnum);

        xStream >> iEnum;
        pxEvent->m_eUpmix = static_cast<ASURA_AUDIO_UPMIX>(iEnum);
    }

    if (Version > 21) {

        xStream >> pxEvent->m_fReplayDelay;
    }

    return true;
}



























































































































// match: 0x00C59560
bool Asura_Chunk_SoundEvent_Mapping::Process(Asura_Chunk_Stream &xStream) const
{


    if (Version > 0) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for sound event mapping", Version);
        return false;
    }



    char acName[128];
    xStream.ReadString(acName, sizeof(acName));











    unsigned int uNewHash;
    xStream >> uNewHash;

    unsigned int uExistingHash;
    xStream >> uExistingHash;

    Asura_Sound_Event_Storage::AddEventMapping(uNewHash, uExistingHash);

    return true;

}




























































// match: 0x00C59720
bool Asura_Chunk_SoundEvent_Mixer::Process(Asura_Chunk_Stream &xStream) const
{


    if (Version > 13) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for sound mixers", Version);
        return false;
    }


    Asura_Sound_Mixer *pxMixerInstance = Asura_Sound_Mixer_System::s_pxInstance;
    if (pxMixerInstance->m_xChannelsArray.Size()) {

        ASURA_ASSERT(!pxMixerInstance->m_xChannelsArray.Size(), "Mixer channels already loaded?");
        return false;
    }









    xStream >> Asura_Sound_Mixer_System::s_pxInstance->m_fMasterVolume;
    if (Version >= 9) {






        Asura_DSP_Params_Limiter xLimiterParams;
        xLimiterParams.ReadFromChunkStream(xStream);
        Asura_Audio_System::SetMasterLimiter(xLimiterParams.m_xParams, 1.0f);

    }

    if (Version >= 10) {


        Asura_DSP_Params_Compressor &xCompressorParams = Asura_Sound_Mixer_System::GetCompressorParams();
        xCompressorParams.ReadFromChunkStream(xStream);
        Asura_Audio_System::SetMasterCompressor(xCompressorParams.m_xParams, 1.0f);
    }


    unsigned int uNumChannels;
    xStream >> uNumChannels;


    pxMixerInstance->m_xChannelsArray.Clear();
    pxMixerInstance->m_xChannelsArray.SetSize(uNumChannels);







    for (unsigned int i = 0; i < uNumChannels; ++i) {

        char acName[128];
        xStream.ReadString(acName, sizeof(acName));

        bool bIsCodeMixer = (strnicmp(acName, "code_", 5) == 0);


        Asura_Sound_Mixer_Channel *pxChannel = new Asura_Sound_Mixer_Channel(acName);
        pxChannel->m_bCodeMixer = bIsCodeMixer;
        pxMixerInstance->m_xChannelsArray[i] = pxChannel;


        char szOutputMixer[128];
        xStream.ReadString(szOutputMixer, sizeof(szOutputMixer));
        pxChannel->SetOutputMixerName(szOutputMixer);

        Asura_Sound_Mixer_Channel_Settings xSettings;

        xStream >> xSettings.m_fVolume;
        xStream >> xSettings.m_xSurroundPan.m_fPan;
        xStream >> xSettings.m_xSurroundPan.m_fFade;
        xStream >> xSettings.m_bPanOverride;
        xStream >> xSettings.m_bMute;
        xStream >> xSettings.m_bSolo;


        xSettings.m_bIgnoreGameSpeedPitch = false;
        xSettings.m_bUseDistanceFilter = true;
        xSettings.m_fReverbSendLevel = 1.0f;

        if (Version >= 1) {

            xStream >> xSettings.m_bIgnoreGameSpeedPitch;
        }

        if (Version >= 3) {

            if (Version < 13) {

                bool bTemp;
                xStream >> bTemp;
                xSettings.m_fReverbSendLevel = bTemp ? 1.0f : 0.0f;

            } else {

                xStream >> xSettings.m_fReverbSendLevel;
            }
            xStream >> xSettings.m_bUseDistanceFilter;
        }

        if (Version >= 4) {

            xStream >> xSettings.m_bUseDoppler;
            xStream >> xSettings.m_bUseOcclusion;
        }

        if (Version == 5) {


            xStream.Skip(4);
        }

        if (Version >= 7) {

            if (Version < 13) {

                bool bTemp;
                xStream >> bTemp;
                xSettings.m_fMasterDSPWetDryMix = bTemp ? 1.0f : 0.0f;

            } else {

                xStream >> xSettings.m_fMasterDSPWetDryMix;
            }
        }

        pxChannel->Set(xSettings, 0.0f);
    }






    unsigned int uNumberOfPresets;
    xStream >> uNumberOfPresets;
    for (unsigned int u = 0; u < uNumberOfPresets; ++u) {

        char acName[128];
        xStream.ReadString(acName, sizeof(acName));

        Asura_Sound_Mixer_Preset *pxPreset = new Asura_Sound_Mixer_Preset(acName);

        xStream >> pxPreset->m_fMasterVolume;

        unsigned int uNumPresetChannels;
        xStream >> uNumPresetChannels;
        pxPreset->m_xChannelsArray.SetSize(uNumPresetChannels);

        for (unsigned int uChannel = 0; uChannel < uNumPresetChannels; ++uChannel) {

            pxPreset->m_xChannelsArray[uChannel] = new Asura_Sound_Mixer_ChannelPreset;

            xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xChannelName;



            xStream >> pxPreset->m_xChannelsArray[uChannel]->m_uChannelHashID;
            xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_fVolume;
            xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_xSurroundPan.m_fPan;
            xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_xSurroundPan.m_fFade;
            xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bPanOverride;
            xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bMute;
            xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bSolo;


            pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bIgnoreGameSpeedPitch = false;
            pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_fReverbSendLevel = 1.0f;
            pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bUseDistanceFilter = true;
            pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bUseDoppler = true;
            pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bUseOcclusion = true;
            pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_fMasterDSPWetDryMix = 1.0f;

            if (Version >= 1) {

                xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bIgnoreGameSpeedPitch;
            }

            if (Version >= 3) {

                if (Version < 13) {

                    bool bTemp;
                    xStream >> bTemp;
                    pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_fReverbSendLevel = bTemp ? 1.0f : 0.0f;

                } else {

                    xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_fReverbSendLevel;
                }
                xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bUseDistanceFilter;
            }

            if (Version >= 4) {

                xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bUseDoppler;
                xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_bUseOcclusion;
            }

            if (Version == 5) {


                xStream.Skip(4);
            }

            if (Version >= 7) {

                if (Version < 13) {

                    bool bTemp;
                    xStream >> bTemp;
                    pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_fMasterDSPWetDryMix = bTemp ? 1.0f : 0.0f;

                } else {

                    xStream >> pxPreset->m_xChannelsArray[uChannel]->m_xSettings.m_fMasterDSPWetDryMix;
                }
            }
        }

        if (Version >= 2) {

            xStream >> pxPreset->m_ucPriority;
            xStream >> pxPreset->m_fFadeInTime;
            xStream >> pxPreset->m_fFadeOutTime;
            xStream >> pxPreset->m_fLifeTime;
        }

        if (Version >= 6) {


            xStream >> pxPreset->m_uDSPChain;
        }

        if (Version == 8) {

            xStream.Skip(4);
        }

        if (Version >= 11) {

            xStream >> pxPreset->m_bUseSidechain;
        }
    }

    if (Version >= 12) {

        xStream >> Asura_Sound_Mixer_System::s_uDefaultCutsceneChannel;
        xStream >> Asura_Sound_Mixer_System::s_uDefaultMusicChannel;
        xStream >> Asura_Sound_Mixer_System::s_uDefaultStreamingSoundChannel;
    }


    Asura_Sound_Mixer_System::SetPresetInternal(0x5C13D641, 0.0f);

    return true;
}






















































































































































// match: 0x00C5A790
bool Asura_Chunk_Sound_Mixer_InGame::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 0) {

        ASURA_ASSERT(false, "Unexpected version in mixer in-game chunk");
        return false;
    }

    Asura_Sound_Mixer_System::ReadFromStream(xStream);

    return true;
}
// match: 0x00C5A860
void Asura_Chunk_Sound_Mixer_InGame::Create(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkFlags = 0;
    xStream.WriteChunk_Start(0x47584D53, 0, uChunkFlags);

    Asura_Sound_Mixer_System::WriteToStream(xStream);

    xStream.WriteChunk_End();
}
// match: 0x00C5A8E0
void Asura_Chunk_Sound_Mixer_InGame::Create(Asura_SaveBlock_Base *pxSaveBlock)
{
    Asura_Chunk_SaveBlock_Stream xStream(pxSaveBlock);
    Create(xStream);
}














// match: 0x00C5A980
bool Asura_Chunk_SoundEvent_Phonon::Process(Asura_Chunk_Stream &xStream) const
{


    if (Version > 7) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for sound event phonon", Version);
        return false;
    }











    int iNumberOfPhonons;
    xStream >> iNumberOfPhonons;

    for (int i = 0; i < iNumberOfPhonons; ++i) {

        unsigned int uGuid;
        xStream >> uGuid;

        Asura_Phonon *pxPhonon = Asura_Phonon_System::AllocatePhonon(uGuid);
        if (pxPhonon != NULL) {

            ProcessSinglePhonon(pxPhonon, xStream);




        } else {


            Asura_Phonon xJunkPhonon;
            xJunkPhonon.Initialise();
            ProcessSinglePhonon(&xJunkPhonon, xStream);
        }
    }

    return true;
}
















































// match: 0x00C5AD60
void Asura_Chunk_SoundEvent_Phonon::ProcessSinglePhonon(Asura_Phonon *pxPhonon, Asura_Chunk_Stream &xStream) const
{
    bool bHasToolsData = (Flags & ChunkFlag_HasToolsData) ? true : false;


    bool bTemp;
    unsigned int uEventHashID;
    xStream >> uEventHashID;



    if (uEventHashID != 0) {

        pxPhonon->m_pxEvent = Asura_Sound_Event_Storage::FindEvent(uEventHashID);
    }

    if (Version >= 4) {

        xStream >> pxPhonon->m_uFlags;

    } else {

        pxPhonon->m_uFlags = 0;
    }

    xStream >> pxPhonon->m_xPosition;




    if (Version < 4) {


        xStream >> bTemp;
        pxPhonon->m_bUseOrient = (bTemp != 0);
    }
    xStream >> pxPhonon->m_xOrient;

    xStream >> pxPhonon->m_fInnerRadius;
    xStream >> pxPhonon->m_fOuterRadius;
    xStream >> pxPhonon->m_xInnerCuboidRadius;
    xStream >> pxPhonon->m_xOuterCuboidRadius;

    if (Version < 4) {


        xStream >> bTemp;
        pxPhonon->m_bUseCuboidFalloff = (bTemp != 0);

        xStream >> bTemp;
        pxPhonon->m_bStartsActive = (bTemp != 0);
        xStream >> bTemp;
        pxPhonon->m_bRetriggerable = (bTemp != 0);

        xStream >> bTemp;
        pxPhonon->m_bUseClipVolume = (bTemp != 0);
        xStream >> bTemp;
        pxPhonon->m_bInvertClipVolume = (bTemp != 0);
    }
    if (Version >= 2) {

        pxPhonon->m_pxClipVolume->ReadFromChunkStream(xStream);

    } else {


        Asura_OrientedVolume xTempOrientedVolume;
        xStream >> xTempOrientedVolume.m_xBox;
        if (Version >= 1) {

            xStream >> xTempOrientedVolume.m_xOrient;

        } else {

            xTempOrientedVolume.m_xOrient = Asura_Maths::IdentityQuat;
        }
        if (pxPhonon->m_bUseClipVolume) {

            Asura_Volume_Cuboid *pxVolume = new Asura_Volume_Cuboid(xTempOrientedVolume.m_xBox, xTempOrientedVolume.m_xOrient);
            pxPhonon->m_pxClipVolume->AddVolume(pxVolume);
        }
    }

    if (Version < 4) {


        xStream >> bTemp;
        pxPhonon->m_bUseRetriggerRadius = (bTemp != 0);
    }
    xStream >> pxPhonon->m_fRetriggerRadius;

    if (Version < 4) {


        xStream >> bTemp;
        pxPhonon->m_bUseRetriggerBoundingBox = (bTemp != 0);
    }
    xStream >> pxPhonon->m_xRetriggerBoundingBox;

    if (Version < 4) {

        pxPhonon->m_fPlayRadius = 0.0f;

    } else {

        xStream >> pxPhonon->m_fPlayRadius;
    }

    if (bHasToolsData) {







        xStream.Skip(8);
        xStream.SkipString();
        if (Version >= 3) {
            xStream.Skip(4);
        }
    }
    if (Version >= 5) {




        Asura_ModificationInfo::SkipInChunkStream(xStream);
    }


    if (Version >= 6) {

        xStream >> pxPhonon->m_fClipFadeRange;
    }

    if (Version >= 7) {

        xStream >> pxPhonon->m_fReplayDelay;

    } else {

        pxPhonon->m_fReplayDelay = 0.0f;
    }

    pxPhonon->m_bIsActive = pxPhonon->m_bStartsActive;
    pxPhonon->m_bHasChanged = true;

    pxPhonon->CalculateLargestRadius();
}











































































































































// match: 0x00C5B370
bool Asura_Chunk_SoundEvent_GlobalSettings::Process(Asura_Chunk_Stream &xStream) const
{


    if (Version > 0) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for global sound settings", Version);
        return false;
    }

    unsigned int uDefaultMaxInstances;
    xStream >> uDefaultMaxInstances;
    Asura_Sound_Event_System::SetDefaultMaxInstances(uDefaultMaxInstances);

    return true;
}
