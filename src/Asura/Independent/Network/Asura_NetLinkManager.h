#pragma once

#include "Core/Asura_ClassFactory.h"

// guess: ASURA_NETLINK_ERROR: read by 27 modules; narrowest common header (27 readers)
// pdbx: 0xF124, 4 bytes
enum ASURA_NETLINK_ERROR {
    ASURA_NETLINK_ERROR_NONE = 0,
    ASURA_NETLINK_ERROR_DROPPED_GENERIC = 512,
    ASURA_NETLINK_ERROR_DROPPED_DUPLICATE_LOGON = 513,
    ASURA_NETLINK_ERROR_DROPPED_SIGNED_OUT = 514,
    ASURA_NETLINK_ERROR_FAILED_GENERIC = 1024,
    ASURA_NETLINK_ERROR_FAILED_PARENTAL_CONTROL = 1025,
    ASURA_NETLINK_ERROR_FAILED_NOT_SIGNED_IN = 1026,
    ASURA_NETLINK_ERROR_FAILED_PROMPT_REJECTED = 1028,
    ASURA_NETLINK_ERROR_FAILED_PERMANENTLY_UNAVAILABLE = 1040,
    ASURA_NETLINK_ERROR_FAILED_TEMPORARILY_UNAVAILABLE = 1041,
    ASURA_NETLINK_ERROR_FAILED_UNREACHABLE = 1042,
};

// guess: ASURA_NETLINK_LEVEL: read by 27 modules; narrowest common header (27 readers)
// pdbx: 0xF120, 4 bytes
enum ASURA_NETLINK_LEVEL {
    ASURA_NETLINK_BASIC = 0,
    ASURA_NETLINK_FULL = 1,
};

// guess: ASURA_NETLINK_ONLINE_DATA_FETCH: read by 27 modules; narrowest common header (27 readers)
// pdbx: 0xF167, 4 bytes
enum ASURA_NETLINK_ONLINE_DATA_FETCH {
    ASURA_NETLINK_ONLINE_DATA_FETCH_NONE = 0,
    ASURA_NETLINK_ONLINE_DATA_FETCH_COMPLETIONHISTORY = 1,
    ASURA_NETLINK_ONLINE_DATA_FETCH_FINISHED = 2,
};

// guess: ASURA_NETLINK_STATUS: read by 27 modules; narrowest common header (27 readers)
// pdbx: 0xF122, 4 bytes
enum ASURA_NETLINK_STATUS {
    ASURA_NETLINK_DISCONNECTED = 0,
    ASURA_NETLINK_CONNECTING = 1,
    ASURA_NETLINK_CONNECTED = 2,
    ASURA_NETLINK_DISCONNECTING = 4,
    ASURA_NETLINK_FETCHING_ONLINE_DATA = 5,
    ASURA_NETLINK_NUM_STATUS_ENTRIES = 6,
};

// guess: ASURA_NETLINK_TYPE: read by 27 modules; narrowest common header (27 readers)
// pdbx: 0xF139, 4 bytes
enum ASURA_NETLINK_TYPE {
    ASURA_NETLINK_INTERNET = 0,
    ASURA_NETLINK_LAN = 1,
    ASURA_NETLINK_ADHOC = 2,
    ASURA_NETLINK_DIRECT = 3,
    ASURA_NETLINK_INTERNET_BASIC = 4,
    ASURA_NETLINK_NUM_TYPES = 5,
};

