#include "Cutscene/Asura_Cutscene_System.h"

#include "Camera/Asura_Camera.h"
#include "Core/Asura_Classified_List.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Timers.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_Actor.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Cutscene/Asura_ServerEntity_CutsceneController.h"
#include "FSFX/Asura_FSFX_System.h"
#include "FSFX/Asura_FSFX_Template.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Player.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"

// data: 0x01B9AA20
Asura_Cutscene_Handler Asura_Cutscene_System::s_xHandler;
// data: 0x01A2D1C8
unsigned int Asura_Cutscene_System::s_uWidescreenBarColour = 0xFF000000u;
// data: 0x01A2D1CC
float Asura_Cutscene_System::s_fTargetFullscreenRatio = 16.0f / 9.0f;
// data: 0x01A2D1D0
float Asura_Cutscene_System::s_fWidescreenRatio = 2.35f;
// data: 0x01B9A9F0
unsigned int Asura_Cutscene_System::s_uSubtitleFontIndex = 0u;
// data: 0x01B9A9F8
Asura_Cutscene *Asura_Cutscene_System::s_pxCutscenePlayingSoundTrack = NULL;
// data: 0x01B9A9F4
void (__cdecl *Asura_Cutscene_System::s_pfnRenderWidescreenBars)() = NULL;
// data: 0x01A2D1D4
float Asura_Cutscene_System::s_fCutsceneSkipTime = -1.0f;
// data: 0x01B9A9FC
const Asura_FSFX_Template *Asura_Cutscene_System::s_pxFSFXTemplate = NULL;
// data: 0x01B9AA00
float Asura_Cutscene_System::s_fFSFXIntensity = 0.0f;
// data: 0x01A2D1D8
unsigned int Asura_Cutscene_Handler::s_uFindCutsceneActorGuid = 999u;
// data: 0x01B9AA08
void (__cdecl *Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithoutData)(unsigned int, Asura_Cutscene **) = NULL;
// data: 0x01B9AA0C
bool (__cdecl *Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithData)(unsigned int, Asura_Cutscene **, void *) = NULL;
// data: 0x01B9AA10
void *Asura_Cutscene_Handler::s_pGenericCutsceneCallbackUserData = NULL;
































// match: 0x00D43310
void Asura_Cutscene_System::Initialise()
{
    s_xHandler.Initialise();
}








// match: 0x00D43360
void Asura_Cutscene_System::Shutdown()
{
    s_xHandler.Shutdown();
}





// match: 0x00D433B0
void Asura_Cutscene_System::Reset()
{
    GetCurrentHandler().Reset();
}







// match: 0x00D43400
void Asura_Cutscene_System::Update()
{
    s_xHandler.Update();
}




































// match: 0x00D43450
void Asura_Cutscene_System::StopAllCutscenes()
{
    s_xHandler.StopAllCutscenes();
}












// match: 0x00D434A0
void Asura_Cutscene_System::SetTargetFullscreenRatio(float fX, float fY)
{
    if (fX > 0.0f && fY > 0.0f) {
        s_fTargetFullscreenRatio = fX / fY;
    } else {



        ASURA_ASSERT(0, "Invalid ratio for SetTargetFullscreenRatio()");
    }
}
// match: 0x00D43580
void Asura_Cutscene_System::SetWidescreenRatio(float fX, float fY)
{
    if (fX > 0.0f && fY > 0.0f) {
        s_fWidescreenRatio = fX / fY;
    } else {



        ASURA_ASSERT(0, "Invalid ratio for SetWidescreenRatio()");
    }
}
// match: 0x00D43660
void Asura_Cutscene_System::ScaleSizeForRatioConversion(float fCurrentRatio, float fDesiredRatio, float &fRelWidth, float &fRelHeight)
{
    if (fCurrentRatio != 0.0f && fDesiredRatio != 0.0f) {
        if (fDesiredRatio > fCurrentRatio) {
            fRelHeight *= fCurrentRatio / fDesiredRatio;
        } else if (fCurrentRatio > fDesiredRatio) {
            fRelWidth = fDesiredRatio / fCurrentRatio;
        }
    }
}








