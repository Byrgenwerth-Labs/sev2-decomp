#pragma once

#include "steam/SteamClientpublic.h"
#include "steam/MatchmakingTypes.h"

class ISteamMatchmakingPingResponse;
class ISteamMatchmakingPlayersResponse;
class ISteamMatchmakingRulesResponse;

enum EMatchMakingServerResponse {
    eServerResponded = 0,
    eServerFailedToRespond = 1,
    eNoServersListedOnMasterServer = 2,
};
// vtable: 0x019BF138
class ISteamMatchmakingServerListResponse {
public:
    virtual void ServerResponded(void *, int) = 0;
    virtual void ServerFailedToRespond(void *, int) = 0;
    virtual void RefreshComplete(void *, EMatchMakingServerResponse) = 0;
};

class ISteamMatchmakingServers {
public:
    virtual void *RequestInternetServerList(unsigned int, MatchMakingKeyValuePair_t **, unsigned int, ISteamMatchmakingServerListResponse *) = 0;
    virtual void *RequestLANServerList(unsigned int, ISteamMatchmakingServerListResponse *) = 0;
    virtual void *RequestFriendsServerList(unsigned int, MatchMakingKeyValuePair_t **, unsigned int, ISteamMatchmakingServerListResponse *) = 0;
    virtual void *RequestFavoritesServerList(unsigned int, MatchMakingKeyValuePair_t **, unsigned int, ISteamMatchmakingServerListResponse *) = 0;
    virtual void *RequestHistoryServerList(unsigned int, MatchMakingKeyValuePair_t **, unsigned int, ISteamMatchmakingServerListResponse *) = 0;
    virtual void *RequestSpectatorServerList(unsigned int, MatchMakingKeyValuePair_t **, unsigned int, ISteamMatchmakingServerListResponse *) = 0;
    virtual void ReleaseRequest(void *) = 0;
    virtual gameserveritem_t *GetServerDetails(void *, int) = 0;
    virtual void CancelQuery(void *) = 0;
    virtual void RefreshQuery(void *) = 0;
    virtual bool IsRefreshing(void *) = 0;
    virtual int GetServerCount(void *) = 0;
    virtual void RefreshServer(void *, int) = 0;
    virtual int PingServer(unsigned int, unsigned short, ISteamMatchmakingPingResponse *) = 0;
    virtual int PlayerDetails(unsigned int, unsigned short, ISteamMatchmakingPlayersResponse *) = 0;
    virtual int ServerRules(unsigned int, unsigned short, ISteamMatchmakingRulesResponse *) = 0;
    virtual void CancelServerQuery(int) = 0;
};

enum ELobbyType {
    k_ELobbyTypePrivate = 0,
    k_ELobbyTypeFriendsOnly = 1,
    k_ELobbyTypePublic = 2,
    k_ELobbyTypeInvisible = 3,
};

enum ELobbyComparison {
    k_ELobbyComparisonEqualToOrLessThan = -2,
    k_ELobbyComparisonLessThan = -1,
    k_ELobbyComparisonEqual = 0,
    k_ELobbyComparisonGreaterThan = 1,
    k_ELobbyComparisonEqualToOrGreaterThan = 2,
    k_ELobbyComparisonNotEqual = 3,
};

enum ELobbyDistanceFilter {
    k_ELobbyDistanceFilterClose = 0,
    k_ELobbyDistanceFilterDefault = 1,
    k_ELobbyDistanceFilterFar = 2,
    k_ELobbyDistanceFilterWorldwide = 3,
};

enum EChatMemberStateChange {
    k_EChatMemberStateChangeEntered = 1,
    k_EChatMemberStateChangeLeft = 2,
    k_EChatMemberStateChangeDisconnected = 4,
    k_EChatMemberStateChangeKicked = 8,
    k_EChatMemberStateChangeBanned = 16,
};

