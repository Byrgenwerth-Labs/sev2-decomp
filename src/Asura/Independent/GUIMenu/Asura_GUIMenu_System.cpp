#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Debugging/Asura_Logfile.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_GUIMenu_Message.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_CommandManager.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Element_StatusText.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Element_Path.h"
#include "GUIMenu/Asura_GUIMenu_Element_Animation.h"
#include "GUIMenu/Asura_GUIMenu_Element_FMV.h"
#include "GUIMenu/Asura_GUIMenu_Element_Custom.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Group.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Button.h"
#include "GUIMenu/Asura_GUIMenu_Widget_CheckBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Slider.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ProgressBar.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_TextListBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListView.h"
#include "GUIMenu/Asura_GUIMenu_Widget_TextBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_AnimatingImage.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Grid.h"
#include "GUIMenu/Asura_GUIMenu_Widget_DropDown.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Numeric.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_TextureManagement.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Collections/Deprecated/Asura_LinkList.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Debugging/Asura_DebugOverlay.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "Input/Asura_ControlManager.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Core/Asura_LocalisedText.h"
#include "Core/Asura_HashedLocalisedText.h"
// data: 0x01BAB2F4
bool Asura_GUIMenu_System::s_bInitialised = false;
// data: 0x01A2E9B8
bool Asura_GUIMenu_System::s_bLoadGenericAudioDataDuringInitialisation = true;
// data: 0x01BAB2F8
Asura_ControlMap *Asura_GUIMenu_System::s_pxMenuControlMaps = NULL;
// data: 0x01BAB2FC
unsigned int Asura_GUIMenu_System::s_uControlMapIndexInUse = 0;
// data: 0x01BAB2F5
bool Asura_GUIMenu_System::s_bControlMapOnStack = false;
// data: 0x01BAB300
unsigned int Asura_GUIMenu_System::s_uTextInputID = 0;
// data: 0x01BAB304
float Asura_GUIMenu_System::s_fLastHAxisValue = 0.0f;
// data: 0x01BAB308
float Asura_GUIMenu_System::s_fLastVAxisValue = 0.0f;
// data: 0x01A2E9B9
bool Asura_GUIMenu_System::s_bShouldUpdateControls = true;
// data: 0x01BAB30C
unsigned int Asura_GUIMenu_System::s_uButtonInput = 0;
// data: 0x01BAB070
Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::s_apxMenuPages[ASURA_GUIMENU_MAX_MENU_PAGES];
// data: 0x01BAAFD0
unsigned char Asura_GUIMenu_System::s_aucMenuPageUsageFlags[ASURA_GUIMENU_MAX_MENU_PAGES];
// data: 0x01BAB314
unsigned int Asura_GUIMenu_System::s_uMenuPageCount = 0;
// data: 0x01BAAFAC
Asura_GUIMenu_Defered_Menu_Link Asura_GUIMenu_System::s_axDeferedMenuPages[4];
// data: 0x01A2E9BC
int Asura_GUIMenu_System::s_iSelectedMenuIndex = -1;

// data: 0x01BAB33D
bool Asura_GUIMenu_System::s_bNeedToUseRenderTarget = false;
// data: 0x01BAB344
int Asura_GUIMenu_System::s_iOldCursorX = 0;
// data: 0x01BAB348
int Asura_GUIMenu_System::s_iOldCursorY = 0;

















// data: 0x01BAB380
Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *> Asura_GUIMenu_System::s_xRenderUpdateMenuPages; // dynamic initializer 0x018C5EC0
// data: 0x01BAB310
Asura_Mempool *Asura_GUIMenu_System::s_pxRenderUpdateDataMempool = NULL;
// data: 0x01BAB2F6
bool Asura_GUIMenu_System::s_bDidGUIRenderAnythingThisFrame = false;
// data: 0x01BAAE30
Asura_GUIMenu_System::SoundEventEntry Asura_GUIMenu_System::s_xSoundsEntries[30];
// data: 0x01A2E9BB
bool Asura_GUIMenu_System::s_bGUIMenuInputEnabled = true;
// data: 0x01BAB340
Asura_GUIMenu_RenderTargetData *Asura_GUIMenu_System::s_pxRenderTarget = NULL;
// data: 0x01BAB33C
bool Asura_GUIMenu_System::s_bIsCurrentlyRenderingToTarget = false;

// data: 0x01BAB390
Asura_StringBuffer<64> Asura_GUIMenu_System::s_xUniqueName; // dynamic initializer 0x018C5F20
// data: 0x01BAAFA8
unsigned int Asura_GUIMenu_System::s_uUniqueMenuNumber = 0;
// data: 0x01BAAFA4
unsigned int Asura_GUIMenu_System::s_uUniqueWidgetNumber = 0;
// data: 0x01BAAFA0
unsigned int Asura_GUIMenu_System::s_uUniqueElementNumber = 0;
// data: 0x01BAB324
int Asura_GUIMenu_System::s_iLanguage = 0;
// data: 0x01BAAE2C
bool Asura_GUIMenu_System::s_bAllowBack = false;
// data: 0x01BAAF9C
int Asura_GUIMenu_System::s_iConsoleVar_ActiveWidget = 0;
// data: 0x01BAAF98
int Asura_GUIMenu_System::s_iConsoleVar_LastActiveWidget = 0;
// data: 0x01BAB2F0
int Asura_GUIMenu_System::s_iConsoleVar_FocusedPage = 0;
// data: 0x01BAAE2D
bool Asura_GUIMenu_System::s_bConsoleVar_SuppressingInput = false;
// data: 0x01BAB2F7
bool Asura_GUIMenu_System::s_bRenderDebugInfo = false;

// data: 0x01BAB3D0
Asura_Vector_2 Asura_GUIMenu_System::s_xAutoMenuSizeDims; // dynamic initializer 0x018C5F70
// data: 0x01BAB3D8
Asura_Vector_2 Asura_GUIMenu_System::s_xAutoMenuOffsetDims(0.0f, 0.0f); // dynamic initializer 0x018C5FC0
// data: 0x01BAB3E0
Asura_Vector_2 Asura_GUIMenu_System::s_xVirtualResolution(0.0f, 0.0f); // dynamic initializer 0x018C6020
// data: 0x01BAB3E8
Asura_Vector_2 Asura_GUIMenu_System::s_xVirtualScreenScale(0.0f, 0.0f); // dynamic initializer 0x018C6080
// data: 0x01BAB31C
bool Asura_GUIMenu_System::s_bRenderDebugBounds = false;
// data: 0x01BAB31D
bool Asura_GUIMenu_System::s_bRenderSafetyBorder = false;
// data: 0x01BAB31E
bool Asura_GUIMenu_System::s_bRenderFunctionalInfo = false;
// data: 0x01BAB31F
bool Asura_GUIMenu_System::s_bRenderAnimatorInfo = false;
// data: 0x01A2E9BA
bool Asura_GUIMenu_System::s_bRenderAnimatorInfoPlayingOnly = true;
// data: 0x01BAB318
void (*Asura_GUIMenu_System::s_pfMessageCallback)(const Asura_Message_GUIMenu_Notify *) = NULL;
// data: 0x01BAB320
bool Asura_GUIMenu_System::s_bUseCursor = false;
// data: 0x01BAB321
bool Asura_GUIMenu_System::s_bAllowCursorDeselect = false;
// data: 0x01BAB322
bool Asura_GUIMenu_System::s_bAutoMenuSizesSet = false;

// data: 0x01BAB3F0
Asura_TemplateHashTree<Asura_GUIMenu_Menu_Widget_Match> Asura_GUIMenu_System::s_xFastWidgetLookUpTree; // dynamic initializer 0x018C60E0
// data: 0x01BAB328
unsigned int Asura_GUIMenu_System::s_uPageHandlingInput = 0;
// data: 0x01BAB32C
const Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::s_pxLoadingMenu = NULL;
// data: 0x01BAB330
void (*Asura_GUIMenu_System::s_pfnProjectPostInitialiseCallback)() = NULL;
// data: 0x01BAB334
void (*Asura_GUIMenu_System::s_pfnProjectPreResetCallback)() = NULL;
// data: 0x01BAB338
void (*Asura_GUIMenu_System::s_pfnProjectPreShutdownCallback)() = NULL;
// data: 0x01BAAFCC
void (*Asura_GUIMenu_System::s_pfnMenuPageOpenCallback)(const char *) = NULL;
// data: 0x01A2E9C0
float Asura_GUIMenu_System::s_fMenuSystemSpeed = 1.0f;
// data: 0x01BAB323
bool Asura_GUIMenu_System::s_bRenderWidescreenBarsThisFrame = false;

// match: 0x00FB0C80

Asura_GUIMenu_RenderTargetData::Asura_GUIMenu_RenderTargetData()
{
    m_iTextureRTIndex = -1;
}
// match: 0x00FB0D80
const Asura_String *Asura_GUIMenu_RenderTargetData::GetTextureRTName() const
{
    return Asura_Texture_Management::GetTextureName(m_iTextureRTIndex);
}

// match: 0x00FB0DE0

void Asura_GUIMenu_System::Initialise()
{












































    Asura_GUIMenu_Animator_Storage::Initialise();

    Asura_GUIMenu_Audio::Initialise();
    if (Asura_GUIMenu_System::s_bLoadGenericAudioDataDuringInitialisation) {

        Asura_GUIMenu_System::LoadGenericAudioData();
    }

    Asura_GUIMenu_System::Reset();

    Asura_GUIMenu_System::ClearLocalVariables();

    Asura_GUIMenu_System::InitSoundEntries();

    Asura_GUIMenu_FMV_System::Initialise();









    Asura_GUIMenu_System::Platform_InitInputMappings();

    Asura_GUIMenu_System::AddConsoleCmdsAndVars();

    Asura_GUIMenu_System::s_xFastWidgetLookUpTree.Reset();

    if (Asura_GUIMenu_System::s_pfnProjectPostInitialiseCallback != NULL) {

        Asura_GUIMenu_System::s_pfnProjectPostInitialiseCallback();
    }

    for (unsigned int i = 0; i < 4; ++i) {

        Asura_GUIMenu_System::s_axDeferedMenuPages[i].pxMenuPage = NULL;
        Asura_GUIMenu_System::s_axDeferedMenuPages[i].pxWaitForMenuPageToClose = NULL;
    }

    Asura_GUIMenu_System::InitialisePageLists();

    Asura_GUIMenu_System::s_bNeedToUseRenderTarget = false;

    Asura_GUIMenu_System::s_bInitialised = true;

    Asura_GUIMenu_MessageBox_System::Initialise();
}

// match: 0x00FB0EF0

void Asura_GUIMenu_System::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddVar(L"GUIMenu.ActiveWidget", &Asura_GUIMenu_System::s_iConsoleVar_ActiveWidget, 0x80000000, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"GUIMenu.LastActiveWidget", &Asura_GUIMenu_System::s_iConsoleVar_LastActiveWidget, 0x80000000, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"GUIMenu.FocusedPage", &Asura_GUIMenu_System::s_iConsoleVar_FocusedPage, 0x80000000, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"GUIMenu.SuppressingInput", &Asura_GUIMenu_System::s_bConsoleVar_SuppressingInput);
    Asura_CommandConsole::AddCmd(L"GUIMenu.OpenPage", Asura_GUIMenu_System::ConsoleCmd_OpenMenuPage);
    Asura_CommandConsole::AddCmd(L"GUIMenu.ChangePage", Asura_GUIMenu_System::ConsoleCmd_ChangeMenuPage);
    Asura_CommandConsole::AddCmd(L"GUIMenu.PlayMusicTrack", Asura_GUIMenu_System::ConsoleCmd_PlayMusicTrack);
    Asura_CommandConsole::AddCmd(L"GUIMenu.StopMusic", Asura_GUIMenu_System::ConsoleCmd_StopMusic);

    Asura_CommandConsole::AddVar(L"GUIMenu.Lang", &Asura_GUIMenu_System::s_iLanguage, 0, 31).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"GUIMenu.AllowBack", &Asura_GUIMenu_System::s_bAllowBack).MakeReadOnly();


    Asura_CommandConsole::AddVar(L"GUIMenu.RenderDebugInfo", &Asura_GUIMenu_System::s_bRenderDebugInfo);
    Asura_CommandConsole::AddVar(L"GUIMenu.RenderDebugBounds", &Asura_GUIMenu_System::s_bRenderDebugBounds);
    Asura_CommandConsole::AddVar(L"GUIMenu.RenderFunctionalInfo", &Asura_GUIMenu_System::s_bRenderFunctionalInfo);
    Asura_CommandConsole::AddVar(L"GUIMenu.RenderAnimatorInfo", &Asura_GUIMenu_System::s_bRenderAnimatorInfo);
    Asura_CommandConsole::AddVar(L"GUIMenu.RenderAnimatorInfo.ShowPlayingOnly", &Asura_GUIMenu_System::s_bRenderAnimatorInfoPlayingOnly);
    Asura_CommandConsole::AddVar(L"GUIMenu.RenderSafetyBorder", &Asura_GUIMenu_System::s_bRenderSafetyBorder);


    Asura_GUIMenu_MessageBox_System::AddConsoleCmdsAndVars();
}

// match: 0x00FB10E0
// stop: byte-identical; relocation CRC differs only by $LN label base +1 (one more internal label in the original)
void Asura_GUIMenu_System::CreateRenderTarget()
{
    if (s_bNeedToUseRenderTarget == true) {



        NotifyVideoModeChange();

        Asura_Vector_2 xScreenSize(1280.0f, 720.0f);

        int iTex = Asura_Texture_Management::GetTextureIndex("/GUIMenu_Output.bmp");















        if (xScreenSize.x == 0.0f || xScreenSize.y == 0.0f) {

            xScreenSize.x = 1280.0f;
            xScreenSize.y = 720.0f;
        }
        if (!Platform_InitialiseRenderTarget(iTex, static_cast<unsigned int>(xScreenSize.x), static_cast<unsigned int>(xScreenSize.y))) {

            s_bNeedToUseRenderTarget = false;
        }
    }
}
// match: 0x00FB12A0
void Asura_GUIMenu_System::DestroyRenderTarget()
{
    if (s_pxRenderTarget != NULL) {

        s_pxRenderTarget->Shutdown();
        delete s_pxRenderTarget;
        s_pxRenderTarget = NULL;
    }
}

// match: 0x00FB13D0

void Asura_GUIMenu_System::Reset()
{
    Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();

    ResetSoundEntries();

    Asura_GUIMenu_FMV_System::Reset();

    if (s_pfnProjectPreResetCallback != NULL) {

        s_pfnProjectPreResetCallback();
    }

    ResetPageLists();

    ReleaseAllMenuPages();
    Asura_GUIMenu_Animator_Storage::Reset();




    s_xFastWidgetLookUpTree.Reset();

    ResetRenderTargets();
}
// match: 0x00FB1470
void Asura_GUIMenu_System::ResetRenderTargets()
{

    DestroyRenderTarget();
    s_bNeedToUseRenderTarget = false;

}

// match: 0x00FB14C0

void Asura_GUIMenu_System::Shutdown()
{
    if (s_pfnProjectPreShutdownCallback != NULL) {

        s_pfnProjectPreShutdownCallback();
    }

    Asura_GUIMenu_MessageBox_System::Shutdown();

    ShutdownSoundEntries();

    Asura_GUIMenu_FMV_System::Shutdown();

    s_xFastWidgetLookUpTree.Reset();





    Platform_ShutdownInputMappings();

    ShutdownPageLists();

    ReleaseAllMenuPages();



    Asura_GUIMenu_Animator_Storage::Shutdown();
    Asura_GUIMenu_Audio::Shutdown();
















    DestroyRenderTarget();

    s_bInitialised = false;
}

// match: 0x00FB1570

void Asura_GUIMenu_System::Update()
{
    if (s_bNeedToUseRenderTarget == true && s_pxRenderTarget == NULL) {

        CreateRenderTarget();
    }

    ASURA_CPU_PROFILE_START(73, "GUIMenu Update");


    Asura_GUIMenu_MessageBox_System::Update();









    UpdateSoundEntries();

    Asura_GUIMenu_FMV_System::Update();

    s_uPageHandlingInput = 0u;
    s_bAllowBack = false;

    if (s_iSelectedMenuIndex != -1) {

        if (s_apxMenuPages[s_iSelectedMenuIndex] != NULL) {

            s_bAllowBack = s_apxMenuPages[s_iSelectedMenuIndex]->CanBackOutOfThisMenu();
        }
    }

    s_uButtonInput = (Platform_ShouldUpdateControls() && s_bShouldUpdateControls) ? Handle_ControllerInput() : 0u;
    Handle_MenuPageUpdate(s_uButtonInput);

    if (!s_bShouldUpdateControls) {
        s_bShouldUpdateControls = true;
    }
    s_bConsoleVar_SuppressingInput = SuppressingInputOnAnyMenuPage();


    Asura_CPUProfile_Renderer::StopProfile(73);
}

// match: 0x00FB16E0

