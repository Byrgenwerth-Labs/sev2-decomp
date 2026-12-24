#pragma once

#include "Network/Asura_NetworkUtilities.h"
#include "Core/Asura_ClassFactory.h"
#include "Network/Asura_GUID.h"
#include "Network/Asura_ReliableSocket.h"
class Asura_Lobby;
// guess: ASURA_CHAT_TYPE: read by 71 modules; narrowest common header (71 readers)
// pdbx: 0x9D08, 4 bytes
enum ASURA_CHAT_TYPE {
    ASURA_CHAT_VOICE = 0,
    ASURA_CHAT_TEXT = 1,
    ASURA_CHAT_NUM_TYPES = 2,
    ASURA_CHAT_ALL = 3,
};

#define ASURA_CHAT_MAX_CHANNELS 8

// guess: ASURA_CHAT_DATA_TYPE: named after this header; the PDB does not show whether the header or Asura_Chat.cpp has it
// pdbx: 0x1D46C, 4 bytes
enum ASURA_CHAT_DATA_TYPE {
    ASURA_CHAT_DATA_NONE = 1,
    ASURA_CHAT_DATA_HAS_MIC = 2,
    ASURA_CHAT_DATA_MUTE_FLAGS = 4,
    ASURA_CHAT_DATA_ACTIVE_CHANNEL = 8,
    ASURA_CHAT_DATA_CONNECTED_CHANNELS = 16,
    ASURA_CHAT_DATA_ALL = 31,
};
















































































// pdbx: 0x9F09, 4 bytes
class Asura_Lobby_MuteFlags {
public:
    // match: 0x01090040
    Asura_Lobby_MuteFlags() : m_uMuteFlags(0) {}
    // match: 0x0108E9C0
    void Clear() { m_uMuteFlags = 0; }
    // match: 0x0108F9C0
    void SetFlag(unsigned int uBitIndex) {
        ASURA_ASSERT(uBitIndex<32, "Flag is outside of the range of Asura_Lobby_MuteFlags, consider increasing it.");
        if (uBitIndex < 32) {
            m_uMuteFlags |= (1 << uBitIndex);
        }
    }


    // match: 0x01090960
    bool GetFlag(unsigned int uBitIndex) const {
        ASURA_ASSERT(uBitIndex<32, "Flag is outside of the range of Asura_Lobby_MuteFlags, consider increasing it.");
        if (uBitIndex < 32) {
            return (m_uMuteFlags & (1 << uBitIndex)) != 0;
        }
        return false;
    }
    // match: 0x01090100
    bool operator==(const Asura_Lobby_MuteFlags &xOther) const { return m_uMuteFlags == xOther.m_uMuteFlags; }
    // match: 0x01090090
    bool operator!=(const Asura_Lobby_MuteFlags &xOther) const { return !operator==(xOther); }
    // match: 0x01090A30
    unsigned int AsUInt() const { return m_uMuteFlags; }
private:
    /* 0x0000 */ unsigned int m_uMuteFlags;
};

// pdbx: 0x9F16, 12 bytes
class Asura_Chat_Data {
public:
    // match: 0x010929C0
    Asura_Chat_Data() { Clear(); }
    // match: 0x0108E950
    void Clear() {
        m_xMuteFlags.Clear();
        Asura_Mem::Set(m_aucDataChannels, 0, sizeof(m_aucDataChannels));
        m_bIsMicrophoneAttached = false;
    }
    // match: 0x01090A70
    bool IsMicrophoneAttached() const { return m_bIsMicrophoneAttached; }
    // match: 0x01090150
    const Asura_Lobby_MuteFlags &GetMuteFlags() const { return m_xMuteFlags; }
    // match: 0x01090AB0
    unsigned char GetChannels(ASURA_CHAT_TYPE eType) const { return m_aucDataChannels[eType]; }
    /* 0x0000 */ unsigned char m_aucDataChannels[2];
    /* 0x0004 */ Asura_Lobby_MuteFlags m_xMuteFlags;
    /* 0x0008 */ bool m_bIsMicrophoneAttached;
};

