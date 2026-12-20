#include "FileAccess/Asura_AsyncLoader.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Core/Asura_MultiThread.h"
#include "Core/Resources/Asura_Resource_System.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "Interface/Asura_CommandConsole.h"
#include "Input/Asura_Input.h"
#include "Input/Asura_ControlManager.h"
#include "Rendering/Asura_Render.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_LogFile.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_TextureManagement.h"

static const unsigned int uASURA_ASYNCLOADER_MAX_QUEUE_LEN = 20;
// data: 0x01A2E260
static const char *szASURA_RESOURCE_BANK_NAME_COMMON = "Common";
// data: 0x01A2E264
static const char *szASURA_RESOURCE_BANK_NAME_FRONTEND = "Frontend";
// data: 0x01A2E268
static const char *szASURA_RESOURCE_BANK_NAME_INGAME = "InGame";
// data: 0x01A2E26C
static const char *szASURA_RESOURCE_BANK_NAME_LOADINGSCREEN = "LoadingScreen";

// data: 0x01BA6300
static __int64 g_xStartTick;
// data: 0x01BA6308
Asura_AsyncLoader::ASURA_ASYNC_LOADING_STATE Asura_AsyncLoader::s_eState = Asura_AsyncLoader::ASURA_ASYNC_LOADING_INACTIVE;
// data: 0x01BA630C
unsigned int Asura_AsyncLoader::s_uLoadingScreenMenuPage = 0;
// data: 0x01BA6310
bool Asura_AsyncLoader::s_bLoadingScreenEnabled = false;
// data: 0x01BA6311
bool Asura_AsyncLoader::s_bSupportInput = false;
// data: 0x01BA6314
unsigned int Asura_AsyncLoader::s_uLoadQueueLen = 0;
// data: 0x01BA6312
bool Asura_AsyncLoader::s_bLoadThreadRunning = false;
// data: 0x01BA6318
Asura_Semaphore *Asura_AsyncLoader::s_pxLoadThreadSemaphore = NULL;
// data: 0x01A2E270
int Asura_AsyncLoader::s_iCurrentFileHandle = -1;
// data: 0x01BA6344
Asura_Collection_Vector<unsigned int> Asura_AsyncLoader::s_xLoadedMenuPages; // dynamic initializer 0x018C5A20
// data: 0x01BA631C
float Asura_AsyncLoader::s_fLastFileProgress = 0.0f;
// data: 0x01BA6320
float Asura_AsyncLoader::s_fCurrentFileFraction = 0.0f;
// data: 0x01BA6358
Asura_AsyncLoader::LoadQueueItem Asura_AsyncLoader::s_axLoadQueue[20]; // dynamic initializer 0x018C5A80
// data: 0x01BA6324
float Asura_AsyncLoader::s_fLoadProgress = 0.0f;
// data: 0x01BA6328
Asura_Mutex *Asura_AsyncLoader::s_pxProgressMutex = NULL;
// data: 0x01BA6313
bool Asura_AsyncLoader::s_bAbort = false;
// data: 0x01A2E274
bool Asura_AsyncLoader::s_bAutoFinish = true;
// data: 0x01BA632C
bool Asura_AsyncLoader::s_bLoadComplete = false;
// data: 0x01A2E275
bool Asura_AsyncLoader::s_bUserReadyToContinue = true;
// data: 0x01A2E276
bool Asura_AsyncLoader::s_bLoadProgressWillBeRequired = true;
// data: 0x01BA632D
bool Asura_AsyncLoader::s_bMultithreadingDisabled = false;
// match: 0x00F58380
void Asura_AsyncLoader::DisableMultithreading()
{
    Asura_AsyncLoader::s_bMultithreadingDisabled = true;
}
// match: 0x00F583C0
void Asura_AsyncLoader::Initialise(bool bSingleThreaded)
{
    bSingleThreaded = bSingleThreaded || Asura_AsyncLoader::s_bMultithreadingDisabled;

    ASURA_ASSERT((s_eState == ASURA_ASYNC_LOADING_INACTIVE) && !s_uLoadQueueLen, "");
    if (!bSingleThreaded) {


        Asura_AsyncLoader::s_pxLoadThreadSemaphore = new(__FILE__, __LINE__, 0) Asura_Semaphore("Asura_AsyncLoader Semaphore", 0, 1);
        Asura_AsyncLoader::s_pxProgressMutex = new(__FILE__, __LINE__, 0) Asura_Mutex();
        Asura_AsyncLoader::s_bLoadThreadRunning = true;
        Asura_Thread_System::CreateThread("Asura_AsyncLoader Thread", Asura_AsyncLoader::LoadingThread, NULL, ASURA_MULTITHREAD_STACK_SIZE_LARGE);
    }
    Asura_CommandConsole_Restrictions xHideFromDVS(4u);
    Asura_CommandConsole::AddVar(L"Load.Progress", &Asura_AsyncLoader::s_fLoadProgress, 0.0f, 1.0f).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Load.ReadyToContinue", &Asura_AsyncLoader::s_bUserReadyToContinue).MakeReadOnly();
    Asura_CommandConsole::AddCmd(L"Load.SetReadyToContinue", Asura_AsyncLoader::ConsoleCmd_SetReadyToContinue);
    Asura_AsyncLoader::Reset();
} // pdbx: the closing brace's line entry is line 101