// match: 0x00D43710
void Asura_Cutscene_System::GetWidescreenRelativeSize(float &fRelWidth, float &fRelHeight)
{
    fRelWidth = 1.0f;
    fRelHeight = 1.0f;
    float fRatio = Asura_Camera::GetPhysicalScreenAspectRatio();
    if (s_fTargetFullscreenRatio != 0.0f) {
        ScaleSizeForRatioConversion(fRatio, s_fTargetFullscreenRatio, fRelWidth, fRelHeight);
        fRatio = s_fTargetFullscreenRatio;
    }
    if (s_fWidescreenRatio != 0.0f) {
        ScaleSizeForRatioConversion(fRatio, s_fWidescreenRatio, fRelWidth, fRelHeight);
    }
}






// match: 0x00D43820
float Asura_Cutscene_System::GetWidescreenBarHeight()
{
    float fWidth;
    float fHeight;
    GetWidescreenRelativeSize(fWidth, fHeight);
    return (1.0f - fHeight) / 2.0f;
}
// match: 0x00D438E0
bool Asura_Cutscene_System::ShouldRenderWidescreenBars()
{
    bool bWidescreen = false;
    if (Asura_Render::GetCutsceneHasCameraControl() && !Asura_ClientCutscene_Actor_Camera::Disable) {
        bWidescreen = s_xHandler.ShouldRenderWidescreenBars();
    }
    return bWidescreen;
}








// match: 0x00D43960
void Asura_Cutscene_System::RenderWidescreenBars()
{
    if (s_pfnRenderWidescreenBars != NULL) {
        s_pfnRenderWidescreenBars();
    } else {
        float fRelWidth;
        float fRelHeight;
        GetWidescreenRelativeSize(fRelWidth, fRelHeight);
        Asura_Render::AllowFullScreenRendering();
        float fScreenWidth = static_cast<float>(Asura_Viewport::GetWidth());
        float fScreenHeight = static_cast<float>(Asura_Viewport::GetHeight());
        if (fRelHeight < 1.0f) {
            float fBarHeight = (1.0f - fRelHeight) / 2.0f;
            Asura_Render::Overlay.Colour = s_uWidescreenBarColour;
            Asura_Render::Overlay.TextureIndex = -1;
            Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
            Asura_Render::Overlay.SetRectXY(0.0f, 0.0f, fScreenWidth, fBarHeight * fScreenHeight);
            Asura_Render::Overlay.Render(true);
            Asura_Render::Overlay.SetRectXY(0.0f, (1.0f - fBarHeight) * fScreenHeight, fScreenWidth, fBarHeight * fScreenHeight);
            Asura_Render::Overlay.Render(true);
        }
        if (fRelWidth < 1.0f) {
            float fBarWidth = (1.0f - fRelWidth) / 2.0f;
            Asura_Render::Overlay.Colour = s_uWidescreenBarColour;
            Asura_Render::Overlay.TextureIndex = -1;
            Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
            Asura_Render::Overlay.SetRectXY(0.0f, 0.0f, fBarWidth * fScreenWidth, fScreenHeight);
            Asura_Render::Overlay.Render(true);
            Asura_Render::Overlay.SetRectXY((1.0f - fBarWidth) * fScreenWidth, 0.0f, fBarWidth * fScreenWidth, fScreenHeight);
            Asura_Render::Overlay.Render(true);
        }
        Asura_Render::FlushDisplay();
    }
}















// match: 0x00D43D10
void Asura_Cutscene_System::RenderSubtitles_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        (*ppxCutscene)->RenderSubtitles();
    }
}

