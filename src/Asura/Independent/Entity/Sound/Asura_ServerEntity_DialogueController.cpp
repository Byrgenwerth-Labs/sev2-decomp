#include "Entity/Sound/Asura_ServerEntity_DialogueController.h"
#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_Interrupt.h"
#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_ToggleLine.h"
#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_TriggerLine.h"
#include "Sound/Asura_Dialogue.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Core/Asura_Timers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/ASURA_ENTITY_EVENT.h"

const int iASURA_DIALOGUE_CONTROLLER_INVALID_LINE = -1;
const int iASURA_DIALOGUE_CONTROLLER_CHUNK_VERSION = 2;
// data: 0x01955374
const float fASURA_DIALOGUE_CONTROLLER_INVALID_TIME = -1.0f;
















// data: 0x01BA3438
Asura_Hashed_List<Asura_ServerEntity_DialogueController> Asura_ServerEntity_DialogueController::s_xList(5, false);







// match: 0x00E60AE0
// Asura_ServerEntity_DialogueController::Asura_ServerEntity_DialogueController
Asura_ServerEntity_DialogueController::Asura_ServerEntity_DialogueController(unsigned short usClassification)
    : Asura_ServerEntity_Activatable(usClassification, true)
{
    Constructor();
}
// match: 0x00E60BE0
// Asura_ServerEntity_DialogueController::Asura_ServerEntity_DialogueController
Asura_ServerEntity_DialogueController::Asura_ServerEntity_DialogueController(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Activatable(usClassification, uGuid)
{
    Constructor();
}
// match: 0x00E60C80
// Asura_ServerEntity_DialogueController::Constructor
void Asura_ServerEntity_DialogueController::Constructor()
{
    s_xList.AddToList(this, true);





    m_uEventHash = 0u;
    m_pxEvent = NULL;

    m_bDeactivateLinesOnUse = false;
    m_bUseRandomDelay = false;

    m_fMinRandomDelay = 0.0f;
    m_fMaxRandomDelay = 0.0f;

    m_xLines.Clear();
    m_xMappings.Clear();

    m_iLastPlayed = iASURA_DIALOGUE_CONTROLLER_INVALID_LINE;
    m_fDelayTimer = 0.0f;
    m_eState = STATE_NOT_PLAYING;

    m_piCDRandomList = NULL;
    m_iCDRandomListSize = 0;
    m_iLastCDRandomPlayed = -1;

    m_bShouldApplyPlayProbability = true;
    m_fLastPlayTime = fASURA_DIALOGUE_CONTROLLER_INVALID_TIME;
}
// match: 0x00E60DC0
Asura_Entity *Asura_ServerEntity_DialogueController::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_DialogueController(AsuraEntityClass_DialogueController, uGuid);
}
// match: 0x00E60E70
void Asura_ServerEntity_DialogueController::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_DialogueController *pxEntity = new Asura_ServerEntity_DialogueController(AsuraEntityClass_DialogueController, uGuid);
    if (pxEntity != NULL) {

        pxEntity->ReadFromChunkStream(xStream);
    }
}

// match: 0x00E60F40
Asura_ServerEntity_DialogueController::~Asura_ServerEntity_DialogueController()
{
    delete[] m_piCDRandomList;
    m_piCDRandomList = NULL;

    s_xList.RemoveFromList(this);
}

// match: 0x00E610D0
void Asura_ServerEntity_DialogueController::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);

    int iVersion = iASURA_DIALOGUE_CONTROLLER_CHUNK_VERSION;
    xStream << iVersion;

    xStream << m_bDeactivateLinesOnUse;
    xStream << m_bUseRandomDelay;
    xStream << m_fMinRandomDelay;
    xStream << m_fMaxRandomDelay;

    xStream << m_uEventHash;

    xStream << m_iLastPlayed;
    xStream << m_fDelayTimer;
    xStream << m_eState;

    unsigned int uNumLines = m_xLines.Size();
    xStream << uNumLines;
    for (unsigned int uLine = 0u; uLine < m_xLines.Size(); ++uLine) {

        m_xLines[uLine].WriteToChunkStream(xStream);
    }

    unsigned int uNumMappings = GetNumMappings();
    xStream << uNumMappings;

    for (unsigned int u = 0u; u < uNumMappings; ++u) {

        xStream << m_xMappings[u].m_uCharacterHashID;
        xStream << m_xMappings[u].m_uCharacterGuid;
    }

    xStream << m_bShouldApplyPlayProbability;
    if (m_fLastPlayTime != fASURA_DIALOGUE_CONTROLLER_INVALID_TIME) {

        xStream << m_fLastPlayTime - Asura_Timers::GetServerAbsoluteTime();
    }
    else {

        xStream << fASURA_DIALOGUE_CONTROLLER_INVALID_TIME;
    }
}

