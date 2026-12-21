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
Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::s_apxMenuPages[160];
// data: 0x01BAAFD0
unsigned char Asura_GUIMenu_System::s_aucMenuPageUsageFlags[160];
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
Asura_Vector_2 Asura_GUIMenu_System::s_xAutoMenuOffsetDims; // dynamic initializer 0x018C5FC0
// data: 0x01BAB3E0
Asura_Vector_2 Asura_GUIMenu_System::s_xVirtualResolution; // dynamic initializer 0x018C6020
// data: 0x01BAB3E8
Asura_Vector_2 Asura_GUIMenu_System::s_xVirtualScreenScale; // dynamic initializer 0x018C6080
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

void Asura_GUIMenu_System::CreateRenderTarget()
{
    // pdbx: partial lift (22 of 58 instructions unrecognised)
    int iTex;
    if (Asura_GUIMenu_System::s_bNeedToUseRenderTarget) {
        Asura_GUIMenu_System::NotifyVideoModeChange();
        Asura_Vector_2 xScreenSize(1280.0f, 720.0f);

        iTex = Asura_Texture_Management::GetTextureIndex("/GUIMenu_Output.bmp");















        if (xScreenSize.x != 0.0f) {
            if (xScreenSize.y == 0.0f) {
                xScreenSize.x = 1280.0f;
                xScreenSize.y = 720.0f;
            }
            // unrec +0x00A0: fnstcw word ptr [ebp - 0xde]
            // unrec +0x00A6: movzx eax, word ptr [ebp - 0xde]
            // unrec +0x00AD: or eax, 0xc00
            // unrec +0x00B2: mov dword ptr [ebp - 0xe4], eax
            // unrec +0x00B8: fldcw word ptr [ebp - 0xe4]
            // unrec +0x00BE: fistp qword ptr [ebp - 0xec]
            // unrec +0x00C4: fldcw word ptr [ebp - 0xde]
            // unrec +0x00CA: mov eax, dword ptr [ebp - 0xec]
            // unrec +0x00D0: push eax
            // unrec +0x00D4: fnstcw word ptr [ebp - 0xee]
            // unrec +0x00DA: movzx eax, word ptr [ebp - 0xee]
            // unrec +0x00E1: or eax, 0xc00
            // unrec +0x00E6: mov dword ptr [ebp - 0xf4], eax
            // unrec +0x00EC: fldcw word ptr [ebp - 0xf4]
            // unrec +0x00F2: fistp qword ptr [ebp - 0xfc]
            // unrec +0x00F8: fldcw word ptr [ebp - 0xee]
            // unrec +0x00FE: mov ecx, dword ptr [ebp - 0xfc]
            // unrec +0x0104: push ecx
            // unrec +0x0109: call 0xb1c513
            // unrec +0x0111: movzx eax, al
            // unrec +0x0114: test eax, eax
            // unrec +0x0116: jne 0xfb11ff
            Asura_GUIMenu_System::s_bNeedToUseRenderTarget = false;
        }
    }
}
// match: 0x00FB12A0

void Asura_GUIMenu_System::DestroyRenderTarget()
{
    // pdbx: partial lift (1 of 23 instructions unrecognised)
    if (Asura_GUIMenu_System::s_pxRenderTarget != NULL) {
        Asura_GUIMenu_System::s_pxRenderTarget->Shutdown();
        if (Asura_GUIMenu_System::s_pxRenderTarget != NULL) {
            Asura_GUIMenu_System::s_pxRenderTarget->~Asura_GUIMenu_RenderTargetData();
            // unrec +0x006F: mov dword ptr [ebp - 0xdc], eax
        } else {
        }
        Asura_GUIMenu_System::s_pxRenderTarget = NULL;
    }
}
// match: 0x00FB13D0

void Asura_GUIMenu_System::Reset()
{
    // pdbx: partial lift (1 of 15 instructions unrecognised)
    Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();
    Asura_GUIMenu_System::ResetSoundEntries();
    Asura_GUIMenu_FMV_System::Reset();
    if (Asura_GUIMenu_System::s_pfnProjectPreResetCallback != NULL) {
        // unrec +0x0038: call dword ptr [0x1bab334]
    }
    Asura_GUIMenu_System::ResetPageLists();
    Asura_GUIMenu_System::ReleaseAllMenuPages();
    Asura_GUIMenu_Animator_Storage::Reset();
    Asura_GUIMenu_System::s_xFastWidgetLookUpTree.Reset();
    Asura_GUIMenu_System::ResetRenderTargets();
}
// match: 0x00FB1470

void Asura_GUIMenu_System::ResetRenderTargets()
{
    Asura_GUIMenu_System::DestroyRenderTarget();
    Asura_GUIMenu_System::s_bNeedToUseRenderTarget = false;
}
// match: 0x00FB14C0

void Asura_GUIMenu_System::Shutdown()
{
    // pdbx: partial lift (1 of 18 instructions unrecognised)
    if (Asura_GUIMenu_System::s_pfnProjectPreShutdownCallback != NULL) {
        // unrec +0x0029: call dword ptr [0x1bab338]
    }
    Asura_GUIMenu_MessageBox_System::Shutdown();
    Asura_GUIMenu_System::ShutdownSoundEntries();
    Asura_GUIMenu_FMV_System::Shutdown();
    Asura_GUIMenu_System::s_xFastWidgetLookUpTree.Reset();
    Asura_GUIMenu_System::Platform_ShutdownInputMappings();
    Asura_GUIMenu_System::ShutdownPageLists();
    Asura_GUIMenu_System::ReleaseAllMenuPages();
    Asura_GUIMenu_Animator_Storage::Shutdown();
    Asura_GUIMenu_Audio::Shutdown();














    Asura_GUIMenu_System::DestroyRenderTarget();

    Asura_GUIMenu_System::s_bInitialised = false;
}







// match: 0x00FB1570