// match: 0x00D43D90
bool Asura_Cutscene_System::CheckAndRequestSkipCutscenes(float fMinPlayingTime)
{
    if (GetCanSkipCutscenes(fMinPlayingTime)) {
        RequestSkipCutscenes();
        if (Asura_Network::IsExternalNetworkActive()) {
            unsigned int uFirstLocalPlayerGuid = 999u;
            Asura_Hashed_List_ConstIt<Asura_Entity_Player> xPlayerIt(Asura_Entity_Player::GetList(), true);
            if (!xPlayerIt.Done()) {
                const Asura_Entity_Player *pxFirstLocalPlayer = xPlayerIt.GetCurrent();
                if (pxFirstLocalPlayer != NULL) {
                    uFirstLocalPlayerGuid = pxFirstLocalPlayer->GetGuid();
                }
            }
            Asura_Message *pxMessage = Asura_Network::CreateMessage(177, 0u, 0, NULL);
            pxMessage->From = uFirstLocalPlayerGuid;
            pxMessage->To = 0u;
            Asura_Network::Send(pxMessage, true, true);
        }
        return true;
    }
    return false;
}













// match: 0x00D43FD0
bool Asura_Cutscene_System::GetCanSkipCutscenes(float fMinPlayingTime)
{
    s_fCutsceneSkipTime = fMinPlayingTime;
    bool bCanSkip = true;
    bCanSkip = s_xHandler.GetCanSkipCutscenes();
    s_fCutsceneSkipTime = -1.0f;
    return bCanSkip;
}






// match: 0x00D44050
void Asura_Cutscene_System::RequestSkipCutscenes()
{
    s_xHandler.SkipCutscenes();
}




// match: 0x00D440A0
void Asura_Cutscene_System::TraverseAllCutscenes(bool (__cdecl *pfnCallback)(unsigned int, Asura_Cutscene **, void *), void *pUserData, bool /*bAllHandlers*/)
{
    Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithData = pfnCallback;
    Asura_Cutscene_Handler::s_pGenericCutsceneCallbackUserData = pUserData;
    GetCurrentHandler().TraverseAllCutscenes();
    Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithData = NULL;
    Asura_Cutscene_Handler::s_pGenericCutsceneCallbackUserData = NULL;
}













// match: 0x00D44120
void Asura_Cutscene_System::TraverseAllCutscenes(void (__cdecl *pfnCallback)(unsigned int, Asura_Cutscene **), bool /*bAllHandlers*/)
{
    Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithoutData = pfnCallback;
    GetCurrentHandler().TraverseAllCutscenes();
    Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithoutData = NULL;
}













// match: 0x00D44190
void Asura_Cutscene_System::TraverseCurrentCutscenes(bool (__cdecl *pfnCallback)(unsigned int, Asura_Cutscene **, void *), void *pUserData, bool /*bAllHandlers*/)
{
    Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithData = pfnCallback;
    Asura_Cutscene_Handler::s_pGenericCutsceneCallbackUserData = pUserData;
    GetCurrentHandler().TraverseCurrentCutscenes();
    Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithData = NULL;
    Asura_Cutscene_Handler::s_pGenericCutsceneCallbackUserData = NULL;
}













// match: 0x00D44210
void Asura_Cutscene_System::TraverseCurrentCutscenes(void (__cdecl *pfnCallback)(unsigned int, Asura_Cutscene **), bool /*bAllHandlers*/)
{
    Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithoutData = pfnCallback;
    GetCurrentHandler().TraverseCurrentCutscenes();
    Asura_Cutscene_Handler::s_pfnGenericCutsceneCallbackWithoutData = NULL;
}
























































































































































































































































// match: 0x00D44280
void Asura_Cutscene_System::SetCutscenePlayingSoundTrack(Asura_Cutscene *pxCutscene, bool bSet)
{
    if (bSet) {

        ASURA_ASSERT(s_pxCutscenePlayingSoundTrack == 0, "Another cutscene is already playing a soundtrack.");
        s_pxCutscenePlayingSoundTrack = pxCutscene;
    } else if (pxCutscene == s_pxCutscenePlayingSoundTrack) {
        s_pxCutscenePlayingSoundTrack = NULL;
    }
}


// match: 0x00D44350
bool Asura_Cutscene_System::ShouldPauseStreamsForCutsceneSoundTrack()
{
    if (s_pxCutscenePlayingSoundTrack != NULL && (s_pxCutscenePlayingSoundTrack->m_iCutsceneFlags & 0x800) == 0) {
        return true;
    }
    return false;
}






