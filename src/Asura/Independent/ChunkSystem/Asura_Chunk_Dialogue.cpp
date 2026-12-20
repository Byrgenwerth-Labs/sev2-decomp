#include "ChunkSystem/Asura_Chunk_Dialogue.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_PrimeSearch.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Sound/Asura_Dialogue.h"
#include "Sound/Asura_Dialogue_System.h"















































// match: 0x00C21080
// Asura_Chunk_Dialogue_Event::Process
bool Asura_Chunk_Dialogue_Event::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 9) {



        ASURA_ASSERTF(false, "Unknown chunk version %d for dialogue event", Version);
        return false;
    }

    char acName[128];
    xStream.ReadString(acName, 128);
    bool bAlreadyExists;
    Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::CreateEventA(acName, bAlreadyExists);



    ASURA_ASSERT(pxEvent, "");
    if (bAlreadyExists) {
        return false;
    }

    int iTemp;
    xStream >> iTemp;
    pxEvent->m_ePlaybackType = static_cast<ASURA_DIALOGUE_PLAYBACK_TYPE>(iTemp);
    xStream >> pxEvent->m_fReplayDelayTime;
    xStream >> pxEvent->m_ucPlayProbability;
    xStream >> pxEvent->m_ucPriority;
    xStream >> pxEvent->m_bGlobalEvent;

    if (Version < 7) {
        unsigned int uJunk;
        if (Version >= 1) {
            unsigned int uNumMessages;
            xStream >> uNumMessages;
            for (unsigned int i = 0; i < uNumMessages; ++i) {
                xStream >> uJunk;
                xStream.SkipString();

                Asura_StaticMessageBlock xJunk;
                xJunk.ReadFromChunkStream(xStream);
            }
        }

        if (Version >= 1) {
            xStream >> uJunk;
        }

        if (Version >= 4) {
            xStream >> uJunk;
        }
    }

    unsigned int uNumLines;
    xStream >> uNumLines;
    if (uNumLines != 0) {
        pxEvent->m_xLines.SetSize(uNumLines);
        for (unsigned int i = 0; i < uNumLines; ++i) {
            Asura_Dialogue_EventLine xItem;
            xStream >> xItem.m_uLineHash;
            if (Version < 8) {
                int iJunk;
                xStream >> iJunk;
            }

            xStream >> xItem.m_fDelay;
            xStream >> xItem.m_ucWeight;

            if (Version < 7) {
                unsigned int uJunk;
                if (Version >= 1) {
                    xStream >> uJunk;
                }

                if (Version >= 2) {
                    xStream >> uJunk;
                }
            }

            if (Version >= 3) {
                xStream.SkipString();
            }

            pxEvent->m_xLines[i] = xItem;
        }
    }

    xStream >> pxEvent->m_xFilename;

    if (Version >= 6) {
        xStream >> pxEvent->m_uEventTemplate;
    }
    else {
        if (pxEvent->m_xLines.Size() > 0) {
            const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(pxEvent->m_xLines[0].GetLineHash());
            if (pxLine != NULL) {
                pxEvent->m_uEventTemplate = pxLine->m_uLineTemplate;
            }
        }
    }

    if (Version >= 9) {
        xStream >> pxEvent->m_fPlaybackDelayMin;
        xStream >> pxEvent->m_fPlaybackDelayMax;
    }

    if (pxEvent->m_ePlaybackType == ASURA_DPT_CDPLAYERRANDOM && pxEvent->GetNumEventLines() > 0) {















































            pxEvent->m_pxPrimeSearch = new Asura_PrimeSearch(pxEvent->GetNumEventLines());
    }

    return true;
}
























