// vtable: 0x0197BC18
// pdbx: 0xF16C, 4 bytes, vtable 0x0197BC18
class Asura_NetLinkManager {
public:
    enum PROMPT_REPLY {
        REPLY_NONE = 0,
        REPLY_YES = 1,
        REPLY_NO = 2,
    };
    typedef Asura_AbstractClassFactory<Asura_NetLinkManager> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x0104CD20
    virtual Asura_NetLinkManager *Duplicate() const {
        Asura_NetLinkManager *pxNewClass;
        if (GetClassFactory().Create(*this, pxNewClass)) {
            return pxNewClass;
        } else {
            return NULL;
        }
    } // vtable +0x04
    // match: 0x0104CDE0
    static Asura_AbstractClassFactory<Asura_NetLinkManager> &GetClassFactory() {
        static Asura_AbstractClassFactory<Asura_NetLinkManager> xClassFactory;
        return xClassFactory;
    }
    virtual ~Asura_NetLinkManager(); // vtable +0x08
    static void Initialise();
    static void Update();
    static void Shutdown();
    static bool Connect(int iType);
    static bool Connect(int iType, bool bHelp, bool bInterrogate);
    static bool Disconnect(bool bHelp = false);
    static bool ResetError(bool bHelp = false);
    // match: 0x0104DA70
    static ASURA_NETLINK_STATUS GetStatus() { return static_cast<ASURA_NETLINK_STATUS>(s_uStatus); }
    // match: 0x0104DAB0
    static ASURA_NETLINK_TYPE GetType() { return static_cast<ASURA_NETLINK_TYPE>(s_uType); }
    // match: 0x0104D400
    static ASURA_NETLINK_LEVEL GetLevel() { return static_cast<ASURA_NETLINK_LEVEL>(s_uLevel); }
    // match: 0x017BD920
    static ASURA_NETLINK_ERROR GetError() { return static_cast<ASURA_NETLINK_ERROR>(s_uError); }
    // match: 0x0104E6D0
    static bool GetReturnToBasicConnection() { return s_bCanReturnToBasicConnection && s_bShouldReturnToBasicConnection; }
    static bool IsConnecting();
    static bool IsDisconnecting();
    static bool IsConnected(ASURA_NETLINK_LEVEL eLevel = ASURA_NETLINK_FULL);
    static bool IsDisconnected();
    // match: 0x0104D440
    static bool GetIsOnline() { return s_bIsOnline; }
    // match: 0x0104E2A0
    static bool HasConnectionDropped() { return (s_uError & ASURA_NETLINK_ERROR_DROPPED_GENERIC) != 0; }
    // match: 0x0104E2F0
    static bool HasConnectionFailed() { return (s_uError & ASURA_NETLINK_ERROR_FAILED_GENERIC) != 0; }
    // match: 0x016539E0
    static bool HasError() { return HasConnectionDropped() || HasConnectionFailed(); }
    static bool DropConnection(ASURA_NETLINK_ERROR eDropStatus, ASURA_NETLINK_LEVEL eLevel);
    // match: 0x0104DAF0
    static ASURA_NETLINK_LEVEL GetTargetLevel() { return GetTargetLevelForType(GetType()); }
    // match: 0x0104DB40
    static ASURA_NETLINK_LEVEL GetLastTargetLevel() { return static_cast<ASURA_NETLINK_LEVEL>(s_uLastTargetLevel); }
    static void SetInvitationPending(int iType);
    static bool IsInvitationPending();
    static int GetInvitationType();
    static bool CanConsumeInvites();
    static unsigned int GetApproxUploadBandwidth() { return s_uUploadBitsPerSec; } // match: 0x0106C5F0
    static unsigned int GetApproxDownloadBandwidth() { return s_uDownloadBitsPerSec; } // match: 0x0106C630
    static bool IsCurrentlyMeasuringBandwidth();
    static void SetApproxUploadBandwidth(unsigned int uUploadBitsPerSec);
    static void SetApproxDownloadBandwidth(unsigned int uDownloadBitsPerSec);
    static void SetCurrentlyMeasuringBandwidth(bool);
    // match: 0x010A2010
    static void RequestNewBandwidthTest() { s_bNewBandwidthTestRequested = true; }
    static void ClearNewBandwidthTestRequest();
    static bool IsNewBandwidthTestRequested();
    static const char *GetStatusDebugText(const ASURA_NETLINK_STATUS *peState);
    static const char *GetErrorDebugText(const ASURA_NETLINK_ERROR *peError);
    static const char *GetTypeDebugText(int iType);
    static const char *GetLevelDebugText(int iLevel);
    static const char *GetOnlineDataFetchDebugText(int iTask);
    static bool ShouldShowPrompt();
    static void SetPromptReply(Asura_NetLinkManager::PROMPT_REPLY eReply);
    static Asura_NetLinkManager::PROMPT_REPLY GetPromptReply();
    static bool GetTypeRequiresOnline(int iType);
    static ASURA_NETLINK_LEVEL GetTargetLevelForType(int iType);
protected:
    Asura_NetLinkManager();
    virtual void API_UpdateConnecting() = 0; // vtable +0x0C
    virtual void API_UpdateDisconnecting() = 0; // vtable +0x10
    virtual void API_UpdateConnected() = 0; // vtable +0x14
    virtual ASURA_NETLINK_ERROR API_InitiateConnection() = 0; // vtable +0x18
    virtual void API_InitiateDisconnection() = 0; // vtable +0x1C
    virtual bool API_ShouldShowPrompt() = 0; // vtable +0x20
    static bool Project_CanConsumeInvites();
    static void Update_Connected();
    static void FinishedPlatformConnecting(bool bSuccess, ASURA_NETLINK_ERROR eFailureStatus);
    static void FinishedPlatformDisconnecting();
    static void ClearInvitationPending();
    static bool ConsoleCmd_IsDisconnected(bool bHelp);
    static bool ConsoleCmd_DropConnectionBasic(bool bHelp);
    static bool ConsoleCmd_DropConnectionFull(bool bHelp);
    static void UpdateDebugOutput();
    static int s_iStateProgress;
    static int s_iInvitationPending;
    static bool s_bIsCurrentlyMeasuringBandwidth;
    static bool s_bNewBandwidthTestRequested;
    static unsigned int s_uUploadBitsPerSec;
    static unsigned int s_uDownloadBitsPerSec;
    static unsigned int s_uUploadkbps;
    static unsigned int s_uDownloadkbps;
private:
    static void ConnectionDropped(ASURA_NETLINK_ERROR eDropError, ASURA_NETLINK_LEVEL eLevel);
    static bool ConnectionFailed(ASURA_NETLINK_ERROR eFailError);
    static void InitiateDisconnection();
    static bool UpdateOnlineDataFetch();
    static bool NextOnlineDataFetch();
    static void SetStatus(ASURA_NETLINK_STATUS eStatus);
    static void SetType(ASURA_NETLINK_TYPE eType);
    static void SetError(ASURA_NETLINK_ERROR eError);
    static void SetLevel(ASURA_NETLINK_LEVEL eLevel);
    static void SetLastTargetLevel(ASURA_NETLINK_LEVEL eLevel);
    static void SetCanReturnToBasicConnection(bool bReturnToBasic);
    static void SetShouldReturnToBasicConnection(bool bReturnToBasic);
    static void SetIsOnline(bool bUseLobby);
    static unsigned int s_uStatus;
    static unsigned int s_uType;
    static unsigned int s_uError;
    static unsigned int s_uLevel;
    static unsigned int s_uLastTargetLevel;
    static ASURA_NETLINK_ONLINE_DATA_FETCH s_eFetchOnlineDataTask;
    static bool s_bCanReturnToBasicConnection;
    static bool s_bShouldReturnToBasicConnection;
    static bool s_bIsOnline;
    static Asura_NetLinkManager::PROMPT_REPLY s_ePromtReply;
    static Asura_NetLinkManager *s_pxInstance;
};