void Asura_GUIMenu_System::Render()
{
    Asura_GUIMenu_System::RenderGUI(false);
}
// match: 0x00FB1730
void Asura_GUIMenu_System::RenderGUI(bool bRenderingToTexture)
{
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_GUI)) {

        return;
    }











    if (bRenderingToTexture == true && s_pxRenderTarget == NULL) {
        return;
    }

    ASURA_CPU_PROFILE_START(74, "GUIMenu Render");




    {
        s_bRenderWidescreenBarsThisFrame = false;


        Asura_GUIMenu_Animator_Sequence::Update();

        Platform_BeginRender();

        if (Platform_ShouldRenderMenuPages()) {

            RenderFromList(bRenderingToTexture);
        }

        if (IsDoingTextInput()) {

            Platform_RenderTextInput();
        }


        bool bRenderWidescreenBars = s_bRenderWidescreenBarsThisFrame;








        if (bRenderWidescreenBars) {

            RenderWidescreenBars();
        }


        if (s_bRenderSafetyBorder && !bRenderingToTexture) {

            Platform_RenderSafetyBorder();
        }
    }








    Platform_EndRender();
    Asura_CPUProfile_Renderer::StopProfile(74);
}
// match: 0x00FB18A0
void Asura_GUIMenu_System::RenderToTarget()
{







    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_GUI)) {
        return;
    }
    if (Asura_GUIMenu_System::s_pxRenderTarget != NULL) {
        Asura_RGBA xColour;
        xColour.Set(0.0f, 0.0f, 0.0f, 1.0f);
        Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::FindFirstActiveRenderToTexturePage();
        if (pxPage != NULL) {
            xColour = pxPage->GetClearColour();
        }
        const unsigned int uOldWidth = Asura_Viewport::GetWidth();
        const unsigned int uOldHeight = Asura_Viewport::GetHeight();
        const float fOldVirtualWidth = Asura_GUIMenu_System::s_xVirtualResolution.x;
        const float fOldVirtualHeight = Asura_GUIMenu_System::s_xVirtualResolution.y;
        const float fPhysicalAspectRatio = Asura_Camera::GetPhysicalScreenAspectRatio();
        Asura_Viewport::Set(1280, 720);
        Asura_Camera::SetPhysicalScreenAspectRatio(1.77777779f);
        Asura_GUIMenu_System::SetVirtualResolution(1280.0f, 720.0f);


        Asura_Render::AllowFullScreenRendering();

        Asura_GUIMenu_System::s_pxRenderTarget->SwitchToUsingRenderTarget();
        Asura_GUIMenu_System::s_pxRenderTarget->SetRenderTarget(xColour);



        Asura_GUIMenu_System::NotifyVideoModeChange();

        Asura_GUIMenu_System::s_bIsCurrentlyRenderingToTarget = true;
        bool bOldSRGBState = Asura_Font_System::GetFontSRGB();
        Asura_Font_System::SetFontSRGB(true);


        Asura_GUIMenu_System::RenderGUI(true);

        Asura_Font_System::SetFontSRGB(bOldSRGBState);
        Asura_GUIMenu_System::s_bIsCurrentlyRenderingToTarget = false;


        Asura_GUIMenu_System::s_pxRenderTarget->ResolveRenderTarget();


        Asura_Viewport::Set(uOldWidth, uOldHeight);
        Asura_Camera::SetPhysicalScreenAspectRatio(fPhysicalAspectRatio);
        Asura_GUIMenu_System::SetVirtualResolution(fOldVirtualWidth, fOldVirtualHeight);


        Asura_Render::ApplyCameraSettings();
        Asura_Render::AllowFullScreenRendering();


        Asura_GUIMenu_System::NotifyVideoModeChange();
    }
}

// match: 0x00FB1DC0

void Asura_GUIMenu_System::EndFrame()
{
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_GUI)) {
        return;
    }
    if (Asura_GUIMenu_System::s_pxRenderTarget != NULL) {

        Asura_GUIMenu_System::s_pxRenderTarget->SwitchToUsingPlaceHolderTexture();
    }
}

// match: 0x00FB1E90

void Asura_GUIMenu_System::RenderWidescreenBars()
{


    if (HasVirtualResolution() == true) {

        float fX = 0.0f;
        float fY = 0.0f;
        float fW = static_cast<float>(Asura_Viewport::GetWidth());
        float fH = static_cast<float>(Asura_Viewport::GetHeight());
        float fPhyAspectRatio = Asura_Camera::GetPhysicalScreenAspectRatio();

















        float fWideScreenAspectRatio = 1.77777779f;


        if (fPhyAspectRatio - 0.001f >= fWideScreenAspectRatio || fWideScreenAspectRatio >= fPhyAspectRatio + 0.001f) {

            if (fPhyAspectRatio > 3.6f) {



                float fBarSize = fW / 3.0f;


                Asura_Render::Overlay.Colour = 0xFF000000;
                Asura_Render::Overlay.m_bGouraudShaded = false;
                Asura_Render::Overlay.TextureIndex = -1;
                Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
                Asura_Render::Overlay.m_bNonRotated = true;

                Asura_Render::Overlay.SetRectXY(fX, fY, fBarSize, fH);

                Asura_Render::Overlay.Render(true);

                Asura_Render::Overlay.SetRectXY(fX + fW - fBarSize, fY, fBarSize, fH);

                Asura_Render::Overlay.Render(true);


                fBarSize = fPhyAspectRatio / 3.0f / fWideScreenAspectRatio;

                fBarSize = 1.0f - fBarSize;

                fBarSize = fBarSize * fH * 0.5f;


                Asura_Render::Overlay.Colour = 0xFF000000;
                Asura_Render::Overlay.m_bGouraudShaded = false;
                Asura_Render::Overlay.TextureIndex = -1;
                Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
                Asura_Render::Overlay.m_bNonRotated = true;

                Asura_Render::Overlay.SetRectXY(fX, fY, fW, fBarSize);

                Asura_Render::Overlay.Render(true);

                Asura_Render::Overlay.SetRectXY(fX, fY + fH - fBarSize, fW, fBarSize);

                Asura_Render::Overlay.Render(true);


            } else if (fWideScreenAspectRatio + 0.001f > fPhyAspectRatio) {

                float fBarSize = fPhyAspectRatio / fWideScreenAspectRatio;

                fBarSize = 1.0f - fBarSize;

                fBarSize = fBarSize * fH * 0.5f;


                Asura_Render::Overlay.Colour = 0xFF000000;
                Asura_Render::Overlay.m_bGouraudShaded = false;
                Asura_Render::Overlay.TextureIndex = -1;
                Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
                Asura_Render::Overlay.m_bNonRotated = true;

                Asura_Render::Overlay.SetRectXY(fX, fY, fW, fBarSize);

                Asura_Render::Overlay.Render(true);

                Asura_Render::Overlay.SetRectXY(fX, fY + fH - fBarSize, fW, fBarSize);

                Asura_Render::Overlay.Render(true);

            } else {

                float fBarSize = fWideScreenAspectRatio / fPhyAspectRatio;

                fBarSize = 1.0f - fBarSize;

                fBarSize = fBarSize * fW * 0.5f;


                Asura_Render::Overlay.Colour = 0xFF000000;
                Asura_Render::Overlay.m_bGouraudShaded = false;
                Asura_Render::Overlay.TextureIndex = -1;
                Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
                Asura_Render::Overlay.m_bNonRotated = true;

                Asura_Render::Overlay.SetRectXY(fX, fY, fBarSize, fH);

                Asura_Render::Overlay.Render(true);

                Asura_Render::Overlay.SetRectXY(fX + fW - fBarSize, fY, fBarSize, fH);

                Asura_Render::Overlay.Render(true);
            }
        }
    }

}

// match: 0x00FB23D0

void Asura_GUIMenu_System::Handle_MenuPageUpdate(unsigned int uButtons)
{




    UpdateFromList(uButtons);


    if (IsDoingTextInput()) {

        Platform_UpdateTextInput();
        bool bCancelled = Platform_IsTextInputCancelled();
        if (Platform_IsTextInputFinished() || bCancelled) {

            EndTextInput(bCancelled);
        }
    }
}

// match: 0x00FB2470

void Asura_GUIMenu_System::EndTextInput(bool bCancelled)
{
    Platform_EndTextInput();




    unsigned int uTextInputID = s_uTextInputID;
    s_uTextInputID = 0u;


    Asura_GUIMenu_Root *pxCaller = FindRootObjectByID(uTextInputID);
    ASURA_ASSERT(pxCaller, "failed to find GUIMenu object");
    if (pxCaller != NULL) {

        pxCaller->TextInputEnded(bCancelled);
    }
}
// match: 0x00FB2570
unsigned int Asura_GUIMenu_System::Handle_ControllerInput()
{
    unsigned int uButtonAction = 0u;
    float fHAxisValue;
    float fVAxisValue;




    if (s_bUseCursor) {

        UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_CLICK, ASURA_GUIMENU_ACTION_BITSHIFT_CLICK);
        UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_CLICK_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_CLICK_HELD);
    }


    if (IsDoingTextInput()) {







        return uButtonAction;
    }

    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_UP, ASURA_GUIMENU_ACTION_BITSHIFT_UP);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_DOWN, ASURA_GUIMENU_ACTION_BITSHIFT_DOWN);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_LEFT, ASURA_GUIMENU_ACTION_BITSHIFT_LEFT);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_RIGHT, ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT);

    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ACCEPT, ASURA_GUIMENU_ACTION_BITSHIFT_ACCEPT);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT1, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT1);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT2, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT2);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT3, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT3);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT4, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT4);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT5, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT5);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT6, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT6);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT7, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT7);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT8, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT8);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT9, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT9);

    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_CANCEL, ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL);

    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_UP_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_UP_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_DOWN_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_DOWN_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_LEFT_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_LEFT_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_RIGHT_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT_HELD);

    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ACCEPT_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ACCEPT_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT1_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT1_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT2_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT2_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT3_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT3_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT4_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT4_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT5_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT5_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT6_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT6_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT7_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT7_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT8_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT8_HELD);
    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT9_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT9_HELD);

    UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_CANCEL_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL_HELD);

    fHAxisValue = s_pxMenuControlMaps[s_uControlMapIndexInUse].GetValue(ASURA_GUIMENU_CONTROL_AXIS_H);
    fVAxisValue = s_pxMenuControlMaps[s_uControlMapIndexInUse].GetValue(ASURA_GUIMENU_CONTROL_AXIS_V);

    if (fHAxisValue > 0.5f) {

        uButtonAction = 1u << ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT_HELD;
        if (0.5f > s_fLastHAxisValue) {

            uButtonAction = 1u << ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT;
        }
    }
    else if (-0.5f > fHAxisValue) {

        uButtonAction = 1u << ASURA_GUIMENU_ACTION_BITSHIFT_LEFT_HELD;
        if (s_fLastHAxisValue > -0.5f) {

            uButtonAction = 1u << ASURA_GUIMENU_ACTION_BITSHIFT_LEFT;
        }
    }

    if (fVAxisValue > 0.5f) {

        uButtonAction = 1u << ASURA_GUIMENU_ACTION_BITSHIFT_DOWN_HELD;
        if (0.5f > s_fLastVAxisValue) {

            uButtonAction = 1u << ASURA_GUIMENU_ACTION_BITSHIFT_DOWN;
        }
    }
    else if (-0.5f > fVAxisValue) {

        uButtonAction = 1u << ASURA_GUIMENU_ACTION_BITSHIFT_UP_HELD;
        if (s_fLastVAxisValue > -0.5f) {

            uButtonAction = 1u << ASURA_GUIMENU_ACTION_BITSHIFT_UP;
        }
    }

    s_fLastHAxisValue = fHAxisValue;
    s_fLastVAxisValue = fVAxisValue;


    if (IsActionRequested(ASURA_GUIMENU_CONTROL_DVS_ACTIVATE)) {


        Asura_DebugVariableSystem::OpenDisplayDVS();
    }



    if (uButtonAction != 0u) {

        uButtonAction = uButtonAction; // RULE-EXCEPTION: R17, target loads and stores uButtonAction to itself here (+0x364)
    }

    return uButtonAction;
}




























































// match: 0x00FB2A20

void Asura_GUIMenu_System::UpdateAction(unsigned int &uCurrentAction, Asura_GUIMenu_System::MenuControls eMapping, Asura_GUIMenu_Action_BitShift eBitShift)
{
    if (uCurrentAction == 0u) {

        uCurrentAction = Asura_GUIMenu_System::IsActionRequested(eMapping) << eBitShift;






    }
}

// match: 0x00FB2A90

bool Asura_GUIMenu_System::IsActionRequested(Asura_GUIMenu_System::MenuControls eMapping)
{
    bool bRetVal = false;

    if (s_bControlMapOnStack && s_pxMenuControlMaps != NULL) {

        return s_pxMenuControlMaps[s_uControlMapIndexInUse].GetValue(eMapping) != 0.0f;
    }

    return bRetVal;
}

// match: 0x00FB2B50

void Asura_GUIMenu_System::RegisterControlEntry(unsigned int uControllerIndex, Asura_GUIMenu_System::MenuControls eControl, int iKeyID, Asura_ControlMapping::KeyHoldType eHoldType, char *pcName)
{
    if (s_pxMenuControlMaps != NULL) {

        ASURA_ASSERT(uControllerIndex < Platform_GetNumControlMaps(), "Asura_GUIMenu_System::RegisterControlEntry - Attempting to add a mapping for a controller index thats not supported.");
        if (uControllerIndex < Platform_GetNumControlMaps()) {

            s_pxMenuControlMaps[uControllerIndex].AddKeyMapping(eControl, iKeyID, eHoldType);

















        }
    }
}













// match: 0x00FB2C30

void Asura_GUIMenu_System::GenerateUniqueMenuName()
{
    char acArray[256];

    Asura_PrintfToBfr(acArray, "MenuPage_%04d", 255u, true, Asura_GUIMenu_System::s_uUniqueMenuNumber);
    Asura_GUIMenu_System::s_xUniqueName = acArray;
    Asura_GUIMenu_System::s_uUniqueMenuNumber = Asura_GUIMenu_System::s_uUniqueMenuNumber + 1;
}
























































































































































































































// match: 0x00FB2D20

void Asura_GUIMenu_System::GenerateUniqueWidgetName(unsigned int uType)
{
    char acArray[256];
    Asura_String xType;

    switch (uType) {


        default:
            xType = "Unknown";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_BUTTON:
            xType = "Button";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX:
            xType = "CheckBox";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_SLIDER:
            xType = "Slider";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX:
            xType = "TextBox";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_TEXTLISTBOX:
            xType = "TextListBox";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_GROUP:
            xType = "Group";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE:
            xType = "AnimImage";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR:
            xType = "ProgressBar";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC:
            xType = "Numeric";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX:
            xType = "ListBox";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY:
            xType = "ListBoxEntry";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTVIEW:
            xType = "ListView";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN:
            xType = "DropDown";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_GRID:
            xType = "Grid";
            break;
    }


    if (uType >= 3000u && uType <= 4000u) {

        xType = "Project";
    }

    Asura_PrintfToBfr(acArray, "Widget_%s_%04d", 255u, true, xType.GetString(), s_uUniqueWidgetNumber);
    s_xUniqueName = acArray;
    s_uUniqueWidgetNumber++;
}

// match: 0x00FB3060

void Asura_GUIMenu_System::GenerateUniqueElementName(unsigned int uType)
{
    char acArray[256];
    Asura_String xType;

    switch (uType) {



        default:
            xType = "Unknown";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE:
            xType = "Image";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_PATH:
            xType = "Path";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_TEXT:
            xType = "Text";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT:
            xType = "StatusText";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_FMV:
            xType = "FMV";
            break;

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM:
            xType = "Custom";
            break;
    }

    Asura_PrintfToBfr(acArray, "Element_%s_%04d", 255u, true, xType.GetString(), s_uUniqueElementNumber);
    s_xUniqueName = acArray;
    s_uUniqueElementNumber++;
}

// match: 0x00FB3290
// stop: instructions and relocations match; temp layout: $T wrap (22 new-expression temps straddle id 94208, needs front-end counter shift +46..+1006 mod 1024; it matched before later edits added symbols above it)
Asura_GUIMenu_Root *Asura_GUIMenu_System::Create(unsigned int uType, const Asura_Bounding_Rectangle &xRect, bool bAddToList)
{
    Asura_GUIMenu_Root *pxItem = NULL;

    switch (uType) {

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_MENUPAGE: pxItem = new Asura_GUIMenu_Menu_Page; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_BUTTON: pxItem = new Asura_GUIMenu_Widget_Button; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX: pxItem = new Asura_GUIMenu_Widget_CheckBox; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_SLIDER: pxItem = new Asura_GUIMenu_Widget_Slider; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX: pxItem = new Asura_GUIMenu_Widget_TextBox; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_TEXTLISTBOX: pxItem = new Asura_GUIMenu_Widget_TextListBox; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_GROUP: pxItem = new Asura_GUIMenu_Widget_Group; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE: pxItem = new Asura_GUIMenu_Widget_AnimatingImage; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR: pxItem = new Asura_GUIMenu_Widget_ProgressBar; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC: pxItem = new Asura_GUIMenu_Widget_Numeric; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN: pxItem = new Asura_GUIMenu_Widget_DropDown; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_GRID: pxItem = new Asura_GUIMenu_Widget_Grid; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE: pxItem = new Asura_GUIMenu_Element_Image; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_TEXT: pxItem = new Asura_GUIMenu_Element_Text; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_PATH: pxItem = new Asura_GUIMenu_Element_Path; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION: pxItem = new Asura_GUIMenu_Element_Animation; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT: pxItem = new Asura_GUIMenu_Element_StatusText; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX: pxItem = new Asura_GUIMenu_Widget_ListBox; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY: pxItem = new Asura_GUIMenu_Widget_ListBoxEntry; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTVIEW: pxItem = new Asura_GUIMenu_Widget_ListView; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_FMV: pxItem = new Asura_GUIMenu_Element_FMV; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM: pxItem = new Asura_GUIMenu_Element_Custom; break;
        default: break;
    }

    InitTypeInstance(uType, pxItem, xRect, bAddToList);

    return pxItem;
}
// match: 0x00FB3D80
Asura_GUIMenu_Element_Text *Asura_GUIMenu_System::CreateTextElementArray(unsigned int uCount)
{
    Asura_GUIMenu_Element_Text *pxItems = new Asura_GUIMenu_Element_Text[uCount];
    Asura_Bounding_Rectangle xRect(0.0f, 0.0f, 0.0f, 0.0f);
    for (unsigned int u = 0u; u < uCount; u++) {

        InitTypeInstance(Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_TEXT, &pxItems[u], xRect, true);
    }
    return pxItems;
}
// match: 0x00FB4000

