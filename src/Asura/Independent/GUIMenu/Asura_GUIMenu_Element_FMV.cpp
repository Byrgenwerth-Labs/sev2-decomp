#include "GUIMenu/Asura_GUIMenu_Element_FMV.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_DebugText.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Timers.h"

// data: 0x01A2E6D8
int Asura_GUIMenu_FMV_System::s_iNextHandle = 1;
// data: 0x01BAAC98
unsigned int Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = 0;






















// data: 0x01BAAC9C
Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> Asura_GUIMenu_FMV_System::s_xRegisteredFMV; // dynamic initializer 0x018C5E00



// match: 0x00F823A0
void Asura_GUIMenu_FMV_System::Initialise()
{
    Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = 0u;
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::Reset is line 49, but line 46 is the first free one

// match: 0x00F823E0
void Asura_GUIMenu_FMV_System::Reset()
{
    Asura_GUIMenu_FMV_System::Shutdown();
} // pdbx: the closing brace's line entry is line 51
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::Shutdown is line 54, but line 53 is the first free one

// match: 0x00F82430
void Asura_GUIMenu_FMV_System::Shutdown()
{
    Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> *pxElement;
    Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> *pxCurrentElement;
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxData;
    pxElement = Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Front();
    while (pxElement != NULL) {
        pxCurrentElement = pxElement;
        pxElement = pxElement->Next();
        pxData = pxCurrentElement->Data();
        Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Remove(pxCurrentElement);
        if (pxData->m_pxVideoToTexture != NULL) {
            pxData->m_pxVideoToTexture->Destroy(true);
        }
        delete pxData;
    }
    Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = 0u;
} // pdbx: the closing brace's line entry is line 74
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::Update is line 77, but line 77 is the first free one

// match: 0x00F82610
void Asura_GUIMenu_FMV_System::Update()
{
    Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> *pxElement;
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxData;
    pxElement = Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Front();
    for (; pxElement != NULL; pxElement = pxElement->Next()) {
        pxData = pxElement->Data();
        if (pxData->m_pxVideoToTexture != NULL) {
            if (pxData->m_pxVideoToTexture->GetPlayerState() == Asura_VideoToTexture::PLAYER_STATE_FILE_OPENED) {
                pxData->m_pxVideoToTexture->Play();
            }
            if (pxData->m_uHeartBeatFrameNum + 4 < Asura_Timers::GetFrameNumber()) {



                pxData->m_iPlayCount = 0;
                Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying - 1;
                pxData->m_pxVideoToTexture->Destroy(false);
                pxData->m_pxVideoToTexture = NULL;
            }
        }
    }
}






















// match: 0x00F82700
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
int Asura_GUIMenu_FMV_System::RegisterFMV(Asura_String xFilename, int iTextureRTIndex, unsigned int uSoundTrackIndex, bool bPlaySound, bool bLoop, bool bAlpha)
{
    unsigned int uFlags = 0u;
    if (bLoop == true) {
        uFlags |= 1;
    }
    if (!bPlaySound) {
        uFlags |= 2;
    }
    if (bAlpha == true) {
        uFlags |= 4;
    }

    Asura_VideoToTexture::ASURA_FMV_FLAGS eFlags = static_cast<Asura_VideoToTexture::ASURA_FMV_FLAGS>(uFlags);

    unsigned int uFilenameHash = Asura_GetHashID(xFilename.GetString());

    Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> *pxElement = Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Front();
    for (; pxElement != NULL; pxElement = pxElement->Next()) {
        Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxData = pxElement->Data();
        if (pxData->m_uFilenameHash == uFilenameHash && pxData->m_iTextureRTIndex == iTextureRTIndex && pxData->m_eFlags == eFlags && pxData->m_uSoundTrackIndex == uSoundTrackIndex) {
            pxData->m_iRegisterCount = pxData->m_iRegisterCount + 1;
            return pxData->m_iHandle;
        }
    }


















    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxFMV = new Asura_GUIMenu_FMV();
    if (pxFMV == NULL) {
        return GUIMENU_FMV_HANDLE_NONE;
    }
    pxFMV->m_pxVideoToTexture = NULL;
    pxFMV->m_eFlags = eFlags;
    pxFMV->m_uFilenameHash = uFilenameHash;
    pxFMV->m_xFilename = xFilename;
    pxFMV->m_iTextureRTIndex = iTextureRTIndex;
    pxFMV->m_iRegisterCount = 1;
    pxFMV->m_iPlayCount = 0;
    pxFMV->m_iHandle = Asura_GUIMenu_FMV_System::s_iNextHandle;
    pxFMV->m_uSoundTrackIndex = uSoundTrackIndex;
    pxFMV->m_pxVideoToTexture = NULL;
    pxFMV->m_uHeartBeatFrameNum = 0u;
    pxFMV->m_uFrameNumStarted = 0u;
    pxFMV->m_bInvalid = false;
    Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Push_Back(pxFMV);
    Asura_GUIMenu_FMV_System::s_iNextHandle = Asura_GUIMenu_FMV_System::s_iNextHandle + 1;
    return pxFMV->m_iHandle;
} // pdbx: the closing brace's line entry is line 195
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::DeregisterFMV is line 200, but line 199 is the first free one

// match: 0x00F82A60
void Asura_GUIMenu_FMV_System::DeregisterFMV(int &iHandle)
{
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxFMV;
    pxFMV = Asura_GUIMenu_FMV_System::FindFMV(iHandle);
    if (pxFMV == NULL) {
        return;
    }
    pxFMV->m_iRegisterCount = pxFMV->m_iRegisterCount - 1;
    if (pxFMV->m_iRegisterCount <= 0) {
        Asura_GUIMenu_FMV_System::DeleteFMV(iHandle);
        pxFMV = NULL;
    }
    iHandle = -1;
} // pdbx: the closing brace's line entry is line 219
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::FindFMV is line 222, but line 220 is the first free one

// match: 0x00F82B10
Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *Asura_GUIMenu_FMV_System::FindFMV(int iHandle)
{
    Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> *pxElement;
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxData;
    pxElement = Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Front();
    for (; pxElement != NULL; pxElement = pxElement->Next()) {
        pxData = pxElement->Data();
        if (pxData->m_iHandle == iHandle) {
            return pxData;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 236
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::DeleteFMV is line 239, but line 239 is the first free one

// match: 0x00F82BA0
void Asura_GUIMenu_FMV_System::DeleteFMV(int iHandle)
{
    Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> *pxElement;
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxData;
    pxElement = Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Front();
    for (; pxElement != NULL; pxElement = pxElement->Next()) {
        pxData = pxElement->Data();
        if (pxData->m_iHandle == iHandle) {
            Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Remove(pxElement);
            if (pxData->m_pxVideoToTexture != NULL) {
                Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying - 1;
                pxData->m_pxVideoToTexture->Destroy(false);
                pxData->m_pxVideoToTexture = NULL;
            }
            delete pxData;
            break;
        }
    }
} // pdbx: the closing brace's line entry is line 261
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::IsPlaying is line 265, but line 266 is the first free one

// match: 0x00F82CD0
bool Asura_GUIMenu_FMV_System::IsPlaying(int iHandle)
{
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxFMV;
    pxFMV = Asura_GUIMenu_FMV_System::FindFMV(iHandle);
    if (pxFMV == NULL) {
        return false;
    }
    if (pxFMV->m_pxVideoToTexture == NULL) {
        return false;
    }
    if (pxFMV->m_pxVideoToTexture->GetPlayerState() == Asura_VideoToTexture::PLAYER_STATE_PLAYING) {
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 286
































// match: 0x00F82D60
bool Asura_GUIMenu_FMV_System::Play(int iHandle)
{
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxFMV = Asura_GUIMenu_FMV_System::FindFMV(iHandle);
    if (pxFMV == NULL) {
        return false;
    }
    if (pxFMV->m_bInvalid == true) {
        return false;
    }
    if (pxFMV->m_pxVideoToTexture != NULL) {
        if (pxFMV->m_pxVideoToTexture->GetPlayerState() == Asura_VideoToTexture::PLAYER_STATE_INITIALISED) {
            pxFMV->m_pxVideoToTexture->SetPlayFlags(pxFMV->m_eFlags);
            pxFMV->m_pxVideoToTexture->SetUseGameTimeScale(false);
            pxFMV->m_pxVideoToTexture->SetSRGB(false);
            if (pxFMV->m_pxVideoToTexture->Open(pxFMV->m_xFilename.GetString(), pxFMV->m_iTextureRTIndex, pxFMV->m_uSoundTrackIndex) == true) {
                pxFMV->m_uHeartBeatFrameNum = Asura_Timers::GetFrameNumber();
                pxFMV->m_uFrameNumStarted = Asura_Timers::GetFrameNumber();
                pxFMV->m_iPlayCount = pxFMV->m_iPlayCount + 1;
                return true;
            }
            pxFMV->m_bInvalid = true;
            pxFMV->m_pxVideoToTexture->Destroy(false);
            pxFMV->m_pxVideoToTexture = NULL;
            Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying - 1;
            return false;
        }
        pxFMV->m_uHeartBeatFrameNum = Asura_Timers::GetFrameNumber();
        pxFMV->m_iPlayCount = pxFMV->m_iPlayCount + 1;
        return true;
    }
    if (Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying >= 1u) {
        return false;
    }
    Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> *pxElement = Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Front();
    for (; pxElement != NULL; pxElement = pxElement->Next()) {
        Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxData = pxElement->Data();
        if (pxData != pxFMV && pxData->m_iTextureRTIndex == pxFMV->m_iTextureRTIndex && pxData->m_pxVideoToTexture != NULL) {
            return false;
        }
    }


















































    Asura_VideoToTexture *pxVideoToTexture = new Asura_VideoToTexture();
    if (pxVideoToTexture != NULL) {
        pxFMV->m_pxVideoToTexture = pxVideoToTexture;
        pxFMV->m_uHeartBeatFrameNum = Asura_Timers::GetFrameNumber();
        pxFMV->m_uFrameNumStarted = Asura_Timers::GetFrameNumber();
        Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying + 1;
        if (pxFMV->m_pxVideoToTexture->GetPlayerState() == Asura_VideoToTexture::PLAYER_STATE_INITIALISED) {
            pxFMV->m_pxVideoToTexture->SetPlayFlags(pxFMV->m_eFlags);
            pxFMV->m_pxVideoToTexture->SetUseGameTimeScale(false);
            pxFMV->m_pxVideoToTexture->SetSRGB(false);
            if (pxFMV->m_pxVideoToTexture->Open(pxFMV->m_xFilename.GetString(), pxFMV->m_iTextureRTIndex, pxFMV->m_uSoundTrackIndex) == true) {
                pxFMV->m_uHeartBeatFrameNum = Asura_Timers::GetFrameNumber();
                pxFMV->m_uFrameNumStarted = Asura_Timers::GetFrameNumber();
                pxFMV->m_iPlayCount = pxFMV->m_iPlayCount + 1;
                return true;
            }
            pxFMV->m_bInvalid = true;
            pxFMV->m_pxVideoToTexture->Destroy(false);
            pxFMV->m_pxVideoToTexture = NULL;
            Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying - 1;
            return false;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 428
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::Stop is line 434, but line 439 is the first free one

// match: 0x00F831C0
void Asura_GUIMenu_FMV_System::Stop(int iHandle)
{
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxFMV;
    pxFMV = Asura_GUIMenu_FMV_System::FindFMV(iHandle);
    if (pxFMV == NULL) {
        return;
    }
    if (pxFMV->m_pxVideoToTexture == NULL) {
        return;
    }
    pxFMV->m_iPlayCount = pxFMV->m_iPlayCount - 1;
    if (pxFMV->m_iPlayCount <= 0) {
        Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying - 1;
        pxFMV->m_pxVideoToTexture->Destroy(false);
        pxFMV->m_pxVideoToTexture = NULL;
    }
} // pdbx: the closing brace's line entry is line 455
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::StopAllForced is line 460, but line 459 is the first free one

// match: 0x00F83270
void Asura_GUIMenu_FMV_System::StopAllForced()
{
    Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> *pxElement;
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxData;
    pxElement = Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Front();
    for (; pxElement != NULL; pxElement = pxElement->Next()) {
        pxData = pxElement->Data();
        if (pxData->m_pxVideoToTexture != NULL) {
            pxData->m_iPlayCount = 0;
            Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying = Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying - 1;
            pxData->m_pxVideoToTexture->Destroy(false);
            pxData->m_pxVideoToTexture = NULL;
        }
    }
} // pdbx: the closing brace's line entry is line 474
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::GetVideoToTexture is line 481, but line 478 is the first free one

// match: 0x00F83330
Asura_VideoToTexture *Asura_GUIMenu_FMV_System::GetVideoToTexture(int iHandle)
{
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxFMV;
    pxFMV = Asura_GUIMenu_FMV_System::FindFMV(iHandle);
    if (pxFMV == NULL) {
        return NULL;
    }
    pxFMV->m_uHeartBeatFrameNum = Asura_Timers::GetFrameNumber();
    return pxFMV->m_pxVideoToTexture;
} // pdbx: the closing brace's line entry is line 492
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::ValidateHandle is line 496, but line 493 is the first free one

// match: 0x00F833B0
bool Asura_GUIMenu_FMV_System::ValidateHandle(int &iHandle)
{
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxFMV;
    pxFMV = Asura_GUIMenu_FMV_System::FindFMV(iHandle);
    if (pxFMV == NULL) {
        iHandle = -1;
        return false;
    }
    return true;
} // pdbx: the closing brace's line entry is line 506



// match: 0x00F83420
void Asura_GUIMenu_FMV_System::HeartBeat(int iHandle)
{
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxFMV;
    pxFMV = Asura_GUIMenu_FMV_System::FindFMV(iHandle);
    if (pxFMV == NULL) {
        return;
    }
    pxFMV->m_uHeartBeatFrameNum = Asura_Timers::GetFrameNumber();
} // pdbx: the closing brace's line entry is line 524
// pdbx: overlap: the first line entry of Asura_GUIMenu_FMV_System::DebugOutput is line 527, but line 525 is the first free one

// match: 0x00F83490
unsigned int Asura_GUIMenu_FMV_System::DebugOutput(unsigned int uCol, unsigned int uRow)
{
    Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> *pxElement;
    Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *pxData;
    Asura_DebugText::AddTextBlock(uCol, uRow++, 0xFFFFFFFFu, 0, "FMV");
    Asura_DebugText::AddTextBlock(uCol, uRow++, 0xFFFFFFFFu, 0, "                               Texture Reg   Play  Heart  Frame");
    Asura_DebugText::AddTextBlock(uCol, uRow++, 0xFFFFFFFFu, 0, "FMV Name                       Index   Count Count Beat   Started Playing");
    pxElement = Asura_GUIMenu_FMV_System::s_xRegisteredFMV.Front();
    for (; pxElement != NULL; pxElement = pxElement->Next()) {
        pxData = pxElement->Data();
        if (pxData->m_pxVideoToTexture != NULL) {
            Asura_DebugText::AddTextBlock(uCol, uRow, 0xFF00FF00, 0, "%-30s %-7d %-5d %-5d %-6d %-7d (Yes)", pxData->m_xFilename.GetString(), pxData->m_iTextureRTIndex, pxData->m_iRegisterCount, pxData->m_iPlayCount, pxData->m_uHeartBeatFrameNum, pxData->m_uFrameNumStarted);
        } else {

            Asura_DebugText::AddTextBlock(uCol, uRow, 0xFFFFFFFFu, 0, "%-30s %-7d %-5d %-5d %-6d %-7d", pxData->m_xFilename.GetString(), pxData->m_iTextureRTIndex, pxData->m_iRegisterCount, pxData->m_iPlayCount, pxData->m_uHeartBeatFrameNum, pxData->m_uFrameNumStarted);
        }

        uRow = uRow + 1;
    }


    return uRow;
}






// match: 0x00F836A0
Asura_GUIMenu_Element_FMV::Asura_GUIMenu_Element_FMV()
{
    m_usType = 1006;



    m_iHandle = -1;
    m_bPlaying = false;

    m_uSoundTrackIndex = 0u;
    m_bPlaySound = true;
    m_bLoop = false;
    m_bAlpha = false;
}



// match: 0x00F83820
Asura_GUIMenu_Element_FMV::~Asura_GUIMenu_Element_FMV()
{




    Stop();

    Asura_GUIMenu_FMV_System::DeregisterFMV(m_iHandle);

}



// match: 0x00F838B0
void Asura_GUIMenu_Element_FMV::Copy(const Asura_GUIMenu_Root *pxSource)
{
    const Asura_GUIMenu_Element_FMV *pxSourceImage;
    Asura_GUIMenu_Element_Image::Copy(pxSource);
    pxSourceImage = static_cast<const Asura_GUIMenu_Element_FMV *>(pxSource);

    m_xFMVName = pxSourceImage->m_xFMVName;
    m_uSoundTrackIndex = pxSourceImage->m_uSoundTrackIndex;
    m_bPlaySound = pxSourceImage->m_bPlaySound;
    m_bLoop = pxSourceImage->m_bLoop;
    m_bAlpha = pxSourceImage->m_bAlpha;
    RegisterFMV();
} // pdbx: the closing brace's line entry is line 610

// match: 0x00F83990
void Asura_GUIMenu_Element_FMV::RegisterFMV()
{
    Asura_GUIMenu_FMV_System::DeregisterFMV(m_iHandle);
    if (GetTexture() != -1 && !m_xFMVName.IsBlank()) {
        m_iHandle = Asura_GUIMenu_FMV_System::RegisterFMV(m_xFMVName.GetString(), GetTexture(), m_uSoundTrackIndex, m_bPlaySound, m_bLoop, m_bAlpha);
    }
} // pdbx: the closing brace's line entry is line 632
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_FMV::SetFMVFilename is line 635, but line 637 is the first free one

// match: 0x00F83AD0
void Asura_GUIMenu_Element_FMV::SetFMVFilename(Asura_String xFilename)
{
    m_xFMVName = xFilename;
} // pdbx: the closing brace's line entry is line 637
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_FMV::Play is line 643, but line 644 is the first free one

// match: 0x00F83B40
void Asura_GUIMenu_Element_FMV::Play()
{
    if (m_bPlaying == true) {
        m_bPlaying = Asura_GUIMenu_FMV_System::IsPlaying(m_iHandle);
        if (m_bPlaying == true) {
            Asura_GUIMenu_FMV_System::HeartBeat(m_iHandle);
        }
    }
    if (!m_bPlaying) {
        Asura_GUIMenu_FMV_System::ValidateHandle(m_iHandle);

        if (!IsHiddenByConditionVar()) {
            if (!IsRenderingDisabled() && m_iHandle != -1) {


                m_bPlaying = Asura_GUIMenu_FMV_System::Play(m_iHandle);



            }
        }
    }
} // pdbx: the closing brace's line entry is line 668
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_FMV::Stop is line 671, but line 670 is the first free one

// match: 0x00F83CB0
void Asura_GUIMenu_Element_FMV::Stop()
{
    if (m_iHandle != -1 && m_bPlaying == true) {
        Asura_GUIMenu_FMV_System::Stop(m_iHandle);
        m_bPlaying = false;
    }
}


// match: 0x00F83D40
void Asura_GUIMenu_Element_FMV::Update(float fElapsedTime)
{
    Asura_GUIMenu_Element_Base::Update(fElapsedTime);
    bool bPlayAllowed = !IsHiddenByConditionVar() && !IsRenderingDisabled();
    if (!bPlayAllowed && m_bPlaying) {
        Stop();
    } else if (bPlayAllowed && !m_bPlaying && m_bFMVAllowAutoplayInUpdate) {
        Play();
    }
} // pdbx: the closing brace's line entry is line 701
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_FMV::Render is line 706, but line 703 is the first free one

// match: 0x00F83E50
void Asura_GUIMenu_Element_FMV::Render(unsigned int uState)
{
    Asura_GUIMenu_Element_Image::Render(uState);
} // pdbx: the closing brace's line entry is line 708
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_FMV::Render is line 713, but line 710 is the first free one

// match: 0x00F83EB0
void Asura_GUIMenu_Element_FMV::Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds)
{


    if (m_bPlaying == true) {
        Asura_GUIMenu_FMV_System::HeartBeat(m_iHandle);
    }


    Asura_GUIMenu_Element_Image::Render(uState, xBounds);
}





































// match: 0x00F83F40
void Asura_GUIMenu_Element_FMV::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    char acName[256];

    Asura_GUIMenu_Element_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);


    xStream >> m_axUV[0].u;
    xStream >> m_axUV[0].v;
    xStream >> m_axUV[1].u;
    xStream >> m_axUV[1].v;

    xStream >> m_uHashTextureName;

    Asura_String xTextureName;
    xStream.ReadString(acName, 256u);
    xTextureName = acName;
    SetTexture(xTextureName, true);

    xStream >> m_fRotation;

    xStream.ReadString(acName, 256u);
    m_xFMVName = acName;

    xStream >> m_uSoundTrackIndex;

    xStream >> m_bPlaySound;
    xStream >> m_bLoop;

    if (uChunkVersion >= 1u) {

        xStream >> m_bAlpha;
    }


    ReadAllChildObjects(xStream, this);

    RegisterFMV();
}


// match: 0x00F841A0
bool Asura_GUIMenu_Element_FMV::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    m_bFMVAllowAutoplayInUpdate = true;




    m_bPlaying = false;

    return true;
}


// match: 0x00F84200
bool Asura_GUIMenu_Element_FMV::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    m_bFMVAllowAutoplayInUpdate = false;

    Stop();

    return true;
}

// pdbx: globals the PDB places in Asura_GUIMenu_Element_FMV.obj (their lines are not recorded):
//   0x01A2E6D8  int Asura_GUIMenu_FMV_System::s_iNextHandle;
//   0x01BAAC98  unsigned int Asura_GUIMenu_FMV_System::s_uNumMoviesPlaying;
//   0x01BAACAC  void (__cdecl *Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::s_pMemReturnFuncPtr)(void *);
//   0x01BAACB0  void *(__cdecl *Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::s_pMemSupplyFuncPtr)();

// pdbx: functions the PDB places in Asura_GUIMenu_Element_FMV.obj whose lines are in other files (or that have none):
//   0x00F846C0  Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:47
//   0x00F84440  Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:53
//   0x00F84480  Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::Data  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:56
//   0x00F84750  Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::SetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:59
//   0x00F84680  Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::~Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:62
//   0x00F847A0  Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:68
//   0x00F84800  Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::SetPrev  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:73
//   0x00F84860  Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:101
//   0x00F848C0  Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::~Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:113
//   0x00F84910  Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::Clear  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:126
//   0x00F84260  Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::Push_Back  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:160
//   0x00F84530  Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:162
//   0x00F842C0  Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::Front  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:181
//   0x00F84300  Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::Remove  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:247
//   0x00F83120  Asura_VideoToTexture::SetUseGameTimeScale  c:\sourcecode\asura_root\asura\independent\fmv\asura_videototexture.h:178
//   0x00F83170  Asura_VideoToTexture::SetSRGB  c:\sourcecode\asura_root\asura\independent\fmv\asura_videototexture.h:270
//   0x00F83A90  Asura_GUIMenu_Element_Image::GetTexture  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:215
//   0x00F83770  Asura_GUIMenu_Element_Image::GetStaticPopulationCallback  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:225
//   0x00F83C60  Asura_GUIMenu_Root::IsHiddenByConditionVar  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:594
//   0x00F82540  Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV::`scalar deleting destructor'  (no line entries)
//   0x00F825B0  Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV::~Asura_GUIMenu_FMV  (no line entries)
//   0x00F82A00  Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV::Asura_GUIMenu_FMV  (no line entries)
//   0x00F837B0  Asura_GUIMenu_Element_FMV::`scalar deleting destructor'  (no line entries)
//   0x00F844C0  Asura_ListElt<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *>::`scalar deleting destructor'  (no line entries)
//   0x018FF230  `dynamic atexit destructor for 'Asura_GUIMenu_FMV_System::s_xRegisteredFMV''  (no line entries)
