#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Dialogue.h"
#include "Sound/Asura_Dialogue_FlowGraph.h"
#include "Sound/Asura_Dialogue_Playback.h"
#include "Sound/Asura_Audio_Debug.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Handle.h"
#include "Core/Asura_Maths.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Sound/Asura_ServerEntity_DialogueController.h"
#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_PlayLine.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Render.h"
#include "Interface/Asura_CommandConsole.h"
#include "Blackboard/Asura_Blackboard_System.h"

// data: 0x01BE91A4
Asura_Dialogue_ActiveEvent *Asura_Dialogue_System::s_apxActiveEvents[4];
// data: 0x01BE918C
Asura_Dialogue_ActiveLine *Asura_Dialogue_System::s_apxActiveLines[6];
// data: 0x01BE91B8
const Asura_Dialogue_Line *Asura_Dialogue_System::s_pxCurrentDialogueLine = NULL;
// data: 0x01A3021C
unsigned int Asura_Dialogue_System::s_uSpeakerGuid = 999u;
// data: 0x01BE9188
float Asura_Dialogue_System::s_fSubtitleDuration = 0.0f;
// data: 0x01BE9184
float Asura_Dialogue_System::s_fSubtitleTimer = 0.0f;
// data: 0x01BE9180
int Asura_Dialogue_System::s_iSubtitleLength = 0;
// data: 0x01BE91C0
wchar_t Asura_Dialogue_System::s_wszSubtitleLine[512];
// data: 0x01BE917C
bool Asura_Dialogue_System::s_bSplitSubtitle = false;
// data: 0x01A30220
bool Asura_Dialogue_System::s_bShowSubtitles = true;
// data: 0x01BE91BC
bool Asura_Dialogue_System::s_bSubtitleDurationBasedOnText = false;
// data: 0x01BE95C0
void (__cdecl *Asura_Dialogue_System::s_pfnProjectRenderSubtitles)(const wchar_t *) = NULL;
// data: 0x01BE95C4
void (__cdecl *Asura_Dialogue_System::s_pfnProjectTriggerAnimation)(unsigned int, unsigned int) = NULL;
// data: 0x01BE95C8
void (__cdecl *Asura_Dialogue_System::s_pfnProjectPostSetCurrentDialogueLine)(const Asura_Dialogue_Line *, unsigned int) = NULL;
// data: 0x01BE95CC
void (__cdecl *Asura_Dialogue_System::s_pfnProjectPostRemoveCurrentDialogueLine)(const Asura_Dialogue_Line *) = NULL;
// data: 0x01BE95D0
bool (__cdecl *Asura_Dialogue_System::s_pfnProjectPlayEvent)(const Asura_Dialogue_Event *, const Asura_Dialogue_CharacterMappingList *, unsigned int) = NULL;
// data: 0x01BE95D4
int (__cdecl *Asura_Dialogue_System::s_pfnProjectVoiceCreateEvent)(const Asura_Dialogue_Line &, unsigned int, float) = NULL;
// data: 0x01BE95D8
void (__cdecl *Asura_Dialogue_System::s_pfnProjectGetTemplate)(const Asura_Dialogue_Line *, unsigned int, unsigned int &) = NULL;
// data: 0x01BE91B4
void (__cdecl *Asura_Dialogue_System::s_pfnProjectGetGuid)(const unsigned int, unsigned int &) = NULL;

// data: 0x01BE95EC
Asura_Collection_LinkedList<Asura_Message *> Asura_Dialogue_System::s_xMessageQueue; // dynamic initializer 0x018C9670
































// match: 0x0119A800
void InvalidateHandlePointer(int *piHandle)
{
    if (piHandle != NULL) {

        *piHandle = -1;
    }
}

// match: 0x01199C50
// Asura_Dialogue_System::Initialise
void Asura_Dialogue_System::Initialise()
{




    Asura_Mem::Set(&Asura_Dialogue_System::s_apxActiveEvents, 0, 16u);
    Asura_Mem::Set(&Asura_Dialogue_System::s_apxActiveLines, 0, 24u);

    Asura_Dialogue_System::s_wszSubtitleLine[0] = 0;















}
// match: 0x01199CD0
// Asura_Dialogue_System::Reset
void Asura_Dialogue_System::Reset()
{
    Asura_Dialogue_Storage::Reset();
    Asura_Dialogue_System::StopAll(true);
    Asura_Dialogue_System::s_wszSubtitleLine[0] = 0;
}
// match: 0x01199D30
// Asura_Dialogue_System::Shutdown
void Asura_Dialogue_System::Shutdown()
{
    Asura_Dialogue_System::StopAll(true);



    Asura_Dialogue_Storage::Shutdown();

    Asura_Dialogue_System::s_wszSubtitleLine[0] = 0;









































}


// match: 0x01199D90
// Asura_Dialogue_System::Update
void Asura_Dialogue_System::Update()
{
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
        if (pxActiveEvent != NULL) {
            pxActiveEvent->Update();
            if (pxActiveEvent->IsCompleted()) {
                if (pxActiveEvent->IsReleased()) {
                    Asura_Dialogue_System::StopEvent(pxActiveEvent);
                }
            }
        }
    }
    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
        if (pxActiveLine != NULL) {
            pxActiveLine->Update();

            if (!pxActiveLine->IsPlaying()) {
                if (pxActiveLine->IsReleased()) {
                    Asura_Dialogue_System::StopLine(pxActiveLine, ASURA_DIALOGUE_COMPLETION_FINISHED);
                }
            }
        }
    }


    while (!Asura_Dialogue_System::s_xMessageQueue.IsEmpty()) {

        Asura_Message *pxMessage = *Asura_Dialogue_System::s_xMessageQueue.GetFront();
        Asura_Network::Send(pxMessage, true, true);
        Asura_Dialogue_System::s_xMessageQueue.PopFront();
    }
}











// match: 0x01199F20
// Asura_Dialogue_System::IsGuidCurrentlyPlayingDialogue
bool Asura_Dialogue_System::IsGuidCurrentlyPlayingDialogue(unsigned int uGuid)
{
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
        if (pxActiveEvent != NULL) {
            if (pxActiveEvent->IsGuidSpeaking(uGuid)) {
                return true;
            }
        }
    }
    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
        if (pxActiveLine != NULL) {
            if (pxActiveLine->IsGuidSpeaking(uGuid)) {
                return true;
            }
        }
    }
    return false;
}







// match: 0x0119A020
// Asura_Dialogue_System::StopByGuid
void Asura_Dialogue_System::StopByGuid(unsigned int uGuid)
{
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
        if (pxActiveEvent != NULL) {
            if (pxActiveEvent->IsGuidSpeaking(uGuid)) {
                Asura_Dialogue_System::StopEvent(pxActiveEvent);
            }
        }
    }
    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
        if (pxActiveLine != NULL) {
            if (pxActiveLine->IsGuidSpeaking(uGuid)) {
                Asura_Dialogue_System::StopLine(pxActiveLine, ASURA_DIALOGUE_COMPLETION_FINISHED);
            }
        }
    }
}







// match: 0x0119A130
// Asura_Dialogue_System::FindEvent
const Asura_Dialogue_Event *Asura_Dialogue_System::FindEvent(unsigned int uHashID)
{
    const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(uHashID);

    ASURA_ASSERTF(pxEvent, "Dialogue event not found - Hash 0x%08X", uHashID);
    return pxEvent;
}






