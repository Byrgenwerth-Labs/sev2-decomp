#include "Core/Asura_Texture_Streaming.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_MemoryManagement_DebugOn.h"
#include "Camera/Asura_Camera.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Hierarchy.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_CPUProfile.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Rendering/Asura_Environment_Renderer.h"
// data: 0x01A2CE48
unsigned int Asura_Texture_Streaming_System::s_uMaxNumberOfLoadedTextures = 512;
// data: 0x01A2CE4C
float Asura_Texture_Streaming_System::s_fObjectIncludeCameraRadius = 30.0f;
// data: 0x01A2CE50
float Asura_Texture_Streaming_System::s_fLoadingDistance = 30.0f;
// data: 0x01A2CE54
static unsigned int g_uLowestLoadedPriority = 0xFFFFFFFF;
// data: 0x01B7BF68
bool Asura_Texture_Streaming_System::s_bHasStartedStreaming;
// data: 0x01B7BF6C
unsigned int Asura_Texture_Streaming_System::s_uTextureMemoryUsedInBytes;
// data: 0x01B7BF70
unsigned int Asura_Texture_Streaming_System::s_uNumberOfLoadedTextures;
// data: 0x01B7BF74
Asura_Semaphore *Asura_Texture_Streaming_System::s_pxLoadingThreadReady;
// data: 0x01B7BF78
Asura_Semaphore *Asura_Texture_Streaming_System::s_pxTextureLoadRequired;
// data: 0x01B7BF7C
Asura_Semaphore *Asura_Texture_Streaming_System::s_pxLoadingThreadTerminated;
// data: 0x01B7BF80
short Asura_Texture_Streaming_System::s_asTextureIndexToStreamingConversion[2048];
// data: 0x01B7CF80
Asura_Streaming_Texture Asura_Texture_Streaming_System::s_axStreamingTextures[2048];
// data: 0x01B90F80
unsigned int Asura_Texture_Streaming_System::s_uNumberOfStreamingTextures;
// data: 0x01B90F84
unsigned int Asura_Streaming_Texture::s_uCurrentFrameStamp;
// data: 0x01B90F88
float Asura_Texture_Streaming_System::s_fMemoryUsedRatio;
// data: 0x01B90F8C
static float g_fLoadingDelay;
// data: 0x01B90F90
static bool g_bDisplayDebugInfo;
// data: 0x01B90F91
static bool g_bTextureStreamingThreadActive;
// data: 0x01B90F94
static Asura_Streaming_Texture *volatile g_pxTextureToLoad;
// data: 0x01B90F98
static unsigned int g_uHighestUnloadedPriority;
// data: 0x01B90F9C
static unsigned int g_uNumTexturesSavedFromUnloading;
// data: 0x01B90FB0
Asura_StringBuffer<128> Asura_Texture_Streaming_System::s_xTextureStreamingFilename;

// guess: the platform's limit in bytes, 0 for none: a constant 0 is compared, shifted and subtracted from; the PDB has no such global
#define ASURA_TEXTURE_STREAMING_MEMORY_LIMIT 0




















// data: 0x01B91030
static Asura_Mutex g_xLoadingMutex;
