void Asura_GUIMenu_System::InitTypeInstance(unsigned int uType, Asura_GUIMenu_Root *pxItem, const Asura_Bounding_Rectangle &xRect, bool bAddToList)
{
    ASURA_ASSERTF(pxItem, "Failed to create menu item of type '%d'", uType);
    if (pxItem != NULL) {

        pxItem->SetUnscaledLocalBounds(xRect);

        if (uType > Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_BEGIN && uType < Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_END) {

            GenerateUniqueWidgetName(uType);
            pxItem->SetName(s_xUniqueName.GetString());

            if (uType == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX) {

                Asura_GUIMenu_Widget_ListBox *pxList = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxItem);
                pxList->GetDefaultEntryTemplate()->SetUnscaledLocalBounds(xRect);
            }

        } else if (uType > Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_BEGIN && uType < Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_END) {


            GenerateUniqueElementName(uType);
            pxItem->SetName(s_xUniqueName.GetString());
            if (uType == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {
                pxItem->ChangeFlag(0x400000, true);
            }
        } else if (uType == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_MENUPAGE) {

            Asura_GUIMenu_Menu_Page *pxMenu = static_cast<Asura_GUIMenu_Menu_Page *>(pxItem);
            GenerateUniqueMenuName();

            pxMenu->SetName(s_xUniqueName.GetString());

            if (bAddToList == true) {
                AddToMenuList(pxMenu);
            }
        }

    }



}
// match: 0x00FB42B0
Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateCopy(Asura_GUIMenu_Root *pxDestParent, const Asura_GUIMenu_Root *pxSource, const char *const szDestName)
{
    Asura_GUIMenu_Root *pxCopy = NULL;

    if (pxSource != NULL) {


        if (pxDestParent != NULL && pxSource->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY) {




            Asura_GUIMenu_Root *pxRoot = NULL;

            for (unsigned int u = 0u; u < pxDestParent->GetContainerCount(); u++) {

                pxRoot = pxDestParent->GetContainerItem(u);

                if (pxRoot != NULL && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY) {

                    pxCopy = pxRoot;
                    break;
                }
            }

            ASURA_ASSERT(pxCopy, "Failed to find existing listbox entry to copy over");

        } else {

            pxCopy = Create(pxSource->GetType(), Asura_Bounding_Rectangle(0.0f, 0.0f, 0.0f, 0.0f), true);

            if (pxCopy != NULL) {

                if (szDestName != NULL) {

                    pxCopy->SetName(szDestName);

                } else {


                    if (pxDestParent != NULL && pxDestParent->FindContainerItemByLocalNameHash(pxSource->GetNameHash(), true)) {



                        char szBuffer[128];
                        Asura_PrintfToBfr(szBuffer, "%s_%u", 128u, true, pxSource->GetNameAsChar(), pxDestParent->GetContainerCount());
                        pxCopy->SetName(szBuffer);





                    } else {


                        pxCopy->SetName(pxSource->GetNameAsChar());
                    }
                }





                if (pxDestParent != NULL && !pxDestParent->AddToThisContainer(pxCopy)) {

                    ASURA_ASSERT(false, "Failed to add GuiMenu object to parent");
                    delete pxCopy;
                    pxCopy = NULL;
                }













                if (pxCopy != NULL) {

                    pxCopy->GenerateHashID();
                }
            }
        }


        if (pxCopy != NULL) {


            for (unsigned int u = 0u; u < pxSource->GetContainerCount(); u++) {

                CreateCopy(pxCopy, pxSource->GetContainerItem(u), NULL);
            }

            pxCopy->Copy(pxSource);
        }
    }

    return pxCopy;
}







// match: 0x00FB4730

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateTextElement(const Asura_String &xText, const Asura_String &xFontName, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour)
{
    Asura_GUIMenu_Root *pxRoot = NULL;

    wchar_t *pwszUnicodeString = new wchar_t[xText.GetLength() + 1];
    if (pwszUnicodeString != NULL) {


        Asura_PrintfToBfr(pwszUnicodeString, L"%s", xText.GetLength() + 1, true, xText.GetString());

        pxRoot = CreateTextElement(pwszUnicodeString, xFontName, xRect, pxColour);

        delete[] pwszUnicodeString;
    }

    return pxRoot;
}

// match: 0x00FB4850

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateTextElement(const wchar_t *pwszText, const Asura_String &xFontName, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour)
{
    Asura_GUIMenu_Root *pxRoot;
    Asura_GUIMenu_Element_Text *pxText = NULL;

    pxRoot = Create(Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_TEXT, xRect, true);
    if (pxRoot != NULL) {

        pxText = static_cast<Asura_GUIMenu_Element_Text *>(pxRoot);
        pxText->SetText(pwszText);
        pxText->SetFontByName(xFontName);

        if (pxColour != NULL) {
            pxText->SetColour(pxColour);
        }
    }
    return pxRoot;
}

// match: 0x00FB4960

void Asura_GUIMenu_System::SendMessageA(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bMessageHandled = false;
    if (pxMessage->uToID == -1) {

        SendExternalMessage(pxMessage);
        return;
    }

    for (int i = 0; i < static_cast<int>(s_uMenuPageCount); i++) {

        bMessageHandled = s_apxMenuPages[i]->Whisper(pxMessage);

        if (bMessageHandled == true && pxMessage->uToID != 0u) {

            return;
        }
    }
}

// match: 0x00FB4A40

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateStatusTextElement(const Asura_String &xFontName, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour)
{
    Asura_GUIMenu_Root *pxRoot;
    Asura_GUIMenu_Element_StatusText *pxText = NULL;

    pxRoot = Create(Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT, xRect, true);
    if (pxRoot != NULL) {

        pxText = static_cast<Asura_GUIMenu_Element_StatusText *>(pxRoot);

        pxText->SetFontByName(xFontName);

        if (pxColour != NULL) {
            pxText->SetColour(pxColour);
        }
    }
    return pxRoot;
}

// match: 0x00FB4B40

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateImageElement(const Asura_String &xTexture, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour)
{
    Asura_GUIMenu_Root *pxRoot;
    Asura_GUIMenu_Element_Image *pxImage;
    pxRoot = Asura_GUIMenu_System::Create(1001u, xRect, true);
    if (pxRoot != NULL) {
        pxImage = static_cast<Asura_GUIMenu_Element_Image *>(pxRoot);


        pxImage->SetTexture(xTexture, false);



        if (pxColour != NULL) {
            pxImage->SetColour(pxColour);
        }
    }

    return pxRoot;
}







// match: 0x00FB4BE0

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreatePathElement(const Asura_Vector_2 *pxPointArray, unsigned int uPointCount, const Asura_RGBA *pxColour)
{
    Asura_GUIMenu_Root *pxRoot;
    Asura_GUIMenu_Element_Path *pxPath;
    Asura_Bounding_Rectangle xRect;


    xRect.MaxY = 0.0f;
    xRect.MaxX = xRect.MaxY;
    xRect.MinY = xRect.MaxX;
    xRect.MinX = xRect.MinY;
    pxRoot = Asura_GUIMenu_System::Create(1003u, xRect, true);
    if (pxRoot != NULL) {
        pxPath = static_cast<Asura_GUIMenu_Element_Path *>(pxRoot);
        pxPath->SetPointArray(pxPointArray, uPointCount);
        if (pxColour != NULL) {
            pxPath->SetColour(pxColour);
        }
    }
    return pxRoot;
}

// match: 0x00FB4CF0

void Asura_GUIMenu_System::SendExternalMessage(const Asura_Message_GUIMenu_Notify *pxMessage)
{










    if (s_pfMessageCallback != NULL) {


        s_pfMessageCallback(pxMessage);
    }

}

// match: 0x00FB4D60

void Asura_GUIMenu_System::RegisterExternalMessageCallback(void (__cdecl *pfCallback)(const Asura_Message_GUIMenu_Notify *))
{
    ASURA_ASSERT(pfCallback != NULL, "Asura_GUIMenu_System::RegisterExternalMessageCallback - pointer passed is NULL");

    Asura_GUIMenu_System::s_pfMessageCallback = pfCallback;
}









// match: 0x00FB4E10

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateMenuPage(const Asura_String &xMenuName, float fPosX, float fPosY, float fWidth, float fHeight)
{
    Asura_Bounding_Rectangle xRect;

    xRect.MinX = fPosX;
    xRect.MinY = fPosY;
    xRect.MaxX = xRect.MinX + fWidth;
    xRect.MaxY = xRect.MinY + fHeight;

    return Asura_GUIMenu_System::CreateMenuPage(xMenuName, xRect);
}

// match: 0x00FB4EF0

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateMenuPage(const Asura_String &xMenuName, const Asura_Bounding_Rectangle &xBoundingRect)
{
    Asura_GUIMenu_Root *pxRoot = NULL;
    Asura_GUIMenu_Menu_Page *pxMenuPage = NULL;

    pxRoot = Create(Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_MENUPAGE, xBoundingRect, true);
    if (pxRoot) {

        pxMenuPage = static_cast<Asura_GUIMenu_Menu_Page *>(pxRoot);
        ASURA_ASSERTF(!DoesMenuPageExist(Asura_GetHashID(xMenuName.GetString())), "menu %s already exists", xMenuName.GetString());
        pxMenuPage->SetName(xMenuName);
    }



    return pxRoot;
}

// match: 0x00FB5040

bool Asura_GUIMenu_System::DestroyMenuPage(unsigned int uMenuPageID, bool bForceDelete)
{
    bool bRetVal;
    Asura_GUIMenu_Menu_Page *pxPage;
    bRetVal = false;
    pxPage = GetMenuPageByID(uMenuPageID);
    if (pxPage != NULL) {
        bRetVal = DestroyMenuPage(pxPage, bForceDelete);
    }
    return bRetVal;
}


// match: 0x00FB50C0

bool Asura_GUIMenu_System::DestroyMenuPage(Asura_GUIMenu_Menu_Page *pxMenuPage, bool bForceDelete)
{
    bool bRet = false;
    unsigned int i;


    unsigned int uFocusedMenu = GetFocusedMenuHashID();

    if (pxMenuPage != NULL) {






















        pxMenuPage->DecRefCount();

        if (pxMenuPage->GetRefCount() == 0 || bForceDelete == true) {

            RemoveFromMenuList(pxMenuPage);
            delete pxMenuPage;
            bRet = true;
        }
    }



    s_iSelectedMenuIndex = -1;
    for (i = 0; i < s_uMenuPageCount; i++) {

        if (s_apxMenuPages[i] != NULL && s_apxMenuPages[i]->GetID() == uFocusedMenu) {

            s_iSelectedMenuIndex = i;
            break;
        }
    }

    return bRet;
}

// match: 0x00FB52B0

void Asura_GUIMenu_System::ReleaseAllMenuPages()
{
    s_xFastWidgetLookUpTree.Reset();


    SetFocusedMenuByID(0);


    for (unsigned int u = 0; u < s_uMenuPageCount; u++) {

        if (IsMenuPageActive(u)) {

            CloseMenuPage(s_apxMenuPages[u]->GetID(), false);
        }
    }


    while (s_uMenuPageCount != 0) {

        unsigned int u = --s_uMenuPageCount;
        if (s_apxMenuPages[u] != NULL) {

            delete s_apxMenuPages[u];
            s_apxMenuPages[u] = NULL;
        }


        s_aucMenuPageUsageFlags[u] = 0;
    }
}

// match: 0x00FB5430

void Asura_GUIMenu_System::DestroyAllMenuPages()
{
    s_xFastWidgetLookUpTree.Reset();


    SetFocusedMenuByID(0u);





    ReleaseAllMenuPages();

}

// match: 0x00FB5490

void Asura_GUIMenu_System::FlagMenuPageAsCodeDrivenByID(unsigned int uHashID, bool bTF)
{
    unsigned int i;

    i = 0u;
    for (; i < s_uMenuPageCount; i = i + 1) {
        if (s_apxMenuPages[i] != NULL) {

            if (s_apxMenuPages[i]->GetID() == uHashID) {

                FlagMenuPageAsCodeDriven(i, bTF);
                return;
            }
        }
    }
}

// match: 0x00FB5540

void Asura_GUIMenu_System::FlagMenuPageAsCodeDriven(int iMenuPageIndex, bool bTF)
{
    if (iMenuPageIndex >= 0 || iMenuPageIndex < static_cast<int>(s_uMenuPageCount)) {

        if (bTF) {

            s_aucMenuPageUsageFlags[iMenuPageIndex] |= 2;

        } else {

            s_aucMenuPageUsageFlags[iMenuPageIndex] &= static_cast<unsigned char>(~2);
        }
    }
}

// match: 0x00FB55D0

void Asura_GUIMenu_System::SetMenuPageActive(int iMenuPageIndex, bool bTF)
{
    if (iMenuPageIndex >= 0 || iMenuPageIndex < static_cast<int>(s_uMenuPageCount)) {

        if (bTF) {

            s_aucMenuPageUsageFlags[iMenuPageIndex] |= 1;

        } else {

            s_aucMenuPageUsageFlags[iMenuPageIndex] &= static_cast<unsigned char>(~1);
        }
    }
}

// match: 0x00FB5660

void Asura_GUIMenu_System::SetMenuPageActiveByID(unsigned int uHashID, bool bTF)
{
    unsigned int i;

    for (i = 0; i < s_uMenuPageCount; i++) {

        if (s_apxMenuPages[i] != NULL) {

            if (s_apxMenuPages[i]->GetID() == uHashID) {

                SetMenuPageActive(i, bTF);

                if (bTF == true) {

                    ProcessActivateEventRequest(s_apxMenuPages[i]);

                } else {

                    ProcessDeactivateEventRequest(s_apxMenuPages[i]);
                }

                return;
            }
        }
    }
}

// match: 0x00FB5750

bool Asura_GUIMenu_System::IsMenuPageActive(int iMenuPageIndex)
{
    bool bRet = false;

    if (iMenuPageIndex >= 0 && iMenuPageIndex < static_cast<int>(s_uMenuPageCount)) {

        bRet = (s_aucMenuPageUsageFlags[iMenuPageIndex] & 1) != 0;
    }

    return bRet;
}

// match: 0x00FB57C0

bool Asura_GUIMenu_System::IsMenuPageHashActive(unsigned int uHashMenuPageID)
{
    unsigned int u;
    bool bRet = false;

    for (u = 0; u < s_uMenuPageCount; u++) {

        if (s_apxMenuPages[u] != NULL) {

            if (s_apxMenuPages[u]->GetID() == uHashMenuPageID) {

                bRet = IsMenuPageActive(u);
                break;
            }
        }
    }

    return bRet;
}

// match: 0x00FB5870

bool Asura_GUIMenu_System::DoesMenuPageExist(unsigned int uHashID)
{
    unsigned int i;
    bool bRet = false;

    for (i = 0; i < s_uMenuPageCount; i++) {

        if (s_apxMenuPages[i] != NULL) {

            if (s_apxMenuPages[i]->GetID() == uHashID) {

                bRet = true;
                break;
            }
        }
    }

    return bRet;
}

// match: 0x00FB5910

bool Asura_GUIMenu_System::DoesWidgetExistOnMenuPage(unsigned int uHashMenuPageID, unsigned int uHashWidgetID)
{
    Asura_GUIMenu_Root *pxItem = NULL;
    bool bRet = false;

    if (DoesMenuPageExist(uHashMenuPageID)) {

        pxItem = FindWidgetObjectByID(uHashWidgetID);
        if (pxItem != NULL) {

            Asura_GUIMenu_Root *pxParentRoot = pxItem->FindOwnerMenu();
            if (pxParentRoot != NULL) {

                if (pxParentRoot->GetID() == uHashMenuPageID) {

                    bRet = true;
                }
            }
        }
    }

    return bRet;
}
// match: 0x00FB59C0


int Asura_GUIMenu_System::SetFocusedMenuByID(unsigned int uHashID)
{
    unsigned int i;
    int iOldFocus = s_iSelectedMenuIndex;


    bool bFound = false;

    for (i = 0; i < s_uMenuPageCount; i++) {

        ASURA_ASSERT(s_apxMenuPages[i], "menu page pointer is NULL");
        if (s_apxMenuPages[i] != NULL && s_apxMenuPages[i]->GetID() == uHashID) {


            if (s_iSelectedMenuIndex == static_cast<int>(i)) {

                return iOldFocus;
            }
            s_iSelectedMenuIndex = i;
            SetFocusedPageConsoleVar(uHashID);

            bFound = true;

            break;
        }
    }

    if (bFound == true && !s_bControlMapOnStack) {

        Asura_ControlManager::PushOverrideControls(&s_pxMenuControlMaps[s_uControlMapIndexInUse]);
        IgnoreControlsThisUpdate();
        s_bControlMapOnStack = true;
    }

    if (uHashID == 0) {

        s_iSelectedMenuIndex = -1;

        if (s_bControlMapOnStack == true) {

            Asura_ControlManager::RemoveOverrideControls(&s_pxMenuControlMaps[s_uControlMapIndexInUse]);
            s_bControlMapOnStack = false;
        }
    }


    return iOldFocus;
}

// match: 0x00FB5C20

int Asura_GUIMenu_System::GetFocusedMenuIndex()
{
    return s_iSelectedMenuIndex;
}

// match: 0x00FB5C60

bool Asura_GUIMenu_System::AnyMenuPageHasFocus()
{
    if (s_iSelectedMenuIndex != -1 && s_iSelectedMenuIndex < 160) {

        return true;
    }
    return false;
}

// match: 0x00FB5CB0

unsigned int Asura_GUIMenu_System::GetFocusedMenuHashID()
{
    unsigned int uHashID = 0;

    Asura_GUIMenu_Menu_Page *pxPage = GetFocusedMenu();
    if (pxPage != NULL) {

        uHashID = pxPage->GetID();
    }

    return uHashID;
}

// match: 0x00FB5D20

Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::GetFocusedMenu()
{
    if (s_iSelectedMenuIndex != -1 && s_iSelectedMenuIndex < 160) {

        ASURA_ASSERT(s_apxMenuPages[s_iSelectedMenuIndex], "no menu at that index");
        if (s_apxMenuPages[s_iSelectedMenuIndex] != NULL) {

            return s_apxMenuPages[s_iSelectedMenuIndex];
        }
    }

    return NULL;
}

// match: 0x00FB5E10

bool Asura_GUIMenu_System::OpenMenuPage(unsigned int uHashMenuPage, float fWidth, float fHeight, bool bGiveControlFocus, bool bSetBackLink)
{
    bool bSuccess;
    bSuccess = false;
    bSuccess = OpenMenuPageOnWidget(uHashMenuPage, 0u, bGiveControlFocus, bSetBackLink);
    if (bSuccess) {

        ResizeMenuPage(uHashMenuPage, fWidth, fHeight);
    }

    return bSuccess;
}

// match: 0x00FB5EB0

bool Asura_GUIMenu_System::OpenMenuPage(unsigned int uHashMenuPage, bool bGiveControlFocus, bool bSetBackLink)
{
    return OpenMenuPageOnWidget(uHashMenuPage, 0u, bGiveControlFocus, bSetBackLink);
}
// match: 0x00FB5F10


