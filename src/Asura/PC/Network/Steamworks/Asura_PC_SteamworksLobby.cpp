#include "Core/Asura_Timers.h"
#include "Network/Steamworks/Asura_PC_SteamworksClient.h"
#include "Network/Steamworks/Asura_PC_SteamworksLobby.h"
















// data: 0x01E618A0
Asura_List<Asura_PC_SteamworksLobby> Asura_PC_SteamworksLobby_System::s_xLobbyList;
// data: 0x01A31234
unsigned int Asura_PC_SteamworksLobby_System::s_xNextLobbyHandle = 1;



// match: 0x0140E830
void Asura_PC_SteamworksLobby_System::Initialise()
{

}

// match: 0x0140E860
void Asura_PC_SteamworksLobby_System::Update()
{

}

// match: 0x0140E890
void Asura_PC_SteamworksLobby_System::Shutdown()
{

}

// match: 0x0140E8C0
unsigned int Asura_PC_SteamworksLobby_System::CreateLobby(const Asura_List<Asura_PC_Steamworks_KeyValuePair> *pxMetaData, const bool bPrivate, int iMaxPlayers)
{



    if (!Asura_PC_Steamworks::IsInitialised()) {

        ASURA_ASSERT(false, "Steamworks not initialised");
        return 0xffffffff;
    }



    Asura_PC_SteamworksLobby *pxLobby = new Asura_PC_SteamworksLobby;

    if (pxLobby) {

        s_xLobbyList.AddToList(pxLobby, true);



        pxLobby->SetHandle(s_xNextLobbyHandle);
        pxLobby->Create(pxMetaData, bPrivate, iMaxPlayers);

        ++s_xNextLobbyHandle;

        return pxLobby->GetHandle();
    }

    return 0xffffffff;
}


// match: 0x0140EA50
unsigned int Asura_PC_SteamworksLobby_System::JoinLobby(const CSteamID xLobbySteamID, Asura_String *axMetaStrings, unsigned int uNextMetaString)
{



    if (!Asura_PC_Steamworks::IsInitialised()) {

        ASURA_ASSERT(false, "Steamworks not initialised");
        return 0xffffffff;
    }



    Asura_PC_SteamworksLobby *pxLobby = new Asura_PC_SteamworksLobby;

    if (pxLobby) {

        s_xLobbyList.AddToList(pxLobby, true);



        pxLobby->SetHandle(s_xNextLobbyHandle);
        pxLobby->Join(xLobbySteamID, axMetaStrings, uNextMetaString);

        ++s_xNextLobbyHandle;

        return pxLobby->GetHandle();
    }

    return 0xffffffff;
}


// match: 0x0140EBE0
Asura_PC_SteamworksLobby *Asura_PC_SteamworksLobby_System::GetLobby(const unsigned __int64 ulSteamID)
{
    return GetLobby(CSteamID(ulSteamID));
}
// match: 0x0140EC50
Asura_PC_SteamworksLobby *Asura_PC_SteamworksLobby_System::GetLobby(const CSteamID xSteamID)
{
    Asura_List_It<Asura_PC_SteamworksLobby> xIter(s_xLobbyList);

    for (; !xIter.Done(); xIter.Next()) {

        Asura_PC_SteamworksLobby *pxLobby = xIter.GetCurrent();

        if (pxLobby && pxLobby->GetSteamID() == xSteamID) {

            return pxLobby;
        }
    }
    return NULL;
}

// match: 0x0140ED40
Asura_PC_SteamworksLobby *Asura_PC_SteamworksLobby_System::GetLobby(const unsigned int xHandle)
{
    Asura_List_It<Asura_PC_SteamworksLobby> xIter(s_xLobbyList);

    for (; !xIter.Done(); xIter.Next()) {

        Asura_PC_SteamworksLobby *pxLobby = xIter.GetCurrent();

        if (pxLobby && pxLobby->GetHandle() == xHandle) {

            return pxLobby;
        }
    }
    return NULL;
}

// match: 0x0140EE20
void Asura_PC_SteamworksLobby_System::LeaveLobby(const unsigned int xHandle)
{
    Asura_PC_SteamworksLobby *pxLobby = GetLobby(xHandle);

    if (!pxLobby) {
        return;
    }

    s_xLobbyList.RemoveFromList(pxLobby);


    delete pxLobby;
}



// match: 0x0140EF50
Asura_PC_SteamworksLobby::Asura_PC_SteamworksLobby()
    : m_xCallback_MembersChanged(this, &Asura_PC_SteamworksLobby::Callback_MembersChanged), m_uActivatedFrame(0)
{
    m_eState = ASURA_STEAM_LOBBY_STATE_IDLE;
    m_eLastJoinResult = k_EChatRoomEnterResponseSuccess;
}

