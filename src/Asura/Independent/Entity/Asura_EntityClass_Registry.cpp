#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_System.h"
#include "Core/Asura_Timers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Debugging/Asura_Logfile.h"

static const unsigned int uASURA_MAX_RECENT_GUIDS = 64u;

// data: 0x01BA1F40
Asura_EntityClass_Registration_Server **Asura_EntityClass_Registry::s_ppxServerClassRegister = NULL;
// data: 0x01BA1F44
Asura_EntityClass_Registration_Client **Asura_EntityClass_Registry::s_ppxClientClassRegister = NULL;
// data: 0x01BA1F48
unsigned int Asura_EntityClass_Registry::s_uEntityClassRegisterSize = 0u;
// data: 0x01A2D5EC
bool Asura_EntityClass_Registry::s_bWarnIfAlreadyRegistered = true;
// data: 0x01BA1F4C
unsigned int Asura_EntityClass_Registry::s_uCurrentRecentList = 0u;
// data: 0x01BA1F58
Asura_EntityClass_Registry::RecentGuidList Asura_EntityClass_Registry::s_axRecentGuidLists[2];

// match: 0x00DA0210
void Asura_EntityClass_Registry::Initialise()
{
    AllocateStorage(98u);
    RegisterEntityClasses();
}

// match: 0x00DA0270
void Asura_EntityClass_Registry::Reset()
{
    for (unsigned short u = 0; u < s_uEntityClassRegisterSize; u++) {
        delete s_ppxServerClassRegister[u];
        s_ppxServerClassRegister[u] = NULL;
        delete s_ppxClientClassRegister[u];
        s_ppxClientClassRegister[u] = NULL;
    }
    ResetRecentGuidLists();
}

// match: 0x00DA0360
void Asura_EntityClass_Registry::ResetRecentGuidLists()
{
    s_uCurrentRecentList = 0u;
    for (unsigned int u = 0u; u < 2u; u++) {
        s_axRecentGuidLists[u].Reset();
    }
}

// match: 0x00DA03F0
void Asura_EntityClass_Registry::Shutdown()
{
    Reset();
    delete[] s_ppxServerClassRegister;
    s_ppxServerClassRegister = NULL;
    delete[] s_ppxClientClassRegister;
    s_ppxClientClassRegister = NULL;
    s_uEntityClassRegisterSize = 0u;
}




























































// match: 0x00DA04A0
bool Asura_EntityClass_Registry::RegisterEntityClass_Server(unsigned short usClassification, const char *szDescription, Asura_Entity *(__cdecl *pfnCreateServer)(unsigned int), bool (__cdecl *pfnRegisterFieldsForUpdateMsg)(unsigned short, unsigned short))
{
    Asura_EntityClass_Registration_Server *&pxServerRegistration = AddOrFindServerRegistration(usClassification);
    if (pxServerRegistration == NULL) {


        pxServerRegistration = new Asura_EntityClass_Registration_Server(usClassification, szDescription, pfnCreateServer, pfnRegisterFieldsForUpdateMsg);
        return true;
    }
    if (s_bWarnIfAlreadyRegistered) {
        ASURA_OUTPUT_TO_DEBUGGER("Server entity class '%s' (#%d) already registered with registry, ignoring.\n", szDescription, usClassification);
    }
    return false;
}












// match: 0x00DA05B0
bool Asura_EntityClass_Registry::RegisterEntityClass_Client(unsigned short usClassification, const char *szDescription, Asura_Entity *(__cdecl *pfnCreateFromUpdateMsg)(const Asura_Message *), Asura_Entity *(__cdecl *pfnCreateFromCreateMsg)(const Asura_Message *), Asura_Entity *(__cdecl *pfnCreateFromChunkStream)(unsigned int, Asura_Chunk_Stream &))
{
    Asura_EntityClass_Registration_Client *&pxClientRegistration = AddOrFindClientRegistration(usClassification);
    if (pxClientRegistration == NULL) {

        pxClientRegistration = new Asura_EntityClass_Registration_Client(usClassification, szDescription, pfnCreateFromUpdateMsg, pfnCreateFromCreateMsg, pfnCreateFromChunkStream);
        return true;
    }
    if (s_bWarnIfAlreadyRegistered) {
        ASURA_OUTPUT_TO_DEBUGGER("Client entity class '%s' (#%d) already registered with registry, ignoring.\n", szDescription, usClassification);
    }
    return false;
}

// match: 0x00DA06C0
bool Asura_EntityClass_Registry::RegisterFieldsForUpdateMessage(unsigned short usMsgID, unsigned short usClassification)
{
    const Asura_EntityClass_Registration_Server *pxEntityData = GetServerRegistration(usClassification);
    if (pxEntityData != NULL) {
        return pxEntityData->RegisterFieldsForUpdateMessage(usMsgID, usClassification);
    }
    return false;
}