// match: 0x00D443B0
void Asura_Cutscene_System::RenderFSFX()
{
    if (s_pxFSFXTemplate != NULL && s_fFSFXIntensity != 0.0f) {
        Asura_FSFX_System::SetViewport(s_pxFSFXTemplate->GetX(), s_pxFSFXTemplate->GetY(), s_pxFSFXTemplate->GetWidth(), s_pxFSFXTemplate->GetHeight());
        s_pxFSFXTemplate->Render(s_fFSFXIntensity);
        Asura_FSFX_System::SetViewport(0.0f, 0.0f, 1.0f, 1.0f);
    }
}










// match: 0x00D446D0
Asura_Cutscene_Handler::Asura_Cutscene_Handler()
{
}




// match: 0x00D44750
Asura_Cutscene_Handler::~Asura_Cutscene_Handler()
{
}




// match: 0x00D44820
void Asura_Cutscene_Handler::Initialise()
{
}

// match: 0x00D44860
void Asura_Cutscene_Handler::Shutdown()
{
    Reset();
}

// match: 0x00D448B0
void Asura_Cutscene_Handler::Reset()
{
    StopAllCutscenes();
    m_xCutsceneStorage.Traverse(DestroyCutscene_Callback);
    m_xCutsceneStorage.Reset();
}


// match: 0x00D44920
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Cutscene_Handler::DestroyCutscene_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        delete *ppxCutscene;
    }
}

// match: 0x00D449E0
void Asura_Cutscene_Handler::Update()
{
    if (m_xInitialisingCutscenes.GetNumberOfNodes() > 0) {
        m_xInitialisingCutscenes.Traverse(AddToCurrentCutscenes_Callback);
        m_xInitialisingCutscenes.Reset();
    }
    if (m_xFinishingCutscenes.GetNumberOfNodes() > 0) {
        m_xFinishingCutscenes.Traverse(RemoveFromCurrentCutscenes_Callback);
        m_xFinishingCutscenes.Reset();
    }
    m_xCurrentCutscenes.Traverse(Update_Callback);
}

















































// match: 0x00D44AB0
void Asura_Cutscene_Handler::Update_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        Asura_Cutscene *pxCutscene = *ppxCutscene;
        if (pxCutscene->PlaysOnServer && pxCutscene->Playing) {
            pxCutscene->Update(Asura_Timers::GetGameTimeSlice());
        }
    }
}


// match: 0x00D44B50
Asura_Cutscene *Asura_Cutscene_Handler::GetCutsceneByHash(const unsigned int uHash)
{
    Asura_Cutscene **ppxResult = m_xCutsceneStorage.GetDataByHash(uHash, true);
    if (ppxResult != NULL) {
        return *ppxResult;
    }
    return NULL;
}

// match: 0x00D44BC0
bool Asura_Cutscene_Handler::AddCutscene(Asura_Cutscene *pxCutscene)
{
    unsigned int uHash = Asura_GetHashID(pxCutscene->CutsceneName.GetString());
    return m_xCutsceneStorage.AddNode(uHash, pxCutscene) != NULL;
}
















// match: 0x00D44C40
void Asura_Cutscene_Handler::DeleteCutsceneByHash(const unsigned int uHash)
{
    m_xCurrentCutscenes.DeleteNodeByHash(uHash);
    delete GetCutsceneByHash(uHash);
    const bool bSuccess = m_xCutsceneStorage.DeleteNodeByHash(uHash);









    ASURA_ASSERT(bSuccess, "failed to delete cutscene from storage");
}
// match: 0x00D44D80
void Asura_Cutscene_Handler::CutsceneStarted(Asura_Cutscene *pxCutscene)
{
    unsigned int uHash = Asura_GetHashID(pxCutscene->CutsceneName.GetString());
    if (m_xCurrentCutscenes.CanAddNode()) {
        m_xCurrentCutscenes.AddNode(uHash, pxCutscene);
    } else if (!m_xFinishingCutscenes.DeleteNodeByHash(uHash)) {
        m_xInitialisingCutscenes.AddNode(uHash, pxCutscene);
    }
}