// match: 0x0140F010
Asura_PC_SteamworksLobby::~Asura_PC_SteamworksLobby()
{
    while (!m_xMetaData.IsEmpty()) {

        delete m_xMetaData.PopHeadObject();
    }

    if (SteamMatchmaking() && IsActive()) {

        const int iNumMembers = SteamMatchmaking()->GetNumLobbyMembers(m_xSteamID);
        for (int i = 0; i < iNumMembers; ++i) {

            CSteamID xMember = SteamMatchmaking()->GetLobbyMemberByIndex(m_xSteamID, i);
            Asura_PC_SteamworksClient::RemovePeerConnection(xMember, false);
        }

        SteamMatchmaking()->LeaveLobby(m_xSteamID);
    }
}

// match: 0x0140F260
void Asura_PC_SteamworksLobby::Join(CSteamID xLobbySteamID, Asura_String *axMetaStrings, unsigned int uNumMetaStrings)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }

    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return;
    }


    for (unsigned int u = 0; u < uNumMetaStrings; ++u) {

        m_xMetaData.AddToList(new Asura_PC_Steamworks_KeyValuePair(axMetaStrings[u]), true);
    }

    m_xSteamID = xLobbySteamID;
    m_eState = ASURA_STEAM_LOBBY_STATE_JOINING;
    m_eLastJoinResult = k_EChatRoomEnterResponseSuccess;

    unsigned __int64 xResult = SteamMatchmaking()->JoinLobby(xLobbySteamID);

    m_xCallResult_EnterLobby.Set(xResult, this, &Asura_PC_SteamworksLobby::Callback_EnterLobby);
}

// match: 0x0140F550
void Asura_PC_SteamworksLobby::Create(const Asura_List<Asura_PC_Steamworks_KeyValuePair> *pxMetaData, const bool bPrivate, int iMaxPlayers)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }

    if (m_eState != ASURA_STEAM_LOBBY_STATE_IDLE) {

        ASURA_ASSERT(false, "Lobby should be idle when calling create");
        return;
    }

    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return;
    }

    if (pxMetaData) {

        Asura_List_ConstIt<Asura_PC_Steamworks_KeyValuePair> xIter(*pxMetaData);

        for (; !xIter.Done(); xIter.Next()) {

            Asura_PC_Steamworks_KeyValuePair *pxNewData = new Asura_PC_Steamworks_KeyValuePair(*xIter.GetCurrent());

            m_xMetaData.AddToList(pxNewData, true);
        }
    }

    unsigned __int64 xResult = SteamMatchmaking()->CreateLobby(
        bPrivate ? k_ELobbyTypeFriendsOnly : k_ELobbyTypePublic, iMaxPlayers);

    m_xCallResult_LobbyCreated.Set(xResult, this, &Asura_PC_SteamworksLobby::Callback_LobbyCreated);

    m_eState = ASURA_STEAM_LOBBY_STATE_CREATING;
}

// match: 0x0140F940
CSteamID Asura_PC_SteamworksLobby::GetSteamID() const
{
    if (!IsActive()) {

        ASURA_ASSERT(false, "Not connected");
        return CSteamID();
    }
    return m_xSteamID;
}

// match: 0x0140FA30
unsigned __int64 Asura_PC_SteamworksLobby::GetSteamID_uint64() const
{
    if (!IsActive()) {

        ASURA_ASSERT(false, "Not connected");
        return CSteamID().ConvertToUint64();
    }

    return m_xSteamID.ConvertToUint64();
}

// match: 0x0140FB10
CSteamID Asura_PC_SteamworksLobby::GetOwner() const
{
    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return CSteamID();
    }

    if (!IsActive()) {

        ASURA_ASSERT(false, "Not connected");
        return CSteamID();
    }

    return SteamMatchmaking()->GetLobbyOwner(m_xSteamID);
}
// match: 0x0140FCC0
bool Asura_PC_SteamworksLobby::SetHost(const wchar_t *szUnicodeHostName, unsigned __int64 uSteamID)
{
    if (OwnerIsMe()) {

        char szHostName[128];

        Asura_StringUtil::UTF16ToUTF8(szUnicodeHostName, szHostName, sizeof(szHostName));



        bool bOK = SteamMatchmaking()->SetLobbyData(m_xSteamID, szASURA_PC_STEAM_HOSTNAME, szHostName);

        char acHostID[17];

        Asura_PrintfToBfr(acHostID, "%016llx", sizeof(acHostID), true, Asura_PC_SteamworksClient::GetSteamID_Int64());



        bOK &= SteamMatchmaking()->SetLobbyData(m_xSteamID, szASURA_PC_STEAM_HOSTID, acHostID);

        ASURA_ASSERT(bOK, "Failed to set steam lobby data");
    }
    // NOTE: the original returns false even when both updates succeed.
    return false;
}
// match: 0x0140FF10
bool __cdecl Asura_PC_SteamworksLobby::SetData(unsigned int uKeyHash, const char *szValueFormat, ...)
{
    if (OwnerIsMe()) {

        const Asura_PC_Steamworks_KeyValuePair *pxDataPair = GetData(uKeyHash);
        if (pxDataPair) {

            char acValue[128];
            va_list xArgs;
            va_start(xArgs, szValueFormat);
            Asura_PrintfToBfr(acValue, szValueFormat, xArgs, sizeof(acValue), true);
            va_end(xArgs);

            bool bOK = SteamMatchmaking()->SetLobbyData(m_xSteamID, pxDataPair->GetKey(), acValue);
            ASURA_ASSERT(bOK, "Failed to set steam lobby data");
            return bOK;
        }
    }

    return false;
}