// match: 0x0119A200
// Asura_Dialogue_System::PlayEvent
void Asura_Dialogue_System::PlayEvent(const Asura_Dialogue_Event *pxEvent, unsigned int uGuid, int *piHandleOut)
{
    Asura_Dialogue_System::PlayEvent(pxEvent, NULL, uGuid, NULL, piHandleOut, 999u, 0u);
} // pdbx: the closing brace's line entry is line 321


// match: 0x0119A270
// Asura_Dialogue_System::PlayEvent
void Asura_Dialogue_System::PlayEvent(const Asura_Dialogue_Event *pxEvent, const Asura_Dialogue_CharacterMappingList *pxMappings, int *piHandleOut)
{
    Asura_Dialogue_System::PlayEvent(pxEvent, pxMappings, 999u, NULL, piHandleOut, 999u, 0u);
} // pdbx: the closing brace's line entry is line 328


// match: 0x0119A2E0
// Asura_Dialogue_System::PlayEvent
void Asura_Dialogue_System::PlayEvent(const Asura_Dialogue_Event *pxEvent, const Asura_Vector_3 &xPosition, unsigned int uGuid, int *piHandleOut)
{
    Asura_Dialogue_System::PlayEvent(pxEvent, NULL, uGuid, &xPosition, piHandleOut, 999u, 0u);
} // pdbx: the closing brace's line entry is line 337







// match: 0x0119A350
// Asura_Dialogue_System::PlayEvent
void Asura_Dialogue_System::PlayEvent(const Asura_Dialogue_Event *pxEvent, const Asura_Dialogue_CharacterMappingList *pxMappings, unsigned int uSpeakerGuid, const Asura_Vector_3 *pxPosition, int *piHandleOut, unsigned int uInstanceGuid, unsigned int uInstanceHandlerID)
{



    if (piHandleOut != NULL) {
        ASURA_ASSERT(*piHandleOut == ASURA_INVALID_HANDLE, "handle is already set, possible leak");
    }

    ASURA_ASSERT(pxEvent, "no event specified");
    if (pxEvent == NULL || !pxEvent->CheckReplayDelayTime() || !pxEvent->CheckPlayProbability()) {
        InvalidateHandlePointer(piHandleOut);
        Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(uInstanceGuid, 0, ASURA_DIALOGUE_COMPLETION_FINISHED);
        return;
    }
    if (!pxEvent->GetNumEventLines()) {




        ASURA_ASSERTF(false, "No entries in event '%s'", pxEvent->GetName());
        InvalidateHandlePointer(piHandleOut);
        Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(uInstanceGuid, 0, ASURA_DIALOGUE_COMPLETION_ERROR);
        return;
    }
    if (Asura_Dialogue_System::s_pfnProjectGetGuid != NULL) {
        if (pxMappings != NULL) {
            Asura_Dialogue_CharacterMappingList xCharmap(pxMappings);
            for (unsigned int uMapping = 0u; uMapping < xCharmap.m_xMappings.Size(); uMapping = uMapping + 1) {
                Asura_Dialogue_System::s_pfnProjectGetGuid(xCharmap.m_xMappings[uMapping].m_uCharacterHashID, xCharmap.m_xMappings[uMapping].m_uCharacterGuid);
            }
            pxMappings = &xCharmap;
        } else {
            Asura_Dialogue_System::s_pfnProjectGetGuid(0u, uSpeakerGuid);
        }
    }
    if (!Asura_Dialogue_System::PriorityCheckOk(pxEvent, uSpeakerGuid, pxMappings)) {

        InvalidateHandlePointer(piHandleOut);
        Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(uInstanceGuid, 0, ASURA_DIALOGUE_COMPLETION_CANNOT_START);
        return;
    }



    if (Asura_Dialogue_System::s_pfnProjectPlayEvent != NULL) {
        if (!Asura_Dialogue_System::s_pfnProjectPlayEvent(pxEvent, pxMappings, uSpeakerGuid)) {
            InvalidateHandlePointer(piHandleOut);
            Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(uInstanceGuid, 0, ASURA_DIALOGUE_COMPLETION_FINISHED);
            return;
        }
    }
    Asura_Dialogue_ActiveEvent *pxActiveEvent = Asura_Dialogue_System::AllocateNewActiveEvent();
    if (pxActiveEvent == NULL) {
        InvalidateHandlePointer(piHandleOut);
        Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(uInstanceGuid, 0, ASURA_DIALOGUE_COMPLETION_ERROR);
        return;
    }

    unsigned int *puSpeakerGuid = (uSpeakerGuid == 999u) ? NULL : &uSpeakerGuid;
    pxActiveEvent->Play(pxEvent->GetHashID(), pxMappings, puSpeakerGuid, pxPosition);
    if (piHandleOut == NULL) {

        pxActiveEvent->Release();

    } else {

        *piHandleOut = pxActiveEvent->GetHandle();
    }

    pxEvent->UpdateLastPlayedTime();
}






















































































// match: 0x0119A850
// Asura_Dialogue_System::PlayLine
void Asura_Dialogue_System::PlayLine(const Asura_Dialogue_Line *pxLine, unsigned int uSpeakerGuid, int *piHandleOut, unsigned int uInstance, int iNotifyFinishedMessageData, unsigned char ucPriority, const unsigned int uTemplateOverride)
{


    if (piHandleOut != NULL) {
        ASURA_ASSERT(*piHandleOut == ASURA_INVALID_HANDLE, "Handle is already set, possible leak");
    }

    ASURA_ASSERT(pxLine, "No line specified");
    if (pxLine == NULL) {

        InvalidateHandlePointer(piHandleOut);
        Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(uInstance, iNotifyFinishedMessageData, ASURA_DIALOGUE_COMPLETION_ERROR);
        return;
    }

    if (Asura_Dialogue_System::s_pfnProjectGetGuid != NULL) {
        Asura_Dialogue_System::s_pfnProjectGetGuid(pxLine->GetCharacter(), uSpeakerGuid);
    }

    if (!Asura_Dialogue_System::PriorityCheckOk(pxLine, uSpeakerGuid, ucPriority)) {

        InvalidateHandlePointer(piHandleOut);
        Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(uInstance, iNotifyFinishedMessageData, ASURA_DIALOGUE_COMPLETION_CANNOT_START);
        return;
    }

    Asura_Dialogue_ActiveLine *pxActiveLine = Asura_Dialogue_System::AllocateNewActiveLine();
    if (pxActiveLine == NULL) {

        InvalidateHandlePointer(piHandleOut);
        Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(uInstance, 0, ASURA_DIALOGUE_COMPLETION_ERROR);
        return;
    }
    unsigned int uEventTemplate = (uTemplateOverride == 0u) ? 0x5C13D641u : uTemplateOverride;
    if (Asura_Dialogue_System::s_pfnProjectGetTemplate != NULL) {
        Asura_Dialogue_System::s_pfnProjectGetTemplate(pxLine, uSpeakerGuid, uEventTemplate);
    }
    pxActiveLine->Play(pxLine->GetHashID(), uSpeakerGuid, uEventTemplate);
    pxActiveLine->SetGuidForNotifiction(uInstance, iNotifyFinishedMessageData);
    pxActiveLine->SetPriority(ucPriority);
    if (piHandleOut == NULL) {
        pxActiveLine->Release();
    } else {
        *piHandleOut = pxActiveLine->GetHandle();
    }
}















