bool Asura_GUIMenu_System::OpenMenuPageOnWidget(unsigned int uHashMenuPage, unsigned int uHashWidget, bool bGiveControlFocus, bool bSetBackLink)
{
    bool bRet = false;

    Asura_GUIMenu_Menu_Page *pxMenuPage = GetMenuPageByID(uHashMenuPage);
    if (pxMenuPage != NULL) {

        if (IsMenuPageOpen(pxMenuPage) == true) {


            Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFFu, "Menu Page already open (%s)", pxMenuPage->GetNameAsChar());



            return true;
        }

        Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFFu, "Open Menu Page (%s)", pxMenuPage->GetNameAsChar());






        if (s_pfnMenuPageOpenCallback != NULL) {

            s_pfnMenuPageOpenCallback(pxMenuPage->GetNameAsChar());
        }



        if ((pxMenuPage->GetMenuPageFlags() & 16) == 0) {

            if (uHashWidget == 0 || DoesWidgetExistOnMenuPage(uHashMenuPage, uHashWidget)) {

                if (bSetBackLink && pxMenuPage->CanBackOutOfThisMenu()) {


                    if (s_iSelectedMenuIndex != -1 && s_apxMenuPages[s_iSelectedMenuIndex] != NULL) {

                        const unsigned int uBackMenuHash = s_apxMenuPages[s_iSelectedMenuIndex]->GetID();
                        const unsigned int uBackWidgetHash = s_apxMenuPages[s_iSelectedMenuIndex]->GetActiveWidgetHash();
                        if (uBackMenuHash != uHashMenuPage) {

                            pxMenuPage->SetBackMenuHash(uBackMenuHash, uBackWidgetHash);

                        } else {

                            ASURA_ASSERT(false, "Asura_GUIMenu_System::OpenMenuPageOnWidget, attempting to set the back menu hash to itself!");
                        }

                    } else {

                        pxMenuPage->SetBackMenuHash(0, 0);
                    }
                }

                pxMenuPage->SetAllowedFocus(bGiveControlFocus);

                if (!IsMenuPageHashActive(uHashMenuPage)) {

                    ProcessOpenEventRequest(pxMenuPage);

                    if (uHashWidget != 0) {

                        pxMenuPage->SetStartupOverrideWidgetID(uHashWidget);
                    }

                    bRet = true;
                }

                if (bGiveControlFocus == true) {


                    bRet = true;
                }
            }

        } else {

            ASURA_ASSERT(0, "Asura_GUIMenu_System::OpenMenuPageOnWidget - The code driven flag is set on this menu.\nThis means that this menu cannot be opened using this function.\nUse InitMenuPageData() instead.");
        }

        pxMenuPage->ApplyDisplayConditionSettings();
    }
    return bRet;

}


// match: 0x00FB62C0
bool Asura_GUIMenu_System::CloseMenuPage(unsigned int uHashMenuPage, bool bCloseImmediate)
{
    bool bRet = false;

    Asura_GUIMenu_Menu_Page *pxMenuPage = GetMenuPageByID(uHashMenuPage);
    if (pxMenuPage != NULL) {

        if (IsMenuPageClosing(pxMenuPage) == true) {




            return true;
        }


        Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFFu, "Close Menu Page (%s)", pxMenuPage->GetNameAsChar());





        if ((pxMenuPage->GetMenuPageFlags() & 16) == 0) {


            if (pxMenuPage->GetState() != 0x100000 && pxMenuPage->GetState() != 0x40000) {

                if (IsMenuPageHashActive(uHashMenuPage) == true) {

                    ProcessCloseEventRequest(pxMenuPage);

                    if (bCloseImmediate) {

                        pxMenuPage->EnableCloseImediateMode();
                        DispatchMessageA(uHashMenuPage, 0, 8, 0, 0);

                        pxMenuPage->Update(0.0f);

                    } else {

                        DispatchMessageA(uHashMenuPage, 0, 8, 0, 0);
                    }

                    bRet = true;
                }
            }

        } else {

            ASURA_ASSERT(0, "Asura_GUIMenu_System::CloseMenuPage - The code driven flag is set on this menu.\nThis means that this menu cannot be opened using this function.\nUse DeInitMenuPageData() instead.");
        }
    }

    return bRet;
}

// match: 0x00FB6500

void Asura_GUIMenu_System::CloseAllMenuPages(bool bCloseImmediate)
{
    Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *> xIt(s_xRenderUpdateMenuPages);
    for (; !xIt.Done(); xIt.Next()) {

        if (xIt.GetCurrent() == NULL) { continue; }

        Asura_GUIMenu_System::RenderUpdatePageData *pxData = *xIt.GetCurrent();
        if (pxData == NULL) { continue; }

        Asura_GUIMenu_Menu_Page *pxPage = pxData->m_pxPage;
        if (pxPage == NULL) { continue; }



        if (!pxData->m_bClosing || (bCloseImmediate && !pxPage->IsCloseImediateModeEnabled())) {

            CloseMenuPage(pxData->m_pxPage->GetID(), bCloseImmediate);
        }
    }
}

// match: 0x00FB6640

bool Asura_GUIMenu_System::InitMenuPageData(unsigned int uMenuPageHash, bool bGiveControlFocus)
{
    bool bRet = false;

    Asura_GUIMenu_Menu_Page *pxMenuPage = GetMenuPageByID(uMenuPageHash);
    if (pxMenuPage != NULL) {


        if (pxMenuPage->GetMenuPageFlags() & 16) {

            DispatchMessageA(uMenuPageHash, 0, 7, 0, 0);

            pxMenuPage->SetAllowedFocus(bGiveControlFocus);

            bRet = true;

        } else {

            ASURA_ASSERT(0, "Asura_GUIMenu_System::InitMenuPageData - The code driven flag isn't set on this menu.\nThis means that this menu cannot be opened using this function.\nUse OpenMenuPage() instead.");
        }
    }

    return bRet;
}

// match: 0x00FB6750

bool Asura_GUIMenu_System::DeInitMenuPageData(unsigned int uHashMenuPage)
{
    bool bRet = false;

    Asura_GUIMenu_Menu_Page *pxMenuPage = GetMenuPageByID(uHashMenuPage);
    if (pxMenuPage != NULL) {


        if (pxMenuPage->GetMenuPageFlags() & 16) {


            DispatchMessageA(uHashMenuPage, 0, 8, 0, 0);

            bRet = true;

        } else {

            ASURA_ASSERT(0, "Asura_GUIMenu_System::DeInitMenuPageData - The code driven flag isn't set on this menu.\nThis means that this menu cannot be closed using this function.\nUse CloseMenuPage() instead.");
        }
    }

    return bRet;
}

// match: 0x00FB6850

bool Asura_GUIMenu_System::SetMenuPageDefaultPos(unsigned int uMenuPageID, Asura_Vector_2 &xPos)
{
    bool bSuccess = false;

    Asura_GUIMenu_Menu_Page *pxMenuPage = GetMenuPageByID(uMenuPageID);
    if (pxMenuPage != NULL) {

        pxMenuPage->SetUnscaledLocalPos(xPos);

        bSuccess = true;
    }

    return bSuccess;
}

// match: 0x00FB68D0

bool Asura_GUIMenu_System::ResizeMenuPage(unsigned int uMenuPageID, float fNewWidth, float fNewHeight)
{
    bool bSuccess = false;

    Asura_GUIMenu_Menu_Page *pxMenuPage = GetMenuPageByID(uMenuPageID);
    if (pxMenuPage != NULL) {

        pxMenuPage->Resize(fNewWidth, fNewHeight);
        bSuccess = true;
    }

    return bSuccess;
}







// match: 0x00FB6970

void Asura_GUIMenu_System::ClearLocalVariables()
{
    unsigned int u;

    for (u = 0; u < 160; u++) {

        s_apxMenuPages[u] = NULL;
        s_aucMenuPageUsageFlags[u] = 0;
    }








    s_uMenuPageCount = 0u;
    s_iSelectedMenuIndex = -1;

    s_pfMessageCallback = NULL;

    s_bControlMapOnStack = false;

    s_xUniqueName.MakeBlank();
    s_uUniqueMenuNumber = 0u;
    s_uUniqueWidgetNumber = 0u;
    s_uUniqueElementNumber = 0u;

    s_uButtonInput = 0u;

    s_pxMenuControlMaps = NULL;
    s_uControlMapIndexInUse = 0u;
    s_fLastHAxisValue = 0.0f;
    s_fLastVAxisValue = 0.0f;





}
// match: 0x00FB6AA0


bool Asura_GUIMenu_System::AddToMenuList(Asura_GUIMenu_Menu_Page *pxMenu)
{
    bool bRet = false;

    ASURA_ASSERT(pxMenu, "NULL pointer in Asura_GUIMenu_System::AddToMenuList");

    if (pxMenu != NULL) {

        ASURA_ASSERT(s_uMenuPageCount < ASURA_GUIMENU_MAX_MENU_PAGES, "too many menus - need to increase ASURA_GUIMENU_MAX_MENU_PAGES. If in tools, some menus will not be saved so you should exit tools before saving anything.");
        if (s_uMenuPageCount < ASURA_GUIMENU_MAX_MENU_PAGES) {

            int iMenuIndex = FindExistingMenuPage(pxMenu->GetNameHash());

            ASURA_ASSERT(iMenuIndex == -1, "Trying to add a menu page that already exists");

            if (iMenuIndex == -1) {

                iMenuIndex = s_uMenuPageCount;
                s_apxMenuPages[s_uMenuPageCount++] = pxMenu;
                bRet = true;
            }


            ASURA_ASSERT(s_apxMenuPages[iMenuIndex]->GetRefCount() == 0, "Asura_GUIMenu_System::AddToMenuList - This menu page has already been loaded.  Returning pointer to original data.  This menu instance has been ignored.");

            s_apxMenuPages[iMenuIndex]->IncRefCount();

            if (s_apxMenuPages[iMenuIndex]->GetMenuPageFlags() & 16) {

                FlagMenuPageAsCodeDriven(iMenuIndex, true);
            }
        }
    }


    return bRet;
}

// match: 0x00FB6D80

Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::GetMenuPageByIndex(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < s_uMenuPageCount, "Asura_GUIMenu_System::GetContainerItem -  u_int uIndex >= Menu Page Entries");
    if (uIndex < s_uMenuPageCount) {

        return s_apxMenuPages[uIndex];
    }

    return NULL;
}

// match: 0x00FB6E40

Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::GetMenuPageByID(unsigned int uHashID)
{
    ASURA_ASSERT(uHashID != ASURA_HASH_ID_UNSET, "Asura_GUIMenu_System::GetMenuPageByID -  requested hash == ASURA_HASH_ID_UNSET");

    for (unsigned int u = 0; u < s_uMenuPageCount; u++) {

        ASURA_ASSERT(s_apxMenuPages[u], "menu page pointer is NULL");
        if (s_apxMenuPages[u] != NULL && s_apxMenuPages[u]->GetID() == uHashID) {

            return s_apxMenuPages[u];
        }
    }

    return NULL;
}

// match: 0x00FB6FB0

bool Asura_GUIMenu_System::RemoveFromMenuList(Asura_GUIMenu_Menu_Page *pxMenuPage)
{
    unsigned int u;
    bool bCopy = false;

    for (u = 0; u < s_uMenuPageCount; u++) {


        if (s_apxMenuPages[u] == pxMenuPage) {

            s_apxMenuPages[u] = NULL;
            s_aucMenuPageUsageFlags[u] = 0;
            bCopy = true;
            continue;
        }

        if (bCopy == true) {

            s_apxMenuPages[u - 1] = s_apxMenuPages[u];
            s_aucMenuPageUsageFlags[u - 1] = s_aucMenuPageUsageFlags[u];
            s_apxMenuPages[u] = NULL;
            s_aucMenuPageUsageFlags[u] = 0;
        }
    }

    if (bCopy == true) {
        s_uMenuPageCount--;
    }
    return bCopy;
}

// match: 0x00FB70C0

Asura_GUIMenu_Root *Asura_GUIMenu_System::FindRootObjectByID(unsigned int uHashID)
{
    unsigned int i;
    Asura_GUIMenu_Root *pxItem = NULL;
    Asura_GUIMenu_Menu_Page *pxMenuPage;

    ASURA_ASSERT(uHashID != ASURA_HASH_ID_UNSET, "Asura_GUIMenu_System::FindRootObjectByID -  requested hash == ASURA_HASH_ID_UNSET");

    for (i = 0; i < s_uMenuPageCount; i++) {

        if (s_apxMenuPages[i]->GetID() == uHashID) {

            pxItem = s_apxMenuPages[i];
            break;
        }

        pxMenuPage = s_apxMenuPages[i];

        pxItem = pxMenuPage->FindContainerItemByID(uHashID);
        if (pxItem != NULL) {

            break;
        }
    }

    return pxItem;
}

// match: 0x00FB71F0

Asura_GUIMenu_Widget_Base *Asura_GUIMenu_System::FindWidgetObjectByID(unsigned int uHashID)
{
    Asura_GUIMenu_Root *pxRootObject = FindRootObjectByID(uHashID);
    if (pxRootObject != NULL) {

        unsigned int uType = pxRootObject->GetType();

        if (uType < Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_BEGIN || uType > Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_PROJECT_SPECIFIC_WIDGET_END) {


            return NULL;
        }
    }
    return static_cast<Asura_GUIMenu_Widget_Base *>(pxRootObject);
}

// match: 0x00FB7280

Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::FindParentMenuOfObjectID(unsigned int uHashID)
{
    Asura_GUIMenu_Root *pxObject = FindRootObjectByID(uHashID);
    Asura_GUIMenu_Menu_Page *pxFoundMenu = NULL;

    while (pxFoundMenu == NULL && pxObject != NULL) {



        pxObject = pxObject->GetParentObject();

        if (pxObject != NULL) {

            if (pxObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_MENUPAGE) {

                pxFoundMenu = static_cast<Asura_GUIMenu_Menu_Page *>(pxObject);
                break;
            }
        }
    }

    return pxFoundMenu;
}

// match: 0x00FB7330

Asura_GUIMenu_Root *Asura_GUIMenu_System::FindRootObjectOnMenuPage(unsigned int uMenuPageHashID, unsigned int uObjectHashID)
{
    Asura_GUIMenu_Menu_Page *pxMenuPage = GetMenuPageByID(uMenuPageHashID);
    ASURA_ASSERT(pxMenuPage, "couldn't find menu page");
    if (pxMenuPage != NULL) {

        Asura_GUIMenu_Root *pxObject = pxMenuPage->FindContainerItemByLocalNameHash(uObjectHashID, true);
        ASURA_ASSERT(pxObject, "couldn't find widget");
        return pxObject;
    }
    return NULL;
}

// match: 0x00FB7460

int Asura_GUIMenu_System::FindExistingMenuPage(const unsigned int uNameHash)
{
    int iRetVal = -1;

    const unsigned int uMenuCount = GetCurrentMenuListCount();
    for (unsigned int u = 0; u < uMenuCount; u++) {

        if (s_apxMenuPages[u] != NULL && s_apxMenuPages[u]->GetNameHash() == uNameHash) {


            iRetVal = u;
        }
    }

    return iRetVal;
}

// match: 0x00FB7510

void Asura_GUIMenu_System::SetControlMapIndexToUse(unsigned int uControllerIndex)
{

    ASURA_ASSERT(uControllerIndex < Platform_GetNumControlMaps(), "Asura_GUIMenu_System::SetControlMapIndexToUse - index passed isn't within the max controller range.");

    if (uControllerIndex < Platform_GetNumControlMaps()) {

        if (s_bControlMapOnStack) {

            Asura_ControlManager::RemoveOverrideControls(&s_pxMenuControlMaps[s_uControlMapIndexInUse]);
        }

        s_uControlMapIndexInUse = uControllerIndex;

        if (s_bControlMapOnStack) {

            Asura_ControlManager::PushOverrideControls(&s_pxMenuControlMaps[s_uControlMapIndexInUse]);
        }
    }

}

// match: 0x00FB7620

void Asura_GUIMenu_System::LoadMenuText(const char *szFilename, unsigned int uTextPageHash, int iLang, bool bReload)
{
    char szFullFilename[50];
    ASURA_ASSERT(!bReload, "Shouldn't be attempting to reload outside of tools");

    if (iLang <= 0) {

        iLang = Asura_LocalisedText::GetCurrentLanguage();
    }



    Asura_PrintfToBfr(szFullFilename, "Text\\%s_%s.asr", 50, true, szFilename, Asura_LocalisedText::GetTwoCharCodeForLang(static_cast<Asura_LocalisedText_Language>(iLang)));























    if (Asura_HashedLocalisedText::GetPage(uTextPageHash) == NULL) {


        Asura_ChunkLoading_System::LoadAsuraFile(szFullFilename, NULL);
    }








    s_iLanguage = iLang;

}















































// match: 0x00FB7790

void Asura_GUIMenu_System::StartTextInput(unsigned int uID, wchar_t *wszBuffer, unsigned int uBufferMaxChars, unsigned int &uCursorPosition, bool bClear, const wchar_t *wszMessage)
{
    ASURA_ASSERT(!IsDoingTextInput(), "already doing text input");
    s_uTextInputID = uID;
    if (wszMessage == NULL) {

        wszMessage = L"";
    }


    Platform_BeginTextInput(wszMessage, wszBuffer, uBufferMaxChars, uCursorPosition, bClear);
}


// match: 0x00FB7880

const char *Asura_GUIMenu_System::GetGenericAudioDataPath()
{
    return "GUIMenu\\GUIAudio.asr";
}
// match: 0x00FB78C0

void Asura_GUIMenu_System::LoadGenericAudioData()
{
    Asura_ChunkLoading_System::LoadAsuraFile(GetGenericAudioDataPath(), NULL);
}


// match: 0x00FB7920

Asura_GUIMenu_Menu_Widget_Match *Asura_GUIMenu_System::FastSearchForWidget(unsigned int uWidgetHash)
{
    Asura_GUIMenu_Menu_Widget_Match *pxMatch;
    pxMatch = NULL;
    pxMatch = s_xFastWidgetLookUpTree.GetDataByHash(uWidgetHash, true);
    ASURA_ASSERT(!pxMatch || pxMatch->pxWidgetBase->GetID() == uWidgetHash, "GUIMenu fast lookup tree contains invalid data - Possibly from editing/renaming in tools.");
    return pxMatch;
}

// match: 0x00FB7A00