// match: 0x00DA0740
bool Asura_EntityClass_Registry::CreateClientEntityFromMessage(const Asura_Message *pxMsg)
{
    Asura_Entity *pxNewEntity = NULL;
    const Asura_EntityClass_Registration_Client *pxEntityData = GetClientRegistration(pxMsg->GetEntityClassification());
    if (pxEntityData != NULL) {
        switch (pxMsg->GetMsgID()) {
        case 152:
            pxNewEntity = pxEntityData->CreateFromUpdateMessage(pxMsg);
            if (pxNewEntity == NULL) {
                if (pxEntityData->UsesCreateMessage()) {
                    RequestCreateMessage(pxMsg);
                    return true;
                }
            }
            break;
        case 153:
            pxNewEntity = pxEntityData->CreateFromCreateMessage(pxMsg);
            break;
        }
    }
    return pxNewEntity != NULL;
}

// match: 0x00DA0850
Asura_Entity *Asura_EntityClass_Registry::CreateClientEntityFromChunkStream(unsigned short usClassification, unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_Entity *pxNewEntity = NULL;
    const Asura_EntityClass_Registration_Client *pxEntityData = GetClientRegistration(usClassification);
    if (pxEntityData != NULL) {
        pxNewEntity = pxEntityData->CreateFromChunkStream(uGuid, xStream);
    }
    return pxNewEntity;
}

// match: 0x00DA08D0
Asura_Entity *Asura_EntityClass_Registry::CreateServerEntityFromChunkStream(unsigned short usClassification, unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_Entity *pxNewEntity = NULL;
    const Asura_EntityClass_Registration_Server *pxEntityData = GetServerRegistration(usClassification);
    if (pxEntityData != NULL) {
        pxNewEntity = pxEntityData->CreateServer(uGuid);
        if (pxNewEntity != NULL) {
            pxNewEntity->ReadFromChunkStream(xStream);
        }
    }
    return pxNewEntity;
}

// match: 0x00DA0980
Asura_Entity *Asura_EntityClass_Registry::CreateServerEntity(unsigned short usClassification, unsigned int uGuid)
{
    Asura_Entity *pxNewEntity = NULL;
    const Asura_EntityClass_Registration_Server *pxEntityData = GetServerRegistration(usClassification);
    if (pxEntityData != NULL) {
        pxNewEntity = pxEntityData->CreateServer(uGuid);
    }
    return pxNewEntity;
}

// match: 0x00DA0A00
bool Asura_EntityClass_Registry::GetEntityClassificationDescription(unsigned short usEntityClassification, const char **pszDesc)
{
    const Asura_EntityClass_Registration *pxEntityData = GetServerRegistration(usEntityClassification);
    if (pxEntityData != NULL) {
        if (pxEntityData->GetDescription()) {
            *pszDesc = pxEntityData->GetDescription();
            return true;
        }
    }
    pxEntityData = GetClientRegistration(usEntityClassification);
    if (pxEntityData != NULL) {
        if (pxEntityData->GetDescription()) {
            *pszDesc = pxEntityData->GetDescription();
            return true;
        }
    }
    return false;
}

// match: 0x00DA0B00
const Asura_EntityClass_Registration_Server *Asura_EntityClass_Registry::GetServerRegistration(unsigned short usClassification)
{
    const unsigned int uIndex = ConvertEntityClassToIndex(usClassification);
    if (uIndex < s_uEntityClassRegisterSize) {
        return s_ppxServerClassRegister[uIndex];
    }
    return NULL;
}

// match: 0x00DA0B80
const Asura_EntityClass_Registration_Client *Asura_EntityClass_Registry::GetClientRegistration(unsigned short usClassification)
{
    const unsigned int uIndex = ConvertEntityClassToIndex(usClassification);
    if (uIndex < s_uEntityClassRegisterSize) {
        return s_ppxClientClassRegister[uIndex];
    }
    return NULL;
}

// match: 0x00DA0C00
Asura_EntityClass_Registration_Server *&Asura_EntityClass_Registry::AddOrFindServerRegistration(unsigned short usClassification)
{
    const unsigned int uIndex = ConvertEntityClassToIndex(usClassification);
    if (uIndex >= s_uEntityClassRegisterSize) {
        AllocateStorage(uIndex + 10);
    }
    return s_ppxServerClassRegister[uIndex];
}

