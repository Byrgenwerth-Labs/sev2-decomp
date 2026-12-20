#include "Entity/Objective/Asura_ClientEntity_Objective.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Entity/Objective/Asura_ClientEntity_ObjectiveMarker.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"

// data: 0x01BA2EF4
Asura_List<Asura_ClientEntity_Objective> Asura_ClientEntity_Objective::s_xSortedList;
// data: 0x01BA2F00
Asura_Hashed_List<Asura_ClientEntity_Objective> Asura_ClientEntity_Objective::s_xList(3, false);
// data: 0x01BA2EDC
Asura_ClientEntity_Objective::ObjectiveChangedCallback *Asura_ClientEntity_Objective::s_pfnChangeCallbackFunction = NULL;
// data: 0x01BA2EE0
Asura_ClientEntity_Objective::ObjectiveTimerChangeCallback *Asura_ClientEntity_Objective::s_pfnTimerChangeCallback = NULL;
// data: 0x01BA2EE4
Asura_ClientEntity_Objective::ObjectiveMarkerVolumeTestPositionCallback *Asura_ClientEntity_Objective::s_pfnGetPositionCallback = NULL;









// match: 0x00E01D40
Asura_ClientEntity_Objective::Asura_ClientEntity_Objective(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_Entity_Renderable(usClassification)
    , m_eObjectiveState(ASURA_OBJECTIVE_PENDING)
    , m_uTextHash(0u)
    , m_uTextPage(0x3FA06E5A)
    , m_uObjectiveNumber(0xFFFFFFFFu)
    , m_uCurrentValue(0u)
    , m_uTargetValue(0u)
    , m_uCurrentVolumeMarker(ASURA_GUID_UNREGISTERED)
    , m_bInitialised(false)
    , m_bTimerCountingUp(false)
    , m_bObjectiveTimerRunning(false)
    , m_bDisplayPermanently(false)
    , m_bDisplayOnUpdate(false)
    , m_bFollowingBreadcrumbs(false)
    , m_fObjectiveTime(0.0f)
    , m_fObjectiveEndTime(0.0f)
    , m_fTimeScaleFromServerEntity(0.0f)
    , m_fTimeRemaining(0.0f)
{
    s_xList.AddToList(this, true);
}
// match: 0x00E01FF0
Asura_ClientEntity_Objective::~Asura_ClientEntity_Objective()
{
    bool bInList = s_xSortedList.FindObject(this) != NULL;

    ASURA_ASSERT(bInList == IsEntityActive(), "objective's active status is not in sync with presence on list!");
    if (IsEntityActive()) {
        s_xSortedList.RemoveFromList(this);
    }
    s_xList.RemoveFromList(this);
}



// match: 0x00E021B0
Asura_Entity *Asura_ClientEntity_Objective::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {
        return NULL;
    }

    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {
        return NULL;
    }

    Asura_ClientEntity_Objective *pxObjective = new Asura_ClientEntity_Objective(79);
    if (pxObjective != NULL) {
        pxObjective->SetInvisibleFlag(true);
        pxObjective->HandleMessage(pxMessage);
        pxObjective->OnCreate();
    }
    return pxObjective;
}








// match: 0x00E02400
void Asura_ClientEntity_Objective::PostCreateInitialise()
{
    if (m_bFollowingBreadcrumbs && IsReady()) {
        Asura_Entity_Client::AddToUpdateableClientList(this);
    }
}




// match: 0x00E024E0
bool Asura_ClientEntity_Objective::ConsoleCmd_Objective_GetNumber(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        const Asura_ClientEntity_Objective *pxObjective = s_xSortedList.GetEntryByIndex(uIndex);
        if (pxObjective != NULL) {
            Asura_CommandConsole::Printf(L"%u", pxObjective->GetObjectiveNumber());
            return true;
        }
    }
    return false;
}








