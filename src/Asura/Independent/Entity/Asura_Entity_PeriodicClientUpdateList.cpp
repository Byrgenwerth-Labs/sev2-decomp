#include "Entity/Asura_Entity_PeriodicClientUpdateList.h"
#include "Entity/Asura_Entity.h"
#include "Core/Asura_Timers.h"
#include "Network/Asura_Network.h"

// data: 0x01946520
static const float ASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES = 0.1f;


























































// match: 0x00D78FF0
Asura_Entity_PeriodicClientUpdateList::Asura_Entity_PeriodicClientUpdateList()
{
    Reset();
}

// match: 0x00D79050
void Asura_Entity_PeriodicClientUpdateList::Reset()
{
    for (unsigned int u = 0u; u < 32u; u++) {
        m_apxHashTable[u] = NULL;
    }
    m_uLastHashIndex = 0u;
    m_pxNextEntry = NULL;
    m_uNumUpdatesPerFrame = 0u;
    m_uNumNodes = 0u;
}

// match: 0x00D79100
Asura_Entity_Server *Asura_Entity_PeriodicClientUpdateList::FindEntity(unsigned int uGuid, bool bIgnoreDestroyedEntities) const
{
    Asura_Entity_PeriodicClientUpdateList_Node *pxEntry = FindEntry(uGuid);
    if (pxEntry != NULL && pxEntry->m_pxEntity != NULL) {
        if (!bIgnoreDestroyedEntities || !pxEntry->m_pxEntity->IsDestroyed()) {
            return pxEntry->m_pxEntity;
        }
    }
    return NULL;
}
// match: 0x00D791A0
void Asura_Entity_PeriodicClientUpdateList::SetAlwaysUpdate(Asura_Entity_Server *pxEntity, bool bEnable)
{
    unsigned int uGuid = pxEntity->GetGuid();
    Asura_Entity_PeriodicClientUpdateList_Node *pxEntry = FindEntry(uGuid);
    if (pxEntry == NULL) {
        pxEntry = AddToList(pxEntity);



        ASURA_ASSERT(pxEntry, "AddToList failed");
    }
    if (bEnable) {
        pxEntry->m_eMode = ClientUpdateList_UpdateMode_Always;
        pxEntry->m_uNextUpdateTime = 0u;
    } else {
        pxEntry->m_eMode = ClientUpdateList_UpdateMode_Burst;
        pxEntry->m_uNextUpdateTime = Asura_Network::IsExternalNetworkActive() ? 5 : 1;
    }
}






// match: 0x00D792D0
void Asura_Entity_PeriodicClientUpdateList::UpdateNeeded(Asura_Entity_Server *pxEntity)
{
    unsigned int uGuid = pxEntity->GetGuid();
    Asura_Entity_PeriodicClientUpdateList_Node *pxEntry = FindEntry(uGuid);
    bool bBurstModeOK = (pxEntry != NULL) ? (pxEntry->m_eMode != ClientUpdateList_UpdateMode_Always) : true;
    if (pxEntry == NULL) {
        pxEntry = AddToList(pxEntity);





        ASURA_ASSERT(pxEntry, "AddToList failed");
    }
    if (bBurstModeOK) {
        pxEntry->m_eMode = ClientUpdateList_UpdateMode_Burst;
        pxEntry->m_uNextUpdateTime = Asura_Network::IsExternalNetworkActive() ? 5 : 1;
    }
}





// match: 0x00D79420
Asura_Entity_PeriodicClientUpdateList_Node *Asura_Entity_PeriodicClientUpdateList::AddToList(Asura_Entity_Server *pxEntity)
{
    ASURA_ASSERT(!FindEntry(pxEntity->GetGuid()), "adding to list twice");
    unsigned int uHash = GetHashIndex(pxEntity->GetGuid());


    Asura_Entity_PeriodicClientUpdateList_Node *pxNewEntry = new Asura_Entity_PeriodicClientUpdateList_Node(pxEntity);
    pxNewEntry->m_pxNext = m_apxHashTable[uHash];
    m_apxHashTable[uHash] = pxNewEntry;
    m_uNumNodes++;
    return pxNewEntry;
}

// match: 0x00D79650
bool Asura_Entity_PeriodicClientUpdateList::RemoveFromList(const Asura_Entity_Server *pxEntity)
{
    unsigned int uGuid = pxEntity->GetGuid();
    unsigned int uHash = GetHashIndex(uGuid);
    Asura_Entity_PeriodicClientUpdateList_Node *pxEntry = m_apxHashTable[uHash];
    Asura_Entity_PeriodicClientUpdateList_Node *pxPrevEntry = NULL;
    while (pxEntry != NULL) {
        if (pxEntry->GetGuid() == uGuid) {
            if (m_pxNextEntry == pxEntry) {
                m_pxNextEntry = pxEntry->m_pxNext;
            }
            if (pxPrevEntry != NULL) {
                pxPrevEntry->m_pxNext = pxEntry->m_pxNext;
            } else {
                m_apxHashTable[uHash] = pxEntry->m_pxNext;
            }
            delete pxEntry;
            m_uNumNodes--;
            return true;
        }
        pxPrevEntry = pxEntry;
        pxEntry = pxEntry->m_pxNext;
    }
    return false;
}

