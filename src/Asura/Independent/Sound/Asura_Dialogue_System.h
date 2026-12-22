#pragma once

#include "Sound/Asura_Dialogue_Playback.h"

template <typename T> class Asura_Collection_LinkedList;
class Asura_Dialogue_CharacterMappingList;
class Asura_Dialogue_Event;
class Asura_Dialogue_Line;
class Asura_Message;
class Asura_Vector_2;
class Asura_Vector_3;

#define ASURA_DIALOGUE_MAX_ACTIVE_LINES 6
#define ASURA_DIALOGUE_MAX_ACTIVE_EVENTS 4

// pdbx: 0x8A0D, 1 bytes
class Asura_Dialogue_System {
    friend class Asura_Chunk_Dialogue_InGame;
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static bool IsGuidCurrentlyPlayingDialogue(unsigned int uGuid);
    static const Asura_Dialogue_Event *FindEvent(unsigned int uHashID);
    static void PlayEvent(const Asura_Dialogue_Event *pxEvent, unsigned int uGuid, int *piHandleOut);
    static void PlayEvent(const Asura_Dialogue_Event *pxEvent, const Asura_Dialogue_CharacterMappingList *pxMappings, int *piHandleOut);
    static void PlayEvent(const Asura_Dialogue_Event *pxEvent, const Asura_Vector_3 &xPosition, unsigned int uGuid, int *piHandleOut);
private:
    static void PlayEvent(const Asura_Dialogue_Event *pxEvent, const Asura_Dialogue_CharacterMappingList *pxMappings, unsigned int uSpeakerGuid, const Asura_Vector_3 *pxPosition, int *piHandleOut, unsigned int uInstanceGuid, unsigned int uInstanceHandlerID);
public:
    static void PlayLine(const Asura_Dialogue_Line *pxLine, unsigned int uSpeakerGuid, int *piHandleOut, unsigned int uInstance, int iNotifyFinishedMessageData, unsigned char ucPriority, const unsigned int uTemplateOverride);
    static void Stop(int &iHandleRef);
    static void StopByGuid(unsigned int uGuid);
    static void StopAll(bool bClearNotificationMsgs);
    static void StopAllWithNoExternalHandle();
    static void FinishedWithHandle(int &iHandleRef);
    static bool IsPlaying(int iHandle);
    static unsigned int GetDialogueEventHashID(const int iHandle);
    static void UpdatePosition(int iHandle, const Asura_Vector_3 &xPos);
    static void HandleMessage(const Asura_Message *pxMessage);
    static void RenderSubtitles();
    static void RenderSubtitles(const wchar_t *wszText);

    static void SetProjectTriggerAnimation(void (__cdecl *)(unsigned int, unsigned int));
    static bool IsSubtitle();
    static const wchar_t *GetSubtitleText();
    static unsigned int GetSubtitleCharacterID();
    static unsigned int GetSubtitleCharacterGuid();
    static void SetCurrentDialogueLine(const Asura_Dialogue_Line *pxLine, unsigned int uSpeakerGuid, float fSubtitleDuration, bool bBaseSubtitleDurationOnText);
    static void RemoveCurrentDialogueLine(const Asura_Dialogue_Line *pxLine);
    static void SetProjectPostSetCurrentDialogueLine(void (__cdecl *)(const Asura_Dialogue_Line *, unsigned int));
    static void SetProjectPostRemoveCurrentDialogueLine(void (__cdecl *)(const Asura_Dialogue_Line *));
    static void SetProjectPlayEvent(bool (__cdecl *)(const Asura_Dialogue_Event *, const Asura_Dialogue_CharacterMappingList *, unsigned int));
    static void SetProjectVoiceCreateEvent(int (__cdecl *)(const Asura_Dialogue_Line &, unsigned int, float));
    static int (__cdecl *GetProjectVoiceCreateEvent())(const Asura_Dialogue_Line &, unsigned int, float);
    static void SetProjectPlayLineGetTemplate(void (__cdecl *)(const Asura_Dialogue_Line *, unsigned int, unsigned int &));
    static void SetProjectGetGuid(void (__cdecl *)(const unsigned int, unsigned int &));
    static void CancelSubtitle();
    static void TriggerAnimation(unsigned int uSpeakerGuid, unsigned int uAnimation);
    static bool GetShowSubtitles();
    static void SetShowSubtitles(const bool bOnOff);
    static unsigned int GetNumActiveHandles();
    static void Debug_RenderInfo(const Asura_Vector_2 &xTopLeft, const Asura_Vector_2 &xBottomRight);
    static void Debug_RenderActiveLineInfo(const Asura_Dialogue_ActiveLine *pxActiveLine, Asura_Vector_2 &xPos, int iMaxLines);
    static void Pause();
    static void Unpause();












































































































