// match: 0x00C217A0
// Asura_Chunk_Dialogue_Event_Template::Process
bool Asura_Chunk_Dialogue_Event_Template::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 2) {



        ASURA_ASSERTF(false, "Unknown chunk version %d for dialogue event template", Version);
        return false;
    }

    char acName[128];
    xStream.ReadString(acName, 128);
    bool bAlreadyExists;
    Asura_Dialogue_Event_Template *pxTemplate = Asura_Dialogue_Storage::CreateEventTemplate(acName, bAlreadyExists);


    ASURA_ASSERT(pxTemplate, "");
    if (bAlreadyExists) {
        return false;
    }

    char acMixerName[128];
    xStream.ReadString(acMixerName, 128);
    pxTemplate->m_xMixingChannelName = acMixerName;
    pxTemplate->m_uMixerHash = Asura_GetHashID(acMixerName);

    xStream >> pxTemplate->m_fGain;
    xStream >> pxTemplate->m_fInnerRange;
    xStream >> pxTemplate->m_fOuterRange;
    xStream >> pxTemplate->m_fMinGain;
    xStream >> pxTemplate->m_uFlags;
    xStream >> pxTemplate->m_uMixerPreset;
    xStream >> pxTemplate->m_uDSPChain;

    if (Version > 1) {
        xStream >> pxTemplate->m_uIntroSoundEvent;
        xStream >> pxTemplate->m_uDuringSoundEvent;
        xStream >> pxTemplate->m_uOutroSoundEvent;
    }

    return true;
}











































































// match: 0x00C21B00
// Asura_Chunk_Dialogue_Line_Template::Process
bool Asura_Chunk_Dialogue_Line_Template::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 9) {



        ASURA_ASSERTF(false, "Unknown chunk version %d for dialogue line template", Version);
        return false;
    }

    if (Version < 7) {
        char acName[128];
        xStream.ReadString(acName, 128);
        bool bAlreadyExists;
        Asura_Dialogue_Event_Template *pxEventTemplate = Asura_Dialogue_Storage::CreateEventTemplate(acName, bAlreadyExists);
        if (pxEventTemplate == NULL || bAlreadyExists) {
            pxEventTemplate = NULL;








            ASURA_ASSERT(false, "Dialogue event already exists");
            return false;
        }
        Asura_Dialogue_Line_Template *pxLineTemplate = Asura_Dialogue_Storage::CreateLineTemplate(acName, bAlreadyExists);
        if (pxLineTemplate == NULL || bAlreadyExists) {
            pxLineTemplate = NULL;


            ASURA_ASSERT(false, "Dialogue line already exists");
            return false;
        }
        char acMixerName[128];
        xStream.ReadString(acMixerName, 128);
        pxEventTemplate->m_xMixingChannelName = acMixerName;
        pxEventTemplate->m_uMixerHash = Asura_GetHashID(acMixerName);

        xStream >> pxEventTemplate->m_fGain;
        xStream >> pxEventTemplate->m_fInnerRange;
        xStream >> pxEventTemplate->m_fOuterRange;
        xStream >> pxEventTemplate->m_fMinGain;

        bool bTemp;
        xStream >> bTemp;
        pxEventTemplate->m_bVoiceover = bTemp;
        xStream >> bTemp;
        pxEventTemplate->m_bIgnoreThisFlag = bTemp;
        if (Version >= 1) {
            xStream >> bTemp;
            pxEventTemplate->m_bNoSubtitle = bTemp;
        }

        if (Version >= 3) {
            xStream >> pxEventTemplate->m_uMixerPreset;
        }

        unsigned short usJunk;
        xStream >> usJunk;
        xStream >> usJunk;

        if (Version >= 2) {
            xStream >> pxLineTemplate->m_bStreamed;
        }

        if (Version >= 4) {
            xStream >> pxLineTemplate->m_usCompressionQualityPS3;
            xStream >> pxLineTemplate->m_usCompressionQuality360;
        }
        else {
            pxLineTemplate->m_usCompressionQualityPS3 = 2;
            pxLineTemplate->m_usCompressionQuality360 = 2;
        }

        if (Version >= 5) {
            xStream >> pxEventTemplate->m_uDSPChain;
        }
        else {
            pxEventTemplate->m_uDSPChain = 0;
        }

        if (Version >= 6) {
            xStream >> pxLineTemplate->m_usCompressionQualityPC;
        }
        else {
            pxLineTemplate->m_usCompressionQualityPC = 2;
        }
    }
    else if (Version == 7) {












































        char acName[128];
        xStream.ReadString(acName, 128);
        bool bAlreadyExists;
        Asura_Dialogue_Event_Template *pxEventTemplate = Asura_Dialogue_Storage::CreateEventTemplate(acName, bAlreadyExists);
        if (pxEventTemplate == NULL || bAlreadyExists) {
            pxEventTemplate = NULL;
            ASURA_ASSERT(false, "Dialogue event already exists");
            return false;
        }
        Asura_Dialogue_Line_Template *pxLineTemplate = Asura_Dialogue_Storage::CreateLineTemplate(acName, bAlreadyExists);
        if (pxLineTemplate == NULL || bAlreadyExists) {
            pxLineTemplate = NULL;


            ASURA_ASSERT(false, "Dialogue line already exists");
            return false;
        }
        char acMixerName[128];
        xStream.ReadString(acMixerName, 128);
        pxEventTemplate->m_xMixingChannelName = acMixerName;
        pxEventTemplate->m_uMixerHash = Asura_GetHashID(acMixerName);

        xStream >> pxEventTemplate->m_fGain;
        xStream >> pxEventTemplate->m_fInnerRange;
        xStream >> pxEventTemplate->m_fOuterRange;
        xStream >> pxEventTemplate->m_fMinGain;

        xStream >> pxEventTemplate->m_uFlags;
        xStream >> pxEventTemplate->m_uMixerPreset;

        unsigned short usJunk;
        xStream >> usJunk;
        xStream >> usJunk;

        xStream >> pxLineTemplate->m_bStreamed;
        xStream >> pxLineTemplate->m_usCompressionQualityPS3;
        xStream >> pxLineTemplate->m_usCompressionQuality360;
        xStream >> pxEventTemplate->m_uDSPChain;
        xStream >> pxLineTemplate->m_usCompressionQualityPC;
    }
    else {
        char acName[128];
        xStream.ReadString(acName, 128);
        bool bAlreadyExists;
        Asura_Dialogue_Line_Template *pxLineTemplate = Asura_Dialogue_Storage::CreateLineTemplate(acName, bAlreadyExists);
        if (pxLineTemplate == NULL || bAlreadyExists) {
            pxLineTemplate = NULL;
            return false;
        }

        xStream >> pxLineTemplate->m_bStreamed;
        xStream >> pxLineTemplate->m_usCompressionQualityPS3;
        xStream >> pxLineTemplate->m_usCompressionQuality360;
        xStream >> pxLineTemplate->m_usCompressionQualityPC;

        if (Version >= 9) {
            xStream >> pxLineTemplate->m_bDynamicLoad;
        }
    }
    return true;
}























































