// match: 0x00E61440
void Asura_ServerEntity_DialogueController::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    if (m_piCDRandomList != NULL) {


        delete[] m_piCDRandomList;
        m_piCDRandomList = NULL;
    }

    m_piCDRandomList = NULL;
    m_iCDRandomListSize = 0;
    m_iLastCDRandomPlayed = -1;

    m_xLines.Clear();
    m_xMappings.Clear();

    Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);

    int iVersion;
    xStream >> iVersion;

    ASURA_ASSERT(iVersion <= iASURA_DIALOGUE_CONTROLLER_CHUNK_VERSION, "Unknown dialogue controller chunk, you probably need new code");

    xStream >> m_bDeactivateLinesOnUse;
    xStream >> m_bUseRandomDelay;
    xStream >> m_fMinRandomDelay;
    xStream >> m_fMaxRandomDelay;

    xStream >> m_uEventHash;

    xStream >> m_iLastPlayed;
    xStream >> m_fDelayTimer;

    int iEnum;
    xStream >> iEnum;
    m_eState = static_cast<CONTROLLER_STATE>(iEnum);

    unsigned int uNumLines;
    xStream >> uNumLines;
    m_xLines.SetSize(uNumLines);
    for (unsigned int uLine = 0u; uLine < uNumLines; ++uLine) {

        m_xLines[uLine].ReadFromChunkStream(xStream);
    }

    unsigned int uNumMappings;
    xStream >> uNumMappings;
    m_xMappings.SetSize(uNumMappings);
    for (unsigned int uMapping = 0u; uMapping < uNumMappings; ++uMapping) {

        xStream >> m_xMappings[uMapping].m_uCharacterHashID;
        xStream >> m_xMappings[uMapping].m_uCharacterGuid;
    }

    if (iVersion > 1) {

        xStream >> m_bShouldApplyPlayProbability;
        xStream >> m_fLastPlayTime;
        if (m_fLastPlayTime != fASURA_DIALOGUE_CONTROLLER_INVALID_TIME) {

            m_fLastPlayTime += Asura_Timers::GetServerAbsoluteTime();
        }
    }


    m_pxEvent = NULL;
    if (m_uEventHash != 0u) {

        m_pxEvent = Asura_Dialogue_System::FindEvent(m_uEventHash);
    }








    if (m_pxEvent != NULL) {


        ValidateLines();

        if (m_pxEvent->GetPlaybackType() == ASURA_DPT_CDPLAYERRANDOM) {


            BuildCDRandomList();








        }
    }
}

// match: 0x00E61A40
unsigned int Asura_ServerEntity_DialogueController::GetNumMappings() const
{
    if (m_pxEvent == NULL) {

        return 0u;
    }
    return m_xMappings.Size();
}

// match: 0x00E61AB0
void Asura_ServerEntity_DialogueController::OnTrigger()
{
    if (m_pxEvent == NULL) {

        return;
    }


    if (m_bShouldApplyPlayProbability) {

        if (Asura_Random::GetInt(1, 100) > m_pxEvent->GetPlayProbability()) {

            return;
        }
    }
    m_bShouldApplyPlayProbability = false;



    if (m_fLastPlayTime != fASURA_DIALOGUE_CONTROLLER_INVALID_TIME && Asura_Timers::GetServerAbsoluteTime() - m_fLastPlayTime < m_pxEvent->GetReplayDelayTime()) {

        return;
    }

    Asura_ServerEntity_Activatable::OnTrigger();

    if (m_eState == STATE_PLAYING || m_eState == STATE_WAITING_TO_PLAY) {

        ASURA_ASSERTF(false, "Dialogue controller with guid %u is already playing, why are you triggering it?", GetGuid());
        return;
    }


    PlayNextLine();
}