// match: 0x0119AB50
// Asura_Dialogue_System::PriorityCheckOk
bool Asura_Dialogue_System::PriorityCheckOk(const Asura_Dialogue_Event *pxEvent, const unsigned int uSpeakerGuid, const Asura_Dialogue_CharacterMappingList *pxMappings)
{
    bool bSharesGUID = false;
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
        if (pxActiveEvent == NULL) {
            continue;
        }
        const Asura_Dialogue_CharacterMappingList *pxCurrentPlaybackMappings = pxActiveEvent->GetCharacterMappings();
        unsigned int uEventSpeaker = pxActiveEvent->GetSpeaker();
        if (pxMappings != NULL) {
            if (pxCurrentPlaybackMappings != NULL) {
                if (pxCurrentPlaybackMappings->SharesGUID(pxMappings)) {
                    bSharesGUID = true;
                }
            } else {

                if (uEventSpeaker != 999u) {
                    if (pxMappings->UsesGUID(uEventSpeaker)) {
                        bSharesGUID = true;
                    }
                }
            }
        } else {

            if (pxCurrentPlaybackMappings != NULL) {

                if (pxCurrentPlaybackMappings->UsesGUID(uSpeakerGuid)) {

                    bSharesGUID = true;
                }

            } else {

                if (uEventSpeaker == uSpeakerGuid) {

                    bSharesGUID = true;
                }
            }
        }

        if (bSharesGUID) {

            const Asura_Dialogue_Event *pxPlayingEvent = Asura_Dialogue_Storage::FindEvent(pxActiveEvent->GetEventHash());
            if (pxPlayingEvent != NULL) {

                if (pxPlayingEvent->GetPriority() > pxEvent->GetPriority()) {


                    return false;

                } else {



                    Asura_Dialogue_System::StopEvent(pxActiveEvent);
                    return true;
                }
            }
        }
    }




    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
        if (pxActiveLine == NULL) {

            continue;
        }

        if (pxMappings != NULL) {

            if (pxMappings->UsesGUID(pxActiveLine->GetSpeaker())) {

                bSharesGUID = true;
            }

        } else {

            if (pxActiveLine->GetSpeaker() == uSpeakerGuid) {

                bSharesGUID = true;
            }
        }

        if (bSharesGUID) {

            if (pxActiveLine->GetPriority() > pxEvent->GetPriority()) {


                return false;

            } else {


                Asura_Dialogue_System::StopLine(pxActiveLine, ASURA_DIALOGUE_COMPLETION_INTERRUPTED);
                return true;
            }
        }
    }


    return true;
}













// match: 0x0119ADE0
// Asura_Dialogue_System::PriorityCheckOk
bool Asura_Dialogue_System::PriorityCheckOk(const Asura_Dialogue_Line *pxLine, const unsigned int uSpeakerGuid, const unsigned char ucPriority)
{
    bool bSharesGUID = false;
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
        if (pxActiveEvent == NULL) {
            continue;
        }
        const Asura_Dialogue_CharacterMappingList *pxCurrentPlaybackMappings = pxActiveEvent->GetCharacterMappings();
        unsigned int uEventSpeaker = pxActiveEvent->GetSpeaker();
        if (pxCurrentPlaybackMappings != NULL) {
            if (pxCurrentPlaybackMappings->UsesGUID(uSpeakerGuid)) {
                bSharesGUID = true;
            }
        } else {
            if (uEventSpeaker != 999u && uSpeakerGuid == uEventSpeaker) {
                bSharesGUID = true;
            }
        }
        if (bSharesGUID) {
            const Asura_Dialogue_Event *pxPlayingEvent = Asura_Dialogue_Storage::FindEvent(pxActiveEvent->GetEventHash());
            if (pxPlayingEvent != NULL) {

                if (pxPlayingEvent->GetPriority() > ucPriority) {


                    return false;

                } else {


                    Asura_Dialogue_System::StopEvent(pxActiveEvent);
                    return true;
                }
            }
        }
    }


    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
        if (pxActiveLine != NULL) {
            if (pxActiveLine->GetSpeaker() == uSpeakerGuid) {
                if (pxActiveLine->GetPriority() > ucPriority) {


                    return false;

                } else {



                    Asura_Dialogue_System::StopLine(pxActiveLine, ASURA_DIALOGUE_COMPLETION_INTERRUPTED);
                    return true;
                }
            }
        }
    }
    return true;
}













// match: 0x0119AFC0
// Asura_Dialogue_System::Stop
void Asura_Dialogue_System::Stop(int &iHandleRef)
{
    if (iHandleRef == -1) {
        return;
    }
    if (Asura_Dialogue_System::IsActiveEventHandle(iHandleRef)) {
        for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
            Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
            if (pxActiveEvent != NULL && pxActiveEvent->GetHandle() == iHandleRef) {
                Asura_Dialogue_System::StopEvent(pxActiveEvent);
                break;
            }
        }
    } else {








        ASURA_ASSERT(IsActiveLineHandle( iHandleRef ), "Invalid handle passed to dialogue system stop");
        for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
            Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
            if (pxActiveLine != NULL && pxActiveLine->GetHandle() == iHandleRef) {
                Asura_Dialogue_System::StopLine(pxActiveLine, ASURA_DIALOGUE_COMPLETION_FINISHED);
                break;
            }
        }
    }
    iHandleRef = -1;
}





// match: 0x0119B170
// Asura_Dialogue_System::FinishedWithHandle
void Asura_Dialogue_System::FinishedWithHandle(int &iHandleRef)
{
    if (iHandleRef == -1) {
        return;
    }
    if (Asura_Dialogue_System::IsActiveEventHandle(iHandleRef)) {

        for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
            Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
            if (pxActiveEvent != NULL && pxActiveEvent->GetHandle() == iHandleRef) {
                pxActiveEvent->Release();
                break;
            }
        }
    } else {









        ASURA_ASSERT(IsActiveLineHandle( iHandleRef ), "Invalid handle passed to dialogue system stop");

        for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
            Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
            if (pxActiveLine != NULL && pxActiveLine->GetHandle() == iHandleRef) {
                pxActiveLine->Release();
                break;
            }
        }
    }
    iHandleRef = -1;
}




// match: 0x0119B320
// Asura_Dialogue_System::IsPlaying
bool Asura_Dialogue_System::IsPlaying(int iHandle)
{
    if (iHandle == -1) {
        return false;
    }
    if (Asura_Dialogue_System::IsActiveEventHandle(iHandle)) {
        for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
            Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
            if (pxActiveEvent != NULL && pxActiveEvent->GetHandle() == iHandle) {
                return !pxActiveEvent->IsCompleted();
            }
        }
    } else {








        ASURA_ASSERT(IsActiveLineHandle( iHandle ), "Invalid handle passed to dialogue system stop");
        for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
            Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
            if (pxActiveLine != NULL && pxActiveLine->GetHandle() == iHandle) {
                return pxActiveLine->IsPlaying();
            }
        }
    }
    return false;
}