// match: 0x00CE8510
void Asura_Texture_Streaming_System::TextureStreamingThread(const void *pParam)
{

    while (g_bTextureStreamingThreadActive)
    {
        s_pxLoadingThreadReady->Signal();
        s_pxTextureLoadRequired->Wait();
        g_xLoadingMutex.Lock();

        if (g_bTextureStreamingThreadActive)
        {
            Asura_Streaming_Texture *pxTextureToLoad = g_pxTextureToLoad;

            if (pxTextureToLoad != NULL)
            {
                pxTextureToLoad->SetStatus(Asura_Streaming_Texture::AST_LOADING);

                if (g_fLoadingDelay > 0.01f)
                {
                    Asura_Thread_System::DelayCurrentThread(g_fLoadingDelay, true);
                }

                Platform_StreamTexture(*pxTextureToLoad);
            }
        }

        g_xLoadingMutex.Unlock();
    }

    s_pxLoadingThreadTerminated->Signal();
}
// match: 0x00CE8770
bool Asura_Texture_Streaming_System::ConsoleCommand_UnloadAll(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Throws away all loaded textures.");
    }
    else
    {
        for (unsigned int u = 0; u < s_uNumberOfStreamingTextures; u++)
        {
            Asura_Streaming_Texture::AST_STATUS eStatus = s_axStreamingTextures[u].GetStatus();

            if (eStatus == Asura_Streaming_Texture::AST_LOADED)
            {
                s_axStreamingTextures[u].SetStatus(Asura_Streaming_Texture::AST_FREEIN3FRAMES);
            }
            if (eStatus != Asura_Streaming_Texture::AST_NOTLOADED)
            {
                s_axStreamingTextures[u].SetForceUnload(true);
            }
        }
    }

    return true;
}
// match: 0x00CE88E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Texture_Streaming_System::Initialise() {
    Platform_Initialise();


    for (unsigned int u = 0; u < 2048; ++u)
    {
        s_asTextureIndexToStreamingConversion[u] = -1;
    }


    s_pxTextureLoadRequired = new Asura_Semaphore("ATSS_TextureLoadRequired", 0, 2);
    s_pxLoadingThreadTerminated = new Asura_Semaphore("ATSS_LoadingThreadTerminated", 0, 1);
    s_pxLoadingThreadReady = new Asura_Semaphore("ATSS_LoadingThreadReady", 0, 1);

    s_uNumberOfStreamingTextures = 0;
    s_uNumberOfLoadedTextures = 0;

    s_uTextureMemoryUsedInBytes = 0;
    s_fMemoryUsedRatio = 0.0f;





    g_bTextureStreamingThreadActive = true;

    Asura_Thread_System::CreateThread("TextureStreamingThread", TextureStreamingThread, NULL, ASURA_MULTITHREAD_STACK_SIZE_LARGE);


    Asura_CommandConsole::AddVar(L"Render.TextureStreaming.LoadingDelay", &g_fLoadingDelay, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Render.TextureStreaming.DisplayDebugInfo", &g_bDisplayDebugInfo);
    Asura_CommandConsole::AddCmd(L"Render.TextureStreaming.UnloadAll", ConsoleCommand_UnloadAll);

}
// match: 0x00CE8CB0
void Asura_Texture_Streaming_System::Reset()
{

    g_pxTextureToLoad = NULL;
    g_uNumTexturesSavedFromUnloading = 0;




    g_xLoadingMutex.Lock();
    g_xLoadingMutex.Unlock();




    for (unsigned int u = 0; u < s_uNumberOfStreamingTextures; ++u)
    {
        Asura_Streaming_Texture::AST_STATUS eStatus = s_axStreamingTextures[u].GetStatus();

        ASURA_ASSERT(eStatus != Asura_Streaming_Texture::AST_LOADING, "Code bug: streaming texture is still loading");

        if (eStatus != Asura_Streaming_Texture::AST_NOTLOADED)
        {
            Platform_UnloadTexture(s_axStreamingTextures[u].GetTextureIndex());
            s_axStreamingTextures[u].SetStatus(Asura_Streaming_Texture::AST_NOTLOADED);
        }
    }

    s_uNumberOfStreamingTextures = 0;
    s_uNumberOfLoadedTextures = 0;

    s_uTextureMemoryUsedInBytes = 0;
    s_fMemoryUsedRatio = 0.0f;


    Platform_EndStreaming();


    for (unsigned int u = 0; u < 2048; ++u)
    {
        s_asTextureIndexToStreamingConversion[u] = -1;
    }





    s_bHasStartedStreaming = false;

}
// match: 0x00CE8F00
void Asura_Texture_Streaming_System::EarlyShutdown()
{












    if (g_bTextureStreamingThreadActive)
    {
        g_pxTextureToLoad = NULL;
        g_bTextureStreamingThreadActive = false;


        s_pxTextureLoadRequired->Signal();


        s_pxLoadingThreadTerminated->Wait();

    }
}
// match: 0x00CE8F80
void Asura_Texture_Streaming_System::Shutdown()
{


    for (unsigned int u = 0; u < s_uNumberOfStreamingTextures; ++u)
    {
        ASURA_ASSERT(s_axStreamingTextures[u].GetStatus() != Asura_Streaming_Texture::AST_LOADING, "Code bug: streaming texture is loading");
        if (s_axStreamingTextures[u].GetStatus() == Asura_Streaming_Texture::AST_LOADED)
        {
            Platform_UnloadTexture(s_axStreamingTextures[u].GetTextureIndex());
            s_axStreamingTextures[u].SetStatus(Asura_Streaming_Texture::AST_NOTLOADED);
        }
    }


    for (unsigned int u = 0; u < s_uNumberOfStreamingTextures; ++u)
    {
        ASURA_ASSERT(s_axStreamingTextures[u].GetStatus() != Asura_Streaming_Texture::AST_LOADING, "Code bug: streaming texture is loading");
        ASURA_ASSERT(s_axStreamingTextures[u].GetStatus() != Asura_Streaming_Texture::AST_LOADED, "Code bug: streaming texture is loaded");
    }


    delete s_pxLoadingThreadTerminated;
    delete s_pxTextureLoadRequired;
    delete s_pxLoadingThreadReady;

    Platform_Shutdown();

    s_bHasStartedStreaming = false;
}