void Asura_GUIMenu_System::AddWidgetToSearchCache(Asura_GUIMenu_Widget_Base *pxWidgetBase, const Asura_GUIMenu_Menu_Page *pxMenuOwner)
{
    Asura_GUIMenu_Menu_Widget_Match xEntry;

    xEntry.pxMenuPage = pxMenuOwner;
    xEntry.pxWidgetBase = pxWidgetBase;

    s_xFastWidgetLookUpTree.AddNode(pxWidgetBase->GetID(), xEntry);
}

// match: 0x00FB7AB0

void Asura_GUIMenu_System::AddLoadingWidgetToSearchCache(Asura_GUIMenu_Widget_Base *pxWidgetBase)
{
    if (s_pxLoadingMenu == NULL) {

        ASURA_ASSERT(0, "No loading menu set, can't add widget to tree");
    }
    AddWidgetToSearchCache(pxWidgetBase, s_pxLoadingMenu);
}
// match: 0x00FB7B70

void Asura_GUIMenu_System::ResetFastWidgetLookUpTree()
{
    s_xFastWidgetLookUpTree.Reset();
}
// match: 0x00FB7BC0

void Asura_GUIMenu_System::RemoveWidgetFromSearchCache(unsigned int uWidgetHash)
{
    s_xFastWidgetLookUpTree.DeleteNodeByHash(uWidgetHash);
}














































// match: 0x00FB7C10

bool Asura_GUIMenu_System::ShouldPause()
{
    unsigned int u;
    u = 0u;
    for (; u < s_uMenuPageCount; u = u + 1) {
        if (IsMenuPageActive(u)) {
            if (s_apxMenuPages[u]->ShouldPause()) {

                return true;
            }
        }
    }
    return false;
}
// match: 0x00FB7D00

bool Asura_GUIMenu_System::ConsoleCmd_PlayMusicTrack(const char *szMusicName, bool bInterrogate, bool bHelp)
{


    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Plays a music name with the specified name.");

    } else {

        ASURA_ASSERT(false, "Asura_Dynamic_Music_System::PlayTrack is depracated");
    }
    return true;
}
// match: 0x00FB7DD0

bool Asura_GUIMenu_System::ConsoleCmd_StopMusic(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf("Stops the current music from playing.");

    } else {


        Asura_Dynamic_Music_System::Stop();
    }
    return true;
}
// match: 0x00FB7E40

bool Asura_GUIMenu_System::ConsoleCmd_OpenMenuPage(const char *szMenuName, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Opens a menu page with the given name. Never sets back link");

    } else {

        OpenMenuPage(Asura_GetHashID(szMenuName), true, false);
    }
    return true;
}
// match: 0x00FB7ED0
bool Asura_GUIMenu_System::ConsoleCmd_ChangeMenuPage(const char *szMenuName, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Opens menu page with the given name and closes current one. Never sets back link");

    } else {

        CloseMenuPage(GetFocusedMenuHashID(), false);
        OpenMenuPage(Asura_GetHashID(szMenuName), true, false);
    }
    return true;
}

// match: 0x00FB7F70

void Asura_GUIMenu_System::SetAutoMenuSizes(float fWidth, float fHeight)
{
    ASURA_ASSERT(fWidth > 0.0f, "Specified width is invalid.");
    ASURA_ASSERT(fHeight > 0.0f, "Specified height is invalid.");

    if (fWidth > 0.0f && fHeight > 0.0f) {

        s_bAutoMenuSizesSet = true;

        s_xAutoMenuSizeDims.x = fWidth;
        s_xAutoMenuSizeDims.y = fHeight;
        s_xVirtualScreenScale.Zero();
    }
}

// match: 0x00FB80E0

void Asura_GUIMenu_System::SetAutoMenuOffsets(float fXOffset, float fYOffset)
{

    if (s_bAutoMenuSizesSet) {

        if (0.0f > fXOffset) {

            ASURA_ASSERT(false, "An offset has been requested that will place a menu page ouside the viewport ON THE TOP, offset has not been applied"); return;
        } else if (fXOffset + s_xAutoMenuSizeDims.x > static_cast<float>(Asura_Viewport::GetWidth())) {



            ASURA_ASSERT(false, "An offset has been requested that will place a menu page ouside the viewport ON THE BOTTOM, offset has not been applied"); return;
        } else if (0.0f > fYOffset) {



            ASURA_ASSERT(false, "An offset has been requested that will place a menu page ouside the viewport ON THE LEFT, offset has not been applied"); return;
        } else if (fYOffset + s_xAutoMenuSizeDims.y > static_cast<float>(Asura_Viewport::GetHeight())) {



            ASURA_ASSERT(false, "An offset has been requested that will place a menu page ouside the viewport ON THE BOTTOM, offset has not been applied");
            return;
        }

        s_xAutoMenuOffsetDims.x = fXOffset;
        s_xAutoMenuOffsetDims.y = fYOffset;

    } else {

        ASURA_ASSERT(false, "Menu Page offset has been requested when the page size has not been defined yet.");
    }
}

// match: 0x00FB83F0

void Asura_GUIMenu_System::CalcWidescreenVirtualResolution(float fScreenWidth, float fScreenHeight)
{
    Asura_Vector_2 xVirtualRes = GetAppropriateVirtualResolutionForWidescreen(fScreenWidth, fScreenHeight);
    SetVirtualResolution(xVirtualRes.x, xVirtualRes.y);
}
// match: 0x00FB84B0
Asura_Vector_2 Asura_GUIMenu_System::GetAppropriateVirtualResolutionForWidescreen(float fScreenWidth, float fScreenHeight)
{
    if (fScreenWidth / fScreenHeight > 1.77777779f) {




        if (fScreenWidth / fScreenHeight > 3.5999999f) {




            return Asura_Vector_2(3840.0f, 3840.0f / (fScreenWidth / fScreenHeight));

        } else {


            return Asura_Vector_2(720.0f * fScreenWidth / fScreenHeight, 720.0f);
        }

    } else {


        return Asura_Vector_2(1280.0f, 1280.0f / fScreenWidth * fScreenHeight);
    }
}
// match: 0x00FB85E0
void Asura_GUIMenu_System::SetVirtualResolution(float fWidth, float fHeight)
{
    s_xVirtualResolution.x = fWidth;
    s_xVirtualResolution.y = fHeight;
    s_xVirtualScreenScale.Zero();
}
// match: 0x00FB8650
bool Asura_GUIMenu_System::HasVirtualResolution()
{







    return s_xVirtualResolution.x >= 1.0f && s_xVirtualResolution.y >= 1.0f;
}
// match: 0x00FB86D0
const Asura_Vector_2 &Asura_GUIMenu_System::GetVirtualScreenScale()
{


















    if (s_xVirtualScreenScale.x == 0.0f || s_xVirtualScreenScale.y == 0.0f) {

        if (HasVirtualResolution()) {

            s_xVirtualScreenScale.x = static_cast<float>(Asura_Viewport::GetWidth()) / s_xVirtualResolution.x;
            s_xVirtualScreenScale.y = static_cast<float>(Asura_Viewport::GetHeight()) / s_xVirtualResolution.y;

        } else {

            s_xVirtualScreenScale.x = 1.0f;
            s_xVirtualScreenScale.y = 1.0f;
        }
    }
    return s_xVirtualScreenScale;
}

// match: 0x00FB87D0

void Asura_GUIMenu_System::NotifyVideoModeChange()
{
    unsigned int u;

    SetAutoMenuSizes((float)Asura_Viewport::GetWidth(), (float)Asura_Viewport::GetHeight());
    SetAutoMenuOffsets(0.0f, 0.0f);

    u = 0u;
    for (; u < s_uMenuPageCount; u = u + 1) {
        if (IsMenuPageInRenderUpdateList(s_apxMenuPages[u])) {

            s_apxMenuPages[u]->AutoResize();
        }
    }
}
// match: 0x00FB88C0


void Asura_GUIMenu_System::SetActiveWidgetConsoleVar(unsigned int uHash)
{
    if (static_cast<int>(uHash) != s_iConsoleVar_ActiveWidget) {

        s_iConsoleVar_LastActiveWidget = s_iConsoleVar_ActiveWidget;
        s_iConsoleVar_ActiveWidget = uHash;
    }
}

// match: 0x00FB8920

int Asura_GUIMenu_System::CompareMenuPagePriorities(Asura_GUIMenu_System::RenderUpdatePageData *const &pxOne, Asura_GUIMenu_System::RenderUpdatePageData *const &pxTwo)
{
    return Asura_GUIMenu_Menu_Page::CompareMenuPagePriorities(pxOne->m_pxPage, pxTwo->m_pxPage);
}
// match: 0x00FB8A20


void Asura_GUIMenu_System::SetMenuPageMinRenderPriority(int iPriority)
{
    Asura_GUIMenu_Menu_Page::SetMinRenderPrioirty(static_cast<Asura_GUIMenu_Menu_Page::DisplayPriority>(iPriority));
}

// match: 0x00FB8AB0

int Asura_GUIMenu_System::GetMenuPageMinRenderPriority()
{
    return Asura_GUIMenu_Menu_Page::GetMinRenderPriority();
}
// match: 0x00FB8B40

void Asura_GUIMenu_System::InitialisePageLists()
{
    ASURA_ASSERT(s_pxRenderUpdateDataMempool == NULL, "Asura_GUIMenu_System::InitialisePageLists - render/update mempool is already allocated");
    s_pxRenderUpdateDataMempool = new Asura_Mempool(28u, 30u, NULL);
}
// match: 0x00FB8C50
void Asura_GUIMenu_System::ResetPageLists()
{
    Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *> *pxElt = s_xRenderUpdateMenuPages.Front();
    while (pxElt != NULL) {

        Asura_GUIMenu_System::RenderUpdatePageData *pxData = pxElt->Data();

        if (pxData->m_bInitialised == true) {





            pxData->m_pxPage->GetOnDeInitCommand()->Execute(NULL, NULL);
        }

        s_pxRenderUpdateDataMempool->Deallocate(pxData);
        s_xRenderUpdateMenuPages.Remove(pxElt);

        pxElt = s_xRenderUpdateMenuPages.Front();
    }

    UpdateFocusedPageFromList();
}
// match: 0x00FB8D20
void Asura_GUIMenu_System::ShutdownPageLists()
{
    s_xRenderUpdateMenuPages.Clear();

    if (s_pxRenderUpdateDataMempool != NULL) {

        delete s_pxRenderUpdateDataMempool;
        s_pxRenderUpdateDataMempool = NULL;
    }

    UpdateFocusedPageFromList();
}
// match: 0x00FB8E50
void Asura_GUIMenu_System::ProcessOpenEventRequest(Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    pxData = FindMenuPageInRenderUpdateList(pxPage);
    if (pxData == NULL) {
        pxData = AddMenuPageToRenderUpdateList(pxPage);
        pxData->m_bOpened = true;



        AddMenuPageLayers(pxPage);
    }
}


// match: 0x00FB8EE0
// stop: bytes identical; target numbers the assert's ucIgnore scope 10, ours 9: one braced scope before it not recovered
void Asura_GUIMenu_System::ProcessActivateEventRequest(Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData = FindMenuPageInRenderUpdateList(pxPage);


    if (pxData == NULL) {

        if (pxPage->IsLayerType() == true) {








            ASURA_ASSERT(false, "ProcessActivateEventRequest. Should never be called for layers");
            return;
        }


        pxData = AddMenuPageToRenderUpdateList(pxPage);

        pxData->m_bOpened = true;



        AddMenuPageLayers(pxPage);
    }


    pxData->m_bInitialised = true;

    UpdateFocusedPageFromList();
}
// match: 0x00FB8FF0
void Asura_GUIMenu_System::ProcessDeactivateEventRequest(Asura_GUIMenu_Menu_Page *pxPage)
{
    if (pxPage->GetState() == 0x100000) {

        const Asura_GUIMenu_ConsoleCmd *pxOnBackCommand = pxPage->GetOnBackCommand();
        pxOnBackCommand->Execute(NULL, NULL);
    }

    if (pxPage->IsLayerType() == true) {



        return;
    }

    Asura_GUIMenu_System::RenderUpdatePageData *pxData = FindMenuPageInRenderUpdateList(pxPage);
    if (pxData != NULL && pxData->m_uActivationCount > 0) {

        RemoveMenuPageLayers(pxPage);
        RemoveMenuPageFromRenderUpdateList(pxPage, false);
    }
}
// match: 0x00FB90C0
void Asura_GUIMenu_System::ProcessCloseEventRequest(Asura_GUIMenu_Menu_Page *pxPage)
{

    Asura_GUIMenu_System::RenderUpdatePageData *pxData = FindMenuPageInRenderUpdateList(pxPage);
    if (pxData != NULL) {

        pxData->m_bClosing = true;
















        Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *> xRenderIter(s_xRenderUpdateMenuPages);




        while (!xRenderIter.Done()) {

            Asura_GUIMenu_System::RenderUpdatePageData *pxLayerData = *xRenderIter.GetCurrent();


            if (pxLayerData != NULL && pxLayerData->m_bAddedAsLayer == true && pxLayerData->m_uActivationCount == 1) {

                if (pxPage->IsLayer(pxLayerData->m_pxPage) == true) {


                    pxLayerData->m_pxPage->DeInitLayer(pxPage);
                    pxLayerData->m_bClosing = true;
                }
            }

            xRenderIter.Next();
        }
    }
}


// match: 0x00FB9200
void Asura_GUIMenu_System::AddMenuPageLayers(Asura_GUIMenu_Menu_Page *pxPage)
{


    Asura_LinkList<unsigned int> *pxLayers = pxPage->GetLayerList();

    if (pxLayers != NULL) {

        Asura_LinkList_It<unsigned int> xLayerIter(pxLayers, NULL);

        while (!xLayerIter.Done()) {

            unsigned int uHashID = *xLayerIter.GetCurrent();
            Asura_GUIMenu_Menu_Page *pxLayerPage = GetMenuPageByID(uHashID);


            if (pxLayerPage != NULL) {


                RenderUpdatePageData *pxData = FindMenuPageInRenderUpdateList(pxLayerPage);

                if (pxData == NULL) {


                    pxData = AddMenuPageToRenderUpdateList(pxLayerPage);
                    pxData->m_bAddedAsLayer = true;





                    pxLayerPage->InitLayer(pxLayerPage);
                    pxData->m_bInitialised = true;





                    pxLayerPage->SetAllowedFocus(false);

                } else {


                    pxData->m_uActivationCount++;

                    if (pxData->m_bClosing == true) {


                        pxLayerPage->InitLayer(pxLayerPage);
                        pxData->m_bInitialised = true;
                        pxData->m_bClosing = false;
                    }
                }






                AddMenuPageLayers(pxLayerPage);
            }


            xLayerIter.Next();
        }
    }
}

// match: 0x00FB93F0
void Asura_GUIMenu_System::RemoveMenuPageLayers(Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_LinkList<unsigned int> *pxLayers = pxPage->GetLayerList();

    if (pxLayers != NULL) {

        Asura_LinkList_It<unsigned int> xLayerIter(pxLayers, NULL);

        while (!xLayerIter.Done()) {

            unsigned int uHashID = *xLayerIter.GetCurrent();
            Asura_GUIMenu_Menu_Page *pxLayerPage = GetMenuPageByID(uHashID);

            if (pxLayerPage != NULL) {


                RenderUpdatePageData *pxData = FindMenuPageInRenderUpdateList(pxLayerPage);

                if (pxData != NULL) {




                    if (pxData->m_uActivationCount > 0) {

                        pxData->m_uActivationCount--;
                    }
                }


                RemoveMenuPageLayers(pxLayerPage);
            }

            xLayerIter.Next();
        }
    }
}
// match: 0x00FB9530
Asura_GUIMenu_System::RenderUpdatePageData *Asura_GUIMenu_System::AddMenuPageToRenderUpdateList(Asura_GUIMenu_Menu_Page *pxPage)
{
    RenderUpdatePageData *pxData = FindMenuPageInRenderUpdateList(pxPage);
    if (pxData != NULL) {


        return pxData;
    }

    pxData = static_cast<RenderUpdatePageData *>(s_pxRenderUpdateDataMempool->Allocate());

    pxData->m_pxPage = pxPage;
    pxData->m_uActivationCount = 1;

    pxData->m_uFrameAdded = Asura_Timers::GetFrameNumber();


    pxData->m_bInitialised = false;
    pxData->m_bAddedAsLayer = false;
    pxData->m_bOpened = false;
    pxData->m_bClosing = false;

    pxData->m_bHasBeenUpdatedAtLeastOnce = false;
    pxData->m_pxWaitingForPageToClose = NULL;
    pxData->m_uFrameLastUpdated = 0;

















    Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFF, "AddMenuPageToRenderUpdateList (%s)", pxPage->GetNameAsChar());



    if (s_xRenderUpdateMenuPages.Size() == 0) {


        s_xRenderUpdateMenuPages.PushFront(pxData);
        return pxData;

    } else {
        RenderUpdatePageData *pxExistingData;


        Asura_ListElt<RenderUpdatePageData *> *pxListElt = s_xRenderUpdateMenuPages.Front();

        while (pxListElt != NULL) {

            pxExistingData = pxListElt->Data();






            if (Asura_GUIMenu_Menu_Page::CompareMenuPagePriorities(pxPage, pxExistingData->m_pxPage) >= 0) {

                s_xRenderUpdateMenuPages.Insert_Before(pxListElt, pxData);
                return pxData;
            }

            pxListElt = pxListElt->Next();
        }
    }


    s_xRenderUpdateMenuPages.PushBack(pxData);
    return pxData;
}
// match: 0x00FB9720
void Asura_GUIMenu_System::RemoveMenuPageFromRenderUpdateList(Asura_GUIMenu_Menu_Page *pxPage, bool bForce)
{
    RenderUpdatePageData *pxData = FindMenuPageInRenderUpdateList(pxPage);


    if (pxData != NULL) {


        Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFF, "RemoveMenuPageFromRenderUpdateList (%s) Count = (%u)", pxPage->GetNameAsChar(), pxData->m_uActivationCount);





        if (pxData->m_uActivationCount > 0) {

            pxData->m_uActivationCount--;
        }
        if (bForce) {

            pxData->m_uActivationCount = 0;
        }
    }
}
// match: 0x00FB97E0
Asura_GUIMenu_System::RenderUpdatePageData *Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(const Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_LinkList_It<RenderUpdatePageData *> xRenderUpdateIter(s_xRenderUpdateMenuPages, NULL);

    while (!xRenderUpdateIter.Done()) {

        RenderUpdatePageData *pxData = *xRenderUpdateIter.GetCurrent();

        if (pxData->m_pxPage == pxPage) {

            return pxData;
        }

        xRenderUpdateIter.Next();
    }

    return NULL;
}
// match: 0x00FB98C0
bool Asura_GUIMenu_System::IsMenuPageInRenderUpdateList(const Asura_GUIMenu_Menu_Page *pxPage)
{
    if (Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxPage)) {
        return true;
    }
    return false;
}