// match: 0x0119B4D0
// Asura_Dialogue_System::GetDialogueEventHashID
unsigned int Asura_Dialogue_System::GetDialogueEventHashID(const int iHandle)
{
    int iEvent;
    const Asura_Dialogue_ActiveEvent *pxActiveEvent;
    if (iHandle == -1) {
        return 0u;
    }
    if (Asura_Dialogue_System::IsActiveEventHandle(iHandle)) {

        iEvent = 0;
        for (; iEvent < 4; iEvent = iEvent + 1) {
            pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
            if (pxActiveEvent != NULL) {
                if (pxActiveEvent->GetHandle() == iHandle) {
                    return pxActiveEvent->GetEventHash();
                }
            }
        }
    }
    return 0u;
}
// match: 0x0119B590
// Asura_Dialogue_System::UpdatePosition
void Asura_Dialogue_System::UpdatePosition(int iHandle, const Asura_Vector_3 &xPos)
{
    if (Asura_Dialogue_System::IsActiveEventHandle(iHandle)) {
        for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
            Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
            if (pxActiveEvent != NULL && pxActiveEvent->GetHandle() == iHandle) {
                pxActiveEvent->SetPosition(xPos);
                return;
            }
        }
    } else {





        ASURA_ASSERT(IsActiveLineHandle( iHandle ), "Invalid handle passed to dialogue system stop");
        for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
            Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
            if (pxActiveLine != NULL && pxActiveLine->GetHandle() == iHandle) {
                pxActiveLine->SetPosition(xPos);
                return;
            }
        }
    }
}



// match: 0x0119B720
// Asura_Dialogue_System::StopAllWithNoExternalHandle
void Asura_Dialogue_System::StopAllWithNoExternalHandle()
{
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
        if (pxActiveEvent != NULL) {
            if (pxActiveEvent->IsReleased()) {
                Asura_Dialogue_System::StopEvent(pxActiveEvent);
            }
        }
    }
    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
        if (pxActiveLine != NULL) {
            if (pxActiveLine->IsReleased()) {
                Asura_Dialogue_System::StopLine(pxActiveLine, ASURA_DIALOGUE_COMPLETION_FINISHED);
                return;
            }
        }
    }
}

// match: 0x0119B830
// Asura_Dialogue_System::StopAll
void Asura_Dialogue_System::StopAll(bool bClearNotificationMsgs)
{
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        Asura_Dialogue_System::StopEvent(Asura_Dialogue_System::s_apxActiveEvents[iEvent]);
    }
    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        Asura_Dialogue_System::StopLine(Asura_Dialogue_System::s_apxActiveLines[iLine], ASURA_DIALOGUE_COMPLETION_FINISHED);
    }
    Asura_Dialogue_System::s_fSubtitleDuration = 0.0f;
    Asura_Dialogue_System::s_fSubtitleTimer = 0.0f;
    Asura_Dialogue_System::s_wszSubtitleLine[0] = 0;
    if (bClearNotificationMsgs) {
        while (!Asura_Dialogue_System::s_xMessageQueue.IsEmpty()) {
            Asura_Message *pxMessage = *Asura_Dialogue_System::s_xMessageQueue.GetFront();
            Asura_Network::DestroyMessage(pxMessage);
            Asura_Dialogue_System::s_xMessageQueue.PopFront();
        }
    }
}












































































































































































































// match: 0x0119B970
// Asura_Dialogue_System::HandleMessage
void Asura_Dialogue_System::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case 74:
    case 75:
    {
        const Asura_Message_Dialogue_PlayLine *pxData = static_cast<const Asura_Message_Dialogue_PlayLine *>(pxMessage->GetData());
        const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(pxData->GetLineID());
        if (pxLine == NULL) {
            return;
        }
        unsigned int uGuid = (pxMessage->GetMsgID() == 75) ? pxMessage->GetFromGuid() : 999u;
        Asura_Dialogue_System::PlayLine(pxLine, uGuid, NULL, 999u, 0, 100, 0u);
        break;
    }

    case 202:
    {
        const Asura_Msg_Dialogue_PlayLine_Controller *pxData = static_cast<const Asura_Msg_Dialogue_PlayLine_Controller *>(pxMessage->GetData());
        const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(pxData->m_uLineID);
        if (pxLine == NULL) {
            return;
        }
        Asura_Dialogue_System::PlayLine(pxLine, pxData->m_uSpeaker, NULL, pxMessage->From, pxData->m_iNotifyFinishedMessageData, pxData->m_ucPriority, pxData->m_uTemplate);
        break;
    }

    case 209:
    {
        const Asura_Msg_Dialogue_PlayLine_Graph *pxData = static_cast<const Asura_Msg_Dialogue_PlayLine_Graph *>(pxMessage->GetData());
        const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(pxData->m_uLineID);
        Asura_Dialogue_System::PlayLine(pxLine, pxData->m_uSpeaker, NULL, pxMessage->From, pxData->m_iNotifyFinishedMessageData, pxData->m_ucPriority, pxData->m_uTemplate);
        break;
    }

    case 210:
    {
        const Asura_Msg_Dialogue_StopLine_Graph *pxData = static_cast<const Asura_Msg_Dialogue_StopLine_Graph *>(pxMessage->GetData());
        for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
            Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
            if (pxActiveLine != NULL && pxActiveLine->GetLineHash() == pxData->m_uLineID) {
                Asura_Dialogue_System::StopLine(pxActiveLine, ASURA_DIALOGUE_COMPLETION_FINISHED);
                break;
            }
        }
        break;
    }

    case 203:
    {
        const Asura_Msg_Dialogue_StopLine_Controller *pxData = static_cast<const Asura_Msg_Dialogue_StopLine_Controller *>(pxMessage->GetData());
        for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
            Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
            if (pxActiveLine != NULL && pxActiveLine->GetLineHash() == pxData->m_uLineID) {
                Asura_Dialogue_System::StopLine(pxActiveLine, ASURA_DIALOGUE_COMPLETION_FINISHED);
                break;
            }
        }
        break;
    }

    case 80:
    {
        Asura_Dialogue_System::CancelSubtitle();
        break;
    }

    default:
    {
























        ASURA_ASSERT(0, "Unexpected message sent to Asura_Dialogue_System::HandleMessage()");
        break;
    }
    }
}
// match: 0x0119BE50
// Asura_Dialogue_System::SetCurrentDialogueLine
void Asura_Dialogue_System::SetCurrentDialogueLine(const Asura_Dialogue_Line *pxLine, unsigned int uSpeakerGuid, float fSubtitleDuration, bool bBaseSubtitleDurationOnText)
{
    Asura_Dialogue_System::s_pxCurrentDialogueLine = pxLine;
    Asura_Dialogue_System::s_uSpeakerGuid = uSpeakerGuid;
    Asura_Dialogue_System::s_fSubtitleDuration = fSubtitleDuration;
    Asura_Dialogue_System::s_fSubtitleTimer = 0.0f;
    Asura_Dialogue_System::s_iSubtitleLength = 0;
    Asura_Dialogue_System::s_bSplitSubtitle = false;
    Asura_Dialogue_System::s_bSubtitleDurationBasedOnText = bBaseSubtitleDurationOnText;
    if (2.5f > Asura_Dialogue_System::s_fSubtitleDuration) {
        Asura_Dialogue_System::s_fSubtitleDuration = 2.5f;
    }
    if (Asura_Dialogue_System::s_pxCurrentDialogueLine != NULL) {
        const wchar_t *wszText = Asura_Dialogue_System::s_pxCurrentDialogueLine->GetText();
        if (wszText != NULL) {
            Asura_Dialogue_System::s_iSubtitleLength = Asura_StringUtil::GetLength(wszText);
            Asura_Dialogue_System::s_bSplitSubtitle = wcschr(wszText, L'|') != NULL;
            wcsncpy(Asura_Dialogue_System::s_wszSubtitleLine, wszText, 511);
        }
    }

    if (Asura_Dialogue_System::s_pfnProjectPostSetCurrentDialogueLine != NULL) {
        Asura_Dialogue_System::s_pfnProjectPostSetCurrentDialogueLine(pxLine, uSpeakerGuid);
    }
}