// match: 0x00E025C0
bool Asura_ClientEntity_Objective::ConsoleCmd_Objective_GetText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        const Asura_ClientEntity_Objective *pxObjective = s_xSortedList.GetEntryByIndex(uIndex);
        if (pxObjective != NULL) {
            const wchar_t *wszText = pxObjective->GetObjectiveText();
            if (wszText == NULL) {
                wszText = L"";
            }
            const unsigned int uTargetCount = pxObjective->GetTargetValue();
            if (uTargetCount != 0u) {
                Asura_CommandConsole::Printf(L"%s (%u / %u)", wszText, pxObjective->GetCurrentValue(), uTargetCount);
            } else {
                Asura_CommandConsole::Printf(L"%s", wszText);
            }
            return true;
        }
    }
    return false;
}













// match: 0x00E02730
bool Asura_ClientEntity_Objective::ConsoleCmd_Objective_PrintCurrentValue(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        const Asura_ClientEntity_Objective *pxObjective = s_xSortedList.GetEntryByIndex(uIndex);
        if (pxObjective != NULL) {
            Asura_CommandConsole::Printf(L"%u", pxObjective->GetCurrentValue());
            return true;
        }
    }
    return false;
}








// match: 0x00E027D0
bool Asura_ClientEntity_Objective::ConsoleCmd_Objective_PrintTargetValue(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        const Asura_ClientEntity_Objective *pxObjective = s_xSortedList.GetEntryByIndex(uIndex);
        if (pxObjective != NULL) {
            Asura_CommandConsole::Printf(L"%u", pxObjective->GetTargetValue());
            return true;
        }
    }
    return false;
}








// match: 0x00E02870
bool Asura_ClientEntity_Objective::ConsoleCmd_Objective_IsPending(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        const Asura_ClientEntity_Objective *pxObjective = s_xSortedList.GetEntryByIndex(uIndex);
        if (pxObjective != NULL) {
            Asura_CommandConsole::Printf(L"%u", pxObjective->IsPending() ? 1u : 0u);
            return true;
        }
    }
    return false;
}








// match: 0x00E02970
bool Asura_ClientEntity_Objective::ConsoleCmd_Objective_IsReady(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        const Asura_ClientEntity_Objective *pxObjective = s_xSortedList.GetEntryByIndex(uIndex);
        if (pxObjective != NULL) {
            Asura_CommandConsole::Printf(L"%u", pxObjective->IsReady() ? 1u : 0u);
            return true;
        }
    }
    return false;
}








// match: 0x00E02A20
bool Asura_ClientEntity_Objective::ConsoleCmd_Objective_IsComplete(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        const Asura_ClientEntity_Objective *pxObjective = s_xSortedList.GetEntryByIndex(uIndex);
        if (pxObjective != NULL) {
            Asura_CommandConsole::Printf(L"%u", pxObjective->IsComplete() ? 1u : 0u);
            return true;
        }
    }
    return false;
}








// match: 0x00E02B20
bool Asura_ClientEntity_Objective::ConsoleCmd_Objective_IsFailed(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        const Asura_ClientEntity_Objective *pxObjective = s_xSortedList.GetEntryByIndex(uIndex);
        if (pxObjective != NULL) {
            Asura_CommandConsole::Printf(L"%u", pxObjective->IsFailed() ? 1u : 0u);
            return true;
        }
    }
    return false;
}








// match: 0x00E02C20
bool Asura_ClientEntity_Objective::ConsoleCmd_Objective_IsSkipped(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        const Asura_ClientEntity_Objective *pxObjective = s_xSortedList.GetEntryByIndex(uIndex);
        if (pxObjective != NULL) {
            Asura_CommandConsole::Printf(L"%u", pxObjective->IsSkipped() ? 1u : 0u);
            return true;
        }
    }
    return false;
}