void Asura_GUIMenu_System::Update()
{
    if (Asura_GUIMenu_System::s_bNeedToUseRenderTarget && Asura_GUIMenu_System::s_pxRenderTarget == NULL) {

        Asura_GUIMenu_System::CreateRenderTarget();
    }

    Asura_CPUProfile_Renderer::SetName(73, "GUIMenu Update");
    Asura_CPUProfile_Renderer::StartProfile(73);

    Asura_GUIMenu_MessageBox_System::Update();









    Asura_GUIMenu_System::UpdateSoundEntries();

    Asura_GUIMenu_FMV_System::Update();

    Asura_GUIMenu_System::s_uPageHandlingInput = 0u;
    Asura_GUIMenu_System::s_bAllowBack = false;

    if (Asura_GUIMenu_System::s_iSelectedMenuIndex != -1 && Asura_GUIMenu_System::s_apxMenuPages[Asura_GUIMenu_System::s_iSelectedMenuIndex] != NULL) {



        Asura_GUIMenu_System::s_bAllowBack = Asura_GUIMenu_System::s_apxMenuPages[Asura_GUIMenu_System::s_iSelectedMenuIndex]->CanBackOutOfThisMenu();
    }


    if (Asura_GUIMenu_System::Platform_ShouldUpdateControls() && Asura_GUIMenu_System::s_bShouldUpdateControls) {
    } else {
    }
    Asura_GUIMenu_System::s_uButtonInput = 0u;
    Asura_GUIMenu_System::Handle_MenuPageUpdate(Asura_GUIMenu_System::s_uButtonInput);
    if (!Asura_GUIMenu_System::s_bShouldUpdateControls) {
        Asura_GUIMenu_System::s_bShouldUpdateControls = true;
    }
    Asura_GUIMenu_System::s_bConsoleVar_SuppressingInput = Asura_GUIMenu_System::SuppressingInputOnAnyMenuPage();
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
    bool bRenderWidescreenBars;
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_GUI)) {
        return;
    }









    if (bRenderingToTexture && Asura_GUIMenu_System::s_pxRenderTarget == NULL) {
        return;
    }

    Asura_CPUProfile_Renderer::SetName(74, "GUIMenu Render");
    Asura_CPUProfile_Renderer::StartProfile(74);




    Asura_GUIMenu_System::s_bRenderWidescreenBarsThisFrame = false;


    Asura_GUIMenu_Animator_Sequence::Update();

    Asura_GUIMenu_System::Platform_BeginRender();

    if (Asura_GUIMenu_System::Platform_ShouldRenderMenuPages()) {

        Asura_GUIMenu_System::RenderFromList(bRenderingToTexture);
    }

    if (Asura_GUIMenu_System::IsDoingTextInput()) {

        Asura_GUIMenu_System::Platform_RenderTextInput();
    }


    bRenderWidescreenBars = Asura_GUIMenu_System::s_bRenderWidescreenBarsThisFrame;








    if (bRenderWidescreenBars) {

        Asura_GUIMenu_System::RenderWidescreenBars();
    }


    if (Asura_GUIMenu_System::s_bRenderSafetyBorder && !bRenderingToTexture) {

        Asura_GUIMenu_System::Platform_RenderSafetyBorder();
    }









    Asura_GUIMenu_System::Platform_EndRender();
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
    float fH;
    float fY;
    float fX;
    float fWideScreenAspectRatio;
    float fW;
    float fPhyAspectRatio;
    float fBarSize;
    if (Asura_GUIMenu_System::HasVirtualResolution()) {
        fX = 0.0f;
        fY = 0.0f;
        fW = (float)Asura_Viewport::GetWidth();
        fH = (float)Asura_Viewport::GetHeight();
        fPhyAspectRatio = Asura_Camera::GetPhysicalScreenAspectRatio();











        fWideScreenAspectRatio = 1.77777779f;


        if (fPhyAspectRatio - 0.00100000005f < fWideScreenAspectRatio) {
            if (fWideScreenAspectRatio >= fPhyAspectRatio + 0.00100000005f) {
                if (fPhyAspectRatio > 3.5999999f) {



                    fBarSize = fW / 3.0f;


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
                    return;
                }
                if (fWideScreenAspectRatio + 0.00100000005f > fPhyAspectRatio) {

                    fBarSize = fPhyAspectRatio / fWideScreenAspectRatio;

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

                    return;
                }
                fBarSize = fWideScreenAspectRatio / fPhyAspectRatio;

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
    bool bCancelled;

    Asura_GUIMenu_System::UpdateFromList(uButtons);


    if (Asura_GUIMenu_System::IsDoingTextInput()) {

        Asura_GUIMenu_System::Platform_UpdateTextInput();
        bCancelled = Asura_GUIMenu_System::Platform_IsTextInputCancelled();
        if (!Asura_GUIMenu_System::Platform_IsTextInputFinished()) {
            if (bCancelled) {
                Asura_GUIMenu_System::EndTextInput(bCancelled);

            }
        }
    }
}

// match: 0x00FB2470

void Asura_GUIMenu_System::EndTextInput(bool bCancelled)
{
    unsigned int uTextInputID;
    Asura_GUIMenu_Root *pxCaller;
    Asura_GUIMenu_System::Platform_EndTextInput();
    uTextInputID = Asura_GUIMenu_System::s_uTextInputID;
    Asura_GUIMenu_System::s_uTextInputID = 0u;


    pxCaller = Asura_GUIMenu_System::FindRootObjectByID(uTextInputID);
    ASURA_ASSERT(pxCaller, "failed to find GUIMenu object");
    if (pxCaller != NULL) {

        pxCaller->TextInputEnded(bCancelled);
    }
}

// match: 0x00FB2570

unsigned int Asura_GUIMenu_System::Handle_ControllerInput()
{
    float fVAxisValue;
    float fHAxisValue;
    unsigned int uButtonAction;
    uButtonAction = 0u;

    if (Asura_GUIMenu_System::s_bUseCursor) {

        Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_CLICK, ASURA_GUIMENU_ACTION_BITSHIFT_CLICK);
        Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_CLICK_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_CLICK_HELD);
    }


    if (Asura_GUIMenu_System::IsDoingTextInput()) {







        return uButtonAction;
    }

    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_UP, ASURA_GUIMENU_ACTION_BITSHIFT_UP);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_DOWN, ASURA_GUIMENU_ACTION_BITSHIFT_DOWN);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_LEFT, ASURA_GUIMENU_ACTION_BITSHIFT_LEFT);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_RIGHT, ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT);

    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ACCEPT, ASURA_GUIMENU_ACTION_BITSHIFT_ACCEPT);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT1, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT1);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT2, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT2);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT3, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT3);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT4, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT4);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT5, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT5);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT6, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT6);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT7, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT7);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT8, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT8);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT9, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT9);

    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_CANCEL, ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL);

    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_UP_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_UP_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_DOWN_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_DOWN_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_LEFT_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_LEFT_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_RIGHT_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT_HELD);

    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ACCEPT_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ACCEPT_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT1_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT1_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT2_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT2_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT3_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT3_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT4_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT4_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT5_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT5_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT6_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT6_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT7_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT7_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT8_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT8_HELD);
    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_ALT_ACCEPT9_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT9_HELD);

    Asura_GUIMenu_System::UpdateAction(uButtonAction, ASURA_GUIMENU_CONTROL_CANCEL_HELD, ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL_HELD);

    fHAxisValue = Asura_GUIMenu_System::s_uControlMapIndexInUse * 28 + Asura_GUIMenu_System::s_pxMenuControlMaps->GetValue(33u);
    fVAxisValue = Asura_GUIMenu_System::s_uControlMapIndexInUse * 28 + Asura_GUIMenu_System::s_pxMenuControlMaps->GetValue(34u);

    if (fHAxisValue > 0.5f) {

        uButtonAction = 0x40000;
        if (0.5f > Asura_GUIMenu_System::s_fLastHAxisValue) {

            uButtonAction = 8u;
        }
    } else {


        uButtonAction = 0x20000;
        if (-0.5f > fHAxisValue) {
            uButtonAction = 0x20000;
            if (Asura_GUIMenu_System::s_fLastHAxisValue > -0.5f) {
                uButtonAction = 4u;
            }
        }
    }
    if (fVAxisValue > 0.5f) {
        uButtonAction = 0x10000;
        if (0.5f > Asura_GUIMenu_System::s_fLastVAxisValue) {

            uButtonAction = 2u;
        }
    } else {


        uButtonAction = 32768u;
        if (-0.5f > fVAxisValue) {
            uButtonAction = 32768u;
            if (Asura_GUIMenu_System::s_fLastVAxisValue > -0.5f) {
                uButtonAction = 1u;
            }
        }
    }
    Asura_GUIMenu_System::s_fLastHAxisValue = fHAxisValue;
    Asura_GUIMenu_System::s_fLastVAxisValue = fVAxisValue;

    if (Asura_GUIMenu_System::IsActionRequested(ASURA_GUIMENU_CONTROL_DVS_ACTIVATE)) {


        Asura_DebugVariableSystem::OpenDisplayDVS();
    }



    if (uButtonAction != 0u) {

        uButtonAction = uButtonAction;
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
    // pdbx: partial lift (7 of 25 instructions unrecognised)
    bool bRetVal;
    bRetVal = false;
    if (Asura_GUIMenu_System::s_bControlMapOnStack && Asura_GUIMenu_System::s_pxMenuControlMaps != NULL) {
        // unrec +0x0050: fxch st(1)
        // unrec +0x0052: fucompi st(1)
        // unrec +0x0054: fstp st(0)
        // unrec +0x0056: lahf
        // unrec +0x0057: test ah, 0x44
        // unrec +0x005A: jnp 0xfb2af8
        // unrec +0x0066: jmp 0xfb2b02
        return false;
    }
    return bRetVal;
}
// match: 0x00FB2B50