// match: 0x0119BFD0
// Asura_Dialogue_System::RemoveCurrentDialogueLine
void Asura_Dialogue_System::RemoveCurrentDialogueLine(const Asura_Dialogue_Line *pxLine)
{
    if (pxLine == Asura_Dialogue_System::s_pxCurrentDialogueLine) {
        Asura_Dialogue_System::s_pxCurrentDialogueLine = NULL;
        Asura_Dialogue_System::s_uSpeakerGuid = 999u;
        Asura_Dialogue_System::s_wszSubtitleLine[0] = 0;
        if (Asura_Dialogue_System::s_pfnProjectPostRemoveCurrentDialogueLine != NULL) {
            Asura_Dialogue_System::s_pfnProjectPostRemoveCurrentDialogueLine(pxLine);
        }
    }
}



// match: 0x0119C070
// Asura_Dialogue_System::GetSubtitleText
const wchar_t *Asura_Dialogue_System::GetSubtitleText()
{
    return (Asura_Dialogue_System::s_pxCurrentDialogueLine != NULL) ? Asura_Dialogue_System::s_pxCurrentDialogueLine->GetText() : NULL;
}



// match: 0x0119C0F0
// Asura_Dialogue_System::GetSubtitleCharacterID
unsigned int Asura_Dialogue_System::GetSubtitleCharacterID()
{
    return (Asura_Dialogue_System::s_pxCurrentDialogueLine != NULL) ? Asura_Dialogue_System::s_pxCurrentDialogueLine->GetCharacter() : 0u;
}
// match: 0x0119C170
// Asura_Dialogue_System::RenderSubtitles
void Asura_Dialogue_System::RenderSubtitles()
{
    const wchar_t *wszText = Asura_Dialogue_System::s_wszSubtitleLine;
    if (!wcslen(wszText))
        return;
    Asura_Dialogue_System::s_fSubtitleTimer = Asura_Timers::GetGameTimeSlice() + Asura_Dialogue_System::s_fSubtitleTimer;
    if (Asura_Dialogue_System::s_bSubtitleDurationBasedOnText && Asura_Dialogue_System::s_fSubtitleTimer >= Asura_Dialogue_System::s_fSubtitleDuration) {
        Asura_Dialogue_System::s_wszSubtitleLine[0] = 0;
        return;
    }
    if (Asura_Dialogue_System::s_bSplitSubtitle) {
        int iCurrentPos = Asura_Maths::FloatToInt((float)Asura_Dialogue_System::s_iSubtitleLength * Asura_Dialogue_System::s_fSubtitleTimer / Asura_Dialogue_System::s_fSubtitleDuration);
        if (iCurrentPos >= Asura_Dialogue_System::s_iSubtitleLength)
            return;
        const wchar_t *pwcStart = &wszText[iCurrentPos];
        while (iCurrentPos > 0) {
            if (*pwcStart == L'|')
                break;
            iCurrentPos = iCurrentPos - 1;
            pwcStart = pwcStart - 1;
        }
        while (*pwcStart == L'|') {
            pwcStart = pwcStart + 1;
        }
        const int iBufferSize = 256;
        wchar_t awcBuffer[iBufferSize];
        const wchar_t *pwcSource = pwcStart;
        wchar_t *pwcDest = awcBuffer;
        int iPos = 0;
        while (*pwcSource && *pwcSource != L'|') {
            if (iPos >= iBufferSize - 1) {





















                ASURA_ASSERT(0, "Buffer not large enough to split dialogue string.\nEither need to increase iBufferSize , or split the line into more segments.");
                break;
            }
            *pwcDest++ = *pwcSource++;
            iPos = iPos + 1;
        }
        *pwcDest = 0;


        if (Asura_Dialogue_System::s_pfnProjectRenderSubtitles != NULL) {
            Asura_Dialogue_System::s_pfnProjectRenderSubtitles(awcBuffer);
        } else {
            Asura_Dialogue_System::RenderSubtitles(awcBuffer);
        }
    } else {
        if (Asura_Dialogue_System::s_pfnProjectRenderSubtitles != NULL) {
            Asura_Dialogue_System::s_pfnProjectRenderSubtitles(wszText);
        } else {
            Asura_Dialogue_System::RenderSubtitles(wszText);
        }
    }
}









// match: 0x0119C560
// Asura_Dialogue_System::RenderSubtitles
void Asura_Dialogue_System::RenderSubtitles(const wchar_t *wszText)
{
    Asura_Bounding_Rectangle xRect;
    xRect.MinX = 0.0599999987f;
    xRect.MaxX = 0.939999998f;
    xRect.MinY = 0.0f;
    xRect.MaxY = 0.125f;
    Asura_Font_System::SetFontToDefault();
    unsigned int uColour = 0xFFFFFFFF;


    Asura_Font_System::Print(xRect, 0.0f, 0.0f, 0.75f, 0.899999976f, uColour, 197u, wszText);
}



// match: 0x0119C680
// Asura_Dialogue_System::TriggerAnimation
void Asura_Dialogue_System::TriggerAnimation(unsigned int uSpeakerGuid, unsigned int uAnimation)
{
    if (Asura_Dialogue_System::s_pfnProjectTriggerAnimation != NULL) {
        Asura_Dialogue_System::s_pfnProjectTriggerAnimation(uSpeakerGuid, uAnimation);
    } else if (uAnimation != 0u) {



        ASURA_ASSERT(0, "Attempting to trigger an animation from dialogue , but no project callback has been set yet.");
    }
}
// match: 0x0119C760
// Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired
void Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(unsigned int uGuid, int iNotifyFinishedMessageData, ASURA_DIALOGUE_COMPLETION_REASON eReason)
{
    if (uGuid != 999u) {
        if (Asura_Network::IsServer()) {
            Asura_Message *pxMessage = Asura_Network::CreateMessage(175, 8u, 0, NULL);
            pxMessage->To = uGuid;
            pxMessage->From = 999u;
            Asura_Message_Dialogue_NotifyFinished *pxData = static_cast<Asura_Message_Dialogue_NotifyFinished *>(pxMessage->GetData());
            pxData->m_iMessageData = iNotifyFinishedMessageData;
            pxData->m_eReason = eReason;
            Asura_Dialogue_System::s_xMessageQueue.PushBack(pxMessage);
        }
    }
}


// match: 0x0119C820
// Asura_Dialogue_System::GetNextActiveEventHandle
int Asura_Dialogue_System::GetNextActiveEventHandle()
{
    bool bAnyFree = false;
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        if (Asura_Dialogue_System::s_apxActiveEvents[iEvent] == NULL) {
            bAnyFree = true;
            break;
        }
    }
    if (!bAnyFree) {
        return -1;
    }
    int iNextHandle = 49;
    bool bUsed;
    do {
        iNextHandle = iNextHandle + 1;
        bUsed = false;
        for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
            Asura_Dialogue_ActiveEvent *&pxActiveEvent = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
            if (pxActiveEvent != NULL) {
                if (pxActiveEvent->GetHandle() == iNextHandle) {
                    bUsed = true;
                    break;
                }
            }
        }
    } while (bUsed);
    return iNextHandle;
}