// pdbx: overlap: the first line entry of Asura_AsyncLoader::Shutdown is line 104, but line 121 is the first free one




// match: 0x00F58680
void Asura_AsyncLoader::Shutdown()
{
    ASURA_ASSERT(s_eState ==ASURA_ASYNC_LOADING_INACTIVE, "Shutting down Asura_AsyncLoader while still active.");
    if (Asura_AsyncLoader::s_bLoadThreadRunning) {
        Asura_AsyncLoader::s_bLoadThreadRunning = false;
        if (Asura_AsyncLoader::s_pxLoadThreadSemaphore != NULL) {
            Asura_AsyncLoader::s_pxLoadThreadSemaphore->Signal();
            delete Asura_AsyncLoader::s_pxLoadThreadSemaphore;
            Asura_AsyncLoader::s_pxLoadThreadSemaphore = NULL;
        }
        delete Asura_AsyncLoader::s_pxProgressMutex;
        Asura_AsyncLoader::s_pxProgressMutex = NULL;
    }
    Asura_AsyncLoader::s_bAbort = false;
} // pdbx: the closing brace's line entry is line 119
// pdbx: overlap: the first line entry of Asura_AsyncLoader::IsComplete is line 124, but line 143 is the first free one



// match: 0x00F58890
bool Asura_AsyncLoader::IsComplete()
{
    if (Asura_AsyncLoader::s_eState == ASURA_ASYNC_LOADING_INACTIVE) {
        return true;
    } else if (!Asura_AsyncLoader::s_bAutoFinish) {
        return (Asura_AsyncLoader::s_eState == ASURA_ASYNC_LOADING_COMPLETE);
    }
    return false;
} // pdbx: the closing brace's line entry is line 138
// pdbx: overlap: the first line entry of Asura_AsyncLoader::BlockUntilLoadIsComplete is line 143, but line 157 is the first free one








// match: 0x00F58900
void Asura_AsyncLoader::BlockUntilLoadIsComplete()
{
    while (!Asura_AsyncLoader::s_bLoadComplete) {
        Asura_Thread_System::DelayCurrentThread(0.00999999978f, true);
    }
    Asura_AsyncLoader::s_fLoadProgress = 1.0f;
    if (Asura_AsyncLoader::s_bAutoFinish) {
        Asura_AsyncLoader::Finish();
    }
} // pdbx: the closing brace's line entry is line 155
// pdbx: overlap: the first line entry of Asura_AsyncLoader::Update is line 159, but line 170 is the first free one




// match: 0x00F58990
void Asura_AsyncLoader::Update()
{
    // pdbx: partial lift (1 of 76 instructions unrecognised)
    Asura_Thread_System::DelayCurrentThread(0.00999999978f, true);
    if (Asura_AsyncLoader::s_bSupportInput) {
        Asura_Input::Update();
        Asura_ControlManager::Update();
    }
    switch (Asura_AsyncLoader::s_eState) {
    case ASURA_ASYNC_LOADING_INACTIVE:
        break;
    case ASURA_ASYNC_LOADING_ACTIVE:
        if (Asura_AsyncLoader::s_bLoadingScreenEnabled) {
            Asura_GUIMenu_System::Update();
        }
        if (Asura_AsyncLoader::s_bLoadComplete) {
            Asura_AsyncLoader::s_eState = ASURA_ASYNC_LOADING_WAITINGFORUSER;
            Asura_AsyncLoader::s_fLoadProgress = 1.0f;
        } else {
            if (!Asura_AsyncLoader::s_bLoadThreadRunning) {
                Asura_AsyncLoader::LoadAllFiles();
            }
            Asura_AsyncLoader::UpdateLoadProgress();
        }
        break;
    case ASURA_ASYNC_LOADING_WAITINGFORUSER:
        if (Asura_AsyncLoader::s_bLoadingScreenEnabled) {
            Asura_GUIMenu_System::Update();
        }
        if (Asura_AsyncLoader::s_bUserReadyToContinue) {
            if (Asura_AsyncLoader::s_bLoadingScreenEnabled) {
                Asura_GUIMenu_System::CloseMenuPage(Asura_AsyncLoader::s_uLoadingScreenMenuPage, false);
                Asura_AsyncLoader::s_eState = ASURA_ASYNC_LOADING_WAITINGFORMENU;
            } else {
                Asura_AsyncLoader::s_eState = ASURA_ASYNC_LOADING_COMPLETE;
            }
        }
        break;
    case ASURA_ASYNC_LOADING_WAITINGFORMENU:
        Asura_GUIMenu_System::Update();
        if (!Asura_GUIMenu_System::IsMenuPageClosingByID(Asura_AsyncLoader::s_uLoadingScreenMenuPage)) {
            Asura_AsyncLoader::s_eState = ASURA_ASYNC_LOADING_COMPLETE;
        }
        break;
    case ASURA_ASYNC_LOADING_COMPLETE:
        if (Asura_AsyncLoader::s_bAutoFinish) {
            Asura_AsyncLoader::Finish();
        } else if (Asura_AsyncLoader::s_bLoadingScreenEnabled) {
            Asura_GUIMenu_System::Update();
        }
        break;
    }
} // pdbx: the closing brace's line entry is line 259
// pdbx: overlap: the first line entry of Asura_AsyncLoader::Render is line 263, but line 261 is the first free one

















