// match: 0x00CE93E0
void Asura_Texture_Streaming_System::Update()
{
    Asura_CPUProfile_Renderer::SetName(ASURA_CPU_PROFILE__ENGINE_DARK_BLUE, "Texture-streaming Update"); Asura_CPUProfile_Renderer::StartProfile(ASURA_CPU_PROFILE__ENGINE_DARK_BLUE);


    if (!s_bHasStartedStreaming && s_uNumberOfStreamingTextures != 0)
    {


        s_bHasStartedStreaming = true;



        bool bOkay = Platform_StartStreaming();
        ASURA_ASSERTF(bOkay, "Failed to open streaming textures file (%s)", s_xTextureStreamingFilename.GetString());
    }


    for (unsigned int u = 0; u < s_uNumberOfStreamingTextures; ++u)
    {

        int iIndex = s_axStreamingTextures[u].GetTextureIndex();

        ASURA_ASSERT(iIndex>=0, "Code bug: texture not found in level");
        if (iIndex >= 0)
        {
            s_asTextureIndexToStreamingConversion[iIndex] = static_cast<short>(u);
        }

        switch (s_axStreamingTextures[u].GetStatus())
        {
        default:
        {
            break;
        }
        case Asura_Streaming_Texture::AST_FREEIN3FRAMES:
        {
            s_axStreamingTextures[u].SetStatus(Asura_Streaming_Texture::AST_FREEIN2FRAMES);
            break;
        }
        case Asura_Streaming_Texture::AST_FREEIN2FRAMES:
        {
            s_axStreamingTextures[u].SetStatus(Asura_Streaming_Texture::AST_FREENEXTFRAME);
            break;
        }
        case Asura_Streaming_Texture::AST_FREENEXTFRAME:
        {
            Platform_UnloadTexture(s_axStreamingTextures[u].GetTextureIndex());
            s_axStreamingTextures[u].SetStatus(Asura_Streaming_Texture::AST_NOTLOADED);
            s_axStreamingTextures[u].SetForceUnload(false);
        }
        }

    }

    if (g_bDisplayDebugInfo)
    {

        Asura_DebugText::AddTextBlock(20, 20, 0xFFFFFF00, 0, "Total textures in world: %d", s_uNumberOfStreamingTextures);
        Asura_DebugText::AddTextBlock(20, 21, 0xFFFFFF00, 0, "Textures allowed loaded: %d", s_uMaxNumberOfLoadedTextures);
        Asura_DebugText::AddTextBlock(20, 22, 0xFFFFFF00, 0, "Textures currently loaded: %d", s_uNumberOfLoadedTextures);
        if (ASURA_TEXTURE_STREAMING_MEMORY_LIMIT == 0)
        {
            Asura_DebugText::AddTextBlock(20, 23, 0xFFFFFF00, 0, "Texture mem allowed: Unlimited");
        }
        else
        {
            Asura_DebugText::AddTextBlock(20, 23, 0xFFFFFF00, 0, "Texture mem allowed: %d kb", ASURA_TEXTURE_STREAMING_MEMORY_LIMIT >> 10);
        }
        Asura_DebugText::AddTextBlock(20, 24, 0xFFFFFF00, 0, "Texture mem used: %d kb", s_uTextureMemoryUsedInBytes >> 10);
        Asura_DebugText::AddTextBlock(20, 25, 0xFFFFFF00, 0, "Texture buffer used: %02.02f percent", s_fMemoryUsedRatio * 100.0f);

        Asura_DebugText::AddTextBlock(20, 27, 0xFFFFFF00, 0, "Highest unloaded priority %d", g_uHighestUnloadedPriority);
        Asura_DebugText::AddTextBlock(20, 28, 0xFFFFFF00, 0, "Lowest loaded priority %d", g_uLowestLoadedPriority);
        Asura_DebugText::AddTextBlock(20, 29, 0xFFFFFF00, 0, "Number Of Textures Saved from Unload %d", g_uNumTexturesSavedFromUnloading);
    }







    if (!s_pxLoadingThreadReady->TryWait())
    {

        Asura_Streaming_Texture::UpdateCurrentFrameStamp();
        Asura_CPUProfile_Renderer::StopProfile(ASURA_CPU_PROFILE__ENGINE_DARK_BLUE);
        return;
    }

    Asura_Environment_Renderer::SetTexturePriorities();





    SetTexturePrioritiesForObjects();


    const unsigned int uTimeStamp = Asura_Timers::GetFrameNumber();

    s_uNumberOfLoadedTextures = 0;
    s_uTextureMemoryUsedInBytes = 0;

    g_uLowestLoadedPriority = 0xFFFFFFFF;
    unsigned int g_uLowestLoadedPriorityTexture = 0;
    g_uHighestUnloadedPriority = 0;
    unsigned int g_uHighestUnloadedPriorityTexture = 0;

    unsigned int uOldestTextureToEvict = 0xFFFFFFFF;
    unsigned int uOldestEvictTimeStamp = uTimeStamp;

    for (unsigned int u = 0; u < s_uNumberOfStreamingTextures; ++u)
    {
        unsigned int uPriority = s_axStreamingTextures[u].GetPriority();

        if (s_axStreamingTextures[u].GetStatus() == Asura_Streaming_Texture::AST_LOADED)
        {
            s_uNumberOfLoadedTextures++;
            s_uTextureMemoryUsedInBytes += s_axStreamingTextures[u].GetFileSize();

            unsigned int uTextureTimeStamp = s_axStreamingTextures[u].GetLastUsedFrameStamp();

            if (uPriority == 0 && uTextureTimeStamp + 100 < uTimeStamp)
            {
                if (uTextureTimeStamp < uOldestEvictTimeStamp)
                {
                    uOldestEvictTimeStamp = uTextureTimeStamp;
                    uOldestTextureToEvict = u;
                }
            }
            else if (uPriority < g_uLowestLoadedPriority)
            {
                g_uLowestLoadedPriority = uPriority;
                g_uLowestLoadedPriorityTexture = u;
            }
        }
        else if (s_axStreamingTextures[u].GetStatus() == Asura_Streaming_Texture::AST_NOTLOADED)
        {
            if (uPriority > g_uHighestUnloadedPriority)
            {
                g_uHighestUnloadedPriority = uPriority;
                g_uHighestUnloadedPriorityTexture = u;
            }
        }
    }


    for (unsigned int u = 0; u < s_uNumberOfStreamingTextures; ++u)
    {
        unsigned int uPriority = s_axStreamingTextures[u].GetPriority();

        Asura_Streaming_Texture::AST_STATUS eStatus = s_axStreamingTextures[u].GetStatus();






        if (eStatus == Asura_Streaming_Texture::AST_FREENEXTFRAME || eStatus == Asura_Streaming_Texture::AST_FREEIN2FRAMES || eStatus == Asura_Streaming_Texture::AST_FREEIN3FRAMES)
        {
            bool bResetTextureToLoaded = false;

            if (uPriority > g_uHighestUnloadedPriority)
            {
                if (g_uHighestUnloadedPriority > 0)
                {



                    if (uPriority > g_uLowestLoadedPriority)
                    {
                        bResetTextureToLoaded = true;
                    }
                }
                else
                {

                    bResetTextureToLoaded = true;
                }
            }
            if (bResetTextureToLoaded)
            {
                if (!s_axStreamingTextures[u].GetForceUnload())
                {
                    s_axStreamingTextures[u].SetStatus(Asura_Streaming_Texture::AST_LOADED);
                    g_uNumTexturesSavedFromUnloading++;
                }
            }
        }
    }


    Asura_Streaming_Texture::UpdateCurrentFrameStamp();



    bool bRemoveATexture = false;

    int iLargestFreeBlock = Platform_GetLargestFreeBlock();

    if (iLargestFreeBlock < 0)
    {
        if (ASURA_TEXTURE_STREAMING_MEMORY_LIMIT == 0)
        {
            iLargestFreeBlock = 0x7FFFFFFF;
        }
        else
        {
            iLargestFreeBlock = ASURA_TEXTURE_STREAMING_MEMORY_LIMIT - s_uTextureMemoryUsedInBytes;
        }
    }


    float fMemoryUsed = static_cast<float>(s_uTextureMemoryUsedInBytes);
    float fTotalMemory = 0.0f;

    if (ASURA_TEXTURE_STREAMING_MEMORY_LIMIT == 0)
    {
        fTotalMemory = static_cast<float>(0x7FFFFFFF);
    }

    s_fMemoryUsedRatio = fMemoryUsed / fTotalMemory;



    if (iLargestFreeBlock == 0)
    {
        s_fMemoryUsedRatio = 1.0f;
    }

    if (uOldestTextureToEvict != 0xFFFFFFFF)
    {
        if (s_fMemoryUsedRatio > 0.9f)
        {
            s_axStreamingTextures[uOldestTextureToEvict].SetStatus(Asura_Streaming_Texture::AST_FREEIN3FRAMES);
        }
        else
        {
            g_uLowestLoadedPriority = 0;
            g_uLowestLoadedPriorityTexture = uOldestTextureToEvict;
        }
    }



    if (s_uNumberOfLoadedTextures > s_uMaxNumberOfLoadedTextures || iLargestFreeBlock < 0)
    {
        bRemoveATexture = true;
    }


    else if (g_uHighestUnloadedPriority > g_uLowestLoadedPriority)
    {
        const int iTextureMemRequired = s_axStreamingTextures[g_uHighestUnloadedPriorityTexture].GetFileSize();


        if (s_uNumberOfLoadedTextures == s_uMaxNumberOfLoadedTextures || iTextureMemRequired > iLargestFreeBlock)
        {
            bRemoveATexture = true;
        }
    }

    if (bRemoveATexture)
    {
        ASURA_ASSERT(s_axStreamingTextures[g_uLowestLoadedPriorityTexture].GetStatus() == Asura_Streaming_Texture::AST_LOADED, "Code bug: texture should be loaded");

        s_axStreamingTextures[g_uLowestLoadedPriorityTexture].SetStatus(Asura_Streaming_Texture::AST_FREEIN3FRAMES);
    }




    if (g_uHighestUnloadedPriority > 0 && s_uNumberOfLoadedTextures < s_uMaxNumberOfLoadedTextures && iLargestFreeBlock > static_cast<int>(s_axStreamingTextures[g_uHighestUnloadedPriorityTexture].GetFileSize()))
    {

        g_pxTextureToLoad = &s_axStreamingTextures[g_uHighestUnloadedPriorityTexture];




        s_pxTextureLoadRequired->Signal();
    }
    else
    {

        g_pxTextureToLoad = NULL;
        s_pxLoadingThreadReady->Signal();
    }

    Asura_CPUProfile_Renderer::StopProfile(ASURA_CPU_PROFILE__ENGINE_DARK_BLUE);
}
// match: 0x00CE9FF0
bool Asura_Texture_Streaming_System::IsTextureLoaded(int iTextureIndex)
{
    if (iTextureIndex < 0) return false;

    int iStreamingTexture = s_asTextureIndexToStreamingConversion[iTextureIndex];

    if (iStreamingTexture >= 0)
    {
        return s_axStreamingTextures[iStreamingTexture].GetStatus() == Asura_Streaming_Texture::AST_LOADED;
    }

    return false;
}
// match: 0x00CEA080
bool Asura_Texture_Streaming_System::IsTextureStreamed(int iTextureIndex)
{
    if (iTextureIndex < 0) return false;

    int iStreamingTexture = s_asTextureIndexToStreamingConversion[iTextureIndex];

    return iStreamingTexture >= 0;
}
// match: 0x00CEA0E0
bool Asura_Texture_Streaming_System::IsTextureInError(int iTextureIndex)
{
    if (iTextureIndex < 0) return false;

    int iStreamingTexture = s_asTextureIndexToStreamingConversion[iTextureIndex];

    if (iStreamingTexture >= 0)
    {
        return s_axStreamingTextures[iStreamingTexture].GetStatus() == Asura_Streaming_Texture::AST_ERROR;
    }

    return false;
}
// match: 0x00CEA170
unsigned int Asura_Texture_Streaming_System::LoadHighestPriorityTexture()
{


    if (!s_bHasStartedStreaming && s_uNumberOfStreamingTextures != 0)
    {
        s_bHasStartedStreaming = true;



        bool bOkay = Platform_StartStreaming();
        ASURA_ASSERTF(bOkay, "Failed to open streaming textures file (%s)", s_xTextureStreamingFilename.GetString());
    }


    s_uNumberOfLoadedTextures = 0;
    s_uTextureMemoryUsedInBytes = 0;

    g_uLowestLoadedPriority = 0xFFFFFFFF;
    g_uHighestUnloadedPriority = 0;

    unsigned int g_uHighestUnloadedPriorityTexture = 0;

    for (unsigned int u = 0; u < s_uNumberOfStreamingTextures; ++u)
    {
        unsigned int uPriority = s_axStreamingTextures[u].GetPriority();

        if (s_axStreamingTextures[u].GetStatus() == Asura_Streaming_Texture::AST_LOADED)
        {
            s_uNumberOfLoadedTextures++;
            s_uTextureMemoryUsedInBytes += s_axStreamingTextures[u].GetFileSize();
            if (uPriority < g_uLowestLoadedPriority)
            {
                g_uLowestLoadedPriority = uPriority;
            }
        }
        else
        if (s_axStreamingTextures[u].GetStatus() == Asura_Streaming_Texture::AST_NOTLOADED)
        {
            if (uPriority > g_uHighestUnloadedPriority)
            {
                g_uHighestUnloadedPriority = uPriority;
                g_uHighestUnloadedPriorityTexture = u;
            }
        }
    }

    int iLargestFreeBlock = Platform_GetLargestFreeBlock();
    if (iLargestFreeBlock < 0)
    {
        if (ASURA_TEXTURE_STREAMING_MEMORY_LIMIT == 0)
        {
            iLargestFreeBlock = 0x7FFFFFFF;
        }
        else
        {
            iLargestFreeBlock = ASURA_TEXTURE_STREAMING_MEMORY_LIMIT - s_uTextureMemoryUsedInBytes;
        }
    }
    float fMemoryUsed = static_cast<float>(s_uTextureMemoryUsedInBytes);

    float fTotalMemory = static_cast<float>(0x7FFFFFFF);

    s_fMemoryUsedRatio = fMemoryUsed / fTotalMemory;



    if (iLargestFreeBlock == 0)
    {
        s_fMemoryUsedRatio = 1.0f;
    }



    if (g_uHighestUnloadedPriority > 0 && s_uNumberOfLoadedTextures < s_uMaxNumberOfLoadedTextures && iLargestFreeBlock > static_cast<int>(s_axStreamingTextures[g_uHighestUnloadedPriorityTexture].GetFileSize()))
    {

        g_pxTextureToLoad = &s_axStreamingTextures[g_uHighestUnloadedPriorityTexture];
        g_xLoadingMutex.Lock();
        Platform_StreamTexture(*g_pxTextureToLoad);
        g_xLoadingMutex.Unlock();
        return g_uHighestUnloadedPriority;
    }

    g_pxTextureToLoad = NULL;
    return 0;
}
// match: 0x00CEA4C0
bool Asura_Texture_Streaming_System::ForceTextureLoad(int iTextureIndex, bool bReload)
{
    if (iTextureIndex < 0)
    {

        return false;
    }

    int iStreamingTexture = s_asTextureIndexToStreamingConversion[iTextureIndex];






















    g_xLoadingMutex.Lock();
    Asura_Streaming_Texture &xStreamingTexture = s_axStreamingTextures[iStreamingTexture];
    if (xStreamingTexture.IsLoaded())
    {

        if (bReload)
        {
            Platform_UnloadTexture(xStreamingTexture.GetTextureIndex());
            xStreamingTexture.SetStatus(Asura_Streaming_Texture::AST_NOTLOADED);
        }
        else
        {
            g_xLoadingMutex.Unlock();
            return true;
        }
    }

    Platform_StreamTexture(xStreamingTexture);
    g_xLoadingMutex.Unlock();
    return xStreamingTexture.IsLoaded();
}
// match: 0x00CEA610
void Asura_Texture_Streaming_System::SetTexturePriorities()
{


    for (unsigned int u = 0; u < s_uNumberOfStreamingTextures; ++u)
    {
        int iIndex = s_axStreamingTextures[u].GetTextureIndex();
        ASURA_ASSERT(iIndex>=0, "Code bug: texture not found in level");
        if (iIndex >= 0)
        {
            s_asTextureIndexToStreamingConversion[iIndex] = static_cast<short>(u);
        }
    }

    Asura_Environment_Renderer::SetTexturePriorities();





    SetTexturePrioritiesForObjects();

}
// match: 0x00CEA720
void Asura_Texture_Streaming_System::SetTexturePriority(int iTextureIndex, unsigned int uPriority)
{
    if (iTextureIndex < 0) return;

    int iStreamingTexture = s_asTextureIndexToStreamingConversion[iTextureIndex];



















    if (iStreamingTexture >= 0)
    {
        s_axStreamingTextures[iStreamingTexture].SetPriority(uPriority);
    }
}
// match: 0x00CEA840
void Asura_Texture_Streaming_System::SetTexturePriority(Asura_Animation *pxAnimation, float fRelativePriority)
{
    const Asura_Hierarchy_Skin *pxSkin = pxAnimation->GetSkin(0u);

    if (pxSkin == NULL)
    {
        return;
    }

    if (!pxSkin->GetStreamTextures())
    {
        return;
    }

    const float fLoadingDistance = GetLoadingDistance();
    const float fLoadingDistanceSqd = fLoadingDistance * fLoadingDistance;
    const float fLoadingDistanceSqdRcp = 1.0f / fLoadingDistanceSqd;
    Asura_Bounding_Box xAABB;


    pxAnimation->GetCachedCoarseBoundingBox(xAABB);





    unsigned int uBasePriority = 10000;

    const Asura_Vector_3 &xCameraPosition = *Asura_Camera::GetPosition();
    Asura_Vector_3 xCameraDirection;

    Asura_Camera::GetForwardVector(xCameraDirection, false);






    Asura_Vector_3 xClosestPoint(Asura_Maths::ClampToRange(xCameraPosition.GetX(), xAABB.MinX, xAABB.MaxX), Asura_Maths::ClampToRange(xCameraPosition.GetY(), xAABB.MinY, xAABB.MaxY), Asura_Maths::ClampToRange(xCameraPosition.GetZ(), xAABB.MinZ, xAABB.MaxZ));


    Asura_Vector_3 xToObject = xClosestPoint - xCameraPosition;

    float fDistanceSqd = xToObject.MagnitudeSquared();

    if (fDistanceSqd > fLoadingDistanceSqd)
    {
        return;
    }
    else if (fDistanceSqd > 0.0001f)
    {
        float fRecip = Asura_Maths::InvSqrt(fDistanceSqd);

        float fDot = Asura_Maths::Max<float>(0.0f, 1.0f + xToObject * xCameraDirection * fRecip);

        float fPriority = Asura_Maths::Max<float>(0.0f, (1.0f - fDistanceSqd * fLoadingDistanceSqdRcp) * fDot) * 10000.0f;

        uBasePriority = Asura_Maths::FloatToInt(fPriority);
    }
    else
    {
        uBasePriority = uBasePriority << 1;
    }




    if (uBasePriority == 0) return;


    Platform_SetTexturePriority(pxAnimation, uBasePriority);
}



