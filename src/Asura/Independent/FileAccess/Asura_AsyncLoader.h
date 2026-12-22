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
inline void Asura_AsyncLoader::SetLoadingScreenEnabled(bool bEnabled) { Asura_AsyncLoader::s_bLoadingScreenEnabled = bEnabled; }
inline bool Asura_AsyncLoader::IsLoadingScreenEnabled() { return Asura_AsyncLoader::s_bLoadingScreenEnabled; }
// match: 0x014E8740
inline void Asura_AsyncLoader::SetLoadProgressWillBeRequired(bool bWillBeRequired) { Asura_AsyncLoader::s_bLoadProgressWillBeRequired = bWillBeRequired; }





// match: 0x014E8A70
inline bool Asura_AsyncLoader::IsInactive() { return Asura_AsyncLoader::s_eState == ASURA_ASYNC_LOADING_INACTIVE; }
// match: 0x014E6B40
inline bool Asura_AsyncLoader::IsLoading() { return Asura_AsyncLoader::s_eState == ASURA_ASYNC_LOADING_ACTIVE; }

// match: 0x014F13B0
inline bool Asura_AsyncLoader::IsAborting() { return Asura_AsyncLoader::s_bAbort; }
// match: 0x014F13F0
inline void Asura_AsyncLoader::ClearAbortFlag() { Asura_AsyncLoader::s_bAbort = false; }








// match: 0x014E8780
inline void Asura_AsyncLoader::SetAutoFinish(bool bSet) { Asura_AsyncLoader::s_bAutoFinish = bSet; }