// match: 0x00E02D20
void Asura_ClientEntity_Objective::AddConsoleCommands()
{
    Asura_CommandConsole_Restrictions xRestrictToMenus(4u);
    Asura_CommandConsole::AddCmd(L"Objective.GetNumber", ConsoleCmd_Objective_GetNumber);
    Asura_CommandConsole::AddCmd(L"Objective.GetText", ConsoleCmd_Objective_GetText);
    Asura_CommandConsole::AddCmd(L"Objective.PrintCurrentValue", ConsoleCmd_Objective_PrintCurrentValue);
    Asura_CommandConsole::AddCmd(L"Objective.PrintTargetValue", ConsoleCmd_Objective_PrintTargetValue);
    Asura_CommandConsole::AddCmd(L"Objective.IsPending", ConsoleCmd_Objective_IsPending);
    Asura_CommandConsole::AddCmd(L"Objective.IsReady", ConsoleCmd_Objective_IsReady);
    Asura_CommandConsole::AddCmd(L"Objective.IsComplete", ConsoleCmd_Objective_IsComplete);
    Asura_CommandConsole::AddCmd(L"Objective.IsFailed", ConsoleCmd_Objective_IsFailed);
    Asura_CommandConsole::AddCmd(L"Objective.IsSkipped", ConsoleCmd_Objective_IsSkipped);
}



// match: 0x00E02E90
bool Asura_ClientEntity_Objective::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_CLIENTCREATE:
            {
                Asura_Chunk_Memory_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
                ReadFromClientCreateStream(xStream, pxMessage->GetSentTime());
                const int iBytesRemaining = xStream.GetMemorySize() - xStream.GetPosition();




                ASURA_ASSERTF(!iBytesRemaining, "Failed to read all data in client creation chunk for entity %d, %d bytes unread, this is bad, call a coder", GetGuid(), iBytesRemaining);
                return true;
            }
        case ASURA_MSG_CLIENTUPDATE:
            {
                const Asura_Message_Objective_ClientUpdate *pxUpdate = static_cast<const Asura_Message_Objective_ClientUpdate *>(pxMessage->GetData());
                if (pxUpdate != NULL) {
                    ASURA_OBJECTIVE_STATE ePreviousState = m_eObjectiveState;
                    unsigned int uPreviousValue = m_uCurrentValue;
                    pxUpdate->FillOutObjective(this);
                    if (m_bInitialised) {
                        if (ePreviousState != m_eObjectiveState || uPreviousValue != m_uCurrentValue) {
                            if (s_pfnChangeCallbackFunction != NULL) {
                                s_pfnChangeCallbackFunction(this, false, m_eObjectiveState, ePreviousState, m_uCurrentValue, uPreviousValue);
                            }
                            if (IsReady() && m_bFollowingBreadcrumbs) {
                                Asura_Entity_Client::AddToUpdateableClientList(this);
                            } else {
                                Asura_Entity_Client::RemoveFromUpdateableClientList(this);
                            }
                        }
                    }
                }
                return true;
            }
        }
    }
    return Asura_Entity::HandleMessage(pxMessage);
}




















// match: 0x00E03260
const wchar_t *Asura_ClientEntity_Objective::GetObjectiveText() const
{
    return Asura_HashedLocalisedText::GetString(m_uTextPage, m_uTextHash);
}
// match: 0x00E032C0
unsigned int Asura_ClientEntity_Objective::GetMarker(unsigned int uIndex) const
{
    if (uIndex < uASURA_OBJECTIVE_NUM_MARKERS) {
        return m_auMarkers[uIndex];
    }

    ASURA_ASSERT(0, "marker index out of range");
    return ASURA_GUID_UNREGISTERED;
}
// match: 0x00E03390
void Asura_ClientEntity_Objective::SetTimerRunning(bool bRunning)
{
    if (m_bObjectiveTimerRunning != bRunning) {
        m_bObjectiveTimerRunning = bRunning;
        if (bRunning) {
            m_fTimeRemaining = m_fObjectiveTime;
        }
        if (s_pfnTimerChangeCallback != NULL) {
            s_pfnTimerChangeCallback(this, bRunning);
        }
    }
}