class ISteamMatchmaking {
public:
    virtual int GetFavoriteGameCount() = 0;
    virtual bool GetFavoriteGame(int, unsigned int *, unsigned int *, unsigned short *, unsigned short *, unsigned int *, unsigned int *) = 0;
    virtual int AddFavoriteGame(unsigned int, unsigned int, unsigned short, unsigned short, unsigned int, unsigned int) = 0;
    virtual bool RemoveFavoriteGame(unsigned int, unsigned int, unsigned short, unsigned short, unsigned int) = 0;
    virtual unsigned __int64 RequestLobbyList() = 0;
    virtual void AddRequestLobbyListStringFilter(const char *, const char *, ELobbyComparison) = 0;
    virtual void AddRequestLobbyListNumericalFilter(const char *, int, ELobbyComparison) = 0;
    virtual void AddRequestLobbyListNearValueFilter(const char *, int) = 0;
    virtual void AddRequestLobbyListFilterSlotsAvailable(int) = 0;
    virtual void AddRequestLobbyListDistanceFilter(ELobbyDistanceFilter) = 0;
    virtual void AddRequestLobbyListResultCountFilter(int) = 0;
    virtual CSteamID GetLobbyByIndex(int) = 0;
    virtual unsigned __int64 CreateLobby(ELobbyType, int) = 0;
    virtual unsigned __int64 JoinLobby(CSteamID) = 0;
    virtual void LeaveLobby(CSteamID) = 0;
    virtual bool InviteUserToLobby(CSteamID, CSteamID) = 0;
    virtual int GetNumLobbyMembers(CSteamID) = 0;
    virtual CSteamID GetLobbyMemberByIndex(CSteamID, int) = 0;
    virtual const char *GetLobbyData(CSteamID, const char *) = 0;
    virtual bool SetLobbyData(CSteamID, const char *, const char *) = 0;
    virtual int GetLobbyDataCount(CSteamID) = 0;
    virtual bool GetLobbyDataByIndex(CSteamID, int, char *, int, char *, int) = 0;
    virtual bool DeleteLobbyData(CSteamID, const char *) = 0;
    virtual const char *GetLobbyMemberData(CSteamID, CSteamID, const char *) = 0;
    virtual void SetLobbyMemberData(CSteamID, const char *, const char *) = 0;
    virtual bool SendLobbyChatMsg(CSteamID, const void *, int) = 0;
    virtual int GetLobbyChatEntry(CSteamID, int, CSteamID *, void *, int, EChatEntryType *) = 0;
    virtual bool RequestLobbyData(CSteamID) = 0;
    virtual void SetLobbyGameServer(CSteamID, unsigned int, unsigned short, CSteamID) = 0;
    virtual bool GetLobbyGameServer(CSteamID, unsigned int *, unsigned short *, CSteamID *) = 0;
    virtual bool SetLobbyMemberLimit(CSteamID, int) = 0;
    virtual int GetLobbyMemberLimit(CSteamID) = 0;
    virtual bool SetLobbyType(CSteamID, ELobbyType) = 0;
    virtual bool SetLobbyJoinable(CSteamID, bool) = 0;
    virtual CSteamID GetLobbyOwner(CSteamID) = 0;
    virtual bool SetLobbyOwner(CSteamID, CSteamID) = 0;
};

struct LobbyChatUpdate_t {
    enum { k_iCallback = 506 };
    unsigned __int64 m_ulSteamIDLobby;
    unsigned __int64 m_ulSteamIDUserChanged;
    unsigned __int64 m_ulSteamIDMakingChange;
    unsigned int m_rgfChatMemberStateChange;
};

struct LobbyCreated_t {
    enum { k_iCallback = 513 };
    EResult m_eResult;
    unsigned __int64 m_ulSteamIDLobby;
};

struct LobbyEnter_t {
    enum { k_iCallback = 504 };
    unsigned __int64 m_ulSteamIDLobby;
    unsigned int m_rgfChatPermissions;
    bool m_bLocked;
    unsigned int m_EChatRoomEnterResponse;
};

struct LobbyInvite_t {
    enum { k_iCallback = 503 };
    unsigned __int64 m_ulSteamIDUser;
    unsigned __int64 m_ulSteamIDLobby;
    unsigned __int64 m_ulGameID;
};

struct LobbyDataUpdate_t {
    enum { k_iCallback = 505 };
    unsigned __int64 m_ulSteamIDLobby;
    unsigned __int64 m_ulSteamIDMember;
    unsigned char m_bSuccess;
};

struct LobbyMatchList_t {
    enum { k_iCallback = 510 };
    unsigned int m_nLobbiesMatching;
};