// match: 0x00D797A0
Asura_Entity_PeriodicClientUpdateList_Node *Asura_Entity_PeriodicClientUpdateList::FindEntry(unsigned int uGuid) const
{
    Asura_Entity_PeriodicClientUpdateList_Node *pxEntry = m_apxHashTable[GetHashIndex(uGuid)];
    while (pxEntry != NULL) {
        if (pxEntry->GetGuid() == uGuid) {
            return pxEntry;
        }
        pxEntry = pxEntry->m_pxNext;
    }
    return NULL;
}

// match: 0x00D79830
int Asura_Entity_PeriodicClientUpdateList::GetUpdateMode(unsigned int uGuid) const
{
    Asura_Entity_PeriodicClientUpdateList_Node *pxEntry = FindEntry(uGuid);
    if (pxEntry != NULL) {
        return pxEntry->m_eMode;
    }
    return -1;
}

// match: 0x00D798A0
void Asura_Entity_PeriodicClientUpdateList::CalculateNumUpdatesPerFrame()
{
    float fUpdatesPerSend = Asura_Timers::GetFrameRate() * ASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES;
    float fTotalUpdatesRequired = static_cast<float>(m_uNumNodes);
    m_uNumUpdatesPerFrame = Asura_Maths::FloatToInt(fTotalUpdatesRequired / fUpdatesPerSend);
}

// match: 0x00D799D0
void Asura_Entity_PeriodicClientUpdateList::DoSomeClientUpdates()
{
    if (m_uNumUpdatesPerFrame == 0u) {
        CalculateNumUpdatesPerFrame();
    }
    DoClientUpdates();
}

// match: 0x00D79A40
void Asura_Entity_PeriodicClientUpdateList::FinishClientUpdates()
{
    m_uNumUpdatesPerFrame = m_uNumNodes;
    DoClientUpdates();
    m_uNumUpdatesPerFrame = 0u;
    m_uLastHashIndex = 0u;
    m_pxNextEntry = NULL;
}

// match: 0x00D79AE0
void Asura_Entity_PeriodicClientUpdateList::DoClientUpdates()
{
    unsigned int uNumRemaining = m_uNumUpdatesPerFrame;
    unsigned int uTime = Asura_Timers::GetMSecsSinceStart();
    unsigned int uHashIndex;
    Asura_Entity_PeriodicClientUpdateList_Node *pxEntry = NULL;
    for (uHashIndex = m_uLastHashIndex; uHashIndex < 32u; uHashIndex++) {
        if (m_pxNextEntry != NULL) {
            pxEntry = m_pxNextEntry;
            m_pxNextEntry = NULL;
        } else {
            pxEntry = m_apxHashTable[uHashIndex];
        }

        while (pxEntry != NULL && uNumRemaining != 0u) {
            uNumRemaining--;
            bool bRemoveNode = false;
            Asura_Entity_Server *pxEntity = pxEntry->m_pxEntity;
            m_pxNextEntry = pxEntry->m_pxNext;
            // RULE-EXCEPTION: R17, empty if-branch emits 9-byte short-circuit jump sequence matching target
            if (pxEntity->IsDestroyed() || !pxEntity->IsEntityActive()) {
            } else {
                if (pxEntry->m_eMode == ClientUpdateList_UpdateMode_Always) {
                    pxEntity->MakeClientUpdateMessage();
                } else if (pxEntry->m_eMode == ClientUpdateList_UpdateMode_Burst) {
                    pxEntry->m_uNextUpdateTime--;
                    if (pxEntry->m_uNextUpdateTime == 0u) {
                        if (Asura_Network::IsExternalNetworkActive()) {
                            pxEntry->m_eMode = ClientUpdateList_UpdateMode_Heartbeat;
                            const int iTimeBetweenUpdates = 100;
                            pxEntry->m_uNextUpdateTime = uTime + Asura_Random::GetSeededInt(iTimeBetweenUpdates, 5000);
                        } else {
                            bRemoveNode = true;
                        }
                    }
                    pxEntity->MakeClientUpdateMessage();
                } else {
                    if (uTime >= pxEntry->m_uNextUpdateTime) {
                        pxEntry->m_uNextUpdateTime += 5000;
                        pxEntity->MakeClientUpdateMessage();
                    }
                }
            }
            if (bRemoveNode) {
                RemoveFromList(pxEntity);
            }
            pxEntry = m_pxNextEntry;
        }
        if (uNumRemaining == 0u && pxEntry != NULL) {
            break;
        }
    }
    m_uLastHashIndex = uHashIndex;
    m_pxNextEntry = pxEntry;
}

// match: 0x00D79DF0
unsigned int Asura_Entity_PeriodicClientUpdateList_Node::GetGuid() const
{
    return m_pxEntity->GetGuid();
}