// match: 0x00E03450
void Asura_ClientEntity_Objective::SetObjectiveTime(float fObjectiveTime)
{
    m_fObjectiveTime = fObjectiveTime;
    if (m_bObjectiveTimerRunning) {
        m_fTimeRemaining = m_fObjectiveTime;
    }
}

// match: 0x00E034D0
void Asura_ClientEntity_Objective::SetEndTime(float fEndTime, float fAssociatedTimeScale)
{
    m_fObjectiveEndTime = fEndTime;
    m_fTimeScaleFromServerEntity = fAssociatedTimeScale;
}
// match: 0x00E03530
float Asura_ClientEntity_Objective::GetUpdatedTime() const
{
    if (m_fTimeScaleFromServerEntity == 0.0f) {
        m_fTimeRemaining = m_fObjectiveEndTime;
    } else {
        m_fTimeRemaining = m_fObjectiveEndTime - Asura_Timers::GetServerAbsoluteTime();
        m_fTimeRemaining *= m_fTimeScaleFromServerEntity;
    }

    float fOutputTime = 0.0f;
    if (m_bTimerCountingUp) {
        fOutputTime = m_fObjectiveTime - m_fTimeRemaining;
    } else {
        fOutputTime = m_fTimeRemaining;
    }

    return Asura_Maths::ClampToRange<float>(fOutputTime, 0.0f, m_fObjectiveTime);
}








// match: 0x00E036C0
void Asura_ClientEntity_Objective::OnEntityActivate()
{
    Asura_Entity_Renderable::OnEntityActivate();
    s_xSortedList.InsertInList(this, Compare);
    if (s_pfnChangeCallbackFunction != NULL) {
        s_pfnChangeCallbackFunction(this, false, m_eObjectiveState, m_eObjectiveState, m_uCurrentValue, m_uCurrentValue);
    }
}





// match: 0x00E03790
void Asura_ClientEntity_Objective::OnEntityDeactivate()
{
    Asura_Entity_Renderable::OnEntityDeactivate();
    s_xSortedList.RemoveFromList(this);
}

// match: 0x00E03800
int Asura_ClientEntity_Objective::Compare(const Asura_ClientEntity_Objective &xOne, const Asura_ClientEntity_Objective &xTwo)
{
    return xOne.m_uObjectiveNumber - xTwo.m_uObjectiveNumber;
}
// match: 0x00E03840
void Asura_ClientEntity_Objective::SetStatus(ASURA_OBJECTIVE_STATE eNewStatus)
{
    if (m_eObjectiveState != eNewStatus) {
        m_eObjectiveState = eNewStatus;
    }
}

// match: 0x00E03890
void Asura_ClientEntity_Objective::SetObjectiveNumber(unsigned int uNewNumber)
{
    const unsigned int uOldNumber = m_uObjectiveNumber;
    m_uObjectiveNumber = uNewNumber;
    if (uOldNumber != m_uObjectiveNumber) {
        if (s_xSortedList.FindObject(this)) {
            s_xSortedList.RemoveFromList(this);
        }
        s_xSortedList.InsertInList(this, Compare);
    }
}






// match: 0x00E03940
void Asura_ClientEntity_Objective::SetMarker(unsigned int uIndex, unsigned int uMarker)
{
    if (uIndex < uASURA_OBJECTIVE_NUM_MARKERS) {
        m_auMarkers[uIndex] = uMarker;
    } else {



        ASURA_ASSERT(0, "marker index out of range");
    }
}

// match: 0x00E03A10
void Asura_ClientEntity_Objective::OnCreate()
{
    m_bInitialised = true;
    if (s_pfnChangeCallbackFunction != NULL) {
        s_pfnChangeCallbackFunction(this, true, m_eObjectiveState, m_eObjectiveState, m_uCurrentValue, m_uCurrentValue);
    }
}