// match: 0x00D44E50
void Asura_Cutscene_Handler::CutsceneFinished(Asura_Cutscene *pxCutscene)
{
    unsigned int uHash = Asura_GetHashID(pxCutscene->CutsceneName.GetString());
    if (m_xCurrentCutscenes.CanAddNode()) {
        m_xCurrentCutscenes.DeleteNode(uHash);
    } else if (!m_xInitialisingCutscenes.DeleteNodeByHash(uHash)) {
        m_xFinishingCutscenes.AddNode(uHash, pxCutscene);
    }
}










// match: 0x00D44F20
void Asura_Cutscene_Handler::AddToCurrentCutscenes_Callback(unsigned int uHash, Asura_Cutscene **ppxCutscene)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        Asura_Cutscene_System::GetCurrentHandler().AddToCurrentCutscenes(uHash, *ppxCutscene);
    }
}

// match: 0x00D44F90
void Asura_Cutscene_Handler::AddToCurrentCutscenes(unsigned int uHash, Asura_Cutscene *pxCutscene)
{
    m_xCurrentCutscenes.AddNode(uHash, pxCutscene);
}
// match: 0x00D44FF0
void Asura_Cutscene_Handler::RemoveFromCurrentCutscenes_Callback(unsigned int uHash, Asura_Cutscene ** /*ppxCutscene*/)
{
    Asura_Cutscene_System::GetCurrentHandler().RemoveFromCurrentCutscenes(uHash);
}
// match: 0x00D45050
void Asura_Cutscene_Handler::RemoveFromCurrentCutscenes(unsigned int uHash)
{
    m_xCurrentCutscenes.DeleteNodeByHash(uHash);
}
// match: 0x00D450B0
void Asura_Cutscene_Handler::StopAllCutscenes()
{
    m_xInitialisingCutscenes.Traverse(AddToCurrentCutscenes_Callback);
    m_xInitialisingCutscenes.Traverse(RemoveFromCurrentCutscenes_Callback);
    m_xCurrentCutscenes.Traverse(StopAllCutscenes_Callback);
    m_xCurrentCutscenes.Reset();
    m_xInitialisingCutscenes.Reset();
    m_xFinishingCutscenes.Reset();
}



// match: 0x00D45160
void Asura_Cutscene_Handler::StopAllCutscenes_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        if ((*ppxCutscene)->IsPlaying()) {
            (*ppxCutscene)->Finish();
            (*ppxCutscene)->PerformEndOfCutsceneTasks();
        }
    }
}

// match: 0x00D45210
void Asura_Cutscene_Handler::CutsceneProfileRequestedByClient(unsigned int uCutsceneHash)
{
    if (!Asura_Network::IsServer()) {


        ASURA_ASSERT(false, "Clients shouldn't receive this message.");
        return;
    }
    if (Asura_Render::GetCutsceneHasCameraControl()) {
        return;
    }
    const Asura_Cutscene *pxCutscene = GetCutsceneByHash(uCutsceneHash);
    if (pxCutscene == NULL) {
        return;
    }
    Asura_Classified_List_Const_It<Asura_Entity_Server> xIt(Asura_Entity_Server::GetList(), true);
    for (; !xIt.Done(); xIt.Next()) {
        const Asura_Entity_Server *pxEntity = xIt.GetCurrent();
        if (pxEntity->GetClassification() != 3) {
            continue;
        }
        const Asura_ServerEntity_CutsceneController *pxController = static_cast<const Asura_ServerEntity_CutsceneController *>(pxEntity);
        if (pxCutscene->CutsceneName.Compare(*pxController->GetCutsceneName(), true)) {
            continue;
        }
        Asura_Message *pxMsg = Asura_Network::CreateMessage(160, 0u, 0, NULL);
        pxMsg->To = pxController->GetGuid();
        pxMsg->From = 0u;
        Asura_Network::Send(pxMsg, true, true);
        break;
    }
}