// match: 0x0119C930
// Asura_Dialogue_System::GetNextActiveLineHandle
int Asura_Dialogue_System::GetNextActiveLineHandle()
{
    bool bAnyFree = false;
    for (int iLine = 0; iLine < 4; iLine = iLine + 1) {
        if (Asura_Dialogue_System::s_apxActiveLines[iLine] == NULL) {
            bAnyFree = true;
            break;
        }
    }
    if (!bAnyFree) {
        return -1;
    }
    int iNextHandle = -1;
    bool bUsed;
    do {
        iNextHandle = iNextHandle + 1;
        bUsed = false;
        for (int iLine = 0; iLine < 4; iLine = iLine + 1) {
            Asura_Dialogue_ActiveLine *&pxActiveLine = Asura_Dialogue_System::s_apxActiveLines[iLine];
            if (pxActiveLine != NULL) {
                if (pxActiveLine->GetHandle() == iNextHandle) {
                    bUsed = true;
                    break;
                }
            }
        }
    } while (bUsed);

    return iNextHandle;
}














// match: 0x0119CA40
// Asura_Dialogue_System::IsActiveLineHandle
bool Asura_Dialogue_System::IsActiveLineHandle(int iHandle)
{
    return iHandle < 50;
}
// match: 0x0119CA80
// Asura_Dialogue_System::IsActiveEventHandle
bool Asura_Dialogue_System::IsActiveEventHandle(int iHandle)
{
    return iHandle >= 50;
}
// match: 0x0119CAC0
// Asura_Dialogue_System::AllocateNewActiveEvent
Asura_Dialogue_ActiveEvent *Asura_Dialogue_System::AllocateNewActiveEvent()
{
    int iEvent;
    iEvent = 0;
    for (; iEvent < 4; iEvent = iEvent + 1) {
        if (Asura_Dialogue_System::s_apxActiveEvents[iEvent] == NULL) {
            Asura_Dialogue_System::s_apxActiveEvents[iEvent] = new Asura_Dialogue_ActiveEvent(Asura_Dialogue_System::GetNextActiveEventHandle());
            return Asura_Dialogue_System::s_apxActiveEvents[iEvent];
        }
    }
    return NULL;
}
// match: 0x0119CBC0
// Asura_Dialogue_System::AllocateNewActiveLine
Asura_Dialogue_ActiveLine *Asura_Dialogue_System::AllocateNewActiveLine()
{
    int iLine;
    iLine = 0;
    for (; iLine < 6; iLine = iLine + 1) {
        if (Asura_Dialogue_System::s_apxActiveLines[iLine] == NULL) {
            Asura_Dialogue_System::s_apxActiveLines[iLine] = new Asura_Dialogue_ActiveLine(Asura_Dialogue_System::GetNextActiveLineHandle());
            return Asura_Dialogue_System::s_apxActiveLines[iLine];
        }
    }
    return NULL;
}
// match: 0x0119CCC0
// Asura_Dialogue_System::StopLine
void Asura_Dialogue_System::StopLine(Asura_Dialogue_ActiveLine *&pxLine, ASURA_DIALOGUE_COMPLETION_REASON eReason)
{
    if (pxLine == NULL) {
        return;
    }
    unsigned int uNotifyGuid;
    int iNotifyData;
    if (pxLine->GetGuidForNotification(uNotifyGuid, iNotifyData)) {
        if (uNotifyGuid != 999u) {
            Asura_Dialogue_System::SendNotifyFinishedMessageIfRequired(uNotifyGuid, iNotifyData, eReason);
        }
    }

    delete pxLine;
    pxLine = NULL;
}

// match: 0x0119CE10
// Asura_Dialogue_System::StopEvent
void Asura_Dialogue_System::StopEvent(Asura_Dialogue_ActiveEvent *&pxEvent)
{
    if (pxEvent == NULL) {
        return;
    }
    delete pxEvent;
    pxEvent = NULL;
}

// match: 0x0119CF30
// Asura_Dialogue_System::GetNumActiveHandles
unsigned int Asura_Dialogue_System::GetNumActiveHandles()
{
    unsigned int uActiveHandles;
    int iEvent;
    int iLine;
    uActiveHandles = 0u;
    iEvent = 0;
    for (; iEvent < 4; iEvent = iEvent + 1) {
        if (Asura_Dialogue_System::s_apxActiveEvents[iEvent] != NULL) {
            uActiveHandles = uActiveHandles + 1;
        }
    }
    iLine = 0;
    for (; iLine < 6; iLine = iLine + 1) {
        if (Asura_Dialogue_System::s_apxActiveLines[iLine] != NULL) {
            uActiveHandles = uActiveHandles + 1;
        }
    }
    return uActiveHandles;
} // pdbx: the closing brace's line entry is line 1707

// match: 0x0119CFF0
// Asura_Dialogue_System::Pause
void Asura_Dialogue_System::Pause()
{
    unsigned int uEvent;
    unsigned int uLine;
    uEvent = 0u;
    for (; uEvent < 4u; uEvent = uEvent + 1) {
        if (Asura_Dialogue_System::s_apxActiveEvents[uEvent] != NULL) {
            Asura_Dialogue_System::s_apxActiveEvents[uEvent]->Pause();
        }
    }
    uLine = 0u;
    for (; uLine < 6u; uLine = uLine + 1) {
        if (Asura_Dialogue_System::s_apxActiveLines[uLine] != NULL) {
            Asura_Dialogue_System::s_apxActiveLines[uLine]->Pause();
        }
    }
} // pdbx: the closing brace's line entry is line 1726
// match: 0x0119D0C0
// Asura_Dialogue_System::Unpause
void Asura_Dialogue_System::Unpause()
{
    unsigned int uEvent;
    unsigned int uLine;
    uEvent = 0u;
    for (; uEvent < 4u; uEvent = uEvent + 1) {
        if (Asura_Dialogue_System::s_apxActiveEvents[uEvent] != NULL) {
            Asura_Dialogue_System::s_apxActiveEvents[uEvent]->Unpause();
        }
    }
    uLine = 0u;
    for (; uLine < 6u; uLine = uLine + 1) {
        if (Asura_Dialogue_System::s_apxActiveLines[uLine] != NULL) {
            Asura_Dialogue_System::s_apxActiveLines[uLine]->Unpause();
        }
    }
} // pdbx: the closing brace's line entry is line 1745





// match: 0x0119DE90
static void TruncateName(Asura_String &xName, unsigned int uLen)
{
    if (static_cast<unsigned int>(xName.GetLength()) > uLen) {

        Asura_String xSuffix = xName.SubString(xName.GetLength() - 2, 2u);
        xName.Truncate(uLen - 4);
        xName.Append("..");
        xName.Append(xSuffix);
    }
}