// match: 0x00E61CF0
bool Asura_ServerEntity_DialogueController::IsTriggered()
{
    return m_eState != STATE_NOT_PLAYING;
}

// match: 0x00E61D40
bool Asura_ServerEntity_DialogueController::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) {

        return true;
    }

    if (pxMessage != NULL) {

        switch (pxMessage->GetMsgID()) {

        case ASURA_MSG_NOTIFYFINISHED: {


            const Asura_Message_Dialogue_NotifyFinished *pxData = static_cast<const Asura_Message_Dialogue_NotifyFinished *>(pxMessage->GetData());

            if (pxData->m_iMessageData != 0) {




                m_eState = STATE_NOT_PLAYING;
                int iLineIndex = pxData->m_iMessageData - 1;
                if (iLineIndex >= 0 && iLineIndex < static_cast<int>(m_xLines.Size())) {

                    m_xLines[iLineIndex].m_xEndMsgBlock.SendMessages(GetGuid(), 0.0f);
                }
                else {

                    ASURA_ASSERT(0, "Invalid line index recieved from notify finished message");
                }
            }
            else {

                ASURA_ASSERT(m_iLastPlayed != iASURA_DIALOGUE_CONTROLLER_INVALID_LINE, "Last played line not set");

                if (m_iLastPlayed != iASURA_DIALOGUE_CONTROLLER_INVALID_LINE) {

                    m_xLines[m_iLastPlayed].m_xEndMsgBlock.SendMessages(GetGuid(), 0.0f);
                }


                CheckSendFinalMessages();

                m_fLastPlayTime = Asura_Timers::GetServerAbsoluteTime();


                if (m_eState != STATE_NOT_PLAYING) {

                    if (m_iLastPlayed == iASURA_DIALOGUE_CONTROLLER_INVALID_LINE || !m_xLines[m_iLastPlayed].m_bPlayNext) {


                        m_eState = STATE_NOT_PLAYING;
                    }
                    else {


                        if (m_xLines[m_iLastPlayed].m_fDelay != 0.0f) {

                            m_fDelayTimer = m_xLines[m_iLastPlayed].m_fDelay;
                            m_eState = STATE_WAITING_TO_PLAY;


                            SetNeverUpdates(false);
                        }
                        else if (m_bUseRandomDelay) {


                            m_fDelayTimer = Asura_Random::GetFloat(m_fMinRandomDelay, m_fMaxRandomDelay);
                            m_eState = STATE_WAITING_TO_PLAY;


                            SetNeverUpdates(false);
                        }
                        else {

                            PlayNextLine();
                        }
                    }
                }
            }
            return true;
        }


        case ASURA_MSG_DIALOGUE_CONTROLLER_TOGGLE_LINE: {
            const Asura_Message_Dialogue_ToggleLine *pxData = static_cast<const Asura_Message_Dialogue_ToggleLine *>(pxMessage->GetData());


            for (int iLine = 0; iLine < static_cast<int>(m_xLines.Size()); ++iLine) {

                if (m_xLines[iLine].m_uDialogueLine == pxData->GetLineID() || pxData->GetLineID() == 0u) {

                    m_xLines[iLine].m_bActive = pxData->GetEnabled();
                }
            }
            return true;
        }

        case ASURA_MSG_DIALOGUE_CONTROLLER_INTERRUPT: {

            const Asura_Message_Dialogue_Interrupt *pxData = static_cast<const Asura_Message_Dialogue_Interrupt *>(pxMessage->GetData());

            if (pxData->GetImmediate() && m_eState == STATE_PLAYING) {


                Asura_Message *pxStopLineMessage = Asura_Network::CreateMessage(ASURA_MSG_DIALOGUE_STOPLINE_CONTROLLER, sizeof(Asura_Msg_Dialogue_StopLine_Controller), 0, NULL);

                if (pxStopLineMessage != NULL) {

                    Asura_Msg_Dialogue_StopLine_Controller *pxStopLineData = static_cast<Asura_Msg_Dialogue_StopLine_Controller *>(pxStopLineMessage->GetData());
                    ASURA_ASSERT(m_iLastPlayed != iASURA_DIALOGUE_CONTROLLER_INVALID_LINE, "Last played line not set");
                    if (m_iLastPlayed != iASURA_DIALOGUE_CONTROLLER_INVALID_LINE) {

                        pxStopLineData->m_uLineID = m_xLines[m_iLastPlayed].m_uDialogueLine;
                    }




                    pxStopLineData->m_uHandlerID = 0u;


                    pxStopLineMessage->To = 8u;
                    pxStopLineMessage->From = GetGuid();

                    Asura_Network::Send(pxStopLineMessage, true, true);
                }
            }

            m_eState = STATE_NOT_PLAYING;

            return true;
        }

        case ASURA_MSG_DIALOGUE_CONTROLLER_TRIGGER_LINE:

            if (IsActive()) {

                const Asura_Message_Dialogue_TriggerLine *pxData = static_cast<const Asura_Message_Dialogue_TriggerLine *>(pxMessage->GetData());


                for (int iLine = 0; iLine < static_cast<int>(m_xLines.Size()); ++iLine) {

                    if (m_xLines[iLine].m_uDialogueLine == pxData->GetLineID()) {

                        PlayLine(iLine, true);
                        break;
                    }
                }
            }
            return true;
        }
    }


    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}

