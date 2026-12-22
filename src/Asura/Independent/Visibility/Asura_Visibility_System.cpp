#include "Visibility/Asura_Visibility_System.h"
#include "Visibility/Asura_Occlusion.h"
#include "Camera/Asura_Camera.h"
#include "Core/Threads/Asura_Task_Function.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x01E5CABD
bool Asura_Visibility_System::s_bRenderEverything = false;
// data: 0x01E5CABC
bool Asura_Visibility_System::s_bXRayMode = false;
// data: 0x01E5CAB8
Asura_OcclusionMesh *Asura_Visibility_System::s_pxOcclusionMesh = NULL;
// data: 0x01E5CAB4
Asura_OcclusionMap *Asura_Visibility_System::s_pxOcclusionMap = NULL;
// data: 0x01A30DC8
int Asura_Visibility_System::s_iOcclusionMapW = 256;
// data: 0x01A30DCC
int Asura_Visibility_System::s_iOcclusionMapH = 144;

// data: 0x01E5CAC0
static unsigned int g_uDebugRenderOpacity = 0;
// data: 0x01E5CAC4
static Asura_Task_Function *g_pxUpdateTask = NULL;
// data: 0x01A30DD0
static bool g_bUsePlatformVersion = true;






















// match: 0x013A7AD0
// Asura_Visibility_System::Initialise
void Asura_Visibility_System::Initialise()
{
    s_bRenderEverything = false;
    s_bXRayMode = false;

    AddConsoleCommands();


    s_pxOcclusionMesh = NULL;
    s_pxOcclusionMap = NULL;


    g_pxUpdateTask = new Asura_Task_Function(ThreadedUpdate);
}
















// match: 0x013A7BB0
// Asura_Visibility_System::Reset
void Asura_Visibility_System::Reset()
{
    delete s_pxOcclusionMesh;
    s_pxOcclusionMesh = NULL;
    delete s_pxOcclusionMap;
    s_pxOcclusionMap = NULL;
}
// match: 0x013A7F00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Visibility_System::Shutdown
void Asura_Visibility_System::Shutdown() {
    delete g_pxUpdateTask;
    g_pxUpdateTask = NULL;
    delete s_pxOcclusionMesh;
    s_pxOcclusionMesh = NULL;
    delete s_pxOcclusionMap;
    s_pxOcclusionMap = NULL;
}







// match: 0x013A8070
// Asura_Visibility_System::AddConsoleCommands
void Asura_Visibility_System::AddConsoleCommands()
{
    Asura_CommandConsole::AddVar(L"Visibility.RenderEverything", &s_bRenderEverything);
    Asura_CommandConsole::AddVar(L"Visibility.DebugRenderOpacity", &g_uDebugRenderOpacity, 0u, 10u);
    Asura_CommandConsole::AddVar(L"Visibility.XRayMode", &s_bXRayMode);
}


// match: 0x013A8100
// Asura_Visibility_System::Update
void Asura_Visibility_System::Update()
{
    if (s_bRenderEverything) {
        return;
    }

    Asura_CPUProfile_Renderer::SetName(68, "Visibility Update");
    Asura_CPUProfile_Renderer::StartProfile(68);
    if (g_pxUpdateTask != NULL) {
        g_pxUpdateTask->SubmitTask();
    }
    Asura_CPUProfile_Renderer::StopProfile(68);
}







// match: 0x013A81A0
// Asura_Visibility_System::FinishUpdate
void Asura_Visibility_System::FinishUpdate()
{
    Asura_CPUProfile_Renderer::SetName(68, "Visibility Update");
    Asura_CPUProfile_Renderer::StartProfile(68);
    if (g_pxUpdateTask != NULL) {
        g_pxUpdateTask->YieldUntilTaskFinished();
    }
    Asura_CPUProfile_Renderer::StopProfile(68);
}
// match: 0x013A8230
// Asura_Visibility_System::ThreadedUpdate
void Asura_Visibility_System::ThreadedUpdate()
{
    if (s_pxOcclusionMesh != NULL && s_pxOcclusionMap == NULL) {

        s_pxOcclusionMap = new Asura_OcclusionMap(s_iOcclusionMapW, s_iOcclusionMapH);
    }
    if (s_pxOcclusionMap != NULL && !s_bRenderEverything) {
        s_pxOcclusionMap->Clear();
        s_pxOcclusionMesh->Render(s_pxOcclusionMap);
    }
}




// match: 0x013A8540
// Asura_Visibility_System::DebugRender
void Asura_Visibility_System::DebugRender()
{
    if (s_pxOcclusionMap == NULL) {
        return;
    }

    if (g_uDebugRenderOpacity != 0) {
        s_pxOcclusionMap->DebugRender(g_uDebugRenderOpacity);
    }
}
















// match: 0x013A85B0
// Asura_Visibility_System::IsAABBVisible
bool Asura_Visibility_System::IsAABBVisible(const Asura_Bounding_Box &xAABB, bool bDoFrustumCheck, bool bDoAccurateCheck)
{
    if (bDoFrustumCheck && !Asura_Camera::IsAABBInFrustum(xAABB)) {
        return false;
    }

    if (s_bRenderEverything || s_pxOcclusionMap == NULL) {
        return true;
    }
    return s_pxOcclusionMap->TestAABB(xAABB, bDoAccurateCheck);
}
// match: 0x013A8650
// Asura_Visibility_System::IsModuleLinkedInFromCurrentCamera
bool Asura_Visibility_System::IsModuleLinkedInFromCurrentCamera(unsigned int uModuleIndex)
{
    return true;
}
// match: 0x013A8680
// Asura_Visibility_System::IsSkyboxVisibleFromCurrentCamera
bool Asura_Visibility_System::IsSkyboxVisibleFromCurrentCamera()
{
    return true;
}









// match: 0x013A86B0
// Asura_Visibility_System::LoadOcclusionMesh
bool Asura_Visibility_System::LoadOcclusionMesh(Asura_Chunk_Stream &xStream, int iVersion)
{





    if (s_pxOcclusionMesh == NULL) {

        s_pxOcclusionMesh = new Asura_OcclusionMesh();
    } else {
        s_pxOcclusionMesh->Reset();
    }
    return s_pxOcclusionMesh->Load(xStream, iVersion);
}



























// match: 0x013A8820
// Asura_Visibility_System::SetOcclusionMapSize
void Asura_Visibility_System::SetOcclusionMapSize(int iWidth, int iHeight)
{

    ASURA_ASSERT(!s_pxOcclusionMap, "setting occlusion map size after it's been created");
    s_iOcclusionMapW = iWidth;
    s_iOcclusionMapH = iHeight;
}
// match: 0x013A88E0
bool Asura_Visibility_System::ShouldUsePlatformVersion()
{
    return g_bUsePlatformVersion;
}