// match: 0x00FB9920
void Asura_GUIMenu_System::CleanUpRenderUpdateList()
{
    bool bChanges = false;

    Asura_LinkList_It<RenderUpdatePageData *> xRenderIter(s_xRenderUpdateMenuPages, NULL);


    while (!xRenderIter.Done()) {

        RenderUpdatePageData *pxData = *xRenderIter.GetCurrent();


        xRenderIter.Next();


        if (pxData != NULL && pxData->m_uActivationCount == 0) {


            Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFF, "CleanUpRenderUpdateList");

            s_xRenderUpdateMenuPages.Remove(pxData);
            s_pxRenderUpdateDataMempool->Deallocate(pxData);
            bChanges = true;
        }
    }

    if (bChanges == true) {

        UpdateFocusedPageFromList();
    }
}
// match: 0x00FB9A60
Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::FindFirstActiveRenderToTexturePage()
{
    Asura_LinkList_ReverseIt<RenderUpdatePageData *> xRenderIter(s_xRenderUpdateMenuPages);

    while (!xRenderIter.Done()) {

        RenderUpdatePageData *pxData = *xRenderIter.GetCurrent();



        if (pxData->m_bInitialised == true && pxData->m_uActivationCount > 0 && pxData->m_bHasBeenUpdatedAtLeastOnce == true) {

            Asura_GUIMenu_Menu_Page *pxPage = pxData->m_pxPage;


            if (pxPage != NULL && pxPage->IsRenderToTexture() == true && pxPage->WillRender() == true) {

                return pxPage;
            }
        }

        xRenderIter.Next();
    }

    return NULL;
}
// match: 0x00FB9BD0
void Asura_GUIMenu_System::RenderFromList(bool bRenderToTexture)
{
    s_bDidGUIRenderAnythingThisFrame = false;

    if (!bRenderToTexture) {

        RenderDebugOutput();
    }

    Asura_LinkList_ReverseIt<RenderUpdatePageData *> xRenderIter(s_xRenderUpdateMenuPages);




    bool bIgnoreRenderTargetFlag = false;
    if (!bRenderToTexture && s_pxRenderTarget == NULL) {

        bIgnoreRenderTargetFlag = true;
    }









    while (!xRenderIter.Done()) {

        RenderUpdatePageData *pxData = *xRenderIter.GetCurrent();



        if (pxData->m_bInitialised == true && pxData->m_uActivationCount > 0 && pxData->m_bHasBeenUpdatedAtLeastOnce == true) {

            Asura_GUIMenu_Menu_Page *pxPage = pxData->m_pxPage;


            if (pxPage != NULL && (bIgnoreRenderTargetFlag == true || pxPage->IsRenderToTexture() == bRenderToTexture)) {

                if (pxPage->WillRender() == true) {

                    s_bDidGUIRenderAnythingThisFrame = true;
                    pxPage->Render(0xFFFFFFFF);
                }


                if (s_bRenderDebugBounds) {


                    Asura_Render::FlushDisplay();

                    pxPage->RenderDebugBounds();


                    Asura_Render::FlushDisplay();
                }
            }
        }


        xRenderIter.Next();
    }

    if (!bRenderToTexture) {

        RenderAnimatorInfo();

        RenderFunctionalInfo();

        CleanUpRenderUpdateList();
    }
}
// match: 0x00FB9DB0
void Asura_GUIMenu_System::DebugNameBuilder(Asura_GUIMenu_Root *pxRoot, Asura_String &xStrName)
{
    if (pxRoot != NULL) {
        xStrName = *pxRoot->GetNamePointer();
        return;
    }
    xStrName = "[None]";

}











// match: 0x00FB9E60
bool Asura_GUIMenu_System::RenderFunctionalShouldRender(Asura_GUIMenu_Root *pxRoot)
{
    if (pxRoot->IsWidget() == true && pxRoot->GetType() != Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_GROUP) {

        return true;
    }

    if (pxRoot->GetDisplayConditionCount() > 0) {

        return true;
    }

    bool bRender = false;

    unsigned int i = 0;
    for (i = 0; i < pxRoot->GetContainerCount(); ++i) {

        Asura_GUIMenu_Root *pxChild = pxRoot->GetContainerItem(i);

        bRender |= RenderFunctionalShouldRender(pxChild);
    }

    return bRender;
}
// match: 0x00FB9F60
const char *Asura_GUIMenu_System::RenderFunctionalType(Asura_GUIMenu_Root *pxRoot)
{
    const char *pcRtn = NULL;

    switch (pxRoot->GetType()) {

        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_MENUPAGE: pcRtn = "Menu Page"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE: pcRtn = "Image Element"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_TEXT: pcRtn = "Text Element"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_PATH: pcRtn = "Path Element"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION: pcRtn = "Animation Element"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT: pcRtn = "Status Text Element"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_FMV: pcRtn = "FMV Element"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM: pcRtn = "Custom Element"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_BUTTON: pcRtn = "Button Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX: pcRtn = "CheckBox Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_SLIDER: pcRtn = "Slider Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX: pcRtn = "Text Box Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_TEXTLISTBOX: pcRtn = "Text List Box Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_GROUP: pcRtn = "Group Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE: pcRtn = "Animating Image Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR: pcRtn = "Progress Bar Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC: pcRtn = "Numeric Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX: pcRtn = "List Box Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY: pcRtn = "List Box Entry Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTVIEW: pcRtn = "List View Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN: pcRtn = "DropDown Widget"; break;
        case Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_GRID: pcRtn = "Grid Widget"; break;


        default: pcRtn = "unknown"; break;
    }


    return pcRtn;
}
// match: 0x00FBA210
void Asura_GUIMenu_System::RenderAnimatorInfo(Asura_GUIMenu_Root *pxRoot, unsigned int &uRow, unsigned int &uCol)
{



    const unsigned int uColour_Playing = 0xFF00AA00;
    const unsigned int uColour_Stopped = 0xFFAA0000;
    const unsigned int uColour_Default = 0xFFFFFFFF;
    const unsigned int uColour_Value = 0xFFBBBBBB;

    for (unsigned int uAnimator = 0; uAnimator < pxRoot->GetAnimatorCount(); ++uAnimator) {

        Asura_GUIMenu_Animator *pxAnim = pxRoot->GetAnimator(uAnimator);

        const bool bIsPlaying = pxAnim->IsPlaying();
        if (bIsPlaying || !s_bRenderAnimatorInfoPlayingOnly) {

            const char uDataValueSize = 20;
            char acDataValue[uDataValueSize];
            switch (pxAnim->GetSequence()->GetDataType()) {

                case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_FLOAT:

                    Asura_PrintfToBfr(acDataValue, "FLT : %f", uDataValueSize, true, pxAnim->GetFloatData());
                    break;

                case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_INT:

                    Asura_PrintfToBfr(acDataValue, "INT : %d", uDataValueSize, true, pxAnim->GetIntData());
                    break;

                case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_VECTOR2:

                    Asura_PrintfToBfr(acDataValue, "VEC : %f , %f", uDataValueSize, true, pxAnim->GetVector2Data().x, pxAnim->GetVector2Data().y);
                    break;

                case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_UVSET:

                    Asura_StringUtil::Copy(acDataValue, "UV  : TODO", uDataValueSize);
                    break;


                case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_RGBA:

                    Asura_PrintfToBfr(acDataValue, "RGBA: %.2f %.2f %.2f %.2f", uDataValueSize, true, pxAnim->GetRGBAData().m_fR, pxAnim->GetRGBAData().m_fG, pxAnim->GetRGBAData().m_fB, pxAnim->GetRGBAData().m_fA);
                    break;


                default:

                    Asura_StringUtil::Copy(acDataValue, "UNKNOWN", uDataValueSize);
                    break;
            }


            const char *szModifierName = "Unknown";


            szModifierName = Asura_GUIMenu_Modifier::GetModifyTypeName(static_cast<ASURA_GUIMENU_MODIFY_TYPE>(pxAnim->GetSequence()->GetModifyType()));


            unsigned int uNameColour = uColour_Default;
            if (!s_bRenderAnimatorInfoPlayingOnly) {

                uNameColour = bIsPlaying ? uColour_Playing : uColour_Stopped;
            }









            Asura_DebugText::AddTextBlock(uCol, uRow, uNameColour, 0, "%-20s", pxRoot->GetNameAsChar());

















            Asura_DebugText::AddTextBlock(uCol, uRow, uColour_Default, 0, "%-20s%-30s%02.2f  %02.2f  %-13s%s%s%s%s%s", "", pxAnim->GetSequenceName(), pxAnim->GetDuration(), pxAnim->GetTimer(), szModifierName, (!s_bRenderAnimatorInfoPlayingOnly && pxAnim->IsPlaying()) ? " Play" : "", pxAnim->IsLooping() ? " Looping" : "", pxAnim->ShouldStartActive() ? " StartActive" : "", pxAnim->GetSequence()->GetPlayToEnd() ? " ToEnd" : "", pxAnim->IsAtEnd() ? " AtEnd" : "");



            ++uRow;

            if (s_bRenderAnimatorInfoPlayingOnly || bIsPlaying) {

                Asura_DebugText::AddTextBlock(uCol + 2, uRow, uColour_Value, 0, "%s", acDataValue);

                ++uRow;
            }
        }
    }

    for (unsigned int uContainer = 0; uContainer < pxRoot->GetContainerCount(); ++uContainer) {

        RenderAnimatorInfo(pxRoot->GetContainerItem(uContainer), uRow, uCol);
    }



}

// match: 0x00FBA930
void Asura_GUIMenu_System::RenderFunctionalInfo(Asura_GUIMenu_Root *pxRoot, unsigned int uLevel, unsigned int &uRow, unsigned int &uCol)
{


    const unsigned int uDebugColour_HiddenByVar = 0xFFFF0000;
    const unsigned int uDebugColour_Highlight = 0xFFFF00FF;
    const unsigned int uDebugColour_Disabled = 0xFF0000FF;
    const unsigned int uDebugColour_Normal = 0xFF00FF00;
    unsigned int i;

    unsigned int uTextColour = 0xFFFFFFFF;

    unsigned int uRenderCol = uLevel * 5 + uCol;

    if (RenderFunctionalShouldRender(pxRoot) == true) {



        if (pxRoot->IsHiddenByConditionVar() == true) {

            uTextColour = uDebugColour_HiddenByVar;

        } else if (pxRoot->IsWidget() == true) {

            Asura_GUIMenu_Widget_State eState = static_cast<Asura_GUIMenu_Widget_Base *>(pxRoot)->GetCurrentState();
            if (eState == ASURA_GUIMENU_WIDGET_STATE_HILIGHTED) {

                uTextColour = uDebugColour_Highlight;

            } else if (eState == ASURA_GUIMENU_WIDGET_STATE_DISABLED) {

                uTextColour = uDebugColour_Disabled;
            }
        }

        Asura_String xStrName;
        DebugNameBuilder(pxRoot, xStrName);



        Asura_DebugText::AddTextBlock(uRenderCol - 3, uRow, uTextColour, 0, "--> %s", xStrName.GetString());

        Asura_String xTypeStr(RenderFunctionalType(pxRoot));

        Asura_DebugText::AddTextBlock(40, uRow, uTextColour, 0, "(%s)", xTypeStr.GetString());

        ++uRow;

        bool bConditionMet = false;

        if (pxRoot->GetDisplayConditionCount() > 0) {

            Asura_GUIMenu_ConditionVarManager *pxDispConds = pxRoot->GetDisplayConditions();

            Asura_String xOperatorName("?");
            switch (pxDispConds->m_eOperator) {

                case ASURA_GUIMENU_LOGIC_AND: xOperatorName = "AND"; break;
                case ASURA_GUIMENU_LOGIC_OR: xOperatorName = "OR"; break;
                case ASURA_GUIMENU_LOGIC_XOR: xOperatorName = "XOR"; break;
                case ASURA_GUIMENU_LOGIC_NUMTYPES: xOperatorName = "Error"; break;
            }

            for (i = 0; i < pxDispConds->m_uNumConditionVars; ++i) {


                if (i == pxDispConds->m_uNumConditionVars - 1) {

                    xOperatorName = "";
                }

                Asura_GUIMenu_ConditionVar *pxCondVar = &pxDispConds->m_pxConditionVars[i];

                bConditionMet = pxCondVar->IsConditionMet();

                Asura_GUIMenu_Display_Condition eCondition = pxCondVar->GetCondition();

                Asura_String xConditionStr("?");
                switch (eCondition) {

                    case ASURA_GUIMENU_CONDITION_NONE: xConditionStr = "None"; break;
                    case ASURA_GUIMENU_CONDITION_EQUAL: xConditionStr = "=="; break;
                    case ASURA_GUIMENU_CONDITION_GREATER: xConditionStr = ">"; break;
                    case ASURA_GUIMENU_CONDITION_GREATER_EQUAL: xConditionStr = ">="; break;
                    case ASURA_GUIMENU_CONDITION_LESS: xConditionStr = "<"; break;
                    case ASURA_GUIMENU_CONDITION_LESS_EQUAL: xConditionStr = "<="; break;
                    case ASURA_GUIMENU_CONDITION_NOT_EQUAL: xConditionStr = "!="; break;
                    default: xConditionStr = "Error"; break;
                }

                uTextColour = uDebugColour_Normal;
                if (!bConditionMet) {

                    uTextColour = uDebugColour_HiddenByVar;
                }


                if (!pxCondVar->IsVarBlank()) {




                    Asura_DebugText::AddTextBlock(uRenderCol + 2, uRow, uTextColour, 0, "(%s %s %s) %s", pxCondVar->GetVarName().GetString(), xConditionStr.GetString(), pxCondVar->GetValue(), xOperatorName.GetString());
                    ++uRow;

                } else if (!pxCondVar->IsCmdBlank()) {




                    Asura_DebugText::AddTextBlock(uRenderCol + 2, uRow, uTextColour, 0, "(%s %s %s) %s", pxCondVar->GetCmdName().GetString(), xConditionStr.GetString(), pxCondVar->GetValue(), xOperatorName.GetString());
                    ++uRow;

                } else {

                    Asura_DebugText::AddTextBlock(uRenderCol + 2, uRow, uTextColour, 0, "(Condition Var Error)");
                    ++uRow;
                }
            }
        }






        if (pxRoot->GetDisplayConditionCount() == 0 || bConditionMet == true) {

            pxRoot->RenderFunctionalAdditionalInfo(uRow, uRenderCol + 2);

            for (i = 0; i < pxRoot->GetContainerCount(); ++i) {

                Asura_GUIMenu_Root *pxChild = pxRoot->GetContainerItem(i);

                RenderFunctionalInfo(pxChild, uLevel + 1, uRow, uCol);
            }
        }
    }


}
// match: 0x00FBB250
void Asura_GUIMenu_System::RenderFunctionalInfo()
{


    if (s_bRenderFunctionalInfo) {

        unsigned int uRow = 9;
        unsigned int uCol = 3;

        Asura_GUIMenu_Menu_Page *pxFocus = GetFocusedMenu();
        if (pxFocus != NULL) {

            if (pxFocus->GetActiveWidget() != NULL) {

                pxFocus->GetActiveWidget()->RenderDebugBounds(0xFFFF00FF);
            }

            uRow += 3;

            RenderFunctionalInfo(pxFocus, 0, uRow, uCol);
        }

        Asura_GUIMenu_Debug_Event_Log::RenderLog(70, 9);
    }


}
// match: 0x00FBB370
void Asura_GUIMenu_System::RenderAnimatorInfo()
{


    const unsigned int uColour_Title = 0xFF666666;

    if (s_bRenderAnimatorInfo) {

        unsigned int uRow = 9;
        unsigned int uCol = 3;







        Asura_DebugText::AddTextBlock(uCol, uRow, uColour_Title, 0, "%-20s%-30s%-6s%-6s%-14s%s", "Widget", "Animator", "Dur.", "Timer", "Type", "Flags");

        ++uRow;

        Asura_GUIMenu_Menu_Page *pxFocus = GetFocusedMenu();
        if (pxFocus != NULL) {


            RenderAnimatorInfo(pxFocus, uRow, uCol);
        }
    }


}