// match: 0x00DA0C90
Asura_EntityClass_Registration_Client *&Asura_EntityClass_Registry::AddOrFindClientRegistration(unsigned short usClassification)
{
    const unsigned int uIndex = ConvertEntityClassToIndex(usClassification);
    if (uIndex >= s_uEntityClassRegisterSize) {
        AllocateStorage(uIndex + 10);
    }
    return s_ppxClientClassRegister[uIndex];
}

// match: 0x00DA0D20
void Asura_EntityClass_Registry::RequestCreateMessage(const Asura_Message *pxMsg)
{
    const unsigned int uGuid = pxMsg->GetFromGuid();
    if (ShouldSendRequestCreateMessage(uGuid)) {
        Asura_Message *pxRequestMsg = Asura_Network::CreateMessage(156, 0u, pxMsg->GetEntityClassification(), NULL);
        if (pxRequestMsg != NULL) {
            pxRequestMsg->SetToGuid(uGuid);
            pxRequestMsg->SetFromGuid(Asura_Network::GetClientID());
            Asura_Network::Send(pxRequestMsg, true, true);
        }
    }
}

// match: 0x00DA0DF0
unsigned int Asura_EntityClass_Registry::ConvertEntityClassToIndex(unsigned short usClassification)
{
    return (usClassification >= 0x8000) ? (usClassification - 0x8000 + 98) : usClassification;
}




































































































































































































// match: 0x00DA0E60
void Asura_EntityClass_Registry::AllocateStorage(unsigned int uNumEntityClasses)
{
    unsigned int uPrevSize = s_uEntityClassRegisterSize;
    Asura_EntityClass_Registration_Server **ppxOldServerClassRegister = s_ppxServerClassRegister;
    Asura_EntityClass_Registration_Client **ppxOldClientClassRegister = s_ppxClientClassRegister;

    s_uEntityClassRegisterSize = uNumEntityClasses;






    s_ppxServerClassRegister = (uNumEntityClasses > 0u) ? new Asura_EntityClass_Registration_Server *[uNumEntityClasses] : NULL;
    Asura_Mem::Set(s_ppxServerClassRegister, 0, uNumEntityClasses * sizeof(Asura_EntityClass_Registration_Server *));

    s_ppxClientClassRegister = (uNumEntityClasses > 0u) ? new Asura_EntityClass_Registration_Client *[uNumEntityClasses] : NULL;
    Asura_Mem::Set(s_ppxClientClassRegister, 0, uNumEntityClasses * sizeof(Asura_EntityClass_Registration_Client *));

    if (uPrevSize > 0u) {
        for (unsigned short u = 0; u < uPrevSize; u++) {
            s_ppxServerClassRegister[u] = ppxOldServerClassRegister[u];
            s_ppxClientClassRegister[u] = ppxOldClientClassRegister[u];
        }
        delete[] ppxOldServerClassRegister;
        delete[] ppxOldClientClassRegister;
    }
}

// match: 0x00DA1090
Asura_EntityClass_Registration_Server::Asura_EntityClass_Registration_Server(unsigned short usClassification, const char *szDescription, Asura_Entity *(__cdecl *pfnCreateServer)(unsigned int), bool (__cdecl *pfnRegisterFieldsForUpdateMsg)(unsigned short, unsigned short))
    : Asura_EntityClass_Registration(usClassification, szDescription)
    , m_pfnCreateServer(pfnCreateServer)
    , m_pfnRegisterFieldsForUpdateMsg(pfnRegisterFieldsForUpdateMsg)
{
}




























// match: 0x00DA1170
Asura_Entity *Asura_EntityClass_Registration_Server::CreateServer(unsigned int uGuid) const
{

    ASURA_ASSERTF(m_pfnCreateServer, "No creation server function set for entity class '%s' (%d).", m_szDescription, m_usClassification);
    Asura_Entity *pxNewEntity = NULL;
    if (m_pfnCreateServer != NULL) {
        pxNewEntity = m_pfnCreateServer(uGuid);
    }
    return pxNewEntity;
}

// match: 0x00DA1280
bool Asura_EntityClass_Registration_Server::RegisterFieldsForUpdateMessage(unsigned short usMsgID, unsigned short usClassification) const
{
    if (m_pfnRegisterFieldsForUpdateMsg != NULL) {
        return m_pfnRegisterFieldsForUpdateMsg(usMsgID, usClassification);
    }
    return false;
}

// match: 0x00DA1300
Asura_EntityClass_Registration_Client::Asura_EntityClass_Registration_Client(unsigned short usClassification, const char *szDescription, Asura_Entity *(__cdecl *pfnCreateFromUpdateMsg)(const Asura_Message *), Asura_Entity *(__cdecl *pfnCreateFromCreateMsg)(const Asura_Message *), Asura_Entity *(__cdecl *pfnCreateFromChunkStream)(unsigned int, Asura_Chunk_Stream &))
    : Asura_EntityClass_Registration(usClassification, szDescription)
    , m_pfnCreateFromUpdateMsg(pfnCreateFromUpdateMsg)
    , m_pfnCreateFromCreateMsg(pfnCreateFromCreateMsg)
    , m_pfnCreateFromChunkStream(pfnCreateFromChunkStream)
{
}

