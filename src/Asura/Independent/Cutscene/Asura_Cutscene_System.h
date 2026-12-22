#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"

class Asura_Cutscene;
class Asura_Cutscene_Actor;
class Asura_Cutscene_Handler;
class Asura_FSFX_Template;
class Asura_Vector_3;


// guess: Asura_Cutscene_Handler: out-of-line functions in Asura_Cutscene_System.cpp (38)
class Asura_Cutscene_Handler {
    friend class Asura_Cutscene_System;
public:
    Asura_Cutscene_Handler();
    ~Asura_Cutscene_Handler();
    void Initialise();
    void Shutdown();
    void Reset();
    void Update();
    Asura_Cutscene *GetCutsceneByHash(const unsigned int uHash);
    bool AddCutscene(Asura_Cutscene *pxCutscene);
    int GetNumberOfCutscenes();
    void DeleteCutscene(const char *);
    void DeleteCutsceneByHash(const unsigned int uHash);
    void CutsceneStarted(Asura_Cutscene *pxCutscene);
    void CutsceneFinished(Asura_Cutscene *pxCutscene);
    const Asura_Cutscene *GetCurrentCutsceneByHash(unsigned int);
    int GetNumberOfCurrentCutscenes();
    void StopAllCutscenes();
    void CutsceneProfileRequestedByClient(unsigned int uCutsceneHash);
    bool ShouldRenderWidescreenBars();
    void RenderSubtitles();
    bool RenameCutscene(const char *szOldName, const char *szNewName);
    bool GetCutsceneStartPosition(Asura_Vector_3 *pxPos, const Asura_Cutscene **ppxCutscene);
    bool AnyOpeningCutscenes();
    Asura_Cutscene_Actor *FindCutsceneActor(unsigned int uGuid);
    void ResetEnabledEventFlags();
    bool GetCanSkipCutscenes();
    void SkipCutscenes();
    void TraverseAllCutscenes();
    void TraverseCurrentCutscenes();
private:
    static void DestroyCutscene_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene);
    static void Update_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene);
    static void StopAllCutscenes_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene);
    static bool ShouldRenderWidescreenBars_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene, void *pUserData);
    static void RenderSubtitles_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene);
    static bool GetCutsceneStartPosition_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene, void *pUserData);
    static unsigned int s_uFindCutsceneActorGuid;
    static bool FindCutsceneActor_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene, void *pUserData);
    static void ResetEnabledEventFlags_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene);
    static bool GetCanSkipCutscenes_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene, void *pUserData);
    static void SkipCutscenes_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene);
    static void AddToCurrentCutscenes_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene);
    void AddToCurrentCutscenes(unsigned int uHash, Asura_Cutscene *pxCutscene);
    static void RemoveFromCurrentCutscenes_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene);
    void RemoveFromCurrentCutscenes(unsigned int uHash);
    /* 0x0000 */ Asura_TemplateHashTree<Asura_Cutscene *> m_xCutsceneStorage;
    /* 0x0020 */ Asura_TemplateHashTree<Asura_Cutscene *> m_xCurrentCutscenes;
    /* 0x0040 */ Asura_TemplateHashTree<Asura_Cutscene *> m_xInitialisingCutscenes;
    /* 0x0060 */ Asura_TemplateHashTree<Asura_Cutscene *> m_xFinishingCutscenes;
    static void (__cdecl *s_pfnGenericCutsceneCallbackWithoutData)(unsigned int, Asura_Cutscene **);
    static bool (__cdecl *s_pfnGenericCutsceneCallbackWithData)(unsigned int, Asura_Cutscene **, void *);
    static void *s_pGenericCutsceneCallbackUserData;
};



























































































































class Asura_Cutscene_System {
    friend class Asura_Cutscene_Handler;
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();

    // match: 0x00C1A9C0
    static Asura_Cutscene *GetCutsceneByHash(const unsigned int uHash) { return GetCurrentHandler().GetCutsceneByHash(uHash); }

    // match: 0x00C1A960
    static Asura_Cutscene *GetCutscene(const char *szName) {
        return GetCutsceneByHash(Asura_GetHashID(szName));
    }
    // match: 0x00C1AA20
    static bool AddCutscene(Asura_Cutscene *pxCutscene) { return GetCurrentHandler().AddCutscene(pxCutscene); }
    static int GetNumberOfCutscenes();