// match: 0x00FBB4A0
void Asura_GUIMenu_System::RenderDebugOutput()
{


    if (s_bRenderDebugInfo) {

        const unsigned int uDebugColour_Focused = 0xFF00FF00;
        const unsigned int uDebugColour_Priority = 0xFFFF00FF;
        const unsigned int uDebugColour_Layer = 0xFF0000FF;
        const unsigned int uDebugColour_Defered = 0xFFFF0000;
        const unsigned int uDebugColour_Normal = 0xFFFFFFFF;

        Asura_String xStrPage;
        Asura_String xStrWidget;
        Asura_String xWaitingName;

        unsigned int uTextColour = uDebugColour_Normal;

        unsigned int uRow = 9;
        unsigned int uCol = 5;

        uRow = Asura_GUIMenu_FMV_System::DebugOutput(uCol, uRow);
        ++uRow;

        Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "Menu page count: %u", s_uMenuPageCount);
        Asura_GUIMenu_Menu_Page *pxFocus = GetFocusedMenu();
        if (pxFocus != NULL) {


            xStrPage = *pxFocus->GetNamePointer();
            xStrWidget = pxFocus->GetActiveWidget() ? *pxFocus->GetActiveWidget()->GetNamePointer() : Asura_String("[None]");





            Asura_DebugText::AddTextBlock(uCol, uRow++, uDebugColour_Focused, 0, "Focus (widget): %-20s (%-20s)", xStrPage.GetString(), xStrWidget.GetString());
        }

        ++uRow;

        Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "                                                              Frame  Frame  Anim");
        Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "Menu                       Init Rend Open Close Layer Pri. ## Added  Update Time Waiting To Close     Back Button");

        Asura_LinkList_ReverseIt<RenderUpdatePageData *> xDebugIter(s_xRenderUpdateMenuPages);

        bool bPriorityInfoRendered = false;
        bool bFirstPage = true;


        while (!xDebugIter.Done()) {

            uTextColour = uDebugColour_Normal;

            RenderUpdatePageData *pxData = *xDebugIter.GetCurrent();

            Asura_GUIMenu_Menu_Page *pxPage = pxData->m_pxPage;

            if (!bPriorityInfoRendered && Asura_GUIMenu_Menu_Page::ComparePriorities(pxPage->GetDisplayPriority(), Asura_GUIMenu_Menu_Page::GetMinRenderPriority()) >= 0) {

                if (!bFirstPage) {


                    Asura_DebugText::AddTextBlock(uCol, uRow++, uDebugColour_Priority, 0, "--------- Pages above will not render - Min Render Priority is %d ---------", GetMenuPageMinRenderPriority());
                }

                bPriorityInfoRendered = true;
            }


            xStrPage = *pxPage->GetNamePointer();
            int iLength = xStrPage.GetLength();
            xStrPage.Truncate(24);
            if (xStrPage.GetLength() != iLength) {

                xStrPage += "..";
            }




            if (pxPage == pxFocus) {

                uTextColour = uDebugColour_Focused;
            }

            Asura_String xStrInit;
            Asura_String xStrRend;
            Asura_String xStrOpened;
            Asura_String xStrClosing;
            Asura_String xStrLayer;
            Asura_String xStrBackButton;

            if (pxData->m_bInitialised == true) {

                xStrInit = "Yes";

            } else {

                xStrInit = "No";
            }

            if (pxPage->WillRender()) {

                xStrRend = "Yes";

            } else {

                xStrRend = "No";
            }

            if (pxData->m_bOpened == true) {

                xStrOpened = "Yes";

            } else {

                xStrOpened = "No";
            }

            if (pxData->m_bAddedAsLayer == true) {

                uTextColour = uDebugColour_Layer;
                xStrLayer = "Yes";

            } else {

                xStrLayer = "No";
            }

            if (pxData->m_bClosing == true) {

                xStrClosing = "Yes";

            } else {

                xStrClosing = "No";
            }

            xWaitingName = "None";

            if (IsMenuPageDefered(pxPage) == true) {

                uTextColour = uDebugColour_Defered;

                Asura_GUIMenu_Menu_Page *pxWaitPage = GetMenuPageWaitingToClose(pxPage);

                if (pxWaitPage != NULL) {


                    xWaitingName = *pxWaitPage->GetNamePointer();
                }
            }




            Asura_GUIMenu_Widget_Button *pxBackButton = pxPage->GetTrapBackKeyPressButton();

            if (pxBackButton != NULL) {


                xStrBackButton = *pxBackButton->GetNamePointer();




            } else {

                xStrBackButton = "None";
            }

            int iPriority = pxPage->GetDisplayPriority();




            Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "%-26s %-4s %-4s %-4s %-5s %-5s %-4d %-2d %-6d %-6d %-2.2f %-20s %-20s", xStrPage.GetString(), xStrRend.GetString(), xStrInit.GetString(), xStrOpened.GetString(), xStrClosing.GetString(), xStrLayer.GetString(), iPriority, pxData->m_uActivationCount, pxData->m_uFrameAdded, pxData->m_uFrameLastUpdated, pxPage->GetTransitionAnimTime(), xWaitingName.GetString(), xStrBackButton.GetString());

            if (bFirstPage)

                bFirstPage = false;
            xDebugIter.Next();
        }
        ++uRow;
    }


}
// match: 0x00FBBF40
void Asura_GUIMenu_System::UpdateFocusedPageFromList()
{

    Asura_LinkList_It<RenderUpdatePageData *> xUpdateIter(s_xRenderUpdateMenuPages, NULL);

    while (!xUpdateIter.Done()) {


        RenderUpdatePageData *pxData = *xUpdateIter.GetCurrent();




        if (pxData->m_bOpened == true && pxData->m_bInitialised == true && !IsMenuPageDefered(pxData->m_pxPage) && pxData->m_pxPage->GetAllowedFocus() == true) {


            SetFocusedMenuByID(pxData->m_pxPage->GetID());
            return;
        }
        xUpdateIter.Next();
    }

    SetFocusedMenuByID(0);
}

// match: 0x00FBC0C0
Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::GetNextFocusedPageFromList(Asura_GUIMenu_Menu_Page *pxPage)
{

    Asura_LinkList_It<RenderUpdatePageData *> xUpdateIter(s_xRenderUpdateMenuPages, NULL);

    bool bMenuPageFound = false;
    while (!xUpdateIter.Done()) {


        RenderUpdatePageData *pxData = *xUpdateIter.GetCurrent();
        if (!bMenuPageFound) {

            if (pxData->m_pxPage == pxPage) {

                bMenuPageFound = true;
            }

        } else {


            if (pxData->m_bOpened == true && pxData->m_bInitialised == true && !IsMenuPageDefered(pxData->m_pxPage) && pxData->m_pxPage->GetAllowedFocus() == true)


                return pxData->m_pxPage;
        }
        xUpdateIter.Next();
    }
    ASURA_ASSERT(bMenuPageFound, "Couldnt find the menu page entered as first focus in GetNextFocusedPageFromList");
    return NULL;
}
// match: 0x00FBC260
// stop: CRC only: static ls_xInput guard is the undecorated file-level $S4 in the target, ours ?$S1@?P@??UpdateFromList@@ (code bytes identical)
void Asura_GUIMenu_System::UpdateFromList(unsigned int uButtons)
{
    float fTimeUpdate = GetFrameTime();

    Asura_LinkList_It<RenderUpdatePageData *> xUpdateIter(s_xRenderUpdateMenuPages, NULL);

    bool bContinueUpdate = true;

    while (bContinueUpdate == true) {

        bContinueUpdate = false;
        xUpdateIter.Restart();

        while (!xUpdateIter.Done()) {

            RenderUpdatePageData *pxData = *xUpdateIter.GetCurrent();





            if (pxData->m_bInitialised == true && pxData->m_uActivationCount > 0 && pxData->m_uFrameLastUpdated != Asura_Timers::GetFrameNumber()) {

                Asura_GUIMenu_Menu_Page *pxPage = pxData->m_pxPage;

                if (pxPage != NULL) {

                    pxData->m_bHasBeenUpdatedAtLeastOnce = true;
                    pxData->m_uFrameLastUpdated = Asura_Timers::GetFrameNumber();

                    if ((s_iSelectedMenuIndex != -1 && pxPage == s_apxMenuPages[s_iSelectedMenuIndex]) || pxPage->CanRecieveInputWhenNotSelected()) {


                        static Asura_GUIMenu_Input ls_xInput;
                        ls_xInput.m_uButtonPresses = uButtons;























































                        ASURA_ASSERT(!s_bUseCursor, "Cursor support not enabled");



                        if (s_bGUIMenuInputEnabled == true && pxPage->CanRecieveInput() == true) {

                            pxPage->ProcessInputActivity(ls_xInput);
                        }
                    }

                    pxPage->Update(fTimeUpdate);
                }
            }






            xUpdateIter.Next();
        }

        xUpdateIter.Restart();

        while (!xUpdateIter.Done()) {

            RenderUpdatePageData *pxData = *xUpdateIter.GetCurrent();



            if (!pxData->m_bInitialised) {

                DispatchMessageA(pxData->m_pxPage, 0, 7, 0, 0);
            }

            xUpdateIter.Next();
        }
    }
}
// match: 0x00FBC560
bool Asura_GUIMenu_System::IsMenuPageOpen(const Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    pxData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxPage);
    if (pxData != NULL) {
        return pxData->m_bOpened;
    }
    return false;
}






// match: 0x00FBC5D0
bool Asura_GUIMenu_System::IsMenuPageOpenByID(unsigned int uHashID)
{
    Asura_GUIMenu_Menu_Page *pxPage;
    pxPage = Asura_GUIMenu_System::GetMenuPageByID(uHashID);
    if (pxPage != NULL) {
        return Asura_GUIMenu_System::IsMenuPageOpen(pxPage);
    }
    return false;
}

// match: 0x00FBC640
bool Asura_GUIMenu_System::IsMenuPageClosing(const Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    pxData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxPage);
    if (pxData != NULL) {
        return pxData->m_bClosing;
    }
    return false;
}


// match: 0x00FBC6B0
bool Asura_GUIMenu_System::IsMenuPageClosingByID(unsigned int uHashID)
{
    Asura_GUIMenu_Menu_Page *pxPage;
    pxPage = Asura_GUIMenu_System::GetMenuPageByID(uHashID);
    if (pxPage != NULL) {
        return Asura_GUIMenu_System::IsMenuPageClosing(pxPage);
    }
    return false;
}



// match: 0x00FBC720
void Asura_GUIMenu_System::DeferOpeningMenuPage(Asura_GUIMenu_Menu_Page *pxMenu, Asura_GUIMenu_Menu_Page *pxWaitToClose, bool bForced)
{
    if (pxMenu != NULL && (pxMenu->GetMenuPageFlags() & 0x400)) {


        pxMenu->SuppressInputUntilClosed(pxWaitToClose);
        return;
    }





    RenderUpdatePageData *pxData = FindMenuPageInRenderUpdateList(pxMenu);
    RenderUpdatePageData *pxWaitingData = FindMenuPageInRenderUpdateList(pxWaitToClose);

    if (pxData != NULL && pxWaitingData != NULL) {




        if (!bForced && pxData->m_uFrameAdded != Asura_Timers::GetFrameNumber()) {

            return;
        }

        pxData->m_pxWaitingForPageToClose = pxWaitToClose;


        DeferLayersOpeningMenuPage(pxMenu, pxWaitToClose);
    }
}
// match: 0x00FBC800
void Asura_GUIMenu_System::DeferLayersOpeningMenuPage(Asura_GUIMenu_Menu_Page *pxMenu, Asura_GUIMenu_Menu_Page *pxWaitToClose)
{
    Asura_LinkList<unsigned int> *pxLayers = pxMenu->GetLayerList();

    if (pxLayers != NULL) {

        Asura_LinkList_It<unsigned int> xLayerIter(pxLayers, NULL);

        while (!xLayerIter.Done()) {

            unsigned int uHashID = *xLayerIter.GetCurrent();
            Asura_GUIMenu_Menu_Page *pxLayerPage = GetMenuPageByID(uHashID);

            if (pxLayerPage != NULL) {


                RenderUpdatePageData *pxData = FindMenuPageInRenderUpdateList(pxLayerPage);

                if (pxData != NULL) {

                    if (pxData->m_uActivationCount == 1) {

                        pxData->m_pxWaitingForPageToClose = pxWaitToClose;
                    }
                }

                DeferLayersOpeningMenuPage(pxLayerPage, pxWaitToClose);
            }

            xLayerIter.Next();
        }
    }
}
// match: 0x00FBC940
bool Asura_GUIMenu_System::IsMenuPageDefered(Asura_GUIMenu_Menu_Page *pxMenu)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    Asura_GUIMenu_System::RenderUpdatePageData *pxWaitingData;
    pxData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxMenu);
    if (pxData != NULL && pxData->m_pxWaitingForPageToClose != NULL) {



        pxWaitingData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxData->m_pxWaitingForPageToClose);

        if (pxWaitingData != NULL && pxWaitingData->m_uActivationCount > 0u) {



            return true;
        }




        pxData->m_pxWaitingForPageToClose = NULL;
    }


    return false;
}



// match: 0x00FBC9F0
Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::GetMenuPageWaitingToClose(Asura_GUIMenu_Menu_Page *pxMenu)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    pxData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxMenu);
    if (pxData != NULL) {
        return pxData->m_pxWaitingForPageToClose;
    }
    return NULL;
}


// match: 0x00FBCA60
void Asura_GUIMenu_System::InitSoundEntries()
{

    for (unsigned int i = 0; i < 30; ++i) {

        s_xSoundsEntries[i].m_uSoundEventHashID = 0;
        s_xSoundsEntries[i].m_iSoundEventHandle = -1;
        s_xSoundsEntries[i].m_pOwnerData = NULL;
    }
}
// match: 0x00FBCAF0
void Asura_GUIMenu_System::ResetSoundEntries()
{

    for (unsigned int i = 0; i < 30; ++i) {

        if (s_xSoundsEntries[i].m_iSoundEventHandle != -1) {



            if (Asura_Sound_Event_System::IsPlaying(s_xSoundsEntries[i].m_iSoundEventHandle) == true || Asura_Sound_Event_System::IsLooping(s_xSoundsEntries[i].m_iSoundEventHandle) == true) {

                Asura_Sound_Event_System::Stop(s_xSoundsEntries[i].m_iSoundEventHandle, -1.0f, true);

            } else {

                Asura_Sound_Event_System::FinishedWithHandle(s_xSoundsEntries[i].m_iSoundEventHandle);
            }
        }
        s_xSoundsEntries[i].m_uSoundEventHashID = 0;
        s_xSoundsEntries[i].m_iSoundEventHandle = -1;
        s_xSoundsEntries[i].m_pOwnerData = NULL;
    }
}
// match: 0x00FBCC40
void Asura_GUIMenu_System::ShutdownSoundEntries()
{
    Asura_GUIMenu_System::ResetSoundEntries();
}

// match: 0x00FBCC90
void Asura_GUIMenu_System::PlaySoundEvent(unsigned int uSoundEventHashID, void *pOwnerData)
{
    const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEventHashID);
    if (pxEvent == NULL) {

        ASURA_ASSERT(false, "Failed to find sound-event for GUIMenu audio.");
        return;
    }

    for (unsigned int i = 0; i < 30; ++i) {

        if (s_xSoundsEntries[i].m_iSoundEventHandle == -1) {


            Asura_Sound_Event_System::PlayEvent(pxEvent, &s_xSoundsEntries[i].m_iSoundEventHandle, NULL, 1.0f, 999, 1.0f);
            s_xSoundsEntries[i].m_uSoundEventHashID = uSoundEventHashID;
            s_xSoundsEntries[i].m_pOwnerData = pOwnerData;
            return;
        }
    }

    ASURA_ASSERT(false, "No free sound slots available. Too many sounds being played.");
}
// match: 0x00FBCE40
void Asura_GUIMenu_System::KillAllSoundEventsForOwner(void *pOwnerData)
{

    for (unsigned int i = 0; i < 30; ++i) {


        if (s_xSoundsEntries[i].m_pOwnerData == pOwnerData && s_xSoundsEntries[i].m_iSoundEventHandle != -1) {



            if (Asura_Sound_Event_System::IsPlaying(s_xSoundsEntries[i].m_iSoundEventHandle) == true || Asura_Sound_Event_System::IsLooping(s_xSoundsEntries[i].m_iSoundEventHandle) == true) {

                Asura_Sound_Event_System::Stop(s_xSoundsEntries[i].m_iSoundEventHandle, -1.0f, true);

            } else {

                Asura_Sound_Event_System::FinishedWithHandle(s_xSoundsEntries[i].m_iSoundEventHandle);
            }
            s_xSoundsEntries[i].m_uSoundEventHashID = 0;
            s_xSoundsEntries[i].m_iSoundEventHandle = -1;
            s_xSoundsEntries[i].m_pOwnerData = NULL;
        }
    }
}
// match: 0x00FBCFB0
void Asura_GUIMenu_System::UpdateSoundEntries()
{
    for (unsigned int i = 0; i < 30; ++i) {

        if (s_xSoundsEntries[i].m_iSoundEventHandle != -1) {


            if (!Asura_Sound_Event_System::IsPlaying(s_xSoundsEntries[i].m_iSoundEventHandle)) {

                Asura_Sound_Event_System::FinishedWithHandle(s_xSoundsEntries[i].m_iSoundEventHandle);
                s_xSoundsEntries[i].m_uSoundEventHashID = 0;
                s_xSoundsEntries[i].m_iSoundEventHandle = -1;
                s_xSoundsEntries[i].m_pOwnerData = NULL;
            }
        }
    }
}


// match: 0x00FBD0A0
void Asura_GUIMenu_System::DispatchMessageA(Asura_GUIMenu_Root *pxRoot, unsigned int uFrom, unsigned int uActionType, unsigned int uWidgetType, unsigned int uData)
{
    Asura_Message_GUIMenu_Notify xMessage;
    if (pxRoot != NULL) {
        xMessage.uToID = pxRoot->GetID();
        xMessage.uFromID = uFrom;
        xMessage.uActionType = uActionType;
        xMessage.WidgetType = uWidgetType;
        xMessage.uData = uData;
        pxRoot->Whisper(&xMessage);
    }
}



// match: 0x00FBD170
void Asura_GUIMenu_System::DispatchMessageA(unsigned int uTo, unsigned int uFrom, unsigned int uActionType, unsigned int uWidgetType, unsigned int uData)
{
    Asura_Message_GUIMenu_Notify xMessage;
    xMessage.uToID = uTo;
    xMessage.uFromID = uFrom;
    xMessage.uActionType = uActionType;
    xMessage.WidgetType = uWidgetType;
    xMessage.uData = uData;
    Asura_GUIMenu_System::SendMessageA(&xMessage);
}


// match: 0x00FBD220
bool Asura_GUIMenu_System::SuppressingInputOnAnyMenuPage()
{



    Asura_LinkList_It<RenderUpdatePageData *> xIter(s_xRenderUpdateMenuPages, NULL);

    while (!xIter.Done()) {


        RenderUpdatePageData *pxData = *xIter.GetCurrent();
        if (pxData->m_pxPage->IsSuppressingInputWhileMenuCloses()) {

            return true;
        }
        xIter.Next();
    }
    return false;
}

// data: 0x01BAB410
Asura_GUIMenu_Debug_Event_Log::Event_Log_Entry Asura_GUIMenu_Debug_Event_Log::s_axLogEntry[20]; // dynamic initializer 0x018C6140

// data: 0x01BAB378
unsigned int Asura_GUIMenu_Debug_Event_Log::s_uLogEntryCount = 0;
// data: 0x01BAB37C
unsigned int Asura_GUIMenu_Debug_Event_Log::s_uNextLogEntry = 0;


































































































