// match: 0x00D454F0
bool Asura_Cutscene_Handler::ShouldRenderWidescreenBars()
{
    bool bWidescreen = false;
    m_xCurrentCutscenes.Traverse(ShouldRenderWidescreenBars_Callback, &bWidescreen);
    return bWidescreen;
}
// match: 0x00D455A0
bool Asura_Cutscene_Handler::ShouldRenderWidescreenBars_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene, void *pUserData)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        if ((*ppxCutscene)->ShouldRenderWidescreenBars()) {
            bool *pbWidescreen = static_cast<bool *>(pUserData);
            *pbWidescreen = true;
            return false;
        }
    }
    return true;
}




// match: 0x00D45640
void Asura_Cutscene_Handler::RenderSubtitles()
{
    if (Asura_Render::GetCutsceneHasCameraControl()) {
        m_xCurrentCutscenes.Traverse(RenderSubtitles_Callback);
    }
}

// match: 0x00D456B0
void Asura_Cutscene_Handler::RenderSubtitles_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        (*ppxCutscene)->RenderSubtitles();
    }
}


// match: 0x00D45730
bool Asura_Cutscene_Handler::RenameCutscene(const char *szOldName, const char *szNewName)
{
    unsigned int uOld = Asura_GetHashID(szOldName);
    unsigned int uNew = Asura_GetHashID(szNewName);
    Asura_Cutscene *pxCutscene = GetCutsceneByHash(uOld);
    if (pxCutscene == NULL) {
        return false;
    }
    if (GetCutsceneByHash(uNew)) {
        return false;
    }
    if (!m_xCutsceneStorage.ReplaceHash(uOld, uNew)) {
        return false;
    }
    m_xCurrentCutscenes.ReplaceHash(uOld, uNew);
    pxCutscene->CutsceneName = szNewName;
    return true;
}


































// match: 0x00D45830
bool Asura_Cutscene_Handler::AnyOpeningCutscenes()
{
    return GetCutsceneStartPosition(NULL, NULL);
}
// match: 0x00D45890
bool Asura_Cutscene_Handler::GetCutsceneStartPosition(Asura_Vector_3 *pxPos, const Asura_Cutscene **ppxCutscene)
{
    const Asura_Cutscene *pxCutscene = NULL;
    m_xCutsceneStorage.Traverse(GetCutsceneStartPosition_Callback, &pxCutscene);
    if (pxCutscene != NULL) {
        if (pxPos != NULL) {
            const Asura_Cutscene_Actor_Camera *pxCamActor = NULL;
            for (int iActor = 0; iActor < pxCutscene->NumberOfActors; iActor++) {
                if (pxCutscene->Actors[iActor]->IsCamera()) {
                    pxCamActor = static_cast<const Asura_Cutscene_Actor_Camera *>(pxCutscene->Actors[iActor]);
                    break;
                }
            }





            ASURA_ASSERT(pxCamActor, "Cutscene controls camera yet has no camera actor?");
            *pxPos = pxCamActor->GetStartPosition();
        }
        if (ppxCutscene != NULL) {
            *ppxCutscene = pxCutscene;
        }
        return true;
    }
    return false;
}


// match: 0x00D45A60
bool Asura_Cutscene_Handler::GetCutsceneStartPosition_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene, void *pUserData)
{
    if (ppxCutscene == NULL || *ppxCutscene == NULL) {
        return true;
    }
    Asura_Cutscene *pxCutscene = *ppxCutscene;
    if ((pxCutscene->m_iCutsceneFlags & 8) == 0) {
        return true;
    }
    if (!pxCutscene->ControlsCamera()) {
        return true;
    }
    const Asura_Cutscene **ppxCutsceneOut = static_cast<const Asura_Cutscene **>(pUserData);
    *ppxCutsceneOut = pxCutscene;
    return false;
}





// match: 0x00D45B00
Asura_Cutscene_Actor *Asura_Cutscene_Handler::FindCutsceneActor(unsigned int uGuid)
{
    Asura_Cutscene_Actor *pxActor = NULL;
    s_uFindCutsceneActorGuid = uGuid;
    m_xCutsceneStorage.Traverse(FindCutsceneActor_Callback, &pxActor);
    return pxActor;
}