// pdbx: 0x9F31, 296 bytes
class Asura_Chat_Text_Data {
public:
    // match: 0x0108EA00
    Asura_Chat_Text_Data()
        : m_uMagicNumber(s_uMagicNumber)
        , m_uChecksum(0)
        , m_uAvailableTextLength(100)
        , m_uUsedTextLength(0)
        , m_ucSendChannel(0)
        , m_bDedicatedServer(false)
    {
        m_awcText[0] = 0;
        m_awcSenderName[0] = 0;
    }
    Asura_Chat_Text_Data(const Asura_Chat_Text_Data &);
    Asura_Chat_Text_Data &operator=(const Asura_Chat_Text_Data &xOther);
    // match: 0x0108EAA0
    void Reset(const Asura_NetPlayerID *pxSender) {
        if (pxSender != NULL) {
            m_xSenderID = *pxSender;
        }
        m_uUsedTextLength = 0;
        m_awcText[0] = 0;
        m_uChecksum = 0;
        m_bDedicatedServer = false;
    }
    const wchar_t *GetSenderName();
    // match: 0x0108F460
    const wchar_t *GetSenderName() const { return m_awcSenderName; }
    bool PrepareForSend();
    bool IsValid(int iSize = -1) const;
    // match: 0x0108E140
    int GetSize() const {
        return sizeof(*this) - ((m_uAvailableTextLength - m_uUsedTextLength) * sizeof(wchar_t) + sizeof(m_awcSenderName));
    }
    // match: 0x0108E310
    unsigned int GetAvailableTextLength() const { return m_uAvailableTextLength; }
    // match: 0x01090B00
    unsigned int GetUsedTextLength() const { return m_uUsedTextLength; }
    const Asura_NetPlayerID &GetSenderID() const;
    unsigned char GetSendChannel() const;
    // match: 0x0108F360
    const wchar_t *GetText() const { return m_awcText; }
    // match: 0x0108E350
    wchar_t *GetTextPtr() { return m_awcText; }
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
// vtable: 0x01987ECC
class Asura_Chat_System {
public:
    enum TEXT_SEND_RESULT {
        RESULT_OK = 0,
        RESULT_STILL_SENDING = 1,
        RESULT_MUST_WAIT = 2,
    };
    typedef Asura_AbstractClassFactory<Asura_Chat_System> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x0108E4D0
    virtual Asura_Chat_System *Duplicate() const {
        Asura_Chat_System *pxNewClass;
        if (GetClassFactory().Create(*this, pxNewClass, true)) {
            return pxNewClass;
        } else {
            return NULL;
        }
    } // vtable +0x04
    // match: 0x0108E590
    static Asura_AbstractClassFactory<Asura_Chat_System> &GetClassFactory() {
        static Asura_AbstractClassFactory<Asura_Chat_System> xClassFactory;
        return xClassFactory;
    }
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
    // match: 0x0109F1F0
    static void ClearLocalMuteFlags() { s_xLocalPlayerData.m_xMuteFlags.Clear(); }
    static unsigned char GetLocalPlayersConnectedChannels(ASURA_CHAT_TYPE eType);
    static unsigned char GetLocalPlayersActiveChannel(ASURA_CHAT_TYPE eType);
    // match: 0x010A7E30
    static const Asura_Chat_Data &GetLocalPlayersChatData() { return s_xLocalPlayerData; }
    static bool IsInitialised();
    static bool IsPlayerMuted(const Asura_NetPlayerID &xPlayerID);
    // match: 0x0108EF90
    static bool IsPlayerTalking(const Asura_NetPlayerID &xPlayerID) { return s_pxInstance->API_IsPlayerTalking(xPlayerID); }
    // match: 0x0108EE50
    static bool IsMicrophoneAttached() { return s_pxInstance->API_IsMicrophoneAttached(); }
    // match: 0x010C39C0
    static unsigned int GetLocalPlayerMuteFlagsBitIndex() { return s_uLocalPlayerMuteFlagsBitIndex; }
    static void RefreshPrivileges();
    static bool SendTextOnActiveChannel(const wchar_t *wszText, float &fTimeToNextSend);
    static bool SendTextOnChannel(unsigned char ucChannel, const wchar_t *wszText, float &fTimeToNextSend);
    static bool IsNewTextAvailable();
    static void ClearNewTextAvailable();
    static bool HandleData(const void *pData, int iSize);
    static void HandleTextData(const Asura_Chat_Text_Data *pxData);
    // match: 0x017B01E0
    static void SetProjectTextMessageCallback(void (__cdecl *pfnCallback)(const Asura_Chat_Text_Data &)) { s_pfnProjectTextMessageCallback = pfnCallback; }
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
























































    // match: 0x01092270
    static unsigned int ConvertIndex(unsigned int uIndex) {
        int iConvertedIndex = static_cast<int>(s_uLastHistoryEntry - uIndex);
        if (iConvertedIndex < 0) {
            iConvertedIndex += 5;
        }
        if (iConvertedIndex >= 0 && iConvertedIndex < 5) {
            return static_cast<unsigned int>(iConvertedIndex);
        } else {
            ASURA_ASSERTF(false, "Invalid converted index %d", iConvertedIndex);
        }
        return 0;
    }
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
public:
protected:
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