// match: 0x00FBD300
void Asura_GUIMenu_Debug_Event_Log::RecordEvent(unsigned int uColor, const char *szString, ...)
{
    char acTextBuffer[255];
    va_list xVaList;

    va_start(xVaList, szString);

    Asura_PrintfToBfr(acTextBuffer, szString, xVaList, sizeof(acTextBuffer), true);

    Event_Log_Entry newEntry;

    newEntry.uColor = uColor;
    newEntry.xLogStr = acTextBuffer;
    newEntry.uLogTime = Asura_Timers::GetCurTicks();
    newEntry.iFrameNumber = Asura_Timers::GetFrameNumber();



    s_axLogEntry[s_uNextLogEntry] = newEntry;
    s_uNextLogEntry++;
    s_uLogEntryCount++;

    if (s_uNextLogEntry >= 20) {

        s_uNextLogEntry = 0;
    }

    if (s_uLogEntryCount > 20) {

        s_uLogEntryCount = 20;
    }
    va_end(xVaList);

    if (Asura_GUIMenu_System::IsRenderingFunctionalInfo() == true) {

        ASURA_OUTPUT_TO_DEBUGGER("GUIMenu Log : %u %s\n", Asura_Timers::GetFrameNumber(), acTextBuffer);
    }
}
// match: 0x00FBD590
void Asura_GUIMenu_Debug_Event_Log::RenderLog(unsigned int uCol, unsigned int uRow)
{
    if (s_uLogEntryCount == 0) {

        return;
    }

    unsigned int uTextColour = 0xFFFFFFFF;

    Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "Log:");



    unsigned int uIndex = s_uNextLogEntry - s_uLogEntryCount;

    uIndex = (uIndex + 20) % 20;

    __int64 uTimeNow = Asura_Timers::GetCurTicks();

    unsigned int uNumOldLogMessages = 0;

    unsigned int uCount = 0;
    while (uCount < s_uLogEntryCount) {


        Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "%6d: %s", s_axLogEntry[uIndex].iFrameNumber, s_axLogEntry[uIndex].xLogStr.GetString());

        if (uTimeNow - s_axLogEntry[uIndex].uLogTime > Asura_Timers::SecondsToTicks(20.0f)) {

            uNumOldLogMessages++;
        }

        uIndex++;
        if (uIndex >= 20)
            uIndex = 0;
        uCount++;
    }

    s_uLogEntryCount -= uNumOldLogMessages;
}

// pdbx: globals the PDB places in Asura_GUIMenu_System.obj (their lines are not recorded):
//   0x01A2E9B8  bool Asura_GUIMenu_System::s_bLoadGenericAudioDataDuringInitialisation;
//   0x01A2E9B9  bool Asura_GUIMenu_System::s_bShouldUpdateControls;
//   0x01A2E9BA  bool Asura_GUIMenu_System::s_bRenderAnimatorInfoPlayingOnly;
//   0x01A2E9BB  bool Asura_GUIMenu_System::s_bGUIMenuInputEnabled;
//   0x01A2E9BC  int Asura_GUIMenu_System::s_iSelectedMenuIndex;
//   0x01A2E9C0  float Asura_GUIMenu_System::s_fMenuSystemSpeed;
//   0x01BAAE28  unsigned int $S4;
//   0x01BAAE2C  bool Asura_GUIMenu_System::s_bAllowBack;
//   0x01BAAE2D  bool Asura_GUIMenu_System::s_bConsoleVar_SuppressingInput;
//   0x01BAAE30  Asura_GUIMenu_System::SoundEventEntry Asura_GUIMenu_System::s_xSoundsEntries[30];
//   0x01BAAF98  int Asura_GUIMenu_System::s_iConsoleVar_LastActiveWidget;
//   0x01BAAF9C  int Asura_GUIMenu_System::s_iConsoleVar_ActiveWidget;
//   0x01BAAFA0  unsigned int Asura_GUIMenu_System::s_uUniqueElementNumber;
//   0x01BAAFA4  unsigned int Asura_GUIMenu_System::s_uUniqueWidgetNumber;
//   0x01BAAFA8  unsigned int Asura_GUIMenu_System::s_uUniqueMenuNumber;
//   0x01BAAFAC  Asura_GUIMenu_Defered_Menu_Link Asura_GUIMenu_System::s_axDeferedMenuPages[4];
//   0x01BAAFCC  void (__cdecl *Asura_GUIMenu_System::s_pfnMenuPageOpenCallback)(const char *);
//   0x01BAAFD0  unsigned char Asura_GUIMenu_System::s_aucMenuPageUsageFlags[ASURA_GUIMENU_MAX_MENU_PAGES];
//   0x01BAB070  Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::s_apxMenuPages[ASURA_GUIMENU_MAX_MENU_PAGES];
//   0x01BAB2F0  int Asura_GUIMenu_System::s_iConsoleVar_FocusedPage;
//   0x01BAB2F4  bool Asura_GUIMenu_System::s_bInitialised;
//   0x01BAB2F5  bool Asura_GUIMenu_System::s_bControlMapOnStack;
//   0x01BAB2F6  bool Asura_GUIMenu_System::s_bDidGUIRenderAnythingThisFrame;
//   0x01BAB2F7  bool Asura_GUIMenu_System::s_bRenderDebugInfo;
//   0x01BAB2F8  Asura_ControlMap *Asura_GUIMenu_System::s_pxMenuControlMaps;
//   0x01BAB2FC  unsigned int Asura_GUIMenu_System::s_uControlMapIndexInUse;
//   0x01BAB300  unsigned int Asura_GUIMenu_System::s_uTextInputID;
//   0x01BAB304  float Asura_GUIMenu_System::s_fLastHAxisValue;
//   0x01BAB308  float Asura_GUIMenu_System::s_fLastVAxisValue;
//   0x01BAB30C  unsigned int Asura_GUIMenu_System::s_uButtonInput;
//   0x01BAB310  Asura_Mempool *Asura_GUIMenu_System::s_pxRenderUpdateDataMempool;
//   0x01BAB314  unsigned int Asura_GUIMenu_System::s_uMenuPageCount;
//   0x01BAB318  void (__cdecl *Asura_GUIMenu_System::s_pfMessageCallback)(const Asura_Message_GUIMenu_Notify *);
//   0x01BAB31C  bool Asura_GUIMenu_System::s_bRenderDebugBounds;
//   0x01BAB31D  bool Asura_GUIMenu_System::s_bRenderSafetyBorder;
//   0x01BAB31E  bool Asura_GUIMenu_System::s_bRenderFunctionalInfo;
//   0x01BAB31F  bool Asura_GUIMenu_System::s_bRenderAnimatorInfo;
//   0x01BAB320  bool Asura_GUIMenu_System::s_bUseCursor;
//   0x01BAB321  bool Asura_GUIMenu_System::s_bAllowCursorDeselect;
//   0x01BAB322  bool Asura_GUIMenu_System::s_bAutoMenuSizesSet;
//   0x01BAB323  bool Asura_GUIMenu_System::s_bRenderWidescreenBarsThisFrame;
//   0x01BAB324  int Asura_GUIMenu_System::s_iLanguage;
//   0x01BAB328  unsigned int Asura_GUIMenu_System::s_uPageHandlingInput;
//   0x01BAB32C  const Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::s_pxLoadingMenu;
//   0x01BAB330  void (__cdecl *Asura_GUIMenu_System::s_pfnProjectPostInitialiseCallback)();
//   0x01BAB334  void (__cdecl *Asura_GUIMenu_System::s_pfnProjectPreResetCallback)();
//   0x01BAB338  void (__cdecl *Asura_GUIMenu_System::s_pfnProjectPreShutdownCallback)();
//   0x01BAB33C  bool Asura_GUIMenu_System::s_bIsCurrentlyRenderingToTarget;
//   0x01BAB33D  bool Asura_GUIMenu_System::s_bNeedToUseRenderTarget;
//   0x01BAB340  Asura_GUIMenu_RenderTargetData *Asura_GUIMenu_System::s_pxRenderTarget;
//   0x01BAB344  int Asura_GUIMenu_System::s_iOldCursorX;
//   0x01BAB348  int Asura_GUIMenu_System::s_iOldCursorY;
//   0x01BAB378  unsigned int Asura_GUIMenu_Debug_Event_Log::s_uLogEntryCount;
//   0x01BAB37C  unsigned int Asura_GUIMenu_Debug_Event_Log::s_uNextLogEntry;
//   0x01BACEC8  void (__cdecl *Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::s_pMemReturnFuncPtr)(void *);
//   0x01BACECC  void *(__cdecl *Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::s_pMemSupplyFuncPtr)();

// pdbx: functions the PDB places in Asura_GUIMenu_System.obj whose lines are in other files (or that have none):
//   0x00FBE170  Asura_Collection_Vector<Asura_GUIMenu_Widget_ListBoxEntry *>::GetFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:162
//   0x00FBFFB0  Asura_TemplateHashTree<Asura_GUIMenu_Menu_Widget_Match>::Asura_TemplateHashTree<Asura_GUIMenu_Menu_Widget_Match>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:873
//   0x00FBD810  Asura_TemplateHashTree<Asura_GUIMenu_Menu_Widget_Match>::GetDataByHash  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:876
//   0x00FBD870  Asura_TemplateHashTree<Asura_GUIMenu_Menu_Widget_Match>::DeleteNodeByHash  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:878
//   0x00FBEDE0  Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>::Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:47
//   0x00FBE400  Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:53
//   0x00FBEE70  Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>::Prev  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:54
//   0x00FBE440  Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>::Data  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:56
//   0x00FBEEB0  Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>::SetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:59
//   0x00FBEF00  Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>::~Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:62
//   0x00FBEF40  Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:68
//   0x00FBEFA0  Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>::SetPrev  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:73
//   0x00FBFF50  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:101
//   0x00FC00B0  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::~Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:113
//   0x00FBDB30  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::Clear  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:126
//   0x00FBDC40  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::PushFront  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:141
//   0x00FBDD90  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:162
//   0x00FBDEE0  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::Front  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:181
//   0x00FBEB90  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::Back  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:182
//   0x00FBEBD0  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::Find  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:188
//   0x00FBDF20  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::Remove  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:242
//   0x00FBDF90  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::Remove  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:247
//   0x00FBE0D0  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::Insert_Before  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:328
//   0x00FBEC60  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::InsertBefore  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:330
//   0x00FBE130  Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *>::Size  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:359
//   0x00FBE1E0  Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *>::Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:397
//   0x00FBE260  Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:426
//   0x00FBE2C0  Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:461
//   0x00FBE350  Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:482
//   0x00FBE3A0  Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:488
//   0x00FBE480  Asura_LinkList_ReverseIt<Asura_GUIMenu_System::RenderUpdatePageData *>::Asura_LinkList_ReverseIt<Asura_GUIMenu_System::RenderUpdatePageData *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:598
//   0x00FBE4E0  Asura_LinkList_ReverseIt<Asura_GUIMenu_System::RenderUpdatePageData *>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:613
//   0x00FBE540  Asura_LinkList_ReverseIt<Asura_GUIMenu_System::RenderUpdatePageData *>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:635
//   0x00FBE5D0  Asura_LinkList_ReverseIt<Asura_GUIMenu_System::RenderUpdatePageData *>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:656
//   0x00FBF000  Asura_LinkList_ReverseIt<Asura_GUIMenu_System::RenderUpdatePageData *>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:662
//   0x00FBF060  Asura_TemplateTree_Node<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::Asura_TemplateTree_Node<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:117
//   0x00FBF880  Asura_TemplateTree_Node<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::UpdateBalanceFactorAndDepth  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:165
//   0x00FC0010  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:258
//   0x00FC0150  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::~Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:262
//   0x00FBD8D0  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::Reset  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:278
//   0x00FBE690  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::GetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:285
//   0x00FBD940  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::AddNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:384
//   0x00FBE790  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::DeleteNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:501
//   0x00FBE8C0  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::FreeAll  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:706
//   0x00FBF0F0  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::FreeAllRecursive  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:734
//   0x00FBF1A0  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::FindNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:748
//   0x00FBF470  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::Compare  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:975
//   0x00FBF9E0  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::RotateOnceLeft  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:995
//   0x00FBFAD0  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::RotateOnceRight  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1013
//   0x00FBFBC0  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::RotateTwiceLeft  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1035
//   0x00FBFD50  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::RotateTwiceRight  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1060
//   0x00FBF510  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::ReBalance  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1088
//   0x00FBF260  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::Insert  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1129
//   0x00FBF5F0  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::Unlink  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1204
//   0x00FBEB00  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::Insert  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1331
//   0x00FBF3D0  Asura_TemplateTree<unsigned int,Asura_GUIMenu_Menu_Widget_Match,Asura_TemplateTree_DefaultCompareFunction>::Unlink  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1350
//   0x00FBBEC0  Asura_String::Truncate  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:669
//   0x00FBD7B0  Asura_Timers::SecondsToTicks  c:\sourcecode\asura_root\asura\independent\core\asura_timers.h:195
//   0x00FBA850  Asura_GUIMenu_Animator::ShouldStartActive  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_animator.h:323
//   0x00FBA890  Asura_GUIMenu_Animator::GetTimer  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_animator.h:332
//   0x00FBA8D0  Asura_GUIMenu_Animator::GetSequenceName  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_animator.h:353
//   0x00FBB080  Asura_GUIMenu_ConditionVar::GetVarName  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:243
//   0x00FBB0E0  Asura_GUIMenu_ConditionVar::GetCmdName  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:244
//   0x00FBB130  Asura_GUIMenu_ConditionVar::GetCondition  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:245
//   0x00FBB170  Asura_GUIMenu_ConditionVar::GetValue  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:263
//   0x00FB4AE0  Asura_GUIMenu_Element_StatusText::SetFontByName  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_statustext.h:114
//   0x00FB4900  Asura_GUIMenu_Element_Text::SetFontByName  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_text.h:122
//   0x00FB6230  Asura_GUIMenu_Menu_Page::GetActiveWidgetHash  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:165
//   0x00FB6D30  Asura_GUIMenu_Menu_Page::IncRefCount  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:228
//   0x00FB5220  Asura_GUIMenu_Menu_Page::DecRefCount  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:229
//   0x00FB5270  Asura_GUIMenu_Menu_Page::GetRefCount  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:230
//   0x00FB7CB0  Asura_GUIMenu_Menu_Page::ShouldPause  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:236
//   0x00FB64B0  Asura_GUIMenu_Menu_Page::EnableCloseImediateMode  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:247
//   0x00FB89E0  Asura_GUIMenu_Menu_Page::GetDisplayPriority  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:250
//   0x00FB8980  Asura_GUIMenu_Menu_Page::CompareMenuPagePriorities  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:261
//   0x00FB8B00  Asura_GUIMenu_Menu_Page::GetMinRenderPriority  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:265
//   0x00FB8A70  Asura_GUIMenu_Menu_Page::SetMinRenderPrioirty  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:267
//   0x00FB6270  Asura_GUIMenu_Menu_Page::SetAllowedFocus  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:271
//   0x00FBC080  Asura_GUIMenu_Menu_Page::GetAllowedFocus  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:272
//   0x00FB93B0  Asura_GUIMenu_Menu_Page::GetLayerList  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:278
//   0x00FB9B90  Asura_GUIMenu_Menu_Page::IsRenderToTexture  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:299
//   0x00FB1D60  Asura_GUIMenu_Menu_Page::GetClearColour  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:302
//   0x00FBB1D0  Asura_GUIMenu_Root::GetDisplayConditions  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:600
//   0x00FB9E20  Asura_GUIMenu_Root::GetNamePointer  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:680
//   0x00FB0D40  Asura_GUIMenu_RenderTargetData::~Asura_GUIMenu_RenderTargetData  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:126
//   0x00FB1370  Asura_GUIMenu_RenderTargetData::Shutdown  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:130
//   0x00FB1B10  Asura_GUIMenu_RenderTargetData::SwitchToUsingRenderTarget  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:135
//   0x00FB1E30  Asura_GUIMenu_RenderTargetData::SwitchToUsingPlaceHolderTexture  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:136
//   0x00FB1B70  Asura_GUIMenu_RenderTargetData::SetRenderTarget  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:138
//   0x00FB1BE0  Asura_GUIMenu_RenderTargetData::ResolveRenderTarget  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:139
//   0x00FB5BA0  Asura_GUIMenu_System::IgnoreControlsThisUpdate  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:255
//   0x00FB1860  Asura_GUIMenu_System::IsDoingTextInput  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:368
//   0x00FB5BE0  Asura_GUIMenu_System::SetFocusedPageConsoleVar  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:374
//   0x00FBD4F0  Asura_GUIMenu_System::IsRenderingFunctionalInfo  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:548
//   0x00FBB210  Asura_GUIMenu_Widget_Base::GetCurrentState  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_base.h:212
//   0x00FB4250  Asura_GUIMenu_Widget_ListBox::GetDefaultEntryTemplate  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_listbox.h:271
//   0x00FB1CE0  Asura_Font_System::SetFontSRGB  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_system.h:304
//   0x00FB1D20  Asura_Font_System::GetFontSRGB  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_system.h:305
//   0x00FB1C40  Asura_Viewport::Set  c:\sourcecode\asura_root\asura\independent\rendering\asura_viewport.h:26
//   0x00FBFEE0  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00FBEA90  Asura_Maths::GetCeilLog2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:131
//   0x00FB0CD0  Asura_GUIMenu_RenderTargetData::`scalar deleting destructor'  (no line entries)
//   0x00FB3F40  Asura_GUIMenu_Element_Text::`vector deleting destructor'  (no line entries)
//   0x00FB8DE0  Asura_Mempool::`scalar deleting destructor'  (no line entries)
//   0x00FBD530  Asura_GUIMenu_Debug_Event_Log::Event_Log_Entry::Event_Log_Entry  (no line entries)
//   0x00FBE620  Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *>::`scalar deleting destructor'  (no line entries)
//   0x00FC0100  Asura_TemplateHashTree<Asura_GUIMenu_Menu_Widget_Match>::~Asura_TemplateHashTree<Asura_GUIMenu_Menu_Widget_Match>  (no line entries)
//   0x018FF320  `dynamic atexit destructor for 'Asura_GUIMenu_System::s_xRenderUpdateMenuPages''  (no line entries)
//   0x018FF370  `dynamic atexit destructor for 'Asura_GUIMenu_System::s_xFastWidgetLookUpTree''  (no line entries)