// match: 0x014100F0
const Asura_PC_Steamworks_KeyValuePair *Asura_PC_SteamworksLobby::GetData(unsigned int uKeyHash) const
{
    const Asura_PC_Steamworks_KeyValuePair *pxResult = NULL;
    for (Asura_List_ConstIt<Asura_PC_Steamworks_KeyValuePair> xIt(m_xMetaData); !xIt.Done(); xIt.Next()) {

        const Asura_PC_Steamworks_KeyValuePair *pxPair = xIt.GetCurrent();
        if (pxPair && pxPair->GetKeyHash() == uKeyHash) {

            pxResult = pxPair;
            break;
        }
    }

    return pxResult;
}

// match: 0x01410220
bool Asura_PC_SteamworksLobby::OwnerIsMe() const
{
    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return false;
    }

    if (!IsActive()) {

        ASURA_ASSERT(false, "Not connected");
        return false;
    }

    return GetOwner() == Asura_PC_SteamworksClient::GetSteamID();
}

// match: 0x01410390
void Asura_PC_SteamworksLobby::SetServer(const CSteamID xServerSteamID, const unsigned int uServerIP, const unsigned short usServerPort)
{
    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return;
    }

    if (!IsActive()) {

        return;
    }

    SteamMatchmaking()->SetLobbyGameServer(m_xSteamID, uServerIP, usServerPort, xServerSteamID);
}

// match: 0x014104D0
void Asura_PC_SteamworksLobby::UpdateMetaData(Asura_List<Asura_PC_Steamworks_KeyValuePair> *pxMetaData)
{
    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return;
    }

    if (!IsActive()) {

        ASURA_ASSERT(false, "Lobby is not running yet, cannot update meta data");
        return;
    }

    if (!pxMetaData) {

        return;
    }


    Asura_List_ConstIt<Asura_PC_Steamworks_KeyValuePair> xIter(*pxMetaData);

    for (; !xIter.Done(); xIter.Next()) {

        const Asura_PC_Steamworks_KeyValuePair *pxMetaDataItem = xIter.GetCurrent();



        bool bOK = SteamMatchmaking()->SetLobbyData(m_xSteamID, pxMetaDataItem->GetKey(), pxMetaDataItem->GetValue());
        ASURA_ASSERT(bOK, "Failed to set steam lobby data");
    }
}

// match: 0x01410760
void Asura_PC_SteamworksLobby::RefreshMetaData()
{
    for (Asura_List_It<Asura_PC_Steamworks_KeyValuePair> xIt(m_xMetaData); !xIt.Done(); xIt.Next()) {

        Asura_PC_Steamworks_KeyValuePair *pxPair = xIt.GetCurrent();
        pxPair->SetValue(SteamMatchmaking()->GetLobbyData(m_xSteamID, pxPair->GetKey()));
    }
}
// match: 0x01410890
void Asura_PC_SteamworksLobby::Callback_LobbyCreated(LobbyCreated_t *pxParam, bool bIOFailure)
{
    if (m_eState != ASURA_STEAM_LOBBY_STATE_CREATING) {

        return;
    }

    if (pxParam->m_eResult == k_EResultOK) {



        m_xSteamID = pxParam->m_ulSteamIDLobby;

        m_uActivatedFrame = Asura_Timers::GetFrameNumber();

        m_eState = ASURA_STEAM_LOBBY_STATE_ACTIVE;



        UpdateMetaData(&m_xMetaData);


        SetHost(Asura_PC_SteamworksClient::GetSteamIDText(), Asura_PC_SteamworksClient::GetSteamID_Int64());


        Asura_PC_SteamworksClient::AddPeerConnection(Asura_PC_SteamworksClient::GetSteamID(), false);

    } else {

        ASURA_ASSERTF(false, "Failed to create lobby, reason: %d", pxParam->m_eResult);
        m_eState = ASURA_STEAM_LOBBY_STATE_ERROR;
    }
}

