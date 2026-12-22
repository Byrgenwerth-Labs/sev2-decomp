#pragma once

#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Objective/Asura_ServerEntity_Objective.h"
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
template <typename T> class Asura_List;
class Asura_Message;
class Asura_Vector_3;
// vtable: 0x0194F368
// vtable: 0x0194F3D8
// pdbx: 0x11B78, 200 bytes
class Asura_ClientEntity_Objective : public Asura_Entity_Renderable {
public:
    virtual ~Asura_ClientEntity_Objective();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual void PostCreateInitialise();
    static bool ConsoleCmd_Objective_GetNumber(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_Objective_GetText(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_Objective_PrintCurrentValue(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_Objective_PrintTargetValue(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_Objective_IsPending(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_Objective_IsReady(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_Objective_IsComplete(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_Objective_IsFailed(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_Objective_IsSkipped(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static void AddConsoleCommands();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime); // vtable +0x40
    virtual void Update();



















    // match: 0x00E01F50
    virtual void Render()
    {
        ASURA_ASSERT(0, "Asura_ClientEntity_Objective::Render must be overriden if added to render list");
    }
    // match: 0x00E02920
    bool IsPending() const { return m_eObjectiveState == ASURA_OBJECTIVE_PENDING; }
    // match: 0x00E02490
    bool IsReady() const { return m_eObjectiveState == ASURA_OBJECTIVE_READY; }
    // match: 0x00E02AD0
    bool IsComplete() const { return m_eObjectiveState == ASURA_OBJECTIVE_COMPLETE; }
    // match: 0x00E02BD0
    bool IsFailed() const { return m_eObjectiveState == ASURA_OBJECTIVE_FAILED; }
    // match: 0x00E02CD0
    bool IsSkipped() const { return m_eObjectiveState == ASURA_OBJECTIVE_SKIPPED; }
    ASURA_OBJECTIVE_STATE GetState() const { return m_eObjectiveState; } // match: 0x017010D0
    // match: 0x00E02580
    unsigned int GetObjectiveNumber() const { return m_uObjectiveNumber; }
    const wchar_t *GetObjectiveText() const;
    // match: 0x0166A760
    unsigned int GetTextHash() const { return m_uTextHash; }
    // match: 0x0166A7A0
    unsigned int GetTextPage() const { return m_uTextPage; }
    unsigned int GetMarker(unsigned int uIndex) const;
    unsigned int GetCurrentVolumeMarker() const { return m_uCurrentVolumeMarker; } // match: 0x016F4BE0
    // match: 0x00E026B0
    unsigned int GetTargetValue() const { return m_uTargetValue; }
    // match: 0x00E026F0
    unsigned int GetCurrentValue() const { return m_uCurrentValue; }
    bool CanDisplay() const { return m_bDisplayPermanently || m_bDisplayOnUpdate; } // match: 0x016F6240
    bool GetIsPermanentDisplay() const { return m_bDisplayPermanently; } // match: 0x01701110
    bool HasBreadcrumbs() const { return m_bFollowingBreadcrumbs; } // match: 0x016F4C20
    float GetObjectiveTime() const;
    bool IsUpdatingTimer() const { return m_bObjectiveTimerRunning; } // match: 0x016F62C0
    void SetTimerRunning(bool bRunning);
    void SetEndTime(float fEndTime, float fAssociatedTimeScale);
    void SetObjectiveTime(float fObjectiveTime);
    float GetUpdatedTime() const;
    virtual void SetStatus(ASURA_OBJECTIVE_STATE eNewStatus); // vtable +0x44
    virtual void SetObjectiveNumber(unsigned int uNewNumber); // vtable +0x48
    virtual void SetText(unsigned int uTextHash, unsigned int uTextPage); // vtable +0x4C
    virtual void SetValue(unsigned int uValue); // vtable +0x50
    void SetMarker(unsigned int uIndex, unsigned int uMarker);
    virtual void OnCreate(); // vtable +0x54
    // match: 0x0166A7E0
    static const Asura_List<Asura_ClientEntity_Objective> *GetSortedList() { return &s_xSortedList; }
    static Asura_ClientEntity_Objective *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); } // match: 0x016F4C60
    typedef void __cdecl ObjectiveChangedCallback(const Asura_ClientEntity_Objective *, bool, unsigned int, unsigned int, unsigned int, unsigned int);

    typedef void __cdecl ObjectiveTimerChangeCallback(const Asura_ClientEntity_Objective *, bool);
    // match: 0x014F47D0
    static void SetObjectiveChangedCallback(void (__cdecl *pfnChangeCallbackFunction)(const Asura_ClientEntity_Objective *, bool, unsigned int, unsigned int, unsigned int, unsigned int)) { s_pfnChangeCallbackFunction = pfnChangeCallbackFunction; }

    typedef void __cdecl ObjectiveMarkerVolumeTestPositionCallback(Asura_Vector_3 &);

    // match: 0x014F4810
    static void SetTimerChangeCallback(void (__cdecl *pfnTimerChangeFunction)(const Asura_ClientEntity_Objective *, bool)) { s_pfnTimerChangeCallback = pfnTimerChangeFunction; }



    // match: 0x014F4850
    static void SetObjectiveMarkerVolumeTestPositionCallback(void (__cdecl *pfnGetPositionFunction)(Asura_Vector_3 &)) { s_pfnGetPositionCallback = pfnGetPositionFunction; }
protected:
    Asura_ClientEntity_Objective(unsigned short usClassification);
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    static int Compare(const Asura_ClientEntity_Objective &xOne, const Asura_ClientEntity_Objective &xTwo);
    /* 0x0058 */ ASURA_OBJECTIVE_STATE m_eObjectiveState;
    /* 0x005C */ unsigned int m_uTextHash;
    /* 0x0060 */ unsigned int m_uTextPage;
    /* 0x0064 */ unsigned int m_uObjectiveNumber;
    /* 0x0068 */ unsigned int m_uCurrentValue;
    /* 0x006C */ unsigned int m_uTargetValue;
    /* 0x0070 */ unsigned int m_uCurrentVolumeMarker;
    /* 0x0074 */ unsigned int m_auMarkers[8];
    /* 0x0094 */ bool m_bInitialised;
    /* 0x0095 */ bool m_bTimerCountingUp;
    /* 0x0096 */ bool m_bObjectiveTimerRunning;
    /* 0x0097 */ bool m_bDisplayPermanently;
    /* 0x0098 */ bool m_bDisplayOnUpdate;
    /* 0x0099 */ bool m_bFollowingBreadcrumbs;
    /* 0x009C */ float m_fObjectiveTime;
    /* 0x00A0 */ float m_fObjectiveEndTime;
    /* 0x00A4 */ float m_fTimeScaleFromServerEntity;
    /* 0x00A8 */ mutable float m_fTimeRemaining;
private:
    static Asura_List<Asura_ClientEntity_Objective> s_xSortedList;
    static Asura_Hashed_List<Asura_ClientEntity_Objective> s_xList;
    static void (__cdecl *s_pfnChangeCallbackFunction)(const Asura_ClientEntity_Objective *, bool, unsigned int, unsigned int, unsigned int, unsigned int);
    static void (__cdecl *s_pfnTimerChangeCallback)(const Asura_ClientEntity_Objective *, bool);
    static void (__cdecl *s_pfnGetPositionCallback)(Asura_Vector_3 &);
public:
    typedef Asura_Entity_Renderable PARENT;
};