// match: 0x00E624F0
void Asura_ServerEntity_DialogueController::PlayNextLine()
{
    const int iLine = GetNextLineToPlay();

    if (iLine == iASURA_DIALOGUE_CONTROLLER_INVALID_LINE) {



        m_eState = STATE_NOT_PLAYING;
    }
    else {

        ASURA_ASSERT(m_xLines[ iLine ].m_bActive && m_xLines[ iLine ].m_bIsValid, "GetNextLineToPlay returned an invalid line");

        PlayLine(iLine, false);
    }
}

// match: 0x00E62630
void Asura_ServerEntity_DialogueController::PlayLine(const int iLineIndex, bool bPlaySingleLine)
{
    ASURA_ASSERT(( static_cast<int>( m_xLines.Size() ) > iLineIndex ) && ( iLineIndex >= 0 ), "Invalid line index");

    if (!m_xLines[iLineIndex].m_bIsValid) {

        if (!bPlaySingleLine) m_eState = STATE_NOT_PLAYING;
        return;
    }

    if (!m_xLines[iLineIndex].m_bActive) {

        if (!bPlaySingleLine) m_eState = STATE_NOT_PLAYING;
        return;
    }


    unsigned int uCharacter = ASURA_GUID_UNREGISTERED;

    const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(m_xLines[iLineIndex].m_uDialogueLine);

    ASURA_ASSERTF(pxLine, "Failed to find line with hash %u", m_xLines[iLineIndex].m_uDialogueLine);

    if (pxLine == NULL) {

        if (!bPlaySingleLine) m_eState = STATE_NOT_PLAYING;
        return;
    }

    for (unsigned int uMapping = 0u; uMapping < m_xMappings.Size(); ++uMapping) {

        if (m_xMappings[uMapping].m_uCharacterHashID == pxLine->GetCharacter()) {

            uCharacter = m_xMappings[uMapping].m_uCharacterGuid;
            break;
        }
    }


    m_xLines[iLineIndex].m_xStartMsgBlock.SendMessages(GetGuid(), 0.0f);



    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_DIALOGUE_PLAYLINE_CONTROLLER, sizeof(Asura_Msg_Dialogue_PlayLine_Controller), 0, NULL);

    if (pxMsg != NULL) {

        Asura_Msg_Dialogue_PlayLine_Controller *pxData = static_cast<Asura_Msg_Dialogue_PlayLine_Controller *>(pxMsg->GetData());

        pxData->m_uLineID = m_xLines[iLineIndex].m_uDialogueLine;
        pxData->m_uSpeaker = uCharacter;



        pxData->m_uHandlerID = 0u;

        if (bPlaySingleLine) {

            pxData->m_iNotifyFinishedMessageData = iLineIndex + 1;
        }
        else {

            pxData->m_iNotifyFinishedMessageData = 0;
        }
        pxData->m_ucPriority = (m_pxEvent != NULL) ? m_pxEvent->GetPriority() : 100;
        pxData->m_uTemplate = (m_pxEvent != NULL) ? m_pxEvent->GetEventTemplateHash() : 0u;

        pxMsg->To = 8u;
        pxMsg->From = GetGuid();
    }

    if (m_bDeactivateLinesOnUse) {

        m_xLines[iLineIndex].m_bActive = false;
    }

    m_iLastPlayed = iLineIndex;

    m_eState = STATE_PLAYING;



    if (pxMsg != NULL) {

        Asura_Network::Send(pxMsg, true, true);
    }
}