// match: 0x00CEB0A0
void Asura_Texture_Streaming_System::SetMaterialTexturePriority(unsigned int uMaterialID, unsigned int uBasePriority, bool bRespectMaterialOverride)
{
    const Asura_MaterialResponse *pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(uMaterialID, bRespectMaterialOverride);







    if (pxMaterial != NULL)
    {
        SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::TRANSPARENCY_MAP), uBasePriority << 2);
        SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::ALBEDO_TEXTURE), uBasePriority * 3);
        SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::DETAIL_MAP), uBasePriority << 1);
        SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::NORMAL_MAP), uBasePriority << 1);
        SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::DETAIL_NORMAL_MAP), uBasePriority << 1);
        SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::PARALLAX_MAP), uBasePriority);
        SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::ENVIRONMENT_MAP), uBasePriority);
        SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::SELFILLUMINATION_MAP), uBasePriority);
        SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::SPECULAR_MAP), uBasePriority);
    }
}

class Asura_Texture_Streaming_System_ObjectTexturePrioritiesFunctor {
public:
    // match: 0x00CEB980
    void operator()(Asura_Entity_Renderable &xEntity)
    {
        if (!xEntity.IsDestroyed() && !xEntity.IsInvisible())
        {
            xEntity.SetTexturePriority();
        }
    }
    // match: 0x00CEBA70
    bool ShouldStop() const { return false; }
};
// match: 0x00CEB270
void Asura_Texture_Streaming_System::SetTexturePrioritiesForObjects()
{
    const Asura_DynamicBVH<Asura_Entity_Renderable> &xBVH = Asura_Entity_Renderable::GetRenderableBVH();

    Asura_Texture_Streaming_System_ObjectTexturePrioritiesFunctor xFunctor;

    for (int i = 0; i < Asura_Camera::GetNumberOfCameras(); i++)
    {
        Asura_Camera::SetCameraIndex(i);
        Asura_Bounding_Box xAABB;




        const Asura_Vector_3 *pxCameraPos = Asura_Camera::GetPosition();

        xAABB.SetToPoint(*pxCameraPos);
        xAABB.Grow(s_fObjectIncludeCameraRadius);

        xBVH.TestAABB<Asura_Texture_Streaming_System_ObjectTexturePrioritiesFunctor>(xAABB, xFunctor);
    }
}
// match: 0x00CEB4C0
bool Asura_Texture_Streaming_System::ShouldUpdatePriorities()
{
    return true;
}
// match: 0x00CEB4F0
Asura_Streaming_Texture *Asura_Texture_Streaming_System::GetStreamingTexture(unsigned int u)
{
    return &s_axStreamingTextures[u];
}
// match: 0x00CEB530
unsigned int Asura_Texture_Streaming_System::GetHighestUnloadedPriority()
{
    return g_uHighestUnloadedPriority;
}






















































































































































































// match: 0x00CEB570
void Asura_Texture_Streaming_System::Test_SetLoadingDelay(float fDelay)
{

    ASURA_ASSERT(fDelay >= 0.0f, "Cannot set a negative delay.");
    g_fLoadingDelay = Asura_Maths::Max<float>(fDelay, 0.0f);

}
// match: 0x00CEB650
void Asura_Texture_Streaming_System::Test_UnloadAll()
{

    ConsoleCommand_UnloadAll(false);
}