// match: 0x00E03AB0
void Asura_ClientEntity_Objective::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float)
{
    unsigned char ucObjectiveState;
    xStream >> ucObjectiveState;
    SetStatus(static_cast<ASURA_OBJECTIVE_STATE>(ucObjectiveState));

    unsigned int uTextHash;
    unsigned int uTextPage;
    xStream >> uTextHash;
    xStream >> uTextPage;
    SetText(uTextHash, uTextPage);

    unsigned int uObjectiveNumber;
    xStream >> uObjectiveNumber;
    SetObjectiveNumber(uObjectiveNumber);

    xStream >> m_uCurrentValue;
    xStream >> m_uTargetValue;
    xStream >> m_fObjectiveTime;
    xStream >> m_bTimerCountingUp;

    Asura_Collection_Vector<unsigned int> xMarkers;
    xStream >> xMarkers;
    const unsigned int uNumMarkers = xMarkers.GetSize();

    ASURA_ASSERT(uNumMarkers <= uASURA_OBJECTIVE_NUM_MARKERS, "Too many markers in client create message");
    for (unsigned int u = 0u; u < uNumMarkers; ++u) {
        unsigned int uMarkerGuid = xMarkers[u];
        if (uMarkerGuid == ASURA_GUID_UNREGISTERED) {
            break;
        }
        SetMarker(u, uMarkerGuid);
    }

    xStream >> m_bDisplayPermanently;
    xStream >> m_bDisplayOnUpdate;
    xStream >> m_bFollowingBreadcrumbs;
}



// match: 0x00E03E40
void Asura_ClientEntity_Objective::Update()
{
    ASURA_ASSERT(IsReady() && m_bFollowingBreadcrumbs, "Asura_ClientEntity_Objective should only update if Ready and one or more of its markers contains a volume");
    ASURA_ASSERT(s_pfnGetPositionCallback, "Asura_ClientEntity_Objective is updating its marker volumes but no callback has been set for the test position.  A programmer will need to set this");

    m_uCurrentVolumeMarker = ASURA_GUID_UNREGISTERED;
    if (s_pfnGetPositionCallback != NULL) {
        Asura_Vector_3 xPosition(0.0f, 0.0f, 0.0f);
        s_pfnGetPositionCallback(xPosition);

        Asura_ClientEntity_ObjectiveMarker *apxActivatableMarkers[uASURA_OBJECTIVE_NUM_MARKERS];
        unsigned int uCount = 0u;
        for (unsigned int u = 0u; u < uASURA_OBJECTIVE_NUM_MARKERS; ++u) {
            Asura_ClientEntity_ObjectiveMarker *pxMarker = Asura_ClientEntity_ObjectiveMarker::FindEntity(m_auMarkers[u]);
            if (pxMarker != NULL && pxMarker->IsEntityActive()) {
                if (pxMarker->IsBreadcrumb()) {
                    if (pxMarker->CanActivateFromVolume(xPosition)) {
                        apxActivatableMarkers[uCount++] = pxMarker;
                    }
                }
            }
        }

        if (uCount != 0u) {
            float fFarthestDistance = 0.0f;
            for (unsigned int u = 0u; u < uCount; ++u) {
                float fDistance = (apxActivatableMarkers[u]->GetCurrentPosition() - xPosition).Magnitude();
                if (fDistance > fFarthestDistance) {
                    fFarthestDistance = fDistance;
                    m_uCurrentVolumeMarker = apxActivatableMarkers[u]->GetGuid();
                }
            }
        }
    }

    Asura_Entity::Update();
}





















// match: 0x00E042F0
void Asura_ClientEntity_Objective::SetText(unsigned int uTextHash, unsigned int uTextPage)
{
    m_uTextHash = uTextHash;
    m_uTextPage = uTextPage;
}
// match: 0x00E04340
void Asura_ClientEntity_Objective::SetValue(unsigned int uValue)
{
    m_uCurrentValue = uValue;
}