// match: 0x00E62B20
// Asura_ServerEntity_DialogueController::GetNextLineToPlay
int Asura_ServerEntity_DialogueController::GetNextLineToPlay()
{


    if (m_pxEvent == NULL) {

        return 1;
    }

    ASURA_DIALOGUE_PLAYBACK_TYPE ePlayType = m_pxEvent->GetPlaybackType();

    switch (ePlayType) {

    case ASURA_DPT_ALLSEQUENTIAL: {


        bool bPlayedFinalLine = false;

        int iLastLine = m_xLines.Size();

        while (iLastLine != 0) {

            --iLastLine;

            if (m_xLines[iLastLine].m_bIsValid && m_xLines[iLastLine].m_bActive) {

                if (m_iLastPlayed == iLastLine) {

                    bPlayedFinalLine = true;
                }
                break;
            }
        }

        if (!bPlayedFinalLine) {

            const int iNextLine = (m_iLastPlayed == iASURA_DIALOGUE_CONTROLLER_INVALID_LINE) ? 0 : (m_iLastPlayed + 1);


            for (unsigned int uLine = iNextLine; uLine < m_xLines.Size(); ++uLine) {

                if (m_xLines[uLine].m_bIsValid && m_xLines[uLine].m_bActive) {

                    if (uLine == m_xLines.Size() - 1) {



                        m_xLines[uLine].m_bPlayNext = true;

                    }
                    return uLine;
                }
            }
        }


        m_iLastPlayed = iASURA_DIALOGUE_CONTROLLER_INVALID_LINE;
        return iASURA_DIALOGUE_CONTROLLER_INVALID_LINE;
    }

    case ASURA_DPT_ONEBYONE: {

        const int iNextLine = (m_iLastPlayed == iASURA_DIALOGUE_CONTROLLER_INVALID_LINE) ? 0 : (m_iLastPlayed + 1) % m_xLines.Size();


        const unsigned int uLineCheckStart = iNextLine;
        unsigned int uCheckLine = uLineCheckStart;

        while (!(m_xLines[uCheckLine].m_bIsValid && m_xLines[uCheckLine].m_bActive)) {

            uCheckLine = (uCheckLine + 1) % m_xLines.Size();

            if (uCheckLine == uLineCheckStart) {


                return iASURA_DIALOGUE_CONTROLLER_INVALID_LINE;
            }
        }

        return uCheckLine;
    }

    case ASURA_DPT_RANDOM: {




        int iArraySize = 0;
        for (unsigned int uLine = 0u; uLine < m_xLines.Size(); ++uLine) {

            if (m_xLines[uLine].m_bIsValid && m_xLines[uLine].m_bActive) {


                iArraySize = m_xLines[uLine].m_ucWeight + iArraySize;
            }
        }

        if (iArraySize == 0) {

            return iASURA_DIALOGUE_CONTROLLER_INVALID_LINE;
        }


        int *piRandomArray = new int[iArraySize];

        int iCurrentElement = 0;
        for (unsigned int uLine = 0u; uLine < m_xLines.Size(); ++uLine) {

            if (m_xLines[uLine].m_bIsValid && m_xLines[uLine].m_bActive) {

                for (int iEntry = 0; iEntry < m_xLines[uLine].m_ucWeight; ++iEntry) {

                    piRandomArray[iCurrentElement] = uLine;
                    ++iCurrentElement;
                }
            }
        }


        const int iLine = piRandomArray[Asura_Random::GetInt(0, iArraySize - 1)];

        delete[] piRandomArray;
        piRandomArray = NULL;

        return iLine;
    }

    case ASURA_DPT_CDPLAYERRANDOM: {

        if (m_iLastCDRandomPlayed == m_iCDRandomListSize) {

            return iASURA_DIALOGUE_CONTROLLER_INVALID_LINE;
        }


        do {

            ++m_iLastCDRandomPlayed;

            if (m_iLastCDRandomPlayed == m_iCDRandomListSize) {

                return iASURA_DIALOGUE_CONTROLLER_INVALID_LINE;
            }


        } while (!m_xLines[m_piCDRandomList[m_iLastCDRandomPlayed]].m_bActive || !m_xLines[m_piCDRandomList[m_iLastCDRandomPlayed]].m_bIsValid);

        return m_piCDRandomList[m_iLastCDRandomPlayed];
    }
    }

    ASURA_ASSERT(false, "Unexpected code path");
    return iASURA_DIALOGUE_CONTROLLER_INVALID_LINE;
}