void Asura_GUIMenu_System::RegisterControlEntry(unsigned int uControllerIndex, Asura_GUIMenu_System::MenuControls eControl, int iKeyID, Asura_ControlMapping::KeyHoldType eHoldType, char *pcName)
{
    if (Asura_GUIMenu_System::s_pxMenuControlMaps != NULL) {
        ASURA_ASSERT(uControllerIndex < Platform_GetNumControlMaps(), "Asura_GUIMenu_System::RegisterControlEntry - Attempting to add a mapping for a controller index thats not supported.");
        if (uControllerIndex < Asura_GUIMenu_System::Platform_GetNumControlMaps()) {
            Asura_GUIMenu_System::s_pxMenuControlMaps[uControllerIndex].AddKeyMapping(eControl, iKeyID, eHoldType);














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
    // pdbx: partial lift (15 of 98 instructions unrecognised)
    char acArray[256];
    Asura_String xType;
    if (uType - 2001 <= 14u) {
        // unrec +0x005D: jmp dword ptr [edx*4 + 0xfb2f7c]
    }


    // unrec +0x0074: jmp 0xfb2ea5



    // unrec +0x0089: jmp 0xfb2ea5



    // unrec +0x009E: jmp 0xfb2ea5



    // unrec +0x00B3: jmp 0xfb2ea5



    // unrec +0x00C8: jmp 0xfb2ea5



    // unrec +0x00DD: jmp 0xfb2ea5



    // unrec +0x00F2: jmp 0xfb2ea5



    // unrec +0x0107: jmp 0xfb2ea5



    // unrec +0x0119: jmp 0xfb2ea5



    // unrec +0x012B: jmp 0xfb2ea5



    // unrec +0x013D: jmp 0xfb2ea5



    // unrec +0x014F: jmp 0xfb2ea5



    // unrec +0x0161: jmp 0xfb2ea5



    // unrec +0x0173: jmp 0xfb2ea5


    xType = "Grid";




    if (uType >= 3000u && uType <= 4000u) {

        xType = "Project";
    }

    Asura_PrintfToBfr(acArray, "Widget_%s_%04d", 255u, true, xType.GetString(), Asura_GUIMenu_System::s_uUniqueWidgetNumber);
    Asura_GUIMenu_System::s_xUniqueName = acArray;
    Asura_GUIMenu_System::s_uUniqueWidgetNumber = Asura_GUIMenu_System::s_uUniqueWidgetNumber + 1;
}

// match: 0x00FB3060

void Asura_GUIMenu_System::GenerateUniqueElementName(unsigned int uType)
{
    // pdbx: partial lift (7 of 59 instructions unrecognised)
    char acArray[256];
    Asura_String xType;
    if (uType - 1001 <= 6u) {
        // unrec +0x005D: jmp dword ptr [edx*4 + 0xfb31f8]
    }



    // unrec +0x0074: jmp 0xfb3140



    // unrec +0x0086: jmp 0xfb3140



    // unrec +0x0098: jmp 0xfb3140



    // unrec +0x00AA: jmp 0xfb3140



    // unrec +0x00BC: jmp 0xfb3140



    // unrec +0x00CE: jmp 0xfb3140


    xType = "Custom";



    Asura_PrintfToBfr(acArray, "Element_%s_%04d", 255u, true, xType.GetString(), Asura_GUIMenu_System::s_uUniqueElementNumber);
    Asura_GUIMenu_System::s_xUniqueName = acArray;
    Asura_GUIMenu_System::s_uUniqueElementNumber = Asura_GUIMenu_System::s_uUniqueElementNumber + 1;
}

// match: 0x00FB3290

Asura_GUIMenu_Root *Asura_GUIMenu_System::Create(unsigned int uType, const Asura_Bounding_Rectangle &xRect, bool bAddToList)
{
    // pdbx: partial lift (24 of 456 instructions unrecognised)
    Asura_GUIMenu_Root *pxItem;
    pxItem = NULL;
    if (uType <= 2001u) {
        if (uType != 2001u) {
            if (uType <= 1001u) {
                if (uType != 1001u) {
                    if (uType != 1u) {
                        // unrec +0x006F: jmp 0xfb3acd
                        if (uType - 1002 <= 5u) {
                            // unrec +0x0099: jmp dword ptr [edx*4 + 0xfb3b00]
                            if (uType - 1002 - 2002 <= 13u) {
                                // unrec +0x00C4: jmp dword ptr [ecx*4 + 0xfb3b18]
                                pxItem = new Asura_GUIMenu_Menu_Page;
                                // unrec +0x011D: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_Button;
                                // unrec +0x0174: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_CheckBox;
                                // unrec +0x01CB: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_Slider;
                                // unrec +0x0222: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_TextBox;
                                // unrec +0x0279: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_TextListBox;
                                // unrec +0x02D0: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_Group;
                                // unrec +0x0327: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_AnimatingImage;
                                // unrec +0x037E: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_ProgressBar;
                                // unrec +0x03D5: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_Numeric;
                                // unrec +0x042C: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_DropDown;
                                // unrec +0x0483: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_Grid;
                                // unrec +0x04DA: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Element_Image;
                                // unrec +0x0531: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Element_Text;
                                // unrec +0x0588: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Element_Path;
                                // unrec +0x05DF: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Element_Animation;
                                // unrec +0x0636: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Element_StatusText;
                                // unrec +0x068D: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_ListBox;
                                // unrec +0x06E4: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_ListBoxEntry;
                                // unrec +0x073B: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Widget_ListView;
                                // unrec +0x0792: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Element_FMV;
                                // unrec +0x07E9: jmp 0xfb3acd
                                pxItem = new Asura_GUIMenu_Element_Custom;
                            }
                        }
                        Asura_GUIMenu_System::InitTypeInstance(uType, pxItem, xRect, bAddToList);
                    }
                }
            }
        }
    }
    return pxItem;
}
// match: 0x00FB3D80

Asura_GUIMenu_Element_Text *Asura_GUIMenu_System::CreateTextElementArray(unsigned int uCount)
{
    // pdbx: partial lift (18 of 77 instructions unrecognised)
    Asura_GUIMenu_Element_Text *pxItems;
    unsigned int u;
    // unrec +0x0053: setb al
    // unrec +0x0056: neg eax
    // unrec +0x0058: or eax, ecx
    // unrec +0x005A: push eax
    // unrec +0x005B: call 0xb038e7
    // unrec +0x0063: mov dword ptr [ebp - 0xf8], eax
    // unrec +0x0069: cmp dword ptr [ebp - 0xf8], 0
    // unrec +0x0070: je 0xfb3e31
    // unrec +0x0072: mov ecx, dword ptr [ebp - 0xf8]
    // unrec +0x007E: mov dword ptr [ecx], edx
    // unrec +0x0091: mov ecx, dword ptr [ebp - 0xf8]
    // unrec +0x0097: add ecx, 4
    // unrec +0x009A: push ecx
    // unrec +0x009B: call 0xaeeae6
    // unrec +0x00A0: mov edx, dword ptr [ebp - 0xf8]
    // unrec +0x00A6: add edx, 4
    // unrec +0x00A9: mov dword ptr [ebp - 0x10c], edx
    // unrec +0x00AF: jmp 0xfb3e3b
    pxItems = NULL;
    Asura_Bounding_Rectangle xRect(0.0f, 0.0f, 0.0f, 0.0f);
    u = 0u;
    for (; u < uCount; u = u + 1) {
        Asura_GUIMenu_System::InitTypeInstance(1002u, u * 260 + pxItems, xRect, true);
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
            if (bAddToList) {
                AddToMenuList(pxMenu);
            }
        }
    }
}
// match: 0x00FB42B0

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateCopy(Asura_GUIMenu_Root *pxDestParent, const Asura_GUIMenu_Root *pxSource, const char *const szDestName)
{
    // pdbx: partial lift (1 of 235 instructions unrecognised)
    Asura_GUIMenu_Root *pxCopy;
    Asura_GUIMenu_Root *pxRoot;
    unsigned int u;
    static unsigned char ucIgnore;
    char szBuffer[128];
    pxCopy = NULL;
    if (pxSource != NULL) {
        if (pxDestParent != NULL) {
            if (pxSource->GetType() == 2011) {
                pxRoot = NULL;
                u = 0u;
                for (; u < pxDestParent->GetContainerCount(); u = u + 1) {
                    pxRoot = pxDestParent->GetContainerItem(u);
                    if (pxRoot != NULL) {
                        if (pxRoot->GetType() == 2011) {
                            pxCopy = pxRoot;
                            break;
                        }
                    }
                }
                ASURA_ASSERT(pxCopy, "Failed to find existing listbox entry to copy over");
            } else {
                pxCopy = Asura_GUIMenu_System::Create(pxSource->GetType(), Asura_Bounding_Rectangle(0.0f, 0.0f, 0.0f, 0.0f), true);
                if (pxCopy != NULL) {
                    if (szDestName != NULL) {
                        pxCopy->SetName(szDestName);
                    } else {
                        if (pxDestParent != NULL) {
                            if (pxDestParent->FindContainerItemByLocalNameHash(pxSource->GetNameHash(), true)) {
                                Asura_PrintfToBfr(szBuffer, "%s_%u", 128u, true, pxSource->GetNameAsChar(), pxDestParent->GetContainerCount());
                                pxCopy->SetName(szBuffer);
                            } else {
                                pxCopy->SetName(pxSource->GetNameAsChar());
                            }
                            if (pxDestParent != NULL) {
                                if (!pxDestParent->AddToThisContainer(pxCopy)) {
                                    ASURA_ASSERT(false, "Failed to add GuiMenu object to parent");
                                    if (pxCopy != NULL) {
                                        pxCopy->~Asura_GUIMenu_Root();
                                        // unrec +0x02B0: mov dword ptr [ebp - 0x1b0], eax
                                    } else {
                                    }
                                    pxCopy = NULL;
                                }
                            }
                            if (pxCopy != NULL) {
                                pxCopy->GenerateHashID();
                            }
                            if (pxCopy != NULL) {
                                u = 0u;
                                for (; u < pxSource->GetContainerCount(); u = u + 1) {
                                    Asura_GUIMenu_System::CreateCopy(pxCopy, pxSource->GetContainerItem(u), NULL);
                                }
                                pxCopy->Copy(pxSource);
                            }
                        }
                    }
                }
            }
        }
    }
    return pxCopy;
}




// match: 0x00FB4730

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateTextElement(const Asura_String &xText, const Asura_String &xFontName, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour)
{
    wchar_t *pwszUnicodeString;
    Asura_GUIMenu_Root *pxRoot;
    pxRoot = NULL;
    pwszUnicodeString = new wchar_t[xText.GetLength() + 1];
    if (pwszUnicodeString != NULL) {
        Asura_PrintfToBfr(pwszUnicodeString, L"%s", xText.GetLength() + 1, true, xText.GetString());
        pxRoot = Asura_GUIMenu_System::CreateTextElement(pwszUnicodeString, xFontName, xRect, pxColour);
        delete[] pwszUnicodeString;
    }
    return pxRoot;
}





// match: 0x00FB4850

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateTextElement(const wchar_t *pwszText, const Asura_String &xFontName, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour)
{
    Asura_GUIMenu_Element_Text *pxText;
    Asura_GUIMenu_Root *pxRoot;
    pxText = NULL;
    pxRoot = Asura_GUIMenu_System::Create(1002u, xRect, true);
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
    bool bMessageHandled;
    int i;
    bMessageHandled = false;
    if (pxMessage->uToID == -1) {
        Asura_GUIMenu_System::SendExternalMessage(pxMessage);
        return;
    }
    i = 0;
    for (; i < static_cast<int>(Asura_GUIMenu_System::s_uMenuPageCount); i = i + 1) {
        bMessageHandled = Asura_GUIMenu_System::s_apxMenuPages[i]->Whisper(pxMessage);
        if (bMessageHandled && pxMessage->uToID != 0u) {
            return;
        }
    }
}



// match: 0x00FB4A40

Asura_GUIMenu_Root *Asura_GUIMenu_System::CreateStatusTextElement(const Asura_String &xFontName, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour)
{
    Asura_GUIMenu_Element_StatusText *pxText;
    Asura_GUIMenu_Root *pxRoot;
    pxText = NULL;
    pxRoot = Asura_GUIMenu_System::Create(1005u, xRect, true);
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
    // pdbx: partial lift (2 of 9 instructions unrecognised)









    if (Asura_GUIMenu_System::s_pfMessageCallback != NULL) {


        // unrec +0x002D: call dword ptr [0x1bab318]
        // unrec +0x0033: add esp, 4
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
    pxPage = Asura_GUIMenu_System::GetMenuPageByID(uMenuPageID);
    if (pxPage != NULL) {
        bRetVal = Asura_GUIMenu_System::DestroyMenuPage(pxPage, bForceDelete);
    }
    return bRetVal;
}


// match: 0x00FB50C0

bool Asura_GUIMenu_System::DestroyMenuPage(Asura_GUIMenu_Menu_Page *pxMenuPage, bool bForceDelete)
{
    bool bRet;
    unsigned int uFocusedMenu;
    unsigned int i;
    bRet = false;
    uFocusedMenu = Asura_GUIMenu_System::GetFocusedMenuHashID();
    if (pxMenuPage != NULL) {














        pxMenuPage->DecRefCount();

        if (pxMenuPage->GetRefCount()) {
            if (bForceDelete) {
                Asura_GUIMenu_System::RemoveFromMenuList(pxMenuPage);
                if (pxMenuPage != NULL) {
                } else {
                }
                bRet = true;
            }


            Asura_GUIMenu_System::s_iSelectedMenuIndex = -1;
            i = 0u;
            for (; i < Asura_GUIMenu_System::s_uMenuPageCount; i = i + 1) {
                if (Asura_GUIMenu_System::s_apxMenuPages[i] != NULL) {
                    if (Asura_GUIMenu_System::s_apxMenuPages[i]->GetID() == uFocusedMenu) {
                        Asura_GUIMenu_System::s_iSelectedMenuIndex = i;
                        break;
                    }
                }
            }
        }
    }
    return bRet;
}








// match: 0x00FB52B0

void Asura_GUIMenu_System::ReleaseAllMenuPages()
{
    // pdbx: partial lift (1 of 62 instructions unrecognised)
    unsigned int u;
    Asura_GUIMenu_System::s_xFastWidgetLookUpTree.Reset();
    Asura_GUIMenu_System::SetFocusedMenuByID(0u);
    u = 0u;
    for (; u < Asura_GUIMenu_System::s_uMenuPageCount; u = u + 1) {
        if (Asura_GUIMenu_System::IsMenuPageActive(u)) {

            Asura_GUIMenu_System::CloseMenuPage(Asura_GUIMenu_System::s_apxMenuPages[u]->GetID(), false);
        }
    }


    while (Asura_GUIMenu_System::s_uMenuPageCount != 0u) {

        Asura_GUIMenu_System::s_uMenuPageCount = Asura_GUIMenu_System::s_uMenuPageCount - 1;
        u = Asura_GUIMenu_System::s_uMenuPageCount;
        if (Asura_GUIMenu_System::s_apxMenuPages[u] != NULL) {
            if (Asura_GUIMenu_System::s_apxMenuPages[u] != NULL) {
            } else {
            }
            Asura_GUIMenu_System::s_apxMenuPages[u] = NULL;
        }
        // unrec +0x0113: mov byte ptr [eax + 0x1baafd0], 0
    }
}



// match: 0x00FB5430

void Asura_GUIMenu_System::DestroyAllMenuPages()
{
    Asura_GUIMenu_System::s_xFastWidgetLookUpTree.Reset();


    Asura_GUIMenu_System::SetFocusedMenuByID(0u);





    Asura_GUIMenu_System::ReleaseAllMenuPages();

}

// match: 0x00FB5490

void Asura_GUIMenu_System::FlagMenuPageAsCodeDrivenByID(unsigned int uHashID, bool bTF)
{
    unsigned int i;

    i = 0u;
    for (; i < Asura_GUIMenu_System::s_uMenuPageCount; i = i + 1) {
        if (Asura_GUIMenu_System::s_apxMenuPages[i] != NULL) {

            if (Asura_GUIMenu_System::s_apxMenuPages[i]->GetID() == uHashID) {

                Asura_GUIMenu_System::FlagMenuPageAsCodeDriven(i, bTF);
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
            s_aucMenuPageUsageFlags[iMenuPageIndex] &= ~2;
        }






    }
}
// match: 0x00FB55D0
// stop: incomplete: body not reconstructed

void Asura_GUIMenu_System::SetMenuPageActive(int iMenuPageIndex, bool bTF)
{














}
// match: 0x00FB5660

void Asura_GUIMenu_System::SetMenuPageActiveByID(unsigned int uHashID, bool bTF)
{
    unsigned int i;
    i = 0u;
    for (; i < Asura_GUIMenu_System::s_uMenuPageCount; i = i + 1) {
        if (Asura_GUIMenu_System::s_apxMenuPages[i] != NULL) {
            if (Asura_GUIMenu_System::s_apxMenuPages[i]->GetID() == uHashID) {
                Asura_GUIMenu_System::SetMenuPageActive(i, bTF);
                if (bTF) {
                    Asura_GUIMenu_System::ProcessActivateEventRequest(Asura_GUIMenu_System::s_apxMenuPages[i]);
                } else {

                    Asura_GUIMenu_System::ProcessDeactivateEventRequest(Asura_GUIMenu_System::s_apxMenuPages[i]);
                }

                return;
            }
        }
    }
}


// match: 0x00FB5750
// stop: incomplete: body not reconstructed

bool Asura_GUIMenu_System::IsMenuPageActive(int iMenuPageIndex)
{
    return 0;











}
// match: 0x00FB57C0

bool Asura_GUIMenu_System::IsMenuPageHashActive(unsigned int uHashMenuPageID)
{
    bool bRet;
    unsigned int u;
    bRet = false;
    u = 0u;
    for (; u < Asura_GUIMenu_System::s_uMenuPageCount; u = u + 1) {
        if (Asura_GUIMenu_System::s_apxMenuPages[u] != NULL) {
            if (Asura_GUIMenu_System::s_apxMenuPages[u]->GetID() == uHashMenuPageID) {
                bRet = Asura_GUIMenu_System::IsMenuPageActive(u);
                break;
            }
        }
    }
    return bRet;
}

// match: 0x00FB5870

bool Asura_GUIMenu_System::DoesMenuPageExist(unsigned int uHashID)
{
    bool bRet;
    unsigned int i;
    bRet = false;
    i = 0u;
    for (; i < Asura_GUIMenu_System::s_uMenuPageCount; i = i + 1) {
        if (Asura_GUIMenu_System::s_apxMenuPages[i] != NULL) {

            if (Asura_GUIMenu_System::s_apxMenuPages[i]->GetID() == uHashID) {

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
    bool bRet;
    Asura_GUIMenu_Root *pxItem;
    Asura_GUIMenu_Root *pxParentRoot;
    pxItem = NULL;
    bRet = false;
    if (Asura_GUIMenu_System::DoesMenuPageExist(uHashMenuPageID)) {
        pxItem = Asura_GUIMenu_System::FindWidgetObjectByID(uHashWidgetID);
        if (pxItem != NULL) {
            pxParentRoot = pxItem->FindOwnerMenu();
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
// stop: incomplete: body not reconstructed

int Asura_GUIMenu_System::SetFocusedMenuByID(unsigned int uHashID)
{
    return 0;












































}

// match: 0x00FB5C20

int Asura_GUIMenu_System::GetFocusedMenuIndex()
{
    return Asura_GUIMenu_System::s_iSelectedMenuIndex;
}

// match: 0x00FB5C60

bool Asura_GUIMenu_System::AnyMenuPageHasFocus()
{
    if (Asura_GUIMenu_System::s_iSelectedMenuIndex != -1 && Asura_GUIMenu_System::s_iSelectedMenuIndex < 160) {

        return true;
    }
    return false;
}

// match: 0x00FB5CB0

unsigned int Asura_GUIMenu_System::GetFocusedMenuHashID()
{
    Asura_GUIMenu_Menu_Page *pxPage;
    unsigned int uHashID;
    uHashID = 0u;
    pxPage = Asura_GUIMenu_System::GetFocusedMenu();
    if (pxPage != NULL) {
        uHashID = pxPage->GetID();
    }

    return uHashID;
}

// match: 0x00FB5D20

Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::GetFocusedMenu()
{
    if (Asura_GUIMenu_System::s_iSelectedMenuIndex != -1 && Asura_GUIMenu_System::s_iSelectedMenuIndex < 160) {

        ASURA_ASSERT(s_apxMenuPages[s_iSelectedMenuIndex], "no menu at that index");
        if (Asura_GUIMenu_System::s_apxMenuPages[Asura_GUIMenu_System::s_iSelectedMenuIndex] != NULL) {

            return Asura_GUIMenu_System::s_apxMenuPages[Asura_GUIMenu_System::s_iSelectedMenuIndex];
        }
    }

    return NULL;
}

// match: 0x00FB5E10

bool Asura_GUIMenu_System::OpenMenuPage(unsigned int uHashMenuPage, float fWidth, float fHeight, bool bGiveControlFocus, bool bSetBackLink)
{
    bool bSuccess;
    bSuccess = false;
    bSuccess = Asura_GUIMenu_System::OpenMenuPageOnWidget(uHashMenuPage, 0u, bGiveControlFocus, bSetBackLink);
    if (bSuccess) {

        Asura_GUIMenu_System::ResizeMenuPage(uHashMenuPage, fWidth, fHeight);
    }

    return bSuccess;
}

// match: 0x00FB5EB0

bool Asura_GUIMenu_System::OpenMenuPage(unsigned int uHashMenuPage, bool bGiveControlFocus, bool bSetBackLink)
{
    return Asura_GUIMenu_System::OpenMenuPageOnWidget(uHashMenuPage, 0u, bGiveControlFocus, bSetBackLink);
}
// match: 0x00FB5F10
// stop: incomplete: body not reconstructed

bool Asura_GUIMenu_System::OpenMenuPageOnWidget(unsigned int uHashMenuPage, unsigned int uHashWidget, bool bGiveControlFocus, bool bSetBackLink)
{
    return 0;






















































































}
// match: 0x00FB62C0
// stop: incomplete: body not reconstructed

bool Asura_GUIMenu_System::CloseMenuPage(unsigned int uHashMenuPage, bool bCloseImmediate)
{
    return 0;

















































}

// match: 0x00FB6500

void Asura_GUIMenu_System::CloseAllMenuPages(bool bCloseImmediate)
{
    // pdbx: partial lift (1 of 51 instructions unrecognised)
    Asura_GUIMenu_Menu_Page *pxPage;
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *> xIt(Asura_GUIMenu_System::s_xRenderUpdateMenuPages, NULL);
    for (; !xIt.Done(); xIt.Next()) {
        if (!xIt.GetCurrent()) {
            continue;
        }
        xIt.GetCurrent();
        pxData = *xIt.GetCurrent();
        if (pxData == NULL) {
            continue;
        }
        pxPage = pxData->m_pxPage;
        if (pxPage == NULL) {
            continue;
        }
        if (pxData->m_bClosing) {
            if (bCloseImmediate) {
                if (!pxPage->IsCloseImediateModeEnabled()) {
                    Asura_GUIMenu_System::CloseMenuPage(pxData->m_pxPage->GetID(), bCloseImmediate);
                }
            }
            // unrec +0x00B3: jmp 0xfb652f
        }
    }
}
// match: 0x00FB6640

bool Asura_GUIMenu_System::InitMenuPageData(unsigned int uMenuPageHash, bool bGiveControlFocus)
{
    // pdbx: partial lift (2 of 48 instructions unrecognised)
    Asura_GUIMenu_Menu_Page *pxMenuPage;
    bool bRet;
    bRet = false;
    pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(uMenuPageHash);
    if (pxMenuPage != NULL) {
        // unrec +0x0046: je 0xfb66af
        Asura_GUIMenu_System::DispatchMessageA(uMenuPageHash, 0u, 7u, 0u, 0u);
        pxMenuPage->SetAllowedFocus(bGiveControlFocus);
        bRet = true;
        // unrec +0x006D: jmp 0xfb66fc
        ASURA_ASSERT(0, "Asura_GUIMenu_System::InitMenuPageData - The code driven flag isn't set on this menu.\nThis means that this menu cannot be opened using this function.\nUse OpenMenuPage() instead.");
    }
    return bRet;
}

// match: 0x00FB6750

bool Asura_GUIMenu_System::DeInitMenuPageData(unsigned int uHashMenuPage)
{
    // pdbx: partial lift (2 of 44 instructions unrecognised)
    Asura_GUIMenu_Menu_Page *pxMenuPage;
    bool bRet;
    bRet = false;
    pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(uHashMenuPage);
    if (pxMenuPage != NULL) {
        // unrec +0x0042: je 0xfb67ae


        Asura_GUIMenu_System::DispatchMessageA(uHashMenuPage, 0u, 8u, 0u, 0u);

        bRet = true;

        // unrec +0x005C: jmp 0xfb67fb

        ASURA_ASSERT(0, "Asura_GUIMenu_System::DeInitMenuPageData - The code driven flag isn't set on this menu.\nThis means that this menu cannot be closed using this function.\nUse CloseMenuPage() instead.");
    }


    return bRet;
}

// match: 0x00FB6850

bool Asura_GUIMenu_System::SetMenuPageDefaultPos(unsigned int uMenuPageID, Asura_Vector_2 &xPos)
{
    Asura_GUIMenu_Menu_Page *pxMenuPage;
    bool bSuccess;
    bSuccess = false;
    pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(uMenuPageID);
    if (pxMenuPage != NULL) {
        pxMenuPage->SetUnscaledLocalPos(xPos);

        bSuccess = true;
    }

    return bSuccess;
}

// match: 0x00FB68D0

bool Asura_GUIMenu_System::ResizeMenuPage(unsigned int uMenuPageID, float fNewWidth, float fNewHeight)
{
    Asura_GUIMenu_Menu_Page *pxMenuPage;
    bool bSuccess;
    bSuccess = false;
    pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(uMenuPageID);
    if (pxMenuPage != NULL) {
        pxMenuPage->Resize(fNewWidth, fNewHeight);
        bSuccess = true;
    }

    return bSuccess;
}







// match: 0x00FB6970

void Asura_GUIMenu_System::ClearLocalVariables()
{
    // pdbx: partial lift (1 of 28 instructions unrecognised)
    unsigned int u;
    u = 0u;
    for (; u < 160u; u = u + 1) {
        Asura_GUIMenu_System::s_apxMenuPages[u] = NULL;
        // unrec +0x004A: mov byte ptr [eax + 0x1baafd0], 0
    }








    Asura_GUIMenu_System::s_uMenuPageCount = 0u;
    Asura_GUIMenu_System::s_iSelectedMenuIndex = -1;

    Asura_GUIMenu_System::s_pfMessageCallback = NULL;

    Asura_GUIMenu_System::s_bControlMapOnStack = false;

    Asura_GUIMenu_System::s_xUniqueName.MakeBlank();
    Asura_GUIMenu_System::s_uUniqueMenuNumber = 0u;
    Asura_GUIMenu_System::s_uUniqueWidgetNumber = 0u;
    Asura_GUIMenu_System::s_uUniqueElementNumber = 0u;

    Asura_GUIMenu_System::s_uButtonInput = 0u;

    Asura_GUIMenu_System::s_pxMenuControlMaps = NULL;
    Asura_GUIMenu_System::s_uControlMapIndexInUse = 0u;
    Asura_GUIMenu_System::s_fLastHAxisValue = 0.0f;
    Asura_GUIMenu_System::s_fLastVAxisValue = 0.0f;





}
// match: 0x00FB6AA0
// stop: incomplete: body not reconstructed

bool Asura_GUIMenu_System::AddToMenuList(Asura_GUIMenu_Menu_Page *pxMenu)
{
    return 0;

































}

// match: 0x00FB6D80

Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::GetMenuPageByIndex(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < s_uMenuPageCount, "Asura_GUIMenu_System::GetContainerItem -  u_int uIndex >= Menu Page Entries");
    if (uIndex < Asura_GUIMenu_System::s_uMenuPageCount) {

        return Asura_GUIMenu_System::s_apxMenuPages[uIndex];
    }

    return NULL;
}

// match: 0x00FB6E40

Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::GetMenuPageByID(unsigned int uHashID)
{
    unsigned int u;
    ASURA_ASSERT(uHashID != ASURA_HASH_ID_UNSET, "Asura_GUIMenu_System::GetMenuPageByID -  requested hash == ASURA_HASH_ID_UNSET");
    u = 0u;
    for (; u < Asura_GUIMenu_System::s_uMenuPageCount; u = u + 1) {
        ASURA_ASSERT(s_apxMenuPages[u], "menu page pointer is NULL");
        if (Asura_GUIMenu_System::s_apxMenuPages[u] != NULL) {
            if (Asura_GUIMenu_System::s_apxMenuPages[u]->GetID() == uHashID) {
                return Asura_GUIMenu_System::s_apxMenuPages[u];
            }
        }
    }
    return NULL;
}

// match: 0x00FB6FB0

bool Asura_GUIMenu_System::RemoveFromMenuList(Asura_GUIMenu_Menu_Page *pxMenuPage)
{
    // pdbx: partial lift (5 of 42 instructions unrecognised)
    bool bCopy;
    unsigned int u;
    bCopy = false;
    u = 0u;
    for (; u < Asura_GUIMenu_System::s_uMenuPageCount; u = u + 1) {
        if (Asura_GUIMenu_System::s_apxMenuPages[u] == pxMenuPage) {

            Asura_GUIMenu_System::s_apxMenuPages[u] = NULL;
            // unrec +0x005F: mov byte ptr [eax + 0x1baafd0], 0
            bCopy = true;
            continue;
        }

        if (bCopy) {

            // unrec +0x0082: mov dword ptr [eax*4 + 0x1bab06c], edx
            // unrec +0x008F: mov dl, byte ptr [ecx + 0x1baafd0]
            // unrec +0x0095: mov byte ptr [eax + 0x1baafcf], dl
            Asura_GUIMenu_System::s_apxMenuPages[u] = NULL;
            // unrec +0x00AC: mov byte ptr [eax + 0x1baafd0], 0
        }
    }
    if (bCopy) {
        Asura_GUIMenu_System::s_uMenuPageCount = Asura_GUIMenu_System::s_uMenuPageCount - 1;
    }
    return bCopy;
}

// match: 0x00FB70C0

Asura_GUIMenu_Root *Asura_GUIMenu_System::FindRootObjectByID(unsigned int uHashID)
{
    Asura_GUIMenu_Menu_Page *pxMenuPage;
    Asura_GUIMenu_Root *pxItem;
    unsigned int i;
    pxItem = NULL;
    ASURA_ASSERT(uHashID != ASURA_HASH_ID_UNSET, "Asura_GUIMenu_System::FindRootObjectByID -  requested hash == ASURA_HASH_ID_UNSET");

    i = 0u;
    for (; i < Asura_GUIMenu_System::s_uMenuPageCount; i = i + 1) {
        if (Asura_GUIMenu_System::s_apxMenuPages[i]->GetID() == uHashID) {

            pxItem = Asura_GUIMenu_System::s_apxMenuPages[i];
            break;
        }

        pxMenuPage = Asura_GUIMenu_System::s_apxMenuPages[i];

        pxItem = pxMenuPage->FindContainerItemByID(uHashID);
        if (pxItem != NULL) {

            break;
        }
    }

    return pxItem;
}
// match: 0x00FB71F0
// stop: incomplete: body not reconstructed

Asura_GUIMenu_Widget_Base *Asura_GUIMenu_System::FindWidgetObjectByID(unsigned int uHashID)
{
    return 0;













}
// match: 0x00FB7280
// stop: incomplete: body not reconstructed

Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::FindParentMenuOfObjectID(unsigned int uHashID)
{
    return 0;

















}

// match: 0x00FB7330

Asura_GUIMenu_Root *Asura_GUIMenu_System::FindRootObjectOnMenuPage(unsigned int uMenuPageHashID, unsigned int uObjectHashID)
{
    Asura_GUIMenu_Menu_Page *pxMenuPage;
    Asura_GUIMenu_Root *pxObject;
    pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(uMenuPageHashID);
    ASURA_ASSERT(pxMenuPage, "couldn't find menu page");
    if (pxMenuPage != NULL) {
        pxObject = pxMenuPage->FindContainerItemByLocalNameHash(uObjectHashID, true);
        ASURA_ASSERT(pxObject, "couldn't find widget");
        return pxObject;
    }
    return NULL;
}
// match: 0x00FB7460
// stop: incomplete: body not reconstructed

int Asura_GUIMenu_System::FindExistingMenuPage(const unsigned int uNameHash)
{
    return 0;













}
// match: 0x00FB7510

void Asura_GUIMenu_System::SetControlMapIndexToUse(unsigned int uControllerIndex)
{

    ASURA_ASSERT(uControllerIndex < Platform_GetNumControlMaps(), "Asura_GUIMenu_System::SetControlMapIndexToUse - index passed isn't within the max controller range.");

    if (uControllerIndex < Asura_GUIMenu_System::Platform_GetNumControlMaps()) {

        if (Asura_GUIMenu_System::s_bControlMapOnStack) {

            Asura_ControlManager::RemoveOverrideControls(Asura_GUIMenu_System::s_uControlMapIndexInUse * 28 + Asura_GUIMenu_System::s_pxMenuControlMaps);
        }

        Asura_GUIMenu_System::s_uControlMapIndexInUse = uControllerIndex;

        if (Asura_GUIMenu_System::s_bControlMapOnStack) {

            Asura_ControlManager::PushOverrideControls(Asura_GUIMenu_System::s_uControlMapIndexInUse * 28 + Asura_GUIMenu_System::s_pxMenuControlMaps);


        }
    }
}
// match: 0x00FB7620
// stop: incomplete: body not reconstructed

void Asura_GUIMenu_System::LoadMenuText(const char *szFilename, unsigned int uTextPageHash, int iLang, bool bReload)
{

















































}













































// match: 0x00FB7790

void Asura_GUIMenu_System::StartTextInput(unsigned int uID, wchar_t *wszBuffer, unsigned int uBufferMaxChars, unsigned int &uCursorPosition, bool bClear, const wchar_t *wszMessage)
{
    ASURA_ASSERT(!IsDoingTextInput(), "already doing text input");
    Asura_GUIMenu_System::s_uTextInputID = uID;
    if (wszMessage == NULL) {

        wszMessage = L"";
    }


    Asura_GUIMenu_System::Platform_BeginTextInput(wszMessage, wszBuffer, uBufferMaxChars, uCursorPosition, bClear);
}


// match: 0x00FB7880

const char *Asura_GUIMenu_System::GetGenericAudioDataPath()
{
    return "GUIMenu\\GUIAudio.asr";
}
// match: 0x00FB78C0
// stop: incomplete: body not reconstructed

void Asura_GUIMenu_System::LoadGenericAudioData()
{

}

// match: 0x00FB7920

Asura_GUIMenu_Menu_Widget_Match *Asura_GUIMenu_System::FastSearchForWidget(unsigned int uWidgetHash)
{
    Asura_GUIMenu_Menu_Widget_Match *pxMatch;
    pxMatch = NULL;
    pxMatch = Asura_GUIMenu_System::s_xFastWidgetLookUpTree.GetDataByHash(uWidgetHash, true);
    ASURA_ASSERT(!pxMatch || pxMatch->pxWidgetBase->GetID() == uWidgetHash, "GUIMenu fast lookup tree contains invalid data - Possibly from editing/renaming in tools.");
    return pxMatch;
}

// match: 0x00FB7A00

void Asura_GUIMenu_System::AddWidgetToSearchCache(Asura_GUIMenu_Widget_Base *pxWidgetBase, const Asura_GUIMenu_Menu_Page *pxMenuOwner)
{
    Asura_GUIMenu_Menu_Widget_Match xEntry;

    xEntry.pxMenuPage = pxMenuOwner;
    xEntry.pxWidgetBase = pxWidgetBase;

    Asura_GUIMenu_System::s_xFastWidgetLookUpTree.AddNode(pxWidgetBase->GetID(), xEntry);
}

// match: 0x00FB7AB0

void Asura_GUIMenu_System::AddLoadingWidgetToSearchCache(Asura_GUIMenu_Widget_Base *pxWidgetBase)
{
    if (Asura_GUIMenu_System::s_pxLoadingMenu == NULL) {

        ASURA_ASSERT(0, "No loading menu set, can't add widget to tree");
    }
    Asura_GUIMenu_System::AddWidgetToSearchCache(pxWidgetBase, Asura_GUIMenu_System::s_pxLoadingMenu);
}
// match: 0x00FB7B70

void Asura_GUIMenu_System::ResetFastWidgetLookUpTree()
{
    Asura_GUIMenu_System::s_xFastWidgetLookUpTree.Reset();
}
// match: 0x00FB7BC0

void Asura_GUIMenu_System::RemoveWidgetFromSearchCache(unsigned int uWidgetHash)
{
    Asura_GUIMenu_System::s_xFastWidgetLookUpTree.DeleteNodeByHash(uWidgetHash);
}














































// match: 0x00FB7C10

bool Asura_GUIMenu_System::ShouldPause()
{
    unsigned int u;
    u = 0u;
    for (; u < Asura_GUIMenu_System::s_uMenuPageCount; u = u + 1) {
        if (Asura_GUIMenu_System::IsMenuPageActive(u)) {
            if (Asura_GUIMenu_System::s_apxMenuPages[u]->ShouldPause()) {

                return true;
            }
        }
    }
    return false;
}
// match: 0x00FB7D00

bool Asura_GUIMenu_System::ConsoleCmd_PlayMusicTrack(const char *szMusicName, bool bInterrogate, bool bHelp)
{


    if (!bHelp) {
        if (bInterrogate) {
            Asura_CommandConsole::Printf("Plays a music name with the specified name.");

        } else {

            ASURA_ASSERT(false, "Asura_Dynamic_Music_System::PlayTrack is depracated");
        }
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
    if (!bHelp) {
        if (bInterrogate) {
            Asura_CommandConsole::Printf("Opens a menu page with the given name. Never sets back link");

        } else {

            Asura_GUIMenu_System::OpenMenuPage(Asura_GetHashID(szMenuName), true, false);
        }
    }
    return true;
}
// match: 0x00FB7ED0

bool Asura_GUIMenu_System::ConsoleCmd_ChangeMenuPage(const char *szMenuName, bool bInterrogate, bool bHelp)
{
    if (!bHelp) {
        if (bInterrogate) {
            Asura_CommandConsole::Printf("Opens menu page with the given name and closes current one. Never sets back link");
        } else {
            Asura_GUIMenu_System::CloseMenuPage(Asura_GUIMenu_System::GetFocusedMenuHashID(), false);
            Asura_GUIMenu_System::OpenMenuPage(Asura_GetHashID(szMenuName), true, false);
        }
    }
    return true;
}
// match: 0x00FB7F70

void Asura_GUIMenu_System::SetAutoMenuSizes(float fWidth, float fHeight)
{
    static unsigned char ucIgnore;
    ASURA_ASSERT(fWidth > 0.0f, "Specified width is invalid.");
    ASURA_ASSERT(fHeight > 0.0f, "Specified height is invalid.");
    if (fWidth > 0.0f && fHeight > 0.0f) {
        Asura_GUIMenu_System::s_bAutoMenuSizesSet = true;
        Asura_GUIMenu_System::s_xAutoMenuSizeDims.x = fWidth;
        Asura_GUIMenu_System::s_xAutoMenuSizeDims.y = fHeight;
        Asura_GUIMenu_System::s_xVirtualScreenScale.Zero();
    }
}



// match: 0x00FB80E0

void Asura_GUIMenu_System::SetAutoMenuOffsets(float fXOffset, float fYOffset)
{
    static unsigned char ucIgnore;
    if (Asura_GUIMenu_System::s_bAutoMenuSizesSet) {

        if (0.0f > fXOffset) {

            ASURA_ASSERT(false, "An offset has been requested that will place a menu page ouside the viewport ON THE TOP, offset has not been applied");
            return;
        } else {
            if (fXOffset + Asura_GUIMenu_System::s_xAutoMenuSizeDims.x > (float)Asura_Viewport::GetWidth()) {

                ASURA_ASSERT(false, "An offset has been requested that will place a menu page ouside the viewport ON THE BOTTOM, offset has not been applied");
                return;
            } else {
                if (0.0f > fYOffset) {

                    ASURA_ASSERT(false, "An offset has been requested that will place a menu page ouside the viewport ON THE LEFT, offset has not been applied");
                    return;
                } else {
                    if (fYOffset + Asura_GUIMenu_System::s_xAutoMenuSizeDims.y > (float)Asura_Viewport::GetHeight()) {

                        ASURA_ASSERT(false, "An offset has been requested that will place a menu page ouside the viewport ON THE BOTTOM, offset has not been applied");
                        return;
                    }
                }
            }
        }
        Asura_GUIMenu_System::s_xAutoMenuOffsetDims.x = fXOffset;
        Asura_GUIMenu_System::s_xAutoMenuOffsetDims.y = fYOffset;
        return;
    }
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
        if (Asura_AssertFired("c:\\sourcecode\\asura_root\\asura\\independent\\guimenu\\asura_guimenu_system.cpp", 3149 + 30, "false", "Menu Page offset has been requested when the page size has not been defined yet.", &ucIgnore)) {
        }
    }
}
// match: 0x00FB83F0

void Asura_GUIMenu_System::CalcWidescreenVirtualResolution(float fScreenWidth, float fScreenHeight)
{
    Asura_Vector_2 xVirtualRes = Asura_GUIMenu_System::GetAppropriateVirtualResolutionForWidescreen(fScreenWidth, fScreenHeight);
    Asura_GUIMenu_System::SetVirtualResolution(xVirtualRes.x, xVirtualRes.y);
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

    }


    return Asura_Vector_2(1280.0f, 1280.0f / fScreenWidth * fScreenHeight);

}

// match: 0x00FB85E0

void Asura_GUIMenu_System::SetVirtualResolution(float fWidth, float fHeight)
{
    Asura_GUIMenu_System::s_xVirtualResolution.x = fWidth;
    Asura_GUIMenu_System::s_xVirtualResolution.y = fHeight;
    Asura_GUIMenu_System::s_xVirtualScreenScale.Zero();
}
// match: 0x00FB8650

bool Asura_GUIMenu_System::HasVirtualResolution()
{



    if (Asura_GUIMenu_System::s_xVirtualResolution.x >= 1.0f && Asura_GUIMenu_System::s_xVirtualResolution.y >= 1.0f) {
    } else {
    }
    return false;
}
// match: 0x00FB86D0

const Asura_Vector_2 &Asura_GUIMenu_System::GetVirtualScreenScale()
{













    if (Asura_GUIMenu_System::s_xVirtualScreenScale.x != 0.0f) {
        if (Asura_GUIMenu_System::s_xVirtualScreenScale.y == 0.0f) {
            if (Asura_GUIMenu_System::HasVirtualResolution()) {

                Asura_GUIMenu_System::s_xVirtualScreenScale.x = (float)Asura_Viewport::GetWidth() / Asura_GUIMenu_System::s_xVirtualResolution.x;
                Asura_GUIMenu_System::s_xVirtualScreenScale.y = (float)Asura_Viewport::GetHeight() / Asura_GUIMenu_System::s_xVirtualResolution.y;

            } else {

                Asura_GUIMenu_System::s_xVirtualScreenScale.x = 1.0f;
                Asura_GUIMenu_System::s_xVirtualScreenScale.y = 1.0f;
            }
        }
    }
    return Asura_GUIMenu_System::s_xVirtualScreenScale;
}




// match: 0x00FB87D0

void Asura_GUIMenu_System::NotifyVideoModeChange()
{
    unsigned int u;

    Asura_GUIMenu_System::SetAutoMenuSizes((float)Asura_Viewport::GetWidth(), (float)Asura_Viewport::GetHeight());
    Asura_GUIMenu_System::SetAutoMenuOffsets(0.0f, 0.0f);

    u = 0u;
    for (; u < Asura_GUIMenu_System::s_uMenuPageCount; u = u + 1) {
        if (Asura_GUIMenu_System::IsMenuPageInRenderUpdateList(Asura_GUIMenu_System::s_apxMenuPages[u])) {

            Asura_GUIMenu_System::s_apxMenuPages[u]->AutoResize();
        }
    }
}
// match: 0x00FB88C0
// stop: incomplete: body not reconstructed

void Asura_GUIMenu_System::SetActiveWidgetConsoleVar(unsigned int uHash)
{





}

// match: 0x00FB8920

int Asura_GUIMenu_System::CompareMenuPagePriorities(Asura_GUIMenu_System::RenderUpdatePageData *const &pxOne, Asura_GUIMenu_System::RenderUpdatePageData *const &pxTwo)
{
    return Asura_GUIMenu_Menu_Page::CompareMenuPagePriorities(pxOne->m_pxPage, pxTwo->m_pxPage);
}
// match: 0x00FB8A20
// stop: incomplete: body not reconstructed

void Asura_GUIMenu_System::SetMenuPageMinRenderPriority(int iPriority)
{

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
    Asura_GUIMenu_System::s_pxRenderUpdateDataMempool = new Asura_Mempool(28u, 30u, NULL);
}
// match: 0x00FB8C50

void Asura_GUIMenu_System::ResetPageLists()
{
    Asura_ListElt<Asura_GUIMenu_System::RenderUpdatePageData *> *pxElt;
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    pxElt = Asura_GUIMenu_System::s_xRenderUpdateMenuPages.Front();
    while (pxElt != NULL) {
        pxElt->Data();
        pxData = pxElt->Data();
        if (pxData->m_bInitialised) {


            pxData->m_pxPage->GetOnDeInitCommand()->Execute(NULL, NULL);
        }

        Asura_GUIMenu_System::s_pxRenderUpdateDataMempool->Deallocate(pxData);
        Asura_GUIMenu_System::s_xRenderUpdateMenuPages.Remove(pxElt);

        pxElt = Asura_GUIMenu_System::s_xRenderUpdateMenuPages.Front();
    }

    Asura_GUIMenu_System::UpdateFocusedPageFromList();
}
// match: 0x00FB8D20

void Asura_GUIMenu_System::ShutdownPageLists()
{
    Asura_GUIMenu_System::s_xRenderUpdateMenuPages.Clear();
    if (Asura_GUIMenu_System::s_pxRenderUpdateDataMempool != NULL) {
        if (Asura_GUIMenu_System::s_pxRenderUpdateDataMempool != NULL) {
        } else {
        }
        Asura_GUIMenu_System::s_pxRenderUpdateDataMempool = NULL;
    }
    Asura_GUIMenu_System::UpdateFocusedPageFromList();
}
// match: 0x00FB8E50

void Asura_GUIMenu_System::ProcessOpenEventRequest(Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    pxData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxPage);
    if (pxData == NULL) {
        pxData = Asura_GUIMenu_System::AddMenuPageToRenderUpdateList(pxPage);
        pxData->m_bOpened = true;



        Asura_GUIMenu_System::AddMenuPageLayers(pxPage);
    }
}


// match: 0x00FB8EE0

void Asura_GUIMenu_System::ProcessActivateEventRequest(Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    pxData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxPage);
    if (pxData == NULL) {
        if (pxPage->IsLayerType()) {








            ASURA_ASSERT(false, "ProcessActivateEventRequest. Should never be called for layers");
            return;
        }


        pxData = Asura_GUIMenu_System::AddMenuPageToRenderUpdateList(pxPage);

        pxData->m_bOpened = true;



        Asura_GUIMenu_System::AddMenuPageLayers(pxPage);
    }


    pxData->m_bInitialised = true;

    Asura_GUIMenu_System::UpdateFocusedPageFromList();
}

// match: 0x00FB8FF0

void Asura_GUIMenu_System::ProcessDeactivateEventRequest(Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    const Asura_GUIMenu_ConsoleCmd *pxOnBackCommand;
    if (pxPage->GetState() == 0x100000) {
        pxOnBackCommand = pxPage->GetOnBackCommand();
        pxOnBackCommand->Execute(NULL, NULL);
    }
    if (pxPage->IsLayerType()) {

        return;
    }

    pxData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxPage);
    if (pxData != NULL && pxData->m_uActivationCount > 0u) {

        Asura_GUIMenu_System::RemoveMenuPageLayers(pxPage);
        Asura_GUIMenu_System::RemoveMenuPageFromRenderUpdateList(pxPage, false);
    }
}

// match: 0x00FB90C0

void Asura_GUIMenu_System::ProcessCloseEventRequest(Asura_GUIMenu_Menu_Page *pxPage)
{
    Asura_GUIMenu_System::RenderUpdatePageData *pxData;
    Asura_GUIMenu_System::RenderUpdatePageData *pxLayerData;
    pxData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxPage);
    if (pxData != NULL) {
        pxData->m_bClosing = true;














        Asura_LinkList_It<Asura_GUIMenu_System::RenderUpdatePageData *> xRenderIter(Asura_GUIMenu_System::s_xRenderUpdateMenuPages, NULL);




        while (!xRenderIter.Done()) {

            xRenderIter.GetCurrent();
            pxLayerData = *xRenderIter.GetCurrent();

            if (pxLayerData != NULL && pxLayerData->m_bAddedAsLayer && pxLayerData->m_uActivationCount == 1u) {

                if (pxPage->IsLayer(pxLayerData->m_pxPage)) {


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
//   0x01BAAFD0  unsigned char Asura_GUIMenu_System::s_aucMenuPageUsageFlags[160];
//   0x01BAB070  Asura_GUIMenu_Menu_Page *Asura_GUIMenu_System::s_apxMenuPages[160];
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