// match: 0x00F58B80
void Asura_AsyncLoader::Render()
{
    Asura_Render::ClearScreen(0xFF000000);
    if (Asura_AsyncLoader::s_bLoadingScreenEnabled) {
        Asura_GUIMenu_System::Render();
    }
    const __int64 xElapsedTicks = Asura_Timers::GetElapsedTicks(g_xStartTick);
    const float fElapsedSecs = Asura_Timers::TicksToSeconds(xElapsedTicks);
    Asura_DebugText::AddTextBlock(10, 10, 0xFFFFFFFFu, 0, "loading time: %.02f secs", fElapsedSecs);
    Asura_DebugText::AddTextBlock(10, 11, 0xFFFFFFFFu, 0, "loading progress: %03.1f%%", GetLoadProgress() * 100.0f);
} // pdbx: the closing brace's line entry is line 277
// pdbx: overlap: the first line entry of Asura_AsyncLoader::SetLoadingScreen is line 281, but line 285 is the first free one





// match: 0x00F58CC0
bool Asura_AsyncLoader::SetLoadingScreen(const char *szFilename, const unsigned int uMenuHash, bool bSupportInput)
{
    ASURA_ASSERT(s_eState == ASURA_ASYNC_LOADING_INACTIVE, "Cannot change loading screen during loading");
    if (szFilename != NULL && *szFilename) {
        const unsigned int uNumMenusBeforeLoad = Asura_GUIMenu_System::GetCurrentMenuListCount();
        Asura_Resource_System::CreateResourceBank(0x51FFC4A8, szASURA_RESOURCE_BANK_NAME_LOADINGSCREEN, 5u);
        if (Asura_Texture_Management::LoadAsuraFileUsingResetGroup(szFilename, 5u)) {
            const unsigned int uNumMenusAfterLoad = Asura_GUIMenu_System::GetCurrentMenuListCount();
            const unsigned int uNumMenusLoaded = uNumMenusAfterLoad - uNumMenusBeforeLoad;
            Asura_AsyncLoader::s_xLoadedMenuPages.Clear();
            Asura_AsyncLoader::s_xLoadedMenuPages.Reserve(uNumMenusLoaded);
            for (unsigned int u = uNumMenusBeforeLoad; u < uNumMenusAfterLoad; ++u) {
                const Asura_GUIMenu_Menu_Page *pxMenuPage = Asura_GUIMenu_System::GetMenuPageByIndex(u);
                if (pxMenuPage != NULL) {
                    const unsigned int uLoadedMenu = pxMenuPage->GetNameHash();
                    Asura_AsyncLoader::s_xLoadedMenuPages.Insert(uLoadedMenu);
                }
            }
        } else {

















            ASURA_ASSERT(false, "Failed to load loading screen menu file");
            return false;
        }
    }
    if (uMenuHash != 0u) {
        const Asura_GUIMenu_Menu_Page *pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(uMenuHash);



        ASURA_ASSERT(pxMenuPage, "Could not get menu page for loading screen");
        if (pxMenuPage == NULL) {
            return false;
        }
        const bool bAllowBack = (pxMenuPage->GetMenuPageFlags() & 2) != 0;
        const bool bCloseOnBack = (pxMenuPage->GetMenuPageFlags() & 4) != 0;




        ASURA_ASSERT((bAllowBack == false), "Asura_AsyncLoader::SetLoadingScreen().  The Allow Back From This Menu flag needs to be unticked");
        ASURA_ASSERT((bCloseOnBack == false), "Asura_AsyncLoader::SetLoadingScreen().  The Close This Menu On Back flag needs to be unticked");
        if (Asura_GUIMenu_System::OpenMenuPage(uMenuHash, true, true)) {
            Asura_AsyncLoader::s_uLoadingScreenMenuPage = uMenuHash;
            Asura_AsyncLoader::s_bLoadingScreenEnabled = true;
            Asura_AsyncLoader::s_bSupportInput = bSupportInput;
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 348
// pdbx: overlap: the first line entry of Asura_AsyncLoader::Reset is line 351, but line 350 is the first free one



// match: 0x00F590F0
void Asura_AsyncLoader::Reset()
{
    Asura_AsyncLoader::s_eState = ASURA_ASYNC_LOADING_INACTIVE;
    for (unsigned int uItem = 0u; uItem < Asura_AsyncLoader::s_uLoadQueueLen; ++uItem) {
        if (s_axLoadQueue[uItem].bIsCallback) {
            s_axLoadQueue[uItem].xCallback.MakeNull();
        } else {
            s_axLoadQueue[uItem].xFileName.MakeBlank();
        }
    }
    Asura_AsyncLoader::s_uLoadQueueLen = 0u;
    Asura_AsyncLoader::s_fLoadProgress = 0.0f;
    Asura_AsyncLoader::s_fLastFileProgress = 0.0f;
    Asura_AsyncLoader::s_bAbort = false;
}
// pdbx: overlap: the first line entry of Asura_AsyncLoader::Abort is line 375, but line 372 is the first free one






// match: 0x00F591F0
// stop: relocation CRC mismatch (0x9795537C vs 0x4CD6AD50) on ASURA_ASSERT ucIgnore scope; 100% byte-identical (175 bytes)
void Asura_AsyncLoader::Abort()
{
    if (Asura_AsyncLoader::s_eState == ASURA_ASYNC_LOADING_ACTIVE) {
        __Asura_OutputToDebugger("Asura_AsyncLoader: Aborting load on request\n");
        Asura_AsyncLoader::s_bAbort = true;
        if (!Asura_ChunkLoading_System::IsTerminatingLoading()) {
            Asura_ChunkLoading_System::TerminateLoading();
        }
    } else






        ASURA_ASSERT(false, "Trying to abort a load, while not loading!");

} // pdbx: the closing brace's line entry is line 391
// pdbx: overlap: the first line entry of Asura_AsyncLoader::AddFile is line 395, but line 400 is the first free one
// match: 0x00F59360
void Asura_AsyncLoader::AddFile(const char *szFilename)
{
    ASURA_ASSERT(s_eState == ASURA_ASYNC_LOADING_INACTIVE, "Cannot add item to load queue during loading");
    ASURA_ASSERT(szFilename && *szFilename, "No filename specified");
    ASURA_ASSERT(!s_uLoadQueueLen || !s_axLoadQueue[s_uLoadQueueLen - 1].bCompletedSuccessfully, "Failed to reset before adding more items to load queue");
    ASURA_ASSERT(s_axLoadQueue[s_uLoadQueueLen].xFileName.IsBlank() && s_axLoadQueue[s_uLoadQueueLen].xCallback.IsNull(), "Queue item wasn't reset correctly");
    s_axLoadQueue[s_uLoadQueueLen].bIsCallback = false;
    s_axLoadQueue[s_uLoadQueueLen].bCompletedSuccessfully = false;
    s_axLoadQueue[s_uLoadQueueLen].xFileName = szFilename;
    Asura_AsyncLoader::s_uLoadQueueLen = Asura_AsyncLoader::s_uLoadQueueLen + 1;
} // pdbx: the closing brace's line entry is line 405
// pdbx: overlap: the first line entry of Asura_AsyncLoader::AddCallback is line 409, but line 415 is the first free one

// match: 0x00F595F0
void Asura_AsyncLoader::AddCallback(const Asura_Callback_Base<void> &xCallback)
{
    ASURA_ASSERT(s_eState == ASURA_ASYNC_LOADING_INACTIVE, "Cannot add item to load queue during loading");
    ASURA_ASSERT(!s_uLoadQueueLen || !s_axLoadQueue[s_uLoadQueueLen - 1].bCompletedSuccessfully, "Failed to reset before adding more items to load queue");
    ASURA_ASSERT(s_axLoadQueue[s_uLoadQueueLen].xFileName.IsBlank() && s_axLoadQueue[s_uLoadQueueLen].xCallback.IsNull(), "Queue item wasn't reset correctly");
    s_axLoadQueue[s_uLoadQueueLen].bIsCallback = true;
    s_axLoadQueue[s_uLoadQueueLen].bCompletedSuccessfully = false;
    s_axLoadQueue[s_uLoadQueueLen].xCallback.SetCallback(&xCallback);
    Asura_AsyncLoader::s_uLoadQueueLen = Asura_AsyncLoader::s_uLoadQueueLen + 1;
} // pdbx: the closing brace's line entry is line 418
// pdbx: overlap: the first line entry of Asura_AsyncLoader::BeginLoad is line 422, but line 429 is the first free one

// match: 0x00F59810
void Asura_AsyncLoader::BeginLoad(const unsigned int uResourceBankHash, const char *szResourceBankName, const unsigned int uTextureResetGroup)
{
    // pdbx: partial lift (1 of 55 instructions unrecognised)
    static unsigned char ucIgnore;
    if (Asura_Resource_System::HasResourceBank(uResourceBankHash)) {
        Asura_Resource_System::SetCurrentResourceBank(uResourceBankHash);
        Asura_Texture_Management::SetTextureResetGroup(uTextureResetGroup);
    } else {
        Asura_Resource_System::CreateResourceBank(uResourceBankHash, szResourceBankName, uTextureResetGroup);
    }





    ASURA_ASSERT(s_eState == ASURA_ASYNC_LOADING_INACTIVE, "Already loading");
    Asura_AsyncLoader::s_eState = ASURA_ASYNC_LOADING_ACTIVE;
    Asura_AsyncLoader::s_fLastFileProgress = 0.0f;
    Asura_AsyncLoader::s_bLoadComplete = false;
    if (Asura_AsyncLoader::s_pxLoadThreadSemaphore != NULL) {
        Asura_AsyncLoader::s_pxLoadThreadSemaphore->Signal();
    }
    g_xStartTick = Asura_Timers::GetCurTicks();
    // unrec +0x00EB: mov dword ptr [0x1ba6304], edx
} // pdbx: the closing brace's line entry is line 448
// pdbx: overlap: the first line entry of Asura_AsyncLoader::GetQueueItemCompletedSuccessfullyByIndex is line 451, but line 452 is the first free one


// match: 0x00F59A80
bool Asura_AsyncLoader::GetQueueItemCompletedSuccessfullyByIndex(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex >= uASURA_ASYNCLOADER_MAX_QUEUE_LEN, "Attempted to access index outside of array.");
    if (uIndex < uASURA_ASYNCLOADER_MAX_QUEUE_LEN) {
        return s_axLoadQueue[uIndex].bCompletedSuccessfully;
    }
    return false;
} // pdbx: the closing brace's line entry is line 458
// pdbx: overlap: the first line entry of Asura_AsyncLoader::GetFileLoadedSuccessfullyByName is line 461, but line 465 is the first free one
// match: 0x00F59B40
bool Asura_AsyncLoader::GetFileLoadedSuccessfullyByName(const char *szFileName)
{
    for (unsigned int uItem = 0u; uItem < Asura_AsyncLoader::s_uLoadQueueLen; ++uItem) {
        if (!s_axLoadQueue[uItem].bIsCallback && !s_axLoadQueue[uItem].xFileName.Compare(szFileName, true)) {
            return s_axLoadQueue[uItem].bCompletedSuccessfully;
        }
    }



    ASURA_ASSERT(false, "Attempting to check load success on file that wasnt attempted to be loaded.");
    return false;
} // pdbx: the closing brace's line entry is line 472
// pdbx: overlap: the first line entry of Asura_AsyncLoader::Finish is line 475, but line 486 is the first free one
// match: 0x00F59C60
void Asura_AsyncLoader::Finish()
{
    Asura_AsyncLoader::s_eState = ASURA_ASYNC_LOADING_INACTIVE;
    Asura_AsyncLoader::DestroyLoadingScreen();
} // pdbx: the closing brace's line entry is line 479
// pdbx: overlap: the first line entry of Asura_AsyncLoader::DestroyLoadingScreen is line 483, but line 494 is the first free one
// match: 0x00F59CC0
void Asura_AsyncLoader::DestroyLoadingScreen()
{
    if (Asura_AsyncLoader::s_uLoadingScreenMenuPage != 0u) {
        Asura_Render::BeginFrame();
        Asura_Render::ClearScreen(0xFF000000);
        Asura_Render::EndFrame();
        Asura_Render::BeginFrame();
        Asura_Render::ClearScreen(0xFF000000);
        Asura_Render::EndFrame();
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIterator = Asura_AsyncLoader::s_xLoadedMenuPages.GetBegin();
        for (; xIterator.IsIterating(); xIterator.Next()) {
            const unsigned int uMenuHash = xIterator.GetData();
            Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::GetMenuPageByID(uMenuHash);
            if (pxPage != NULL) {
                Asura_GUIMenu_System::CloseMenuPage(uMenuHash, true);
                Asura_GUIMenu_System::RemoveMenuPageFromRenderUpdateList(pxPage, false);
                Asura_GUIMenu_System::DestroyMenuPage(pxPage, false);
                Asura_GUIMenu_System::CleanUpRenderUpdateList();
            }
        }
        Asura_AsyncLoader::s_xLoadedMenuPages.Release();
        Asura_AsyncLoader::s_uLoadingScreenMenuPage = 0u;
        Asura_Resource_System::DestroyResourceBank(0x51FFC4A8);
    }
    Asura_AsyncLoader::s_bLoadingScreenEnabled = false;
    Asura_AsyncLoader::s_bSupportInput = false;
} // pdbx: the closing brace's line entry is line 519
// pdbx: overlap: the first line entry of Asura_AsyncLoader::LoadingThread is line 523, but line 527 is the first free one











// match: 0x00F59E60
void Asura_AsyncLoader::LoadingThread(const void *pvParam)
{
    while (Asura_AsyncLoader::s_bLoadThreadRunning) {
        if (Asura_AsyncLoader::s_pxLoadThreadSemaphore != NULL) {
            Asura_AsyncLoader::s_pxLoadThreadSemaphore->Wait();
        }
        if (!Asura_AsyncLoader::s_bLoadThreadRunning) {
            break;
        }
        Asura_AsyncLoader::LoadAllFiles();
    }
} // pdbx: the closing brace's line entry is line 538
// pdbx: overlap: the first line entry of Asura_AsyncLoader::LoadAllFiles is line 541, but line 544 is the first free one



// match: 0x00F59EE0
// stop: relocation CRC mismatch (0xF3C70E79 vs 0xC8726185) on ASURA_ASSERT/ASURA_ASSERTF ucIgnore scopes; 100% byte-identical (1352 bytes)
void Asura_AsyncLoader::LoadAllFiles()
{
    ASURA_ASSERT(!s_bLoadComplete, "Load already completed?");
    unsigned int auFileSizes[20];
    unsigned int uTotalFileSize = 0u;
    if (Asura_AsyncLoader::s_bLoadProgressWillBeRequired) {
        for (unsigned int uItem = 0u; uItem < Asura_AsyncLoader::s_uLoadQueueLen; ++uItem) {
            if (s_axLoadQueue[uItem].bIsCallback) {
                auFileSizes[uItem] = 0u;
            } else {







                ASURA_ASSERT(!s_axLoadQueue[uItem].xFileName.IsBlank(), "Missing filename");
                unsigned int uFileSize = Asura_FileAccess::GetFileSize(s_axLoadQueue[uItem].xFileName.GetString());
                ASURA_ASSERTF(uFileSize > 0, "File %s has zero size (missing?)", s_axLoadQueue[uItem].xFileName.GetString());
                auFileSizes[uItem] = uFileSize;
                uTotalFileSize += uFileSize;
            }
        }
    }
    __Asura_OutputToDebugger("Asura_AsyncLoader: Started processing queue @ %.4f\n", Asura_Timers::GetLocalUnscaledTime());
    const float fTotalFileSize = static_cast<float>(uTotalFileSize);
    unsigned int uBytesLoaded = 0u;
    Asura_AsyncLoader::s_fLastFileProgress = 0.0f;
    for (unsigned int uItem = 0u; uItem < Asura_AsyncLoader::s_uLoadQueueLen; ++uItem) {
        bool bSuccess = false;
        if (s_axLoadQueue[uItem].bIsCallback) {
            __Asura_OutputToDebugger("Asura_AsyncLoader: [item %u] Executing callback...\n", uItem);
            s_axLoadQueue[uItem].xCallback.Execute();
            bSuccess = true;
        } else {
            const char *szFilename = s_axLoadQueue[uItem].xFileName.GetString();
            __Asura_OutputToDebugger("Asura_AsyncLoader: [item %u] Loading file '%s'...\n", uItem, szFilename);
            const int iFileHandle = Asura_FileAccess::Open(szFilename, false, false);
            if (iFileHandle != -1) {
                if (Asura_AsyncLoader::s_bLoadProgressWillBeRequired) {
                    if (Asura_AsyncLoader::s_pxProgressMutex != NULL) {
                        Asura_AsyncLoader::s_pxProgressMutex->Lock();
                    }
                    Asura_AsyncLoader::s_iCurrentFileHandle = iFileHandle;
                    Asura_AsyncLoader::s_fCurrentFileFraction = static_cast<float>(auFileSizes[uItem]) / fTotalFileSize;
                    if (Asura_AsyncLoader::s_pxProgressMutex != NULL) {
                        Asura_AsyncLoader::s_pxProgressMutex->Unlock();
                    }
                }
                bSuccess = Asura_ChunkLoading_System::LoadAsuraFile(iFileHandle);
                if (Asura_AsyncLoader::s_bLoadProgressWillBeRequired) {
                    if (Asura_AsyncLoader::s_pxProgressMutex != NULL) {
                        Asura_AsyncLoader::s_pxProgressMutex->Lock();
                    }
                    Asura_AsyncLoader::s_iCurrentFileHandle = -1;
                    uBytesLoaded += auFileSizes[uItem];
                    Asura_AsyncLoader::s_fLastFileProgress = static_cast<float>(uBytesLoaded) / fTotalFileSize;
                    if (Asura_AsyncLoader::s_pxProgressMutex != NULL) {
                        Asura_AsyncLoader::s_pxProgressMutex->Unlock();
                    }
                }
                Asura_FileAccess::Close(iFileHandle, NULL, false);
            }
            if (!bSuccess) {
                __Asura_OutputToDebugger("Asura_AsyncLoader: ERROR: Couldn't load file %s\n", szFilename);


















































                ASURA_ASSERTF(false, "Couldn't load file %s", szFilename);
            }
        }
        if (Asura_AsyncLoader::s_bAbort) {
            __Asura_OutputToDebugger("Asura_AsyncLoader: ERROR: load aborted during item %u\n", uItem);
            break;
        }
        s_axLoadQueue[uItem].bCompletedSuccessfully = bSuccess;
    }
    __Asura_OutputToDebugger("Asura_AsyncLoader: Finished processing queue @ %.4f\n", Asura_Timers::GetLocalUnscaledTime());
    Asura_AsyncLoader::s_bLoadComplete = true;
} // pdbx: the closing brace's line entry is line 672
// pdbx: overlap: the first line entry of Asura_AsyncLoader::UpdateLoadProgress is line 675, but line 679 is the first free one




// match: 0x00F5A5D0
void Asura_AsyncLoader::UpdateLoadProgress()
{
    if (Asura_AsyncLoader::s_bLoadProgressWillBeRequired) {
        if (Asura_AsyncLoader::s_pxProgressMutex != NULL) {
            Asura_AsyncLoader::s_pxProgressMutex->Lock();
        }
        Asura_AsyncLoader::s_fLoadProgress = Asura_AsyncLoader::s_fLastFileProgress;
        if (Asura_AsyncLoader::s_iCurrentFileHandle != -1) {
            unsigned int uBytesLoaded = Asura_FileAccess::GetFilePosition(Asura_AsyncLoader::s_iCurrentFileHandle);
            unsigned int uFileSize = Asura_FileAccess::GetDecompressedFileSize(Asura_AsyncLoader::s_iCurrentFileHandle);
            const float fFileProgress = static_cast<float>(uBytesLoaded) / static_cast<float>(uFileSize);
            Asura_AsyncLoader::s_fLoadProgress += fFileProgress * Asura_AsyncLoader::s_fCurrentFileFraction;
        }
        if (Asura_AsyncLoader::s_pxProgressMutex != NULL) {
            Asura_AsyncLoader::s_pxProgressMutex->Unlock();
        }
    } else {
        Asura_AsyncLoader::s_fLoadProgress = 0.0f;
    }
} // pdbx: the closing brace's line entry is line 703
// pdbx: overlap: the first line entry of Asura_AsyncLoader::ConsoleCmd_SetReadyToContinue is line 708, but line 705 is the first free one











// match: 0x00F5A720
bool Asura_AsyncLoader::ConsoleCmd_SetReadyToContinue(bool bReady, bool bHelp, bool bInterrogate)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Sets the value of the 'ready to continue' variable at the end of the loading process.");
    } else if (bInterrogate) {
        Asura_CommandConsole::Printf(L"UserReadyToContinue: %ls", Asura_AsyncLoader::s_bUserReadyToContinue ? L"TRUE" : L"FALSE");
    } else {
        Asura_AsyncLoader::SetUserReadyToContinue(bReady);
    }
    return true;
}