// match: 0x00E631A0
void Asura_ServerEntity_DialogueController::BuildCDRandomList()
{
    if (m_piCDRandomList != NULL) {

        delete[] m_piCDRandomList;
        m_piCDRandomList = NULL;
    }


    m_iCDRandomListSize = 0;

    for (unsigned int uLine = 0u; uLine < m_xLines.Size(); ++uLine) {

        if (m_xLines[uLine].m_bIsValid && m_xLines[uLine].m_bActive) {

            ++m_iCDRandomListSize;
        }
    }


    m_piCDRandomList = new int[m_iCDRandomListSize];
    int i = m_iCDRandomListSize;
    while (i != 0) {

        m_piCDRandomList[i - 1] = i - 1;
        --i;
    }


    for (int iEntry = 0; iEntry < m_iCDRandomListSize; ++iEntry) {

        const int iSwap = Asura_Random::GetInt(0, m_iCDRandomListSize - 1);

        if (iSwap != iEntry) {

            const int iTemp = m_piCDRandomList[iSwap];
            m_piCDRandomList[iSwap] = m_piCDRandomList[iEntry];
            m_piCDRandomList[iEntry] = iTemp;
        }
    }

    m_iLastCDRandomPlayed = -1;
}

// match: 0x00E633D0
void Asura_ServerEntity_DialogueController::Update()
{
    Asura_Entity::Update();

    if (m_eState == STATE_WAITING_TO_PLAY) {

        m_fDelayTimer -= Asura_Timers::GetGameTimeSlice();

        if (m_fDelayTimer < 0.0f) {

            m_fDelayTimer = 0.0f;


            PlayNextLine();
        }
    }

    if (m_eState != STATE_WAITING_TO_PLAY) {


        SetNeverUpdates(true);
    }
}

// match: 0x00E634A0
void Asura_ServerEntity_DialogueController::ValidateLines()
{
    if (m_pxEvent == NULL) {

        return;
    }

    for (int iLine = 0; iLine < static_cast<int>(m_xLines.Size()); ++iLine) {


        bool bFound = false;

        const unsigned int uNumItems = m_pxEvent->GetNumEventLines();

        for (unsigned int uItem = 0u; uItem < uNumItems; ++uItem) {

            const Asura_Dialogue_EventLine *pxEventLine = m_pxEvent->GetEventLinePointerByIndex(uItem);
            if (pxEventLine != NULL) {

                const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(pxEventLine->GetLineHash());
                if (pxLine != NULL && pxLine->GetHashID() == m_xLines[iLine].m_uDialogueLine) {

                    bFound = true;
                    break;
                }
            }
        }
        m_xLines[iLine].m_bIsValid = bFound;
    }
}

// match: 0x00E63630
void Asura_ServerEntity_DialogueController::CheckSendFinalMessages()
{

    for (unsigned int uLine = 0u; uLine < m_xLines.Size(); ++uLine) {

        if (m_xLines[uLine].m_bIsValid && m_xLines[uLine].m_bActive) {


            return;
        }
    }


    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONFINISHED);
}
