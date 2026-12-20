#pragma once

#include "Core/Asura_ClassFactory.h"

class Asura_Leaderboard;
class Asura_Leaderboard_Row;

// guess: ASURA_LB_DATAFORMAT: read by 8 modules; narrowest common header (8 readers)
// pdbx: 0xF212, 4 bytes
enum ASURA_LB_DATAFORMAT {
    ASURA_LB_DATAFORMAT_UINT = 0,
    ASURA_LB_DATAFORMAT_FLOAT = 1,
};

// pdbx: 0xF223, 4 bytes, vtable 0x01988D5C
// vtable: 0x01988D5C
class Asura_Leaderboard_System {
public:
    typedef Asura_AbstractClassFactory<Asura_Leaderboard_System> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x010935B0
    virtual Asura_Leaderboard_System *Duplicate() const {
        Asura_Leaderboard_System *pxNewClass;
        if (GetClassFactory().Create(*this, pxNewClass, true)) {
            return pxNewClass;
        } else {
            return NULL;
        }
    } // vtable +0x04
    // match: 0x01093670
    static Asura_AbstractClassFactory<Asura_Leaderboard_System> &GetClassFactory() {
        static Asura_AbstractClassFactory<Asura_Leaderboard_System> xClassFactory;
        return xClassFactory;
    }
    virtual ~Asura_Leaderboard_System(); // vtable +0x08
    static void AddConsoleCmdsAndVars();
    static bool Initialise(bool bHelp);
    static bool Update(bool bHelp);
    static bool Shutdown(bool bHelp);
    // match: 0x01093F80
    static bool IsInitialised() { return s_ppxLeaderboards != NULL; }
    static Asura_Leaderboard *GetCurrentLeaderboard();
    // match: 0x010941C0
    static unsigned int GetCurrentLeaderboardIndex() { return s_uCurrentLeaderboard; }
    // match: 0x01094200
    static bool GetFriendsOnly() { return s_bFriendsOnly; }
    static bool ConsoleCmd_GetNumEntries(bool bHelp);
    static bool ConsoleCmd_IsDataPending(bool bHelp);
    static bool ConsoleCmd_ResetErrorFlag(bool bHelp);
    static bool SetCurrentLeaderboard(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ToggleFriendsOnly(bool bHelp);
    static bool ConsoleCmd_PageUp(bool bHelp);
    static bool ConsoleCmd_PageDown(bool bHelp);
    static bool ConsoleCmd_IsOnFirstPage(bool bHelp);
    static bool ConsoleCmd_IsOnLastPage(bool bHelp);
    static bool ConsoleCmd_FindLoggedInUser(bool bHelp);
    static bool ConsoleCmd_GotoTop(bool bHelp);
    static bool ConsoleCmd_GetRank(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_GetName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    template <typename T>
    static bool ConsoleCmd_GetCol(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_DoPlayerListAction(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_LoggedInUserVisibility(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static unsigned int Project_GetNumLeaderboards();
    static unsigned int Project_GetNumLeaderboardColumns(unsigned int uLeaderboard);
    static bool Project_ShouldWriteLeaderboard(unsigned int uLeaderboard);
    static unsigned int Project_GetRowsPerPage();
    static ASURA_LB_DATAFORMAT Project_GetDataFormat(unsigned int uLeaderboard, unsigned int uColumn);
    static const char *Project_GetDataFormatString(unsigned int uLeaderboard, unsigned int uColumn);
    static bool Project_PrintColumnToConsole(unsigned int uLeaderboard, unsigned int uColumn, float fData);
protected:
    Asura_Leaderboard_System();
    virtual void API_Initialise() = 0; // vtable +0x0C
    virtual void API_Shutdown() = 0; // vtable +0x10
    virtual Asura_Leaderboard *API_AllocateLeaderboard(unsigned int, bool) = 0; // vtable +0x14
    virtual void API_DoPlayerListAction(const unsigned int) = 0; // vtable +0x18
    static void PrintColumnToConsole(unsigned int uRow, unsigned int uColumn);
    static void UpdateDebugOutput();
    static unsigned int s_uCurrentLeaderboard;
    static Asura_Leaderboard **s_ppxLeaderboards;
    static Asura_Leaderboard **s_ppxFriendsLeaderboards;
    static Asura_Leaderboard *s_pxLeaderboard;
    static bool s_bError;
    static bool s_bFriendsOnly;
    static bool s_bShowDebugOutput;
    static Asura_Leaderboard_System *s_pxInstance;
};

// match: 0x017BCCE0
inline Asura_Leaderboard *Asura_Leaderboard_System::GetCurrentLeaderboard() { return s_pxLeaderboard; }

// pdbx: 0xF275, 4 bytes, vtable 0x01989AEC
// vtable: 0x01989AEC
class Asura_Leaderboard_PreGameReader {
public:
    typedef Asura_AbstractClassFactory<Asura_Leaderboard_PreGameReader> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x01095260
    virtual Asura_Leaderboard_PreGameReader *Duplicate() const {
        Asura_Leaderboard_PreGameReader *pxNewClass;
        if (GetClassFactory().Create(*this, pxNewClass, true)) {
            return pxNewClass;
        } else {
            return NULL;
        }
    } // vtable +0x04
    // match: 0x01095320
    static Asura_AbstractClassFactory<Asura_Leaderboard_PreGameReader> &GetClassFactory() {
        static Asura_AbstractClassFactory<Asura_Leaderboard_PreGameReader> xClassFactory;
        return xClassFactory;
    }
    virtual ~Asura_Leaderboard_PreGameReader(); // vtable +0x08
    static bool IsReady();
    static void FetchCurrentUser();
    static unsigned int GetUserUintStat(unsigned int uLeaderboard, unsigned int uColumn);
    static float GetUserFloatStat(unsigned int uLeaderboard, unsigned int uColumn);
    static void SetStatsReadyCallback(void (__cdecl *)());
    static void OnStatsReady();
protected:
    Asura_Leaderboard_PreGameReader();
    virtual bool API_IsReady() = 0; // vtable +0x0C
    virtual void API_FetchCurrentUser() = 0; // vtable +0x10
    virtual unsigned int API_GetUserUintStat(unsigned int, unsigned int) = 0; // vtable +0x14
    virtual float API_GetUserFloatStat(unsigned int, unsigned int) = 0; // vtable +0x18
    static void (__cdecl *s_pfnStatsReadyCallback)();
    static Asura_Leaderboard_PreGameReader *s_pxInstance;
};

// pdbx: 0xF258, 56 bytes, vtable 0x01989B2C
// vtable: 0x01989B2C
class Asura_Leaderboard {
public:
    Asura_Leaderboard(unsigned int uLeaderboardIndex, bool bFriendsOnly);
    virtual ~Asura_Leaderboard(); // vtable +0x00
    void Update();
    // match: 0x010940B0
    bool HasErrorOccurred() const { return m_bError; }
    // match: 0x01094750
    void ResetErrorFlag() { m_bError = false; }
    // match: 0x01094650
    bool IsCurrentPagePending() const { return !m_bDataValid; }
    unsigned int GetNumAvailableRowsInPage() const;
    // match: 0x01094550
    unsigned int GetTotalEntries() const { return m_uTotalEntries; }
    // match: 0x01095000
    unsigned int GetViewPosition() const { return m_uFirstRow + m_uViewOffset; }
    void SetViewPosition(unsigned int uPos, unsigned int uSuggestedPreFetch);
    void PageUp();
    void PageDown();
    bool IsOnFirstPage();
    bool IsOnLastPage();
    void FindLoggedInUser();
    unsigned int GetLoggedInUser();
    const wchar_t *GetName(unsigned int uRowOffset) const;
    unsigned int GetRank(unsigned int uRowOffset) const;
    float GetData(unsigned int uRowOffset, unsigned int uColumn) const;
    void UpdateDebugOutput();
    unsigned int GetNumRowsInMemory() const;
    unsigned int GetViewOffset() const;
    const void *GetPlatformPerUserData() const;
    // match: 0x01093FC0
    void PostCreate() { API_Initialise(); }
    // match: 0x01094470
    void PreDestruction() { API_Shutdown(); }
protected:
    bool UpdateFetch();
    void SetData(unsigned int uRow, unsigned int uColumn, float fData);
    void SetASCIINameAndRank(unsigned int uRow, const char *szName, unsigned int uRank);
    void SetUCS2NameAndRank(unsigned int uRow, const wchar_t *wszName, unsigned int uRank);
    void SetUTF8NameAndRank(unsigned int uRow, const char *szName, unsigned int uRank);
    void SortData();
    virtual void API_Initialise() = 0; // vtable +0x04
    virtual void API_Shutdown() = 0; // vtable +0x08
    virtual bool API_Update() = 0; // vtable +0x0C
    virtual bool API_FetchData() = 0; // vtable +0x10
    /* 0x0004 */ const bool m_bFriendsOnly;
    /* 0x0008 */ const unsigned int m_uLeaderboardIndex;
    /* 0x000C */ unsigned int m_uNumColumns;
    /* 0x0010 */ Asura_Leaderboard_Row *m_pxData;
    /* 0x0014 */ unsigned int m_uNumRows;
    /* 0x0018 */ unsigned int m_uFirstRow;
    /* 0x001C */ unsigned int m_uViewOffset;
    /* 0x0020 */ unsigned int m_uTotalEntries;
    /* 0x0024 */ bool m_bDataValid;
    /* 0x0025 */ bool m_bError;
    /* 0x0026 */ bool m_bFetchInProgress;
    /* 0x0027 */ bool m_bFetchQueued;
    /* 0x0028 */ bool m_bFetchLoggedInuser;
    /* 0x002C */ unsigned int m_uLoggedInUser;
    /* 0x0030 */ void *m_pPlatformData;
    /* 0x0034 */ void *m_pPlatformPerUserData;
    static Asura_Leaderboard *s_pxFetchingLeaderboard;
};

// guess: Asura_Leaderboard_Row: read by 3 modules; narrowest common header (8 readers)
// pdbx: 0xF291, 128 bytes
class Asura_Leaderboard_Row {
public:
    /* 0x0000 */ unsigned int m_uRank;
    /* 0x0004 */ wchar_t m_awcName[32];
    /* 0x0044 */ float m_afData[15];
};