// match: 0x00C22570
// Asura_Chunk_Dialogue_Line::Process
bool Asura_Chunk_Dialogue_Line::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 4) {



        ASURA_ASSERTF(false, "Unknown chunk version %d for dialogue line", Version);
        return false;
    }

    char acName[128];
    xStream.ReadString(acName, 128);
    bool bAlreadyExists;
    Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::CreateLine(acName, bAlreadyExists);



    ASURA_ASSERT(pxLine, "");
    if (bAlreadyExists) {
        return false;
    }

    xStream >> pxLine->m_xCharacterID;
    xStream >> pxLine->m_uLineTemplate;
    xStream >> pxLine->m_uSoundHash;

    if (Version >= 4) {
        xStream >> pxLine->m_bAlwaysShowSubtitle;
    }
    if (Version >= 3) {
        xStream >> pxLine->m_uFaceAnimationHash;
    }
    if (Version >= 1) {
        xStream >> pxLine->m_uAnimation;
    }
    if (Version >= 2) {
        xStream >> pxLine->m_fSoundLength;
    }

    int iLength;
    xStream >> iLength;

















    wchar_t *wszText = (iLength != 0) ? new wchar_t[iLength] : NULL;
    for (int i = 0; i < iLength; ++i) {
        xStream >> wszText[i];
    }
    pxLine->m_wszText = wszText;
    return true;
}

































































































































































































