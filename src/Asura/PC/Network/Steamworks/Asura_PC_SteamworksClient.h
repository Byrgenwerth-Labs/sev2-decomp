#pragma once

#include "steam/steam_api.h"

template<class T> class Asura_PC_Steam_Callback;
template<class T> class Asura_List;
struct Asura_NetAddress;
class Asura_MemHeap;
class Asura_SC_PeerConnection;
class Asura_SC_PeerVoice;
class Asura_PC_Steamworks_AuthTicket;
struct ValidateAuthTicketResponse_t;
struct P2PSessionRequest_t;
struct P2PSessionConnectFail_t;
struct PersonaStateChange_t;

class Asura_PC_SteamworksClient {
    friend class Asura_PC_Steamworks;
public:
    static CSteamID GetSteamID();
    static unsigned __int64 GetSteamID_Int64();
    static const wchar_t *GetSteamIDText();
    static bool IsLoggedOn();
    static bool IsFriend(const CSteamID);
    static bool IsBlocked(const CSteamID);
    static bool IsMuted(const CSteamID);
    // match: 0x013F9C10
    static bool IsConnectedToServer() { return s_bConnectedToServer; }
    static bool InitiateServerConnection(const ASURA_PC_STEAMWORKS_AUTH_LEVEL, const Asura_NetAddress, const unsigned short);
    static void TerminateServerConnection();
    static Asura_NetAddress GetServerAddress();
    static unsigned short GetServerPort();
    static bool AcquireAuthBlob(void *&, unsigned int &);
    static void ReleaseAuthBlob();
    static bool InitiateP2PConnection(const CSteamID);
    static void TerminateP2PConnection(const CSteamID);
    static bool HandleUserConnection(const void *, const unsigned int, CSteamID);
    static void HandleUserDisconnection(const CSteamID);
    static bool GetAuthTicketForClient(const CSteamID, char *&, unsigned int &);
    static void ClearAuthTicketForClient(const CSteamID);
    static void RegisterCallback_ClientAccept(void (__cdecl *)(const CSteamID, void *), void *);
    static void RegisterCallback_ClientReject(void (__cdecl *)(const CSteamID, EAuthSessionResponse, void *), void *);
    static void UnregisterCallback_ClientAccept(const bool, const void *);
    static void UnregisterCallback_ClientReject(const bool, const void *);
    static void StartVoiceRecording();
    static void StopVoiceRecording();
    // match: 0x013FF120
    static bool IsVoiceRecordingActive() { return s_bVoiceRecActive; }
    static void SetVoicePlaybackEnabled(const bool);
    static bool IsVoicePlaybackEnabled();
    static bool IsPeerVoicePlaying(const CSteamID);
    static void SetVoiceSendList(const CSteamID *, const unsigned int);
    static bool AddPeerConnection(const CSteamID &, bool);
    static bool RemovePeerConnection(const CSteamID &, bool);
    static bool SendDataToPeer(const CSteamID &, unsigned short, unsigned short, const void *, unsigned int, bool);
    static bool IsMicrophoneAttached();
    static bool IsLocalPlayerTalking();
    static void RegisterCallback_IsPlayerMuted(bool (__cdecl *)(const CSteamID));
    static void UnregisterCallback_IsPlayerMuted();
    static unsigned int GetRemoteFileSize(const char *);
    static bool WriteToRemoteStorage(const void *, const unsigned int, const char *);
    static bool ReadFromRemoteStorage(void *, const unsigned int, const char *);
    static bool RemoteStorageFileExists(const char *);
protected:
    static void Initialise();
    static void Update();
    static void UpdateDebugOutput();
    static void Shutdown();
    static void ClearClientList();
    static void PreAudioReset();
    static void RegisterConsoleCmds();
private:
    Asura_PC_SteamworksClient();
    ~Asura_PC_SteamworksClient();
    static void AudioVoiceBufferCallback(void *);
    static void HandleMessage_VoiceData(const void *, const unsigned int, const CSteamID);
    static Asura_SC_PeerConnection *FindPeerConnection(const CSteamID &);
    static void Callback_TicketResponse(const ValidateAuthTicketResponse_t *const);
    static void RunCallback_AcceptClient(const CSteamID);
    static void RunCallback_RejectClient(const CSteamID, EAuthSessionResponse);
    static Asura_PC_Steamworks_AuthTicket *FindAuthTicket(const CSteamID);
    static void Callback_PeerConnectionRequest(const P2PSessionRequest_t *const);
    static void Callback_PeerConnectionFail(const P2PSessionConnectFail_t *const);
    static void Callback_PersonaStateChanged(const PersonaStateChange_t *const);
    static Asura_PC_Steam_Callback<P2PSessionRequest_t> s_xCallback_PeerConnectionRequest;
    static Asura_PC_Steam_Callback<P2PSessionConnectFail_t> s_xCallback_PeerConnectionFail;
    static Asura_PC_Steam_Callback<PersonaStateChange_t> s_xCallback_PersonaStateChanged;
    static bool s_bConnectedToServer;
    static Asura_NetAddress s_xServerAddress;
    static unsigned short s_usServerPort;
    static wchar_t s_awcSteamIDText[128];
    static char *s_pcAuthBlob;
    static unsigned int s_uAuthBlobSize;
    static bool s_bVoiceRecActive;
    static bool s_bMicrophoneAttached;
    static bool s_bLocalPlayerTalking;
    static char *s_pcVoiceRecData;
    static unsigned int s_uVoiceRecDataSize;
    static unsigned int s_uLastVoiceRecUpdate;
    static Asura_List<Asura_SC_PeerConnection> s_xPeerConnectionList;
    static bool s_bAllowVoicePlayback;
    static Asura_List<Asura_SC_PeerVoice> s_xPeerVoices;
    static Asura_MemHeap *s_pxVoicePlaybackMemHeap;
    static char *s_pcVoicePlaybackMemory;
    static Asura_List<Asura_PC_Steamworks_AuthTicket> s_xPeerAuthTicketList;
    static void *s_pCallbackUserData_Accept;
    static void *s_pCallbackUserData_Reject;
    static void (__cdecl *s_pfnAsuraCallback_ClientAccept)(const CSteamID, void *);
    static void (__cdecl *s_pfnAsuraCallback_ClientReject)(const CSteamID, EAuthSessionResponse, void *);
    static bool (__cdecl *s_pfnAsuraCallback_IsPlayerMuted)(const CSteamID);
    static Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t> s_xCallback_TicketResponse;
    static bool s_bUpdateDebugOutput;
};