// pdbx: globals the PDB places in Asura_AsyncLoader.obj (their lines are not recorded):
//   0x01A2E260  const char *szASURA_RESOURCE_BANK_NAME_COMMON;
//   0x01A2E264  const char *szASURA_RESOURCE_BANK_NAME_FRONTEND;
//   0x01A2E268  const char *szASURA_RESOURCE_BANK_NAME_INGAME;
//   0x01A2E26C  const char *szASURA_RESOURCE_BANK_NAME_LOADINGSCREEN;
//   0x01A2E270  int Asura_AsyncLoader::s_iCurrentFileHandle;
//   0x01A2E274  bool Asura_AsyncLoader::s_bAutoFinish;
//   0x01A2E275  bool Asura_AsyncLoader::s_bUserReadyToContinue;
//   0x01A2E276  bool Asura_AsyncLoader::s_bLoadProgressWillBeRequired;
//   0x01BA6300  __int64 g_xStartTick;
//   0x01BA6308  Asura_AsyncLoader::ASURA_ASYNC_LOADING_STATE Asura_AsyncLoader::s_eState;
//   0x01BA630C  unsigned int Asura_AsyncLoader::s_uLoadingScreenMenuPage;
//   0x01BA6310  bool Asura_AsyncLoader::s_bLoadingScreenEnabled;
//   0x01BA6311  bool Asura_AsyncLoader::s_bSupportInput;
//   0x01BA6312  bool Asura_AsyncLoader::s_bLoadThreadRunning;
//   0x01BA6313  bool Asura_AsyncLoader::s_bAbort;
//   0x01BA6314  unsigned int Asura_AsyncLoader::s_uLoadQueueLen;
//   0x01BA6318  Asura_Semaphore *Asura_AsyncLoader::s_pxLoadThreadSemaphore;
//   0x01BA631C  float Asura_AsyncLoader::s_fLastFileProgress;
//   0x01BA6320  float Asura_AsyncLoader::s_fCurrentFileFraction;
//   0x01BA6324  float Asura_AsyncLoader::s_fLoadProgress;
//   0x01BA6328  Asura_Mutex *Asura_AsyncLoader::s_pxProgressMutex;
//   0x01BA632C  bool Asura_AsyncLoader::s_bLoadComplete;
//   0x01BA632D  bool Asura_AsyncLoader::s_bMultithreadingDisabled;

