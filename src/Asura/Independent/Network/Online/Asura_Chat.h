#pragma once

#include "Network/Asura_NetworkUtilities.h"

template <typename T> class Asura_AbstractClassFactory;
class Asura_Lobby;

// guess: ASURA_CHAT_TYPE: read by 71 modules; narrowest common header (71 readers)
// pdbx: 0x9D08, 4 bytes
enum ASURA_CHAT_TYPE {
    ASURA_CHAT_VOICE = 0,
    ASURA_CHAT_TEXT = 1,
    ASURA_CHAT_NUM_TYPES = 2,
    ASURA_CHAT_ALL = 3,
};

// pdbx: 0x9F09, 4 bytes
class Asura_Lobby_MuteFlags {
public:
    Asura_Lobby_MuteFlags();
    void Clear();
    void SetFlag(unsigned int uBitIndex);
    bool GetFlag(unsigned int uBitIndex) const;
    bool operator==(const Asura_Lobby_MuteFlags &xOther) const;
    bool operator!=(const Asura_Lobby_MuteFlags &xOther) const;
    unsigned int AsUInt() const;
private:
    /* 0x0000 */ unsigned int m_uMuteFlags;
};

// pdbx: 0x9F16, 12 bytes
class Asura_Chat_Data {
public:
    Asura_Chat_Data();
    void Clear();
    bool IsMicrophoneAttached() const;
    const Asura_Lobby_MuteFlags &GetMuteFlags() const;
    unsigned char GetChannels(ASURA_CHAT_TYPE eType) const;
    /* 0x0000 */ unsigned char m_aucDataChannels[2];
    /* 0x0004 */ Asura_Lobby_MuteFlags m_xMuteFlags;
    /* 0x0008 */ bool m_bIsMicrophoneAttached;
};

// pdbx: 0x9F31, 296 bytes
class Asura_Chat_Text_Data {
public:
    Asura_Chat_Text_Data();
    Asura_Chat_Text_Data(const Asura_Chat_Text_Data &);
    Asura_Chat_Text_Data &operator=(const Asura_Chat_Text_Data &xOther);
    void Reset(const Asura_NetPlayerID *pxSender);
    const wchar_t *GetSenderName();
    const wchar_t *GetSenderName() const;
    bool PrepareForSend();
    bool IsValid(int iSize) const;
    int GetSize() const;
    unsigned int GetAvailableTextLength() const;
    unsigned int GetUsedTextLength() const;
    const Asura_NetPlayerID &GetSenderID() const;
    unsigned char GetSendChannel() const;
    const wchar_t *GetText() const;
    wchar_t *GetTextPtr();
    bool GetDedicatedServer() const;
    void SetUsedTextLength(unsigned int uLength);
    void Set(const wchar_t *wszMessage, unsigned char ucChannel);
    static void SetMagicNumber(unsigned int uMagicNumber);
private:
    /* 0x0000 */ unsigned int m_uMagicNumber;
    /* 0x0004 */ unsigned int m_uChecksum;
    /* 0x0008 */ const unsigned int m_uAvailableTextLength;
    /* 0x000C */ unsigned int m_uUsedTextLength;
    /* 0x0010 */ Asura_NetPlayerID m_xSenderID;
    /* 0x0018 */ unsigned char m_ucSendChannel;
    /* 0x0019 */ bool m_bDedicatedServer;
    /* 0x001A */ wchar_t m_awcText[100];
    /* 0x00E2 */ wchar_t m_awcSenderName[32];
    static unsigned int s_uMagicNumber;
};

