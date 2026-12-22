#pragma once

#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "GUIMenu/Asura_GUIMenu_Element_Base.h"

class Asura_Chat_Text_Data;
class Sniper2_ClientEntity_PlayerInfo;

// guess: SNIPER2_DEATH_TYPE: read by 26 modules; narrowest common header (26 readers)
// pdbx: 0xF9F7, 4 bytes
enum SNIPER2_DEATH_TYPE {
    SNIPER2_DT_SUICIDE = 0,
    SNIPER2_DT_GRENADE = 1,
    SNIPER2_DT_RIFLE = 2,
    SNIPER2_DT_PISTOL = 3,
    SNIPER2_DT_SHOTGUN = 4,
    SNIPER2_DT_MACHINEGUN = 5,
    SNIPER2_DT_OTHER = 6,
    SNIPER2_DT_TRAP = 7,
    SNIPER2_NUM_DEATH_TYPES = 8,
};





























// pdbx: class template (3 instances in PDB)
template <typename T1, typename T2>
class Sniper2_Message_Queue {
public:

    // match: 0x017B3030
    Sniper2_Message_Queue() : m_uFront(0), m_uBack(0), m_uSize(0) {}

    void PushBackForce(const T2 &);
    bool PopBack();
    void PushFrontForce(const T2 &);
    bool PopFront();
    void Clear();
    T2 *GetBack();
    const T2 *GetBack() const;
    T2 *GetFront();
    const T2 *GetFront() const;
    T2 *GetOrderedData(unsigned int);







    // match: 0x017B30B0
    unsigned int GetSize() const { return m_uSize; }
    // match: 0x017B30F0
    unsigned int GetCapacity() const { return m_xMessageBuffer.GetCapacity(); }
    // match: 0x017B42F0
    bool IsEmpty() const { return m_uSize == 0; }
    // match: 0x017B4340
    bool IsFull() const { return m_uSize == GetCapacity(); }
private:
    void Increment(unsigned int &) const;
    void Decrement(unsigned int &) const;
    /* 0x0000 */ unsigned int m_uFront;
    /* 0x0004 */ unsigned int m_uBack;
    /* 0x0008 */ unsigned int m_uSize;
    /* 0x000C */ T1 m_xMessageBuffer;
};













// pdbx: 0xFA15, 1 bytes
class Sniper2_Multiplayer_GameMessageSystem {
public:
    class MessageEntryIcon;
    class MessageEntry;
    class SpamMessageEntry;
    class KilledMessageEntry;
    class MessageEntryIcon {
    public:

        // match: 0x017B2870
        MessageEntryIcon() : m_uTextureNameHash(0) { m_xTopLeftUV.Zero(); m_xBottomRightUV.Zero(); }
        // match: 0x017B4FF0
        MessageEntryIcon(unsigned int uTextureNameHash) : m_uTextureNameHash(uTextureNameHash) { m_xTopLeftUV.Zero(); m_xBottomRightUV.Zero(); }

        MessageEntryIcon(unsigned int, Asura_GUIMenu_UV, Asura_GUIMenu_UV);
        // match: 0x017B5060
        MessageEntryIcon(unsigned int uTextureNameHash, float fTLu, float fTLv, float fBRu, float fBRv) : m_uTextureNameHash(uTextureNameHash) { m_xTopLeftUV.u = fTLu; m_xTopLeftUV.v = fTLv; m_xBottomRightUV.u = fBRu; m_xBottomRightUV.v = fBRv; }