    // match: 0x00D2A7C0
    static unsigned int GetSubtitleFontIndex() { return s_uSubtitleFontIndex; }
    static void SetSubtitleFontIndex(unsigned int);
    static void DeleteCutscene(const char *);
    static void DeleteCutsceneByHash(const unsigned int);



    // match: 0x00D28C90
    static void CutsceneStarted(Asura_Cutscene *pxCutscene) { GetCurrentHandler().CutsceneStarted(pxCutscene); }
    // match: 0x00D290C0
    static void CutsceneFinished(Asura_Cutscene *pxCutscene) { GetCurrentHandler().CutsceneFinished(pxCutscene); }

    static const Asura_Cutscene *GetCurrentCutsceneByHash(unsigned int);
    static int GetNumberOfCurrentCutscenes();
    static void StopAllCutscenes();
    static void CutsceneProfileRequestedByClient(unsigned int);
    static void SetWidescreenBarColour(unsigned int);
    static unsigned int GetWidescreenBarColour();
    static void SetTargetFullscreenRatio(float fX, float fY);












    // match: 0x00D33FE0
    static float GetTargetFullscreenRatio() { return s_fTargetFullscreenRatio; }
    static void SetWidescreenRatio(float fX, float fY);
    static float GetWidescreenRatio();
    static float GetWidescreenBarHeight();
    static void GetWidescreenRelativeSize(float &fRelWidth, float &fRelHeight);
    static void ScaleSizeForRatioConversion(float fCurrentRatio, float fDesiredRatio, float &fRelWidth, float &fRelHeight);
    static bool ShouldRenderWidescreenBars();
    static void RenderWidescreenBars();
    static void SetRenderWidescreenBarsFunction(void (__cdecl *)());





    // match: 0x011E71F0
    static void RenderSubtitles() { TraverseCurrentCutscenes(RenderSubtitles_Callback, true); }
    static void RenderSubtitles_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene);
    static bool RenameCutscene(const char *, const char *);
    static bool GetCutsceneStartPosition(Asura_Vector_3 *, const Asura_Cutscene **);
    static bool AnyOpeningCutscenes();
    static bool IsPlayingSoundTrack();
    static bool ShouldPauseStreamsForCutsceneSoundTrack();
    static void SetCutscenePlayingSoundTrack(Asura_Cutscene *pxCutscene, bool bSet);





























    // match: 0x01196650
    static Asura_Cutscene_Actor *FindCutsceneActor(unsigned int uGuid) { return GetCurrentHandler().FindCutsceneActor(uGuid); }
    static void ResetEnabledEventFlags();
    static bool CheckAndRequestSkipCutscenes(float fMinPlayingTime);
    static bool GetCanSkipCutscenes(float fMinPlayingTime);
    static void RequestSkipCutscenes();
    // match: 0x00D42BE0
    static void SetFSFX(const Asura_FSFX_Template *pxTemplate, float fIntensity) { s_pxFSFXTemplate = pxTemplate; s_fFSFXIntensity = fIntensity; }
    // match: 0x00D42DC0
    static const Asura_FSFX_Template *GetFSFX() { return s_pxFSFXTemplate; }
    static void RenderFSFX();
    static void TraverseAllCutscenes(bool (__cdecl *pfnCallback)(unsigned int, Asura_Cutscene **, void *), void *pUserData, bool bAllHandlers);
    static void TraverseAllCutscenes(void (__cdecl *pfnCallback)(unsigned int, Asura_Cutscene **), bool bAllHandlers);
    static void TraverseCurrentCutscenes(bool (__cdecl *pfnCallback)(unsigned int, Asura_Cutscene **, void *), void *pUserData, bool bAllHandlers);
    static void TraverseCurrentCutscenes(void (__cdecl *pfnCallback)(unsigned int, Asura_Cutscene **), bool bAllHandlers);





























    // match: 0x00C1AA80
    static Asura_Cutscene_Handler &GetCurrentHandler() { return s_xHandler; }
private:
    static Asura_Cutscene_Handler s_xHandler;
    static unsigned int s_uWidescreenBarColour;
    static float s_fWidescreenRatio;
    static float s_fTargetFullscreenRatio;
    static unsigned int s_uSubtitleFontIndex;
    static Asura_Cutscene *s_pxCutscenePlayingSoundTrack;
    static void (__cdecl *s_pfnRenderWidescreenBars)();
    static float s_fCutsceneSkipTime;
    static const Asura_FSFX_Template *s_pxFSFXTemplate;
    static float s_fFSFXIntensity;
};