    // match: 0x014F48D0
    static void SetProjectRenderSubtitles(void (__cdecl *pfnProjectRenderSubtitles)(const wchar_t *)) { s_pfnProjectRenderSubtitles = pfnProjectRenderSubtitles; }
private:
    static void StopAllWithNoExternalHandleCallback(int);
    static void SkipLineCallback(int);
    static void SendNotifyFinishedMessageIfRequired(unsigned int uGuid, int iNotifyFinishedMessageData, ASURA_DIALOGUE_COMPLETION_REASON eReason);
    static bool PriorityCheckOk(const Asura_Dialogue_Event *pxEvent, const unsigned int uSpeakerGuid, const Asura_Dialogue_CharacterMappingList *pxMappings);
    static bool PriorityCheckOk(const Asura_Dialogue_Line *pxLine, const unsigned int uSpeakerGuid, const unsigned char ucPriority);
    static int GetNextActiveEventHandle();
    static int GetNextActiveLineHandle();
    static bool IsActiveLineHandle(int iHandle);
    static bool IsActiveEventHandle(int iHandle);
    static Asura_Dialogue_ActiveEvent *AllocateNewActiveEvent();
    static Asura_Dialogue_ActiveLine *AllocateNewActiveLine();
    static void StopLine(Asura_Dialogue_ActiveLine *&pxLine, ASURA_DIALOGUE_COMPLETION_REASON eReason);
    static void StopEvent(Asura_Dialogue_ActiveEvent *&pxEvent);
    static Asura_Dialogue_ActiveEvent *s_apxActiveEvents[4];
    static Asura_Dialogue_ActiveLine *s_apxActiveLines[6];
    static const Asura_Dialogue_Line *s_pxCurrentDialogueLine;
    static unsigned int s_uSpeakerGuid;
    static float s_fSubtitleDuration;
    static float s_fSubtitleTimer;
    static int s_iSubtitleLength;
    static wchar_t s_wszSubtitleLine[512];
    static bool s_bSplitSubtitle;
    static bool s_bShowSubtitles;
    static bool s_bSubtitleDurationBasedOnText;
    static void (__cdecl *s_pfnProjectRenderSubtitles)(const wchar_t *);
    static void (__cdecl *s_pfnProjectTriggerAnimation)(unsigned int, unsigned int);
    static void (__cdecl *s_pfnProjectPostSetCurrentDialogueLine)(const Asura_Dialogue_Line *, unsigned int);
    static void (__cdecl *s_pfnProjectPostRemoveCurrentDialogueLine)(const Asura_Dialogue_Line *);
    static bool (__cdecl *s_pfnProjectPlayEvent)(const Asura_Dialogue_Event *, const Asura_Dialogue_CharacterMappingList *, unsigned int);
    static int (__cdecl *s_pfnProjectVoiceCreateEvent)(const Asura_Dialogue_Line &, unsigned int, float);
    static void (__cdecl *s_pfnProjectGetTemplate)(const Asura_Dialogue_Line *, unsigned int, unsigned int &);
    static void (__cdecl *s_pfnProjectGetGuid)(const unsigned int, unsigned int &);
    static Asura_Collection_LinkedList<Asura_Message *> s_xMessageQueue;
};








// match: 0x01195AA0
inline int (__cdecl *Asura_Dialogue_System::GetProjectVoiceCreateEvent())(const Asura_Dialogue_Line &, unsigned int, float)
{

    return s_pfnProjectVoiceCreateEvent;
}












// match: 0x0119BDD0
inline void Asura_Dialogue_System::CancelSubtitle() { Asura_Dialogue_System::s_pxCurrentDialogueLine = NULL; }

// match: 0x01196AC0
inline bool Asura_Dialogue_System::GetShowSubtitles() { return s_bShowSubtitles; }

// match: 0x0150BB20
inline void Asura_Dialogue_System::SetShowSubtitles(const bool bOnOff) { s_bShowSubtitles = bOnOff; }
