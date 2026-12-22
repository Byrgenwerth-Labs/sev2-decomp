#pragma once

#include "Core/Asura_Callback.h"
#include "Core/Asura_StringBuffer.h"

template <typename T> class Asura_Collection_Vector;
class Asura_Mutex;
class Asura_Semaphore;

// pdbx: 0x24748, 1 bytes
class Asura_AsyncLoader {
public:
    enum ASURA_ASYNC_LOADING_STATE {
        ASURA_ASYNC_LOADING_INACTIVE = 0,
        ASURA_ASYNC_LOADING_ACTIVE = 1,
        ASURA_ASYNC_LOADING_COMPLETE = 2,
        ASURA_ASYNC_LOADING_WAITINGFORUSER = 3,
        ASURA_ASYNC_LOADING_WAITINGFORMENU = 4,
    };
    struct LoadQueueItem {
        /* 0x0000 */ Asura_StringBuffer<256> xFileName;
        /* 0x0100 */ Asura_Callback_Wrapper<void> xCallback;
        /* 0x0104 */ bool bIsCallback;
        /* 0x0105 */ bool bCompletedSuccessfully;
    };
    static void DisableMultithreading();
    static void Initialise(bool bSingleThreaded);
    static void Shutdown();
    static void Update();
    static void Render();
    static bool SetLoadingScreen(const char *szFilename, const unsigned int uMenuHash, bool bSupportInput);
    static void SetLoadingScreenEnabled(bool bEnabled);
    static bool IsLoadingScreenEnabled();
    // match: 0x00F5A7E0
    static void SetUserReadyToContinue(bool bReady) { s_bUserReadyToContinue = bReady; }
    static void SetLoadProgressWillBeRequired(bool bWillBeRequired);
    static void Reset();
    static void AddFile(const char *szFilename);
    static void AddCallback(const Asura_Callback_Base<void> &xCallback);
    static void BeginLoad(const unsigned int uResourceBankHash, const char *szResourceBankName, const unsigned int uTextureResetGroup);
    static bool IsInactive();
    static bool IsComplete();
    static bool IsLoading();
    static void BlockUntilLoadIsComplete();
    static void Abort();
    static bool IsAborting();
    static void ClearAbortFlag();
    // match: 0x00F58C80
    static float GetLoadProgress() { return s_fLoadProgress; }
    static bool GetQueueItemCompletedSuccessfullyByIndex(unsigned int uIndex);
    static bool GetFileLoadedSuccessfullyByName(const char *szFileName);
    static void SetAutoFinish(bool bSet);
    static void Finish();
    static bool ConsoleCmd_SetReadyToContinue(bool bReady, bool bHelp, bool bInterrogate);
    typedef Asura_Collection_Vector<unsigned int> MenuPageCollection;
private:
    static void LoadAllFiles();
    static void UpdateLoadProgress();
    static void LoadingThread(const void *pvParam);
    static void DestroyLoadingScreen();
    static Asura_AsyncLoader::ASURA_ASYNC_LOADING_STATE s_eState;
    static Asura_Collection_Vector<unsigned int> s_xLoadedMenuPages;
    static unsigned int s_uLoadingScreenMenuPage;
    static bool s_bLoadingScreenEnabled;
    static bool s_bSupportInput;
public:
private:
    static Asura_AsyncLoader::LoadQueueItem s_axLoadQueue[20];
    static unsigned int s_uLoadQueueLen;
    static bool s_bLoadThreadRunning;
    static Asura_Semaphore *s_pxLoadThreadSemaphore;
    static int s_iCurrentFileHandle;
    static float s_fLastFileProgress;
    static float s_fCurrentFileFraction;
    static float s_fLoadProgress;
    static Asura_Mutex *s_pxProgressMutex;
    static bool s_bAbort;
    static bool s_bAutoFinish;
    static bool s_bLoadComplete;
    static bool s_bUserReadyToContinue;
    static bool s_bLoadProgressWillBeRequired;
    static bool s_bMultithreadingDisabled;
};
inline void Asura_AsyncLoader::SetLoadingScreenEnabled(bool bEnabled) { Asura_AsyncLoader::s_bLoadingScreenEnabled = bEnabled; } // match: 0x014E86C0
inline bool Asura_AsyncLoader::IsLoadingScreenEnabled() { return Asura_AsyncLoader::s_bLoadingScreenEnabled; } // match: 0x014E8700
// match: 0x014E8740
inline void Asura_AsyncLoader::SetLoadProgressWillBeRequired(bool bWillBeRequired) { Asura_AsyncLoader::s_bLoadProgressWillBeRequired = bWillBeRequired; }
static const char *szASURA_RESOURCE_BANK_NAME_COMMON = "Common";
static const char *szASURA_RESOURCE_BANK_NAME_FRONTEND = "Frontend";
static const char *szASURA_RESOURCE_BANK_NAME_INGAME = "InGame";
static const char *szASURA_RESOURCE_BANK_NAME_LOADINGSCREEN = "LoadingScreen";

// match: 0x014E8A70
inline bool Asura_AsyncLoader::IsInactive() { return Asura_AsyncLoader::s_eState == ASURA_ASYNC_LOADING_INACTIVE; }
// match: 0x014E6B40
inline bool Asura_AsyncLoader::IsLoading() { return Asura_AsyncLoader::s_eState == ASURA_ASYNC_LOADING_ACTIVE; }

// match: 0x014F13B0
inline bool Asura_AsyncLoader::IsAborting() { return Asura_AsyncLoader::s_bAbort; }
// match: 0x014F13F0
inline void Asura_AsyncLoader::ClearAbortFlag() { Asura_AsyncLoader::s_bAbort = false; }
const unsigned int uASURA_RESOURCE_BANK_HASH_COMMON = 0xAF3F29EB; // guess: placement: this header is the only one all users of the four hashes read
const unsigned int uASURA_RESOURCE_BANK_HASH_FRONTEND = 0xB5EC8E12;
const unsigned int uASURA_RESOURCE_BANK_HASH_INGAME = 0xB96B3E97;
const unsigned int uASURA_RESOURCE_BANK_HASH_LOADINGSCREEN = 0x51FFC4A8;
const unsigned int uASURA_TEXTURE_RESETTABLE_GROUP_COMMON = 1;
const unsigned int uASURA_TEXTURE_RESETTABLE_GROUP_FRONTEND = 3;
const unsigned int uASURA_TEXTURE_RESETTABLE_GROUP_INGAME = 3;
const unsigned int uASURA_TEXTURE_RESETTABLE_GROUP_LOADINGSCREEN = 5;
// match: 0x014E8780
inline void Asura_AsyncLoader::SetAutoFinish(bool bSet) { Asura_AsyncLoader::s_bAutoFinish = bSet; }