// pdbx: functions the PDB places in Asura_AsyncLoader.obj whose lines are in other files (or that have none):
//   0x00F592D0  Asura_ChunkLoading_System::TerminateLoading  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_loaders.h:387
//   0x00F59320  Asura_ChunkLoading_System::IsTerminatingLoading  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_loaders.h:388
//   0x00F5AC00  Asura_Callback_Wrapper<void>::Asura_Callback_Wrapper<void>  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:162
//   0x00F5A820  Asura_Callback_Wrapper<void>::IsNull  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:222
//   0x00F5A8C0  Asura_StringBuffer<256>::IsBlank  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:248
//   0x00F5A910  Asura_StringBuffer<256>::MakeBlank  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:259
//   0x00F5A950  Asura_StringBuffer<256>::operator=  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:295
//   0x00F5A9D0  Asura_StringBuffer<256>::Compare  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:448
//   0x00F59960  Asura_Resource_System::SetCurrentResourceBank  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resource_system.h:77
//   0x00F59A20  Asura_Resource_System::HasResourceBank  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resource_system.h:94
//   0x00F5A7E0  Asura_AsyncLoader::SetUserReadyToContinue  c:\sourcecode\asura_root\asura\independent\fileaccess\asura_asyncloader.h:86
//   0x00F58C80  Asura_AsyncLoader::GetLoadProgress  c:\sourcecode\asura_root\asura\independent\fileaccess\asura_asyncloader.h:103
//   0x00F5A580  Asura_FileAccess::GetFileSize  c:\sourcecode\asura_root\asura\independent\fileaccess\asura_fileaccess.h:112
//   0x00F59070  Asura_GUIMenu_Root::GetNameHash  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:673
//   0x00F590B0  Asura_GUIMenu_System::GetCurrentMenuListCount  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:283
//   0x00F5AAB0  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F5AB20  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00F58820  Asura_Mutex::`scalar deleting destructor'  (no line entries)
//   0x00F5AB90  Asura_AsyncLoader::LoadQueueItem::LoadQueueItem  (no line entries)
//   0x00F5AC50  Asura_AsyncLoader::LoadQueueItem::~LoadQueueItem  (no line entries)
//   0x018FEF90  `dynamic atexit destructor for 'Asura_AsyncLoader::s_xLoadedMenuPages''  (no line entries)
//   0x018FEFE0  `dynamic atexit destructor for 'Asura_AsyncLoader::s_axLoadQueue''  (no line entries)