// pdbx: 0x9F72, 4 bytes, vtable 0x01987ECC
class Asura_Chat_System {
public:
    enum TEXT_SEND_RESULT {
        RESULT_OK = 0,
        RESULT_STILL_SENDING = 1,
        RESULT_MUST_WAIT = 2,
    };
    typedef Asura_AbstractClassFactory<Asura_Chat_System> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    virtual Asura_Chat_System *Duplicate() const; // vtable +0x04
    static Asura_AbstractClassFactory<Asura_Chat_System> &GetClassFactory();
    virtual ~Asura_Chat_System(); // vtable +0x08
    static void Initialise();
    static void Shutdown();
    static void Update();
    static void SetLobby(Asura_Lobby *pxLobby);
    static void AddConsoleCmdsAndVars();
    static void ClearHistory();
    static void AddPlayer(const Asura_NetPlayerID &xPlayerID);
    static void RemovePlayer(const Asura_NetPlayerID &xPlayerID);
    static bool DisconnectLocalPlayerFromChannel(ASURA_CHAT_TYPE eType, unsigned char ucChannel);
    static bool ConnectLocalPlayerToChannel(ASURA_CHAT_TYPE eType, unsigned char ucChannel);
    static void SetLocalPlayersActiveChannel(ASURA_CHAT_TYPE eType, unsigned char ucChannel);
    static bool SetPlayerChannelsByGuid(ASURA_CHAT_TYPE eType, unsigned int uClientGuid, unsigned char ucChannels);
    static void RefreshLocalMuteFlags();
    static void BuildLocalMuteFlags(Asura_Lobby_MuteFlags &xMuteFlag);
    static void ClearLocalMuteFlags();
    static unsigned char GetLocalPlayersConnectedChannels(ASURA_CHAT_TYPE eType);
    static unsigned char GetLocalPlayersActiveChannel(ASURA_CHAT_TYPE eType);
    static const Asura_Chat_Data &GetLocalPlayersChatData();
    static bool IsInitialised();
    static bool IsPlayerMuted(const Asura_NetPlayerID &xPlayerID);
    static bool IsPlayerTalking(const Asura_NetPlayerID &xPlayerID);
    static bool IsMicrophoneAttached();
    // match: 0x010C39C0
    static unsigned int GetLocalPlayerMuteFlagsBitIndex() { return s_uLocalPlayerMuteFlagsBitIndex; }
    static void RefreshPrivileges();
    static bool SendTextOnActiveChannel(const wchar_t *wszText, float &fTimeToNextSend);
    static bool SendTextOnChannel(unsigned char ucChannel, const wchar_t *wszText, float &fTimeToNextSend);
    static bool IsNewTextAvailable();
    static void ClearNewTextAvailable();
    static bool HandleData(const void *pData, int iSize);
    static void HandleTextData(const Asura_Chat_Text_Data *pxData);
    static void SetProjectTextMessageCallback(void (__cdecl *pfnCallback)(const Asura_Chat_Text_Data &));
    static void SetProjectTextFormatCallback(const wchar_t *(__cdecl *)(const Asura_Chat_Text_Data &));
    static unsigned int GetNumMessages();
    static const Asura_Chat_Text_Data *GetMessageA(unsigned int uMessageNumber);
    static const wchar_t *FindMessageSender(const Asura_NetPlayerID &xSenderID);
protected:
    Asura_Chat_System();
    static bool ConsoleCmd_IsLocalPlayerTalking(bool bHelp);
    static bool ConsoleCmd_IsLocalMicrophoneAttached(bool bHelp);
    static bool ConsoleCmd_GetLocalPlayersActiveChannel(unsigned int uChatType, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ConsumeMessage(bool bHelp);
    static bool ConsoleCmd_ClearMessage(bool bHelp);
    static bool ConsoleCmd_GetMessageText(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_GetMessageSender(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_GetTextBlob(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_SendMessageOnActiveChannel(const wchar_t *wszText, bool bHelp, bool bInterrogate);
    static bool ConsoleCmd_ClearNewTextAvailable(bool bHelp);
    static bool ConsoleCmd_IsNewTextAvailable(bool bHelp);
    static void ClearOutgoingData(bool bConsume);
    static void RefreshTextBlob();
    static unsigned int ConvertIndex(unsigned int uIndex);
    static void SetLocalPlayerDataChanged(unsigned int uDataFlags);
    static void UpdateDebugOutput();
    virtual void API_Initialise() = 0; // vtable +0x0C
    virtual void API_Shutdown() = 0; // vtable +0x10
    virtual void API_Update() = 0; // vtable +0x14
    virtual void API_AddPlayer(const Asura_NetPlayerID &) = 0; // vtable +0x18
    virtual void API_RemovePlayer(const Asura_NetPlayerID &) = 0; // vtable +0x1C
    virtual bool API_IsPlayerTalking(const Asura_NetPlayerID &) = 0; // vtable +0x20
    virtual bool API_IsMicrophoneAttached() = 0; // vtable +0x24
    static bool s_bInitialised;
    static bool s_bShowDebugOutput;
    static Asura_Lobby *s_pxLobby;
    static Asura_Chat_Data s_xLocalPlayerData;
    static unsigned char s_aucLocalPlayerActiveChannel[2];
    static unsigned int s_uLocalPlayerMuteFlagsBitIndex;
    static void (__cdecl *s_pfnProjectTextMessageCallback)(const Asura_Chat_Text_Data &);
    static const wchar_t *(__cdecl *s_pfnProjectTextFormatCallback)(const Asura_Chat_Text_Data &);
    static bool s_bNewTextAvailable;
    static Asura_Chat_Text_Data s_xOutgoingData;
    static Asura_Chat_Text_Data *s_paxIncomingData;
    static bool s_bSendingOutgoingData;
    static unsigned int s_uLastOutgoingDataSendTime;
    static unsigned int s_uLastHistoryEntry;
    static unsigned int s_uNumMessages;
    static Asura_Chat_System *s_pxInstance;
};

// guess: Asura_Lobby_PlayerIndexMap: out-of-line functions in Asura_Chat.cpp (5)
// pdbx: 0x1D47A, 108 bytes
class Asura_Lobby_PlayerIndexMap {
public:
    struct Data {
        /* 0x0000 */ int m_iPlayerID;
        /* 0x0004 */ unsigned int m_uPlayerIndex;
    };
    Asura_Lobby_PlayerIndexMap(const Asura_Lobby *pxLobby);
    void Refresh();
    unsigned int GetPlayerIndex(unsigned int uBitIndex) const;
    unsigned int GetLocalPlayerBitIndex() const;
private:
    static int ComparePlayerData(const void *pData1, const void *pData2);
    /* 0x0000 */ Asura_Lobby_PlayerIndexMap::Data m_axPlayerData[12];
    /* 0x0060 */ const Asura_Lobby *const m_pxLobby;
    /* 0x0064 */ unsigned int m_uNumPlayers;
    /* 0x0068 */ unsigned int m_uLocalPlayerBitIndex;
};