// match: 0x0119D190
// stop: CRC: static-local guard $S1 vs $S4 (3 earlier header statics; bytes identical)
// Asura_Dialogue_System::Debug_RenderInfo
void Asura_Dialogue_System::Debug_RenderInfo(const Asura_Vector_2 &xTopLeft, const Asura_Vector_2 &xBottomRight)
{
    const int iVertLines = static_cast<int>((xBottomRight.y - xTopLeft.y) / Asura_Primitive_Render::GetDebugFontHeight());
    const int iVertLines_BigSection = (iVertLines / 5) * 2;
    char szText[64];
    const unsigned int uMajorCol = Asura_Audio_Debug::GetColour1(1.0f);
    const unsigned int uMinorCol = Asura_Audio_Debug::GetColour2(1.0f);
    Asura_Vector_2 xPos(xTopLeft);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Active Events");
    float fDivY = Asura_Primitive_Render::GetDebugFontHeight() * 1.20000005f + xPos.y;
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(xTopLeft.x, fDivY), Asura_Vector_2(xBottomRight.x - 10.0f, fDivY), uMinorCol);
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    int iNumActiveEvents = 0;
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        if (Asura_Dialogue_System::s_apxActiveEvents[iEvent] != NULL) {
            iNumActiveEvents = iNumActiveEvents + 1;
        }
    }
    const int iLinesPerEvent = (iNumActiveEvents > 0) ? (iVertLines_BigSection / iNumActiveEvents - 2) : 0;
    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        const Asura_Dialogue_ActiveLine *pxActiveLine = NULL;
        if (Asura_Dialogue_System::s_apxActiveEvents[iEvent] != NULL) {
            pxActiveLine = Asura_Dialogue_System::s_apxActiveEvents[iEvent]->GetActiveLine();
            const unsigned int uEventHash = Asura_Dialogue_System::s_apxActiveEvents[iEvent]->GetEventHash();
            const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(uEventHash);
            if (pxEvent != NULL) {
                Asura_String xName(pxEvent->GetName());
                TruncateName(xName, 30u);
                Asura_PrintfToBfr(szText, "> %s", 64u, true, xName.GetString());
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szText);
                xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
                if (iLinesPerEvent > 1) {
                    const unsigned int uEventTemplateHash = pxEvent->GetEventTemplateHash();
                    const Asura_Dialogue_Event_Template *pxEventTemplate = Asura_Dialogue_Storage::FindEventTemplate(uEventTemplateHash);
                    if (pxEventTemplate != NULL) {
                        Asura_PrintfToBfr(szText, "Template: %s", 33u, true, pxEventTemplate->m_xName.GetString());
                        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szText);
                        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
                    }
                }
            }
        }

        if (iLinesPerEvent > 2) {
            Asura_Dialogue_System::Debug_RenderActiveLineInfo(pxActiveLine, xPos, iLinesPerEvent - 2);
        } else {
            xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        }

        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    }

    xPos = xTopLeft;
    xPos.y = static_cast<float>(iVertLines_BigSection) * Asura_Primitive_Render::GetDebugFontHeight() + xTopLeft.y;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Active Lines");
    fDivY = Asura_Primitive_Render::GetDebugFontHeight() * 1.20000005f + xPos.y;
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(xTopLeft.x, fDivY), Asura_Vector_2(xBottomRight.x - 10.0f, fDivY), uMinorCol);
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;

    int iNumActiveLines = 0;

    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        if (Asura_Dialogue_System::s_apxActiveLines[iLine] != NULL) {
            iNumActiveLines = iNumActiveLines + 1;
        }
    }

    const int iLinesPerLine = (iNumActiveLines > 0) ? (iVertLines_BigSection / iNumActiveLines - 2) : 0;
    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        Asura_Dialogue_System::Debug_RenderActiveLineInfo(Asura_Dialogue_System::s_apxActiveLines[iLine], xPos, iLinesPerLine);
    }

    static const int iHistorySize = 8;
    static Asura_String axHistory[iHistorySize];
    static int iHistoryHead = 0;
    static void *apEventHistory[4];
    static void *apLineHistory[6];

    for (int iEvent = 0; iEvent < 4; iEvent = iEvent + 1) {
        if (apEventHistory[iEvent] != Asura_Dialogue_System::s_apxActiveEvents[iEvent]) {
            if (Asura_Dialogue_System::s_apxActiveEvents[iEvent] != NULL) {
                const unsigned int uEventHash = Asura_Dialogue_System::s_apxActiveEvents[iEvent]->GetEventHash();
                const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(uEventHash);
                if (pxEvent != NULL) {
                    Asura_String xName(pxEvent->GetName());
                    TruncateName(xName, 28u);
                    Asura_PrintfToBfr(szText, "[E] %s", 64u, true, xName.GetString());
                    axHistory[iHistoryHead] = szText;
                    iHistoryHead = (iHistoryHead + 1) % iHistorySize;
                }
            }
            apEventHistory[iEvent] = Asura_Dialogue_System::s_apxActiveEvents[iEvent];
        }
    }
    for (int iLine = 0; iLine < 6; iLine = iLine + 1) {
        if (apLineHistory[iLine] != Asura_Dialogue_System::s_apxActiveLines[iLine]) {
            if (Asura_Dialogue_System::s_apxActiveLines[iLine] != NULL) {
                const unsigned int uLineHash = Asura_Dialogue_System::s_apxActiveLines[iLine]->GetLineHash();
                const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(uLineHash);
                if (pxLine != NULL) {
                    Asura_String xName(pxLine->GetName());
                    TruncateName(xName, 28u);
                    Asura_PrintfToBfr(szText, "[L] %s", 64u, true, xName.GetString());
                    axHistory[iHistoryHead] = szText;
                    iHistoryHead = (iHistoryHead + 1) % iHistorySize;
                }
            }
            apLineHistory[iLine] = Asura_Dialogue_System::s_apxActiveLines[iLine];
        }
    }
    xPos = xTopLeft;
    xPos.y = xTopLeft.y + (static_cast<float>(iVertLines_BigSection) * Asura_Primitive_Render::GetDebugFontHeight()) * 2.0f;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Recent activity");
    fDivY = Asura_Primitive_Render::GetDebugFontHeight() * 1.20000005f + xPos.y;
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(xTopLeft.x, fDivY), Asura_Vector_2(xBottomRight.x - 10.0f, fDivY), uMinorCol);
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    int iHistoryPointer = iHistoryHead;
    while (true) {
        if (axHistory[iHistoryPointer].GetString()) {
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, axHistory[iHistoryPointer].GetString());
        }
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        if (xPos.y >= xBottomRight.y) {
            return;
        }

        if (iHistoryPointer == 0) {
            iHistoryPointer = 8;
        }
        iHistoryPointer = iHistoryPointer - 1;
        if (iHistoryPointer == iHistoryHead) {
            return;
        }
    }
}











































