// match: 0x00C22950
// Asura_Chunk_Dialogue_InGame::Process
bool Asura_Chunk_Dialogue_InGame::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 2) {



        ASURA_ASSERTF(false, "Unknown chunk version %d for dialogue in-game state", Version);
        return false;
    }

    if (Version < 2) {

        ASURA_ASSERT(false, "In-game dialogue chunk is too old, ignoring");
        return false;
    }

    int iLines = 0;
    xStream >> iLines;
    ASURA_ASSERT(iLines <= ASURA_DIALOGUE_MAX_ACTIVE_LINES, "Too many lines!");
    while (iLines) {

        Asura_Dialogue_System::s_apxActiveLines[iLines - 1] = new Asura_Dialogue_ActiveLine(0);
        if (!Asura_Dialogue_System::s_apxActiveLines[iLines - 1]->ReadFromChunkStream(xStream)) {
            return false;
        }
        --iLines;
    }

    int iEvents = 0;
    xStream >> iEvents;

    ASURA_ASSERT(iLines <= ASURA_DIALOGUE_MAX_ACTIVE_EVENTS, "Too many lines!");
    while (iEvents) {

        Asura_Dialogue_System::s_apxActiveEvents[iEvents - 1] = new Asura_Dialogue_ActiveEvent(0);
        if (!Asura_Dialogue_System::s_apxActiveEvents[iEvents - 1]->ReadFromChunkStream(xStream)) {
            return false;
        }
        --iEvents;
    }
    return true;
}

// match: 0x00C22D50
// Asura_Chunk_Dialogue_InGame::Create
void Asura_Chunk_Dialogue_InGame::Create(Asura_Chunk_Stream &xStream)
{
    const unsigned int uChunkFlags = 0;
    xStream.WriteChunk_Start(0x47494C44, 2, uChunkFlags);

    int iNumLines = 0;
    for (int iLine = 0; iLine < ASURA_DIALOGUE_MAX_ACTIVE_LINES; ++iLine) {
        if (Asura_Dialogue_System::s_apxActiveLines[iLine] != NULL && Asura_Dialogue_System::s_apxActiveLines[iLine]->IsReleased()) {
            ++iNumLines;
        }
    }
    xStream << iNumLines;

    for (int iLine = 0; iLine < ASURA_DIALOGUE_MAX_ACTIVE_LINES; ++iLine) {
        if (Asura_Dialogue_System::s_apxActiveLines[iLine] != NULL && Asura_Dialogue_System::s_apxActiveLines[iLine]->IsReleased()) {
            Asura_Dialogue_System::s_apxActiveLines[iLine]->WriteToChunkStream(xStream);
        }
    }

    int iNumEvents = 0;
    for (int iEvent = 0; iEvent < ASURA_DIALOGUE_MAX_ACTIVE_EVENTS; ++iEvent) {
        if (Asura_Dialogue_System::s_apxActiveEvents[iEvent] != NULL && Asura_Dialogue_System::s_apxActiveEvents[iEvent]->IsReleased()) {
            ++iNumEvents;
        }
    }
    xStream << iNumEvents;

    for (int iEvent = 0; iEvent < ASURA_DIALOGUE_MAX_ACTIVE_EVENTS; ++iEvent) {
        if (Asura_Dialogue_System::s_apxActiveEvents[iEvent] != NULL && Asura_Dialogue_System::s_apxActiveEvents[iEvent]->IsReleased()) {
            Asura_Dialogue_System::s_apxActiveEvents[iEvent]->WriteToChunkStream(xStream);
        }
    }

    xStream.WriteChunk_End();
}

// match: 0x00C22F60
// Asura_Chunk_Dialogue_InGame::Create
void Asura_Chunk_Dialogue_InGame::Create(Asura_SaveBlock_Base *pxSaveBlock)
{
    Asura_Chunk_SaveBlock_Stream xStream(pxSaveBlock);
    Create(xStream);
}