// match: 0x00DA1390
Asura_Entity *Asura_EntityClass_Registration_Client::CreateFromUpdateMessage(const Asura_Message *pxUpdateMsg) const
{
    Asura_Entity *pxNewEntity = NULL;
    if (m_pfnCreateFromUpdateMsg != NULL) {
        pxNewEntity = m_pfnCreateFromUpdateMsg(pxUpdateMsg);
        if (pxNewEntity != NULL) {
            if (Asura_Entity_System::HaveDonePostLoadInitialise()) {
                Asura_Entity_Client *pxClient = Asura_Entity_Client::FindEntity(pxNewEntity->GetGuid(), true);
                if (pxClient != NULL) {
                    pxClient->PostCreateInitialise();
                }
            }
        }
    }
    return pxNewEntity;
}





















// match: 0x00DA14D0
Asura_Entity *Asura_EntityClass_Registration_Client::CreateFromCreateMessage(const Asura_Message *pxCreateMsg) const
{


    ASURA_ASSERTF(m_pfnCreateFromCreateMsg, "No create-from-create-message function set for entity class '%s' (%d). Couldn't handle creation message.", m_szDescription, m_usClassification);
    Asura_Entity *pxNewEntity = NULL;
    if (m_pfnCreateFromCreateMsg != NULL) {
        pxNewEntity = m_pfnCreateFromCreateMsg(pxCreateMsg);
        if (pxNewEntity != NULL) {
            if (Asura_Entity_System::HaveDonePostLoadInitialise()) {
                Asura_Entity_Client *pxClient = Asura_Entity_Client::FindEntity(pxNewEntity->GetGuid(), true);
                if (pxClient != NULL) {
                    pxClient->PostCreateInitialise();
                }
            }
        }
    }
    return pxNewEntity;
}

// match: 0x00DA1650
Asura_Entity *Asura_EntityClass_Registration_Client::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream) const
{
    Asura_Entity *pxNewEntity = NULL;
    if (m_pfnCreateFromChunkStream != NULL) {
        pxNewEntity = m_pfnCreateFromChunkStream(uGuid, xStream);
    }
    return pxNewEntity;
}

// match: 0x00DA16E0
bool Asura_EntityClass_Registry::ShouldSendRequestCreateMessage(unsigned int uGuid)
{
    if (s_axRecentGuidLists[s_uCurrentRecentList].HasExpired()) {
        s_uCurrentRecentList = 1 - s_uCurrentRecentList;
        s_axRecentGuidLists[s_uCurrentRecentList].Reset();
    }
    const bool bInList = s_axRecentGuidLists[s_uCurrentRecentList].IsInList(uGuid) || s_axRecentGuidLists[1 - s_uCurrentRecentList].IsInList(uGuid);
    if (!bInList) {
        s_axRecentGuidLists[s_uCurrentRecentList].AddToList(uGuid);
        return true;
    }
    return false;
}

// match: 0x00DA1830
Asura_EntityClass_Registry::RecentGuidList::RecentGuidList()
{
    m_uNumGuids = 0u;
    m_uExpiryTime = 0u;
}

// match: 0x00DA1890
bool Asura_EntityClass_Registry::RecentGuidList::IsInList(unsigned int uGuid) const
{
    for (unsigned int u = 0u; u < m_uNumGuids; u++) {
        if (m_axGuids[u] == uGuid) {
            return true;
        }
    }
    return false;
}











































































































































































































// match: 0x00DA1910
void Asura_EntityClass_Registry::RecentGuidList::AddToList(unsigned int uGuid)
{
    ASURA_ASSERT(m_uNumGuids < uASURA_MAX_RECENT_GUIDS, "recent guid list size too small");
    if (m_uNumGuids < uASURA_MAX_RECENT_GUIDS) {
        m_axGuids[m_uNumGuids++] = uGuid;
    }
}

// match: 0x00DA1A00
void Asura_EntityClass_Registry::RecentGuidList::Reset()
{
    m_uNumGuids = 0u;
    m_uExpiryTime = Asura_Timers::GetMSecsSinceStart() + 1000;
}

// match: 0x00DA1A70
bool Asura_EntityClass_Registry::RecentGuidList::HasExpired() const
{
    return Asura_Timers::GetMSecsSinceStart() >= m_uExpiryTime;
}