// match: 0x0119E010
// Asura_Dialogue_System::Debug_RenderActiveLineInfo
void Asura_Dialogue_System::Debug_RenderActiveLineInfo(const Asura_Dialogue_ActiveLine *pxActiveLine, Asura_Vector_2 &xPos, int iMaxLines)
{
    const unsigned int uMajorCol = Asura_Audio_Debug::GetColour1(1.0f);
    if (pxActiveLine != NULL) {
        const unsigned int uLineHash = pxActiveLine->GetLineHash();
        const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(uLineHash);
        if (pxLine != NULL) {
            char szText[64];
            Asura_String xName(pxLine->GetName());
            TruncateName(xName, 30u);
            Asura_PrintfToBfr(szText, ">> %s", 64u, true, xName.GetString());
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szText);
            xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
            if (iMaxLines > 1) {
                Asura_PrintfToBfr(szText, "Char    : %s", 33u, true, pxLine->GetCharacterName());
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szText);
                xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
            }
            if (iMaxLines > 2) {
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Priority: %u", pxActiveLine->GetPriority());
                xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
            }
            if (iMaxLines > 3) {
                Asura_PrintfToBfr(szText, "Template: %s", 33u, true, pxLine->GetTemplateName());
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szText);
                xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
            }
            if (iMaxLines > 4) {
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Speaker : %u", pxActiveLine->GetSpeaker());
                xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
            }
        }
    }
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
}

// pdbx: globals the PDB places in Asura_Dialogue_System.obj (their lines are not recorded):
//   0x0199CF24  const float Pi;
//   0x01A3021C  unsigned int Asura_Dialogue_System::s_uSpeakerGuid;
//   0x01A30220  bool Asura_Dialogue_System::s_bShowSubtitles;
//   0x01BE9178  unsigned int $S4;
//   0x01BE917C  bool Asura_Dialogue_System::s_bSplitSubtitle;
//   0x01BE9180  int Asura_Dialogue_System::s_iSubtitleLength;
//   0x01BE9184  float Asura_Dialogue_System::s_fSubtitleTimer;
//   0x01BE9188  float Asura_Dialogue_System::s_fSubtitleDuration;
//   0x01BE918C  Asura_Dialogue_ActiveLine *Asura_Dialogue_System::s_apxActiveLines[6];
//   0x01BE91A4  Asura_Dialogue_ActiveEvent *Asura_Dialogue_System::s_apxActiveEvents[4];
//   0x01BE91B4  void (__cdecl *Asura_Dialogue_System::s_pfnProjectGetGuid)(const unsigned int, unsigned int &);
//   0x01BE91B8  const Asura_Dialogue_Line *Asura_Dialogue_System::s_pxCurrentDialogueLine;
//   0x01BE91BC  bool Asura_Dialogue_System::s_bSubtitleDurationBasedOnText;
//   0x01BE91C0  wchar_t Asura_Dialogue_System::s_wszSubtitleLine[512];
//   0x01BE95C0  void (__cdecl *Asura_Dialogue_System::s_pfnProjectRenderSubtitles)(const wchar_t *);
//   0x01BE95C4  void (__cdecl *Asura_Dialogue_System::s_pfnProjectTriggerAnimation)(unsigned int, unsigned int);
//   0x01BE95C8  void (__cdecl *Asura_Dialogue_System::s_pfnProjectPostSetCurrentDialogueLine)(const Asura_Dialogue_Line *, unsigned int);
//   0x01BE95CC  void (__cdecl *Asura_Dialogue_System::s_pfnProjectPostRemoveCurrentDialogueLine)(const Asura_Dialogue_Line *);
//   0x01BE95D0  bool (__cdecl *Asura_Dialogue_System::s_pfnProjectPlayEvent)(const Asura_Dialogue_Event *, const Asura_Dialogue_CharacterMappingList *, unsigned int);
//   0x01BE95D4  int (__cdecl *Asura_Dialogue_System::s_pfnProjectVoiceCreateEvent)(const Asura_Dialogue_Line &, unsigned int, float);
//   0x01BE95D8  void (__cdecl *Asura_Dialogue_System::s_pfnProjectGetTemplate)(const Asura_Dialogue_Line *, unsigned int, unsigned int &);

// pdbx: functions the PDB places in Asura_Dialogue_System.obj whose lines are in other files (or that have none):
//   0x0119E3A0  Asura_Collection_LinkedList<Asura_Message *>::GetFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:134
//   0x0119E400  Asura_Collection_LinkedList<Asura_Message *>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:150
//   0x0119EFA0  Asura_Collection_LinkedList<Asura_Message *>::GetBackSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:194
//   0x0119EFE0  Asura_Collection_LinkedList<Asura_Message *>::GetFrontSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:195
//   0x0119E7D0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Message *>::SetPrevious  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:234
//   0x0119E820  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Message *>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:235
//   0x0119E450  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Message *>::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:240
//   0x0119E5B0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Message *>::GetPrevious  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:243
//   0x0119E490  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Message *>::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:246
//   0x0119E870  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Message *>::IsSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:249
//   0x0119EBD0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Message *>::Asura_CollectionNode_DoublyLinkedList_Base<Asura_Message *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:301
//   0x0119EB60  Asura_CollectionNode_DoublyLinkedList<Asura_Message *>::Asura_CollectionNode_DoublyLinkedList<Asura_Message *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:307
//   0x0119ED20  Asura_Collection_LinkedList<Asura_Message *>::Asura_Collection_LinkedList<Asura_Message *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:320
//   0x0119F020  Asura_Collection_LinkedList<Asura_Message *>::~Asura_Collection_LinkedList<Asura_Message *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:345
//   0x0119F080  Asura_Collection_LinkedList<Asura_Message *>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:381
//   0x0119E5F0  Asura_Collection_LinkedList<Asura_Message *>::InsertBetweenNodes  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:503
//   0x0119E4D0  Asura_Collection_LinkedList<Asura_Message *>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:562
//   0x0119E700  Asura_Collection_LinkedList<Asura_Message *>::EraseNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:581
//   0x0119E550  Asura_Collection_LinkedList<Asura_Message *>::PopFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:640
//   0x0119E8C0  Asura_Collection_LinkedList<Asura_Message *>::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:649
//   0x0119EA20  Asura_Collection_LinkedList<Asura_Message *>::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:676
//   0x0119EDB0  Asura_Collection_LinkedList<Asura_Message *>::InitialiseSentinels  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:704
//   0x0119EC30  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_DoublyLinkedList<Asura_Message *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x0119ECA0  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_DoublyLinkedList<Asura_Message *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x0119DFA0  Asura_String::Append  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:738
//   0x0119BE10  Asura_Message_Dialogue_PlayLine::GetLineID  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\sound\asura_message_dialogue_playline.h:66
//   0x0119A7C0  Asura_Dialogue_Event::GetHashID  c:\sourcecode\asura_root\asura\independent\sound\asura_dialogue.h:229
//   0x0119E2E0  Asura_Dialogue_Line::GetCharacterName  c:\sourcecode\asura_root\asura\independent\sound\asura_dialogue.h:348
//   0x0119E340  Asura_Dialogue_Line::GetTemplateName  c:\sourcecode\asura_root\asura\independent\sound\asura_dialogue.h:349
//   0x0119DE30  Asura_Dialogue_Line::GetName  c:\sourcecode\asura_root\asura\independent\sound\asura_dialogue.h:350
//   0x0119BDD0  Asura_Dialogue_System::CancelSubtitle  c:\sourcecode\asura_root\asura\independent\sound\asura_dialogue_system.h:272
//   0x0119C4E0  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x0119CEC0  Asura_Dialogue_ActiveEvent::`scalar deleting destructor'  (no line entries)
//   0x01900EB0  `dynamic atexit destructor for 'Asura_Dialogue_System::s_xMessageQueue''  (no line entries)
//   0x01900F00  `Asura_Dialogue_System::Debug_RenderInfo'::`33'::`dynamic atexit destructor for 'axHistory''  (no line entries)