// match: 0x01410A20
void Asura_PC_SteamworksLobby::Callback_EnterLobby(LobbyEnter_t *pxParam, bool bIOFailure)
{
    if (m_eState != ASURA_STEAM_LOBBY_STATE_JOINING) {

        return;
    }

    if (pxParam->m_ulSteamIDLobby == m_xSteamID.ConvertToUint64()) {

        m_eLastJoinResult = static_cast<EChatRoomEnterResponse>(pxParam->m_EChatRoomEnterResponse);
        if (m_eLastJoinResult == k_EChatRoomEnterResponseSuccess && SteamMatchmaking()) {

            m_uActivatedFrame = Asura_Timers::GetFrameNumber();
            m_eState = ASURA_STEAM_LOBBY_STATE_ACTIVE;


            const int iNumMembers = SteamMatchmaking()->GetNumLobbyMembers(pxParam->m_ulSteamIDLobby);
            for (int i = 0; i < iNumMembers; ++i) {

                CSteamID xMember = SteamMatchmaking()->GetLobbyMemberByIndex(pxParam->m_ulSteamIDLobby, i);
                Asura_PC_SteamworksClient::AddPeerConnection(xMember, false);
            }

        } else {

            m_eState = ASURA_STEAM_LOBBY_STATE_ERROR;
        }
    }
}
// match: 0x01410C50
void Asura_PC_SteamworksLobby::Callback_MembersChanged(LobbyChatUpdate_t *pxParam)
{





    if (m_eState != ASURA_STEAM_LOBBY_STATE_ACTIVE || m_uActivatedFrame == Asura_Timers::GetFrameNumber()) {

        return;
    }

    if (m_xSteamID.ConvertToUint64() == pxParam->m_ulSteamIDLobby) {

        unsigned __int64 ulSteamID = pxParam->m_ulSteamIDUserChanged;
        if (pxParam->m_rgfChatMemberStateChange & k_EChatMemberStateChangeEntered) {

            Asura_PC_SteamworksClient::AddPeerConnection(ulSteamID, false);

        } else {

            Asura_PC_SteamworksClient::RemovePeerConnection(ulSteamID, false);
        }
    }
}
// match: 0x01410D90
unsigned int Asura_PC_SteamworksLobby::GetHandle() const
{
    return m_xHandle;
}

// match: 0x01410DD0
void Asura_PC_SteamworksLobby::SetHandle(const unsigned int xHandle)
{
    m_xHandle = xHandle;
}

// match: 0x01410E20
bool Asura_PC_SteamworksLobby::IsActive() const
{
    return m_eState == ASURA_STEAM_LOBBY_STATE_ACTIVE;
}

// match: 0x01410E70
ASURA_STEAM_LOBBY_STATE Asura_PC_SteamworksLobby::GetState() const
{
    return m_eState;
}

// match: 0x01410EB0
void Asura_PC_SteamworksLobby::SetMaxPlayers(const unsigned int uPlayers)
{
    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return;
    }

    if (!IsActive()) {

        ASURA_ASSERT(false, "Lobby is not running yet");
        return;
    }

    SteamMatchmaking()->SetLobbyMemberLimit(m_xSteamID, uPlayers);
}

// match: 0x01411040
unsigned int Asura_PC_SteamworksLobby::GetMaxPlayers() const
{
    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return 0;
    }

    if (!IsActive()) {

        ASURA_ASSERT(false, "Lobby is not running yet");
        return 0;
    }

    return SteamMatchmaking()->GetLobbyMemberLimit(m_xSteamID);
}

// match: 0x014111D0
bool Asura_PC_SteamworksLobby::SetOwner(CSteamID xOwnerSteamID)
{
    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return false;
    }

    if (!IsActive()) {

        ASURA_ASSERT(false, "Lobby is not running yet");
        return false;
    }

    if (!OwnerIsMe()) {

        ASURA_ASSERT(false, "I am not the lobby leader so I cannot set the lobby owner");
        return false;
    }

    return SteamMatchmaking()->SetLobbyOwner(m_xSteamID, xOwnerSteamID);
}

// match: 0x014113F0
void Asura_PC_SteamworksLobby::SetJoinable(const bool bJoinable)
{
    if (!SteamMatchmaking()) {

        ASURA_ASSERT(false, "No steam matchmaking API object");
        return;
    }

    if (!IsActive()) {

        ASURA_ASSERT(false, "Lobby is not running yet");
        return;
    }

    SteamMatchmaking()->SetLobbyJoinable(m_xSteamID, bJoinable);
}