        void Reset();
        /* 0x0000 */ unsigned int m_uTextureNameHash;
        /* 0x0004 */ Asura_GUIMenu_UV m_xTopLeftUV;
        /* 0x000C */ Asura_GUIMenu_UV m_xBottomRightUV;
    };
    class MessageEntry {
    public:
        /* 0x0000 */ float m_fEntryTime;
    };
    class SpamMessageEntry : public Sniper2_Multiplayer_GameMessageSystem::MessageEntry {
    public:
        /* 0x0004 */ Asura_Collection_ArrayWrapper<wchar_t,71> m_aswzSpamMessageBuffer;
    };
    class KilledMessageEntry : public Sniper2_Multiplayer_GameMessageSystem::MessageEntry {
    public:
        /* 0x0004 */ Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon m_xKillerIcon;
        /* 0x0018 */ Asura_Collection_ArrayWrapper<wchar_t,32> m_aswzKillerNameBuffer;
        /* 0x0058 */ Asura_Collection_ArrayWrapper<wchar_t,32> m_aswzWeaponNameBuffer;
        /* 0x0098 */ Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon m_xDeathIcon;
        /* 0x00AC */ Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon m_xVictimIcon;
        /* 0x00C0 */ Asura_Collection_ArrayWrapper<wchar_t,32> m_aswzVictimNameBuffer;
        /* 0x0100 */ Asura_Collection_ArrayWrapper<wchar_t,12> m_aswzExtraInfoBuffer;
    };
    static void Initialise();
    static void Update();
    static void Render();
    static void Shutdown();
    static void AddConsoleCmdsAndVars();
    static void OnActorGetsKilled(unsigned int uExecutorGuid, unsigned int uVictimGuid, unsigned int uDamageType, bool bStealth);
    static void AddSpamMessage_PlayerTextMessage(const Asura_Chat_Text_Data &xMessage);
    static void AddKilledMessage_PlayerKilledPlayer(const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfoKiller, const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfoVictim, SNIPER2_DEATH_TYPE eKillType);
    static const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon BlankMessageEntryIcon;
    static const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon DefaultTeam1MessageEntryIcon;
    static const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon DefaultTeam2MessageEntryIcon;
    static const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon DefaultTeam3MessageEntryIcon;
    static const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon DefaultTeam4MessageEntryIcon;
protected:
    static void CleanupMessageQueues();
    static void SetDeathIcon(SNIPER2_DEATH_TYPE eDeathType, Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &xDeathIcon);
    static void AddSpamMessage(wchar_t *swzMessage);
    static void AddKilledMessage(Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &xKillerIcon, const wchar_t *swzKillerName, const wchar_t *swzWeaponName, Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &xDeathIcon, Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &xVictimIcon, const wchar_t *swzVictimName, const wchar_t *swzExtraInfo);
    static bool GetSpamMessageByIndex(unsigned int uMessageIndex, bool bInterrogate, bool bHelp);
    static bool GetKilledMessageKillerIcon(unsigned int uMessageIndex, bool bInterrogate, bool bHelp);
    static bool GetKilledMessageKillerName(unsigned int uMessageIndex, bool bInterrogate, bool bHelp);
    static bool GetKilledMessageWeaponName(unsigned int uMessageIndex, bool bInterrogate, bool bHelp);
    static bool GetKilledMessageDeathIcon(unsigned int uMessageIndex, bool bInterrogate, bool bHelp);
    static bool GetKilledMessageVictimIcon(unsigned int uMessageIndex, bool bInterrogate, bool bHelp);
    static bool GetKilledMessageVictimName(unsigned int uMessageIndex, bool bInterrogate, bool bHelp);
    static bool GetKilledMessageExtraInfo(unsigned int uMessageIndex, bool bInterrogate, bool bHelp);
    static bool GetKilledMessageHasExtraInfo(unsigned int uMessageIndex, bool bInterrogate, bool bHelp);
public:
    typedef Asura_Collection_ArrayWrapper<wchar_t,71> SpamMessageBuffer_ArrayWrapper_Collection;
    typedef Asura_Collection_ArrayWrapper<wchar_t,32> NameMessageBuffer_ArrayWrapper_Collection;
    typedef Asura_Collection_ArrayWrapper<wchar_t,12> ExtraInfoMessageBuffer_ArrayWrapper_Collection;
protected:
    static unsigned int GetSpamMessageSize();
    static unsigned int GetSpamMessageCapacity();
    static const Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry *GetSpamMessageEntry(unsigned int uIndex);
    static unsigned int GetKilledMessageSize();
    static unsigned int GetKilledMessageCapacity();
    static const Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry *GetKilledMessageEntry(unsigned int uIndex);
public:
    typedef Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry,50> SpamMessage_Lobby_ArrayWrapper_Collection;
    typedef Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry,6> SpamMessage_InGame_ArrayWrapper_Collection;
    typedef Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry,8> KilledMessage_ArrayWrapper_Collection;
    typedef Sniper2_Message_Queue<Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry,50>,Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry> Sniper2_SpamMsg_Lobby_Queue;
    typedef Sniper2_Message_Queue<Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry,6>,Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry> Sniper2_SpamMsg_InGame_Queue;
    typedef Sniper2_Message_Queue<Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry,8>,Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry> Sniper2_KilledMsg_Queue;
protected:
    static Sniper2_Message_Queue<Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry,50>,Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry> *s_pxSpamMessagesLobby;
    static Sniper2_Message_Queue<Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry,6>,Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry> *s_pxSpamMessagesInGame;
    static Sniper2_Message_Queue<Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry,8>,Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry> *s_pxKilledMessages;
    static Asura_Collection_ArrayWrapper<wchar_t,71> s_aswzSpamMessageTempBuffer;
    static Asura_Collection_ArrayWrapper<wchar_t,12> s_aswzExtraInfoTempBuffer;
    static bool s_bInitialised;
};