// match: 0x00D45BB0
bool Asura_Cutscene_Handler::FindCutsceneActor_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene, void *pUserData)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        Asura_Cutscene_Actor *pxActor = (*ppxCutscene)->FindCutsceneActor(s_uFindCutsceneActorGuid);
        if (pxActor != NULL) {
            Asura_Cutscene_Actor **ppxActorOut = static_cast<Asura_Cutscene_Actor **>(pUserData);
            *ppxActorOut = pxActor;
            return false;
        }
    }
    return true;
}






// match: 0x00D45C40
void Asura_Cutscene_Handler::ResetEnabledEventFlags()
{
    m_xCutsceneStorage.Traverse(ResetEnabledEventFlags_Callback);
}
// match: 0x00D45CA0
void Asura_Cutscene_Handler::ResetEnabledEventFlags_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        (*ppxCutscene)->EnableAllEvents();
    }
}


// match: 0x00D45D50
bool Asura_Cutscene_Handler::GetCanSkipCutscenes()
{
    bool bCanSkip = true;
    m_xCurrentCutscenes.Traverse(GetCanSkipCutscenes_Callback, &bCanSkip);
    return bCanSkip;
}

// match: 0x00D45E00
bool Asura_Cutscene_Handler::GetCanSkipCutscenes_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene, void *pUserData)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        Asura_Cutscene *pxCutscene = *ppxCutscene;
        if (pxCutscene->ControlsCamera() && pxCutscene->IsPlaying()) {
            bool *pbCanSkip = static_cast<bool *>(pUserData);
            *pbCanSkip &= (pxCutscene->IsSkippable() && (pxCutscene->Timer - pxCutscene->m_fCutsceneStartTime > Asura_Cutscene_System::s_fCutsceneSkipTime));
            return *pbCanSkip;
        }
    }
    return true;
}







// match: 0x00D45F60
void Asura_Cutscene_Handler::SkipCutscenes()
{
    m_xCurrentCutscenes.Traverse(SkipCutscenes_Callback);
}

// match: 0x00D45FC0
void Asura_Cutscene_Handler::SkipCutscenes_Callback(unsigned int /*uHash*/, Asura_Cutscene **ppxCutscene)
{
    if (ppxCutscene != NULL && *ppxCutscene != NULL) {
        Asura_Cutscene *pxCutscene = *ppxCutscene;
        if (pxCutscene->ControlsCamera() && pxCutscene->IsPlaying()) {
            pxCutscene->SkipToEndOfCutscene();
        }
    }
}





// match: 0x00D46060
void Asura_Cutscene_Handler::TraverseAllCutscenes()
{
    ASURA_ASSERT(s_pfnGenericCutsceneCallbackWithoutData || s_pfnGenericCutsceneCallbackWithData, "No cutscene callback function set");
    if (s_pfnGenericCutsceneCallbackWithoutData != NULL) {
        m_xCutsceneStorage.Traverse(s_pfnGenericCutsceneCallbackWithoutData);
    } else if (s_pfnGenericCutsceneCallbackWithData != NULL) {
        m_xCutsceneStorage.Traverse(s_pfnGenericCutsceneCallbackWithData, s_pGenericCutsceneCallbackUserData);
    }
}




// match: 0x00D46160
void Asura_Cutscene_Handler::TraverseCurrentCutscenes()
{
    ASURA_ASSERT(s_pfnGenericCutsceneCallbackWithoutData || s_pfnGenericCutsceneCallbackWithData, "No cutscene callback function set");
    if (s_pfnGenericCutsceneCallbackWithoutData != NULL) {
        m_xCurrentCutscenes.Traverse(s_pfnGenericCutsceneCallbackWithoutData);
    } else if (s_pfnGenericCutsceneCallbackWithData != NULL) {
        m_xCurrentCutscenes.Traverse(s_pfnGenericCutsceneCallbackWithData, s_pGenericCutsceneCallbackUserData);
    }
}
