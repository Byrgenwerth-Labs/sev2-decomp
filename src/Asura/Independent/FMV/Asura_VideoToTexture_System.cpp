#include "FMV/Asura_VideoToTexture_System.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Debugging/Asura_Logfile.h"



















// data: 0x01A30E88
const char *szPRIMITIVE_RENDER_CATEGORY_FMV = "FMV";
// guess: the category passed to IsCategoryActive is Asura_GetHashID("FMV").
#define PRIMITIVE_RENDER_CATEGORY_FMV 0x18C8F

// The list instantiations and s_pMemReturnFuncPtr need template definitions in Collections/Deprecated/Asura_LinkList.h.
// data: 0x01E5CC74
Asura_LinkList<Asura_VideoToTexture *> Asura_VideoToTexture_System::s_xVideoStorage;






// match: 0x013BC3C0
void Asura_VideoToTexture_System::Initialise()
{




    Platform_Initialise();


    Asura_Primitive_Render::RegisterCategory(szPRIMITIVE_RENDER_CATEGORY_FMV, false);


    Asura_String xCodecStr("Unknown");
    Asura_VideoToTexture::GetCodecVersionString(xCodecStr);
    ASURA_OUTPUT_TO_DEBUGGER("FMV Codec: %s\n", xCodecStr.GetString());
}






// match: 0x013BC4A0
void Asura_VideoToTexture_System::Reset()
{
    Platform_Reset();

    ASURA_ASSERT(s_xVideoStorage.Size() == 0, "Video to texture system still contains elements on reset");


    Asura_ListElt<Asura_VideoToTexture *> *pxElement = s_xVideoStorage.Front();
    while (pxElement) {

        Asura_ListElt<Asura_VideoToTexture *> *pxCurrentElement = pxElement;
        pxElement = pxElement->Next();
        Asura_VideoToTexture *pxData = pxCurrentElement->Data();
        s_xVideoStorage.Remove(pxCurrentElement);
        pxData->Destroy(true);
    }
}







// match: 0x013BC5B0
void Asura_VideoToTexture_System::Render()
{
    Asura_ListElt<Asura_VideoToTexture *> *pxElement;
    for (pxElement = s_xVideoStorage.Front(); pxElement; pxElement = pxElement->Next()) {

        Asura_VideoToTexture *pxData = pxElement->Data();
        pxData->Render();
    }
}








// match: 0x013BC640
void Asura_VideoToTexture_System::Render_Subtitles()
{
    Asura_ListElt<Asura_VideoToTexture *> *pxElement;
    for (pxElement = s_xVideoStorage.Front(); pxElement; pxElement = pxElement->Next()) {

        Asura_VideoToTexture *pxData = pxElement->Data();
        Asura_VideoToTexture::PLAYER_STATE xPlayerState = pxData->GetPlayerState();
        if (Asura_VideoToTexture::GetSubtitleCallback()) {

            if (xPlayerState == Asura_VideoToTexture::PLAYER_STATE_PLAYING) {

                Asura_VideoToTexture::GetSubtitleCallback()(pxData->GetStrippedFilenameHash(), pxData->GetPlayedTimeInSeconds());
            }
        }
    }
}






// match: 0x013BC790
void Asura_VideoToTexture_System::Shutdown()
{

    Reset();

    Platform_Shutdown();
}






// match: 0x013BC7E0
void Asura_VideoToTexture_System::Update()
{

    if (Asura_Primitive_Render::IsCategoryActive(PRIMITIVE_RENDER_CATEGORY_FMV)) {

        Asura_Primitive_Render::SetRenderParams(0.0f, PRIMITIVE_RENDER_CATEGORY_FMV, true);
        Asura_Primitive_Render::DrawConsoleText("Currently playing FMV's:");
        Asura_Primitive_Render::DrawConsoleText(" ");
    }


    Asura_ListElt<Asura_VideoToTexture *> *pxElement = s_xVideoStorage.Front();
    while (pxElement) {

        Asura_ListElt<Asura_VideoToTexture *> *pxCurrentElement = pxElement;
        pxElement = pxElement->Next();
        Asura_VideoToTexture *pxData = pxCurrentElement->Data();


        pxData->Update();


        if (Asura_Primitive_Render::IsCategoryActive(PRIMITIVE_RENDER_CATEGORY_FMV)) {

            pxData->RenderDebugInfo();
        }

    }


    if (Asura_Primitive_Render::IsCategoryActive(PRIMITIVE_RENDER_CATEGORY_FMV)) {

        Asura_Primitive_Render::DrawConsoleText("--------------------------------------------------------------");
    }


    Platform_Update();
}






// match: 0x013BC910
bool Asura_VideoToTexture_System::RemoveVideo(Asura_VideoToTexture *pxVideo)
{
    return s_xVideoStorage.Remove(pxVideo);
}
