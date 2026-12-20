#pragma once

#include "steam/SteamClientpublic.h"

enum EPersonaState {
    k_EPersonaStateOffline = 0,
    k_EPersonaStateOnline = 1,
    k_EPersonaStateBusy = 2,
    k_EPersonaStateAway = 3,
    k_EPersonaStateSnooze = 4,
    k_EPersonaStateMax = 5,
};

enum EFriendRelationship {
    k_EFriendRelationshipNone = 0,
    k_EFriendRelationshipBlocked = 1,
    k_EFriendRelationshipRequestRecipient = 2,
    k_EFriendRelationshipFriend = 3,
    k_EFriendRelationshipRequestInitiator = 4,
    k_EFriendRelationshipIgnored = 5,
    k_EFriendRelationshipIgnoredFriend = 6,
};

struct FriendGameInfo_t {
    CGameID m_gameID;
    unsigned int m_unGameIP;
    unsigned short m_usGamePort;
    unsigned short m_usQueryPort;
    CSteamID m_steamIDLobby;
};

struct PersonaStateChange_t {
    enum { k_iCallback = 304 };
    unsigned __int64 m_ulSteamID;
    int m_nChangeFlags;
};

struct GameOverlayActivated_t {
    enum { k_iCallback = 331 };
    unsigned char m_bActive;
};

struct GameLobbyJoinRequested_t {
    enum { k_iCallback = 333 };
    CSteamID m_steamIDLobby;
    CSteamID m_steamIDFriend;
};

class ISteamFriends {
public:
    virtual const char *GetPersonaName() = 0;
    virtual void SetPersonaName(const char *) = 0;
    virtual EPersonaState GetPersonaState() = 0;
    virtual int GetFriendCount(int) = 0;
    virtual CSteamID GetFriendByIndex(int, int) = 0;
    virtual EFriendRelationship GetFriendRelationship(CSteamID) = 0;
    virtual EPersonaState GetFriendPersonaState(CSteamID) = 0;
    virtual const char *GetFriendPersonaName(CSteamID) = 0;
    virtual bool GetFriendGamePlayed(CSteamID, FriendGameInfo_t *) = 0;
    virtual const char *GetFriendPersonaNameHistory(CSteamID, int) = 0;
    virtual bool HasFriend(CSteamID, int) = 0;
    virtual int GetClanCount() = 0;
    virtual CSteamID GetClanByIndex(int) = 0;
    virtual const char *GetClanName(CSteamID) = 0;
    virtual const char *GetClanTag(CSteamID) = 0;
    virtual int GetFriendCountFromSource(CSteamID) = 0;
    virtual CSteamID GetFriendFromSourceByIndex(CSteamID, int) = 0;
    virtual bool IsUserInSource(CSteamID, CSteamID) = 0;
    virtual void SetInGameVoiceSpeaking(CSteamID, bool) = 0;
    virtual void ActivateGameOverlay(const char *) = 0;
    virtual void ActivateGameOverlayToUser(const char *, CSteamID) = 0;
    virtual void ActivateGameOverlayToWebPage(const char *) = 0;
    virtual void ActivateGameOverlayToStore(unsigned int) = 0;
    virtual void SetPlayedWith(CSteamID) = 0;
    virtual void ActivateGameOverlayInviteDialog(CSteamID) = 0;
    virtual int GetSmallFriendAvatar(CSteamID) = 0;
    virtual int GetMediumFriendAvatar(CSteamID) = 0;
    virtual int GetLargeFriendAvatar(CSteamID) = 0;
    virtual bool RequestUserInformation(CSteamID, bool) = 0;
    virtual unsigned __int64 RequestClanOfficerList(CSteamID) = 0;
    virtual CSteamID GetClanOwner(CSteamID) = 0;
    virtual int GetClanOfficerCount(CSteamID) = 0;
    virtual CSteamID GetClanOfficerByIndex(CSteamID, int) = 0;
    virtual unsigned int GetUserRestrictions() = 0;
    virtual bool SetRichPresence(const char *, const char *) = 0;
    virtual void ClearRichPresence() = 0;
    virtual const char *GetFriendRichPresence(CSteamID, const char *) = 0;
    virtual int GetFriendRichPresenceKeyCount(CSteamID) = 0;
    virtual const char *GetFriendRichPresenceKeyByIndex(CSteamID, int) = 0;
    virtual bool InviteUserToGame(CSteamID, const char *) = 0;
    virtual int GetCoplayFriendCount() = 0;
    virtual CSteamID GetCoplayFriend(int) = 0;
    virtual int GetFriendCoplayTime(CSteamID) = 0;
    virtual unsigned int GetFriendCoplayGame(CSteamID) = 0;
};
