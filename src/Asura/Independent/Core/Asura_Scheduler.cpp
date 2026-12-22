#include "Core/Asura_Scheduler.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_String.h"
#include "Rendering/Asura_Font_System.h"
#include "Debugging/Asura_Logfile.h"
#include "Core/Asura_MemoryManagement_DebugOn.h"
#include <stdarg.h>





































// data: 0x01A2CDB0
static float dbg_fSchedulerNewCallbackDurationEstimateFactor = 0.125f;
// data: 0x01B7BE0C
Asura_ResizingMempool Asura_Scheduler::s_xListNodeMempool(32, Asura_List<QueueEntry>::GetMemoryElementSize(), __FILE__, __LINE__);
Asura_ResizingMempool Asura_Scheduler::s_xQueueEntryMempool(32, sizeof(QueueEntry), __FILE__, __LINE__);
Asura_ResizingMempool Asura_Scheduler::s_xCallbackMempool(32, 16, __FILE__, __LINE__);

// match: 0x00CD4510
// Asura_Scheduler::Asura_Scheduler
Asura_Scheduler::Asura_Scheduler()
    : m_fMaxPerFrameTime(0.002f)
    , m_iNextHandle(0)
    , m_bMidUpdate(false)
    , m_fPrevInitialScaledTime(0.0f)
    , m_fAvScaledUpdatePeriod(0.03333333f)
    , m_uNumUpdates(0)
    , m_xToBeUnregistered(32)
    , m_xToBeUpdated(32)
    , m_szPerFrameLogFile(NULL)
    , m_szAccumulatedLog(NULL)
    , m_uAccumulatedLogLength(0)
{
}

// match: 0x00CD4720
// Asura_Scheduler::~Asura_Scheduler
Asura_Scheduler::~Asura_Scheduler()
{
    Asura_List_It<QueueEntry> xQueueIter(&m_xQueue);
    while (!xQueueIter.Done()) {
        QueueEntry *pxEntry = xQueueIter.GetCurrent();
        xQueueIter.DeleteCurrent();
        s_xCallbackMempool.Deallocate(pxEntry->m_pxCallback);
        s_xQueueEntryMempool.Deallocate(pxEntry);
    }

    Asura_List_It<QueueEntry> xToBeRegisteredIter(&m_xToBeRegistered);
    while (!xToBeRegisteredIter.Done()) {
        QueueEntry *pxEntry = xToBeRegisteredIter.GetCurrent();
        xToBeRegisteredIter.DeleteCurrent();
        s_xCallbackMempool.Deallocate(pxEntry->m_pxCallback);
        s_xQueueEntryMempool.Deallocate(pxEntry);
    }

    m_xToBeUnregistered.Clear();
    m_xToBeUpdated.Clear();

    FlushSchedulerLog(true);
    delete[] m_szAccumulatedLog;
}

// match: 0x00CD4920
// Asura_Scheduler::ResetUpdateStatistics
void Asura_Scheduler::ResetUpdateStatistics()
{
    m_fPrevInitialScaledTime = 0.0f;
    m_fAvScaledUpdatePeriod = 0.03333333f;
    m_uNumUpdates = 0;

    m_xAvExecutionPeriodFraction.Reset();
    m_xAvPerFrameTime.Reset();
    m_xAvTasksPerFrame.Reset();
}

// match: 0x00CD49D0
// stop: CRC: the two statics are 12 scopes short at their only line-table slot (269-273, before the third loop): compiled-out code; blocks per the PDB
// Asura_Scheduler::Update
void Asura_Scheduler::Update()
{


    m_bMidUpdate = true;

    const float fScaledTimeAtStartOfFrame = Asura_Timers::GetLocalScaledTime();
    const float fInitialInFrameTime = Asura_Timers::GetTimeInFrame();
    const float fInitialScaledTime = fScaledTimeAtStartOfFrame + fInitialInFrameTime * Asura_Timers::GetGameTimeScale();

    m_uNumUpdates++;
    if (m_uNumUpdates > 1) {
        const float fTimeBetweenUpdates = Asura_Maths::Min<float>(fInitialScaledTime - m_fPrevInitialScaledTime, 0.2f);
        m_fAvScaledUpdatePeriod += (fTimeBetweenUpdates - m_fAvScaledUpdatePeriod) * 0.01f;
    }
    m_fPrevInitialScaledTime = fInitialScaledTime;

    int iNumEntriesExecuted = 0;
    int iNumEntriesPreemptivelyExecuted = 0;

    for (Asura_List_ConstIt<QueueEntry> xIt(&m_xQueue); !xIt.Done(); xIt.Next()) {
    }

    AddToSchedulerLog("task exec period %%age: av %.2f%%, stddev %.2f%%\n",
        m_xAvExecutionPeriodFraction.GetMean() * 100.0f,
        m_xAvExecutionPeriodFraction.GetStdDev() * 100.0f);

    bool bExecutedATask = false;

    QueueEntry *pxTask;
    while ((pxTask = m_xQueue.GetHeadObject()) != NULL) {
        const float fInitialInFrameTimeThisIteration = Asura_Timers::GetTimeInFrame();
        const float fInitialScaledTimeThisIteration = fScaledTimeAtStartOfFrame + fInitialInFrameTimeThisIteration * Asura_Timers::GetGameTimeScale();

        if (pxTask->m_fNextScaledExecutionTime >= fInitialScaledTimeThisIteration) {
            break;
        }

        const float fEndInFrameTimeThisIteration = Asura_Timers::GetTimeInFrame();
        const float fRemainingExecutionTime = m_fMaxPerFrameTime - (fEndInFrameTimeThisIteration - fInitialInFrameTime);
        if (bExecutedATask && pxTask->m_fAvInFrameExecutionTime >= fRemainingExecutionTime) {
            break;
        }

        ExecuteTaskAndUpdateStats(pxTask, fInitialInFrameTimeThisIteration, fInitialScaledTimeThisIteration);
        bExecutedATask = true;
        iNumEntriesExecuted++;

        m_xQueue.RemoveFromList(pxTask);
        m_xToBeRegistered.AddToList(pxTask, true);
    }
    {
        HandleVector::ConstIterator xIt(m_xToBeUpdated.GetEnd());
        for (xIt.Previous(); xIt.IsIterating(); xIt.Previous()) {
            const int iHandleToMove = xIt.GetData();
            for (Asura_List_It<QueueEntry> xQueueIter(&m_xQueue); !xQueueIter.Done(); xQueueIter.Next()) {
                QueueEntry *pxEntry = xQueueIter.GetCurrent();
                if (pxEntry->m_iHandle == iHandleToMove) {
                    pxEntry->m_fNextScaledExecutionTime = fInitialScaledTime;
                    pxEntry->m_bUpdatePeriodHasChanged = true;
                    m_xQueue.RemoveFromList(pxEntry);
                    m_xQueue.PushHead(pxEntry);
                    break;
                }
            }
        }
        m_xToBeUpdated.Clear();
    }
    while ((pxTask = m_xQueue.GetHeadObject()) != NULL) {
        const float fInitialInFrameTimeThisIteration = Asura_Timers::GetTimeInFrame();
        const float fInitialScaledTimeThisIteration = fScaledTimeAtStartOfFrame + fInitialInFrameTimeThisIteration * Asura_Timers::GetGameTimeScale();

        if (pxTask->m_fNextScaledExecutionTime >= fInitialScaledTimeThisIteration) {
            break;
        }

        const float fEndInFrameTimeThisIteration = Asura_Timers::GetTimeInFrame();
        const float fRemainingExecutionTime = m_fMaxPerFrameTime - (fEndInFrameTimeThisIteration - fInitialInFrameTime);
        if (pxTask->m_fAvInFrameExecutionTime >= fRemainingExecutionTime) {
            break;
        }

        ExecuteTaskAndUpdateStats(pxTask, fInitialInFrameTimeThisIteration, fInitialScaledTimeThisIteration);
        iNumEntriesExecuted++;

        m_xQueue.RemoveFromList(pxTask);
        m_xToBeRegistered.AddToList(pxTask, true);
    }
    static float dbg_fSchedulerPreemptiveExecutionDurationOverestimate = 1.5f;
    static float dbg_fSchedulerPreemptiveExecutionOverduePercentage = 0.15f;
    while ((pxTask = m_xQueue.GetHeadObject()) != NULL) {
        const float fInitialInFrameTimeThisIteration = Asura_Timers::GetTimeInFrame();
        const float fInitialScaledTimeThisIteration = fScaledTimeAtStartOfFrame + fInitialInFrameTimeThisIteration * Asura_Timers::GetGameTimeScale();

        const float fRemainingExecutionTime = m_fMaxPerFrameTime - (fInitialInFrameTimeThisIteration - fInitialInFrameTime);
        if (dbg_fSchedulerPreemptiveExecutionDurationOverestimate * pxTask->m_fAvInFrameExecutionTime > fRemainingExecutionTime) {
            break;
        }

        const float fNextExpectedScaledUpdateTime = fInitialScaledTime + m_fAvScaledUpdatePeriod;
        const float fScaledTimeOverdueNext = fNextExpectedScaledUpdateTime - pxTask->m_fNextScaledExecutionTime;
        if (dbg_fSchedulerPreemptiveExecutionOverduePercentage * pxTask->m_fScaledUpdatePeriod > fScaledTimeOverdueNext) {
            break;
        }

        ExecuteTaskAndUpdateStats(pxTask, fInitialInFrameTimeThisIteration, fInitialScaledTimeThisIteration);
        iNumEntriesExecuted++;
        iNumEntriesPreemptivelyExecuted++;

        m_xQueue.RemoveFromList(pxTask);
        m_xToBeRegistered.AddToList(pxTask, true);
    }

    m_xAvPerFrameTime.AddSample(Asura_Timers::GetTimeInFrame() - fInitialInFrameTime);
    m_xAvTasksPerFrame.AddSample(iNumEntriesExecuted);

    m_bMidUpdate = false;

    if (m_xToBeRegistered.GetNumEntries()) {
        Asura_List_It<QueueEntry> xToBeRegisteredIter(&m_xToBeRegistered);
        while (!xToBeRegisteredIter.Done()) {
            QueueEntry *pxToBeRegistered = xToBeRegisteredIter.GetCurrent();
            xToBeRegisteredIter.DeleteCurrent();
            m_xQueue.InsertInList(pxToBeRegistered, QueueEntry::Compare);
        }
    }

    if (m_xToBeUnregistered.GetSize() > 0) {
        for (HandleVector::ConstIterator xIt = m_xToBeUnregistered.GetBegin(); xIt.IsIterating(); xIt.Next()) {
            UnregisterCallback(xIt.GetData());
        }
        m_xToBeUnregistered.Clear();
    }
}
































































































// match: 0x00CD5450
// Asura_Scheduler::RegisterCallback
int Asura_Scheduler::RegisterCallback(const float fUpdatePeriod, const Asura_Callback_Base_1Arg<void,float> *pxCallback)
{
    if (pxCallback->GetSize() > s_xQueueEntryMempool.GetSizeOfElement()) {

        ASURA_ASSERT(false, "Asura_Scheduler::RegisterCallback - callback is larger than the element size allowed by the mempool");
        return -1;
    }

    if (0.0f > fUpdatePeriod) {
        ASURA_ASSERT(false, "Asura_Scheduler::RegisterCallback - negative update period");
        return -1;
    }

    QueueEntry *pxNewEntry = static_cast<QueueEntry *>(s_xQueueEntryMempool.Allocate());
    if (pxNewEntry == NULL) {
        return -1;
    }

    pxNewEntry->m_iHandle = m_iNextHandle++;
    pxNewEntry->m_pxCallback = pxCallback->Clone(s_xCallbackMempool.Allocate());
    pxNewEntry->m_fScaledUpdatePeriod = fUpdatePeriod;
    pxNewEntry->m_fLastScaledExecutionTime = -1.0f;
    pxNewEntry->m_bUpdatePeriodHasChanged = true;
    pxNewEntry->m_fNextScaledExecutionTime = Asura_Timers::GetLocalScaledTime() + Asura_Random::GetFloat(0.0f, fUpdatePeriod);
    pxNewEntry->m_fAvInFrameExecutionTime = dbg_fSchedulerNewCallbackDurationEstimateFactor * m_fMaxPerFrameTime;
    pxNewEntry->m_uNumExecutions = 0;

    if (m_bMidUpdate) {
        m_xToBeRegistered.AddToList(pxNewEntry, true);
    } else {
        m_xQueue.InsertInList(pxNewEntry, QueueEntry::Compare);
    }

    return pxNewEntry->m_iHandle;
}



// match: 0x00CD5740
// Asura_Scheduler::SetUpdatePeriodForCallback
void Asura_Scheduler::SetUpdatePeriodForCallback(const int iHandle, const float fUpdatePeriod)
{
    if (iHandle == -1) {
        return;
    }

    if (0.0f > fUpdatePeriod) {

        ASURA_ASSERT(false, "Asura_Scheduler::SetUpdatePeriodForCallback - negative update period");
        return;
    }

    Asura_List_It<QueueEntry> xQueueIter(&m_xQueue);
    while (!xQueueIter.Done()) {
        QueueEntry *pxEntry = xQueueIter.GetCurrent();
        if (pxEntry->m_iHandle == iHandle) {
            pxEntry->m_fScaledUpdatePeriod = fUpdatePeriod;
            pxEntry->m_bUpdatePeriodHasChanged = true;
            pxEntry->m_fNextScaledExecutionTime = Asura_Maths::Min<float>(pxEntry->m_fNextScaledExecutionTime, Asura_Timers::GetLocalScaledTime() + Asura_Timers::GetTimeInFrame() + fUpdatePeriod);
            return;
        }
        xQueueIter.Next();
    }

    Asura_List_It<QueueEntry> xToBeRegisteredIter(&m_xToBeRegistered);
    while (!xToBeRegisteredIter.Done()) {
        QueueEntry *pxEntry = xToBeRegisteredIter.GetCurrent();
        if (pxEntry->m_iHandle == iHandle) {
            pxEntry->m_fScaledUpdatePeriod = fUpdatePeriod;
            pxEntry->m_bUpdatePeriodHasChanged = true;
            return;
        }
        xToBeRegisteredIter.Next();
    }


















    ASURA_ASSERT(false, "Asura_Scheduler::SetUpdatePeriodForCallback() - could not find entry");
}

// match: 0x00CD5A00
// Asura_Scheduler::RequestUpdateCallback
void Asura_Scheduler::RequestUpdateCallback(const int iHandle)
{
    if (m_xToBeUpdated.Contains(iHandle)) {
        return;
    }

    if (m_xToBeUpdated.IsFull()) {
        m_xToBeUpdated.Reserve(m_xToBeUpdated.GetCapacity() * 2);
    }
    m_xToBeUpdated.PushBack(iHandle);
}

// match: 0x00CD5AB0
// Asura_Scheduler::UnregisterCallback
void Asura_Scheduler::UnregisterCallback(const int iHandle)
{
    if (m_bMidUpdate) {
        if (m_xToBeUnregistered.IsFull()) {
            m_xToBeUnregistered.Reserve(m_xToBeUnregistered.GetCapacity() * 2);
        }
        m_xToBeUnregistered.PushBack(iHandle);
    } else {
        Asura_List_It<QueueEntry> xQueueIter(&m_xQueue);
        while (!xQueueIter.Done()) {
            QueueEntry *pxEntry = xQueueIter.GetCurrent();
            if (pxEntry->m_iHandle == iHandle) {
                xQueueIter.DeleteCurrent();
                s_xCallbackMempool.Deallocate(pxEntry->m_pxCallback);
                s_xQueueEntryMempool.Deallocate(pxEntry);
                return;
            } else {
                xQueueIter.Next();
            }
        }
    }
}
// match: 0x00CD5C20
// Asura_Scheduler::Initialise
void Asura_Scheduler::Initialise()
{
    Asura_List<QueueEntry>::SetMemorySupplyFunction(AllocateFromQueueListNodeMempool);
    Asura_List<QueueEntry>::SetMemoryReturnFunction(DeallocateToQueueListNodeMempool);
}








// match: 0x00CD5D20
// Asura_Scheduler::Shutdown
void Asura_Scheduler::Shutdown()
{
    ASURA_ASSERT(s_xQueueEntryMempool.IsEmpty(), "Asura_Scheduler::Shutdown - there are queue entries still allocated");
    ASURA_ASSERT(s_xCallbackMempool.IsEmpty(), "Asura_Scheduler::Shutdown - there are callbacks still allocated");
}

// match: 0x00CD5E40
// Asura_Scheduler::ExecuteTaskAndUpdateStats
void Asura_Scheduler::ExecuteTaskAndUpdateStats(QueueEntry *pxTask, const float fInitialInFrameTimeThisIteration, const float fInitialScaledTimeThisIteration)
{
    float fActualUpdatePeriod;
    if (0.0f > pxTask->m_fLastScaledExecutionTime) {
        fActualUpdatePeriod = pxTask->m_fScaledUpdatePeriod;
    } else {
        fActualUpdatePeriod = fInitialScaledTimeThisIteration - pxTask->m_fLastScaledExecutionTime;
    }

    pxTask->m_pxCallback->Execute(fActualUpdatePeriod);

    pxTask->m_uNumExecutions++;
    float fDurationOfThisUpdate = Asura_Timers::GetTimeInFrame() - fInitialInFrameTimeThisIteration;
    if (fDurationOfThisUpdate > m_fMaxPerFrameTime) {
        fDurationOfThisUpdate = pxTask->m_fAvInFrameExecutionTime;
    }
    pxTask->m_fAvInFrameExecutionTime += (fDurationOfThisUpdate - pxTask->m_fAvInFrameExecutionTime) / pxTask->m_uNumExecutions;

    pxTask->m_fLastScaledExecutionTime = fInitialScaledTimeThisIteration;
    pxTask->m_fNextScaledExecutionTime = fInitialScaledTimeThisIteration + Asura_Random::GetFloat(pxTask->m_fScaledUpdatePeriod * 0.95f, pxTask->m_fScaledUpdatePeriod * 1.05f);

    float fExecutionPeriodFraction;
    if (pxTask->m_bUpdatePeriodHasChanged) {
        fExecutionPeriodFraction = 1.0f;
        pxTask->m_bUpdatePeriodHasChanged = false;
    } else {
        fExecutionPeriodFraction = fActualUpdatePeriod / pxTask->m_fScaledUpdatePeriod;
    }
    m_xAvExecutionPeriodFraction.AddSample(fExecutionPeriodFraction);
}

// match: 0x00CD6080
// Asura_Scheduler::RenderDebugInfo
void Asura_Scheduler::RenderDebugInfo(Asura_Vector_2 &xTextPosition)
{
    unsigned int uColour = 0xFFFFFFFF;
    Asura_Font_System::Print(xTextPosition.x, xTextPosition.y, 1.0f, uColour, 0x1002, "Number of tasks: %d", m_xQueue.GetNumEntries());
    xTextPosition.y += Asura_Font_System::GetFontHeight();

    Asura_Font_System::Print(xTextPosition.x, xTextPosition.y, 1.0f, uColour, 0x1002, "Tasks executed per frame: average %f, stddev %f",
        Asura_Maths::FtoD(m_xAvTasksPerFrame.GetMean()),
        Asura_Maths::FtoD(m_xAvTasksPerFrame.GetStdDev()));
    xTextPosition.y += Asura_Font_System::GetFontHeight();

    uColour = (m_xAvPerFrameTime.GetMean() > m_fMaxPerFrameTime) ? 0xFFFF0000 : 0xFF00FF00;
    Asura_Font_System::Print(xTextPosition.x, xTextPosition.y, 1.0f, uColour, 0x1002, "Execution time: average %f (%f%% of max), stddev %f",
        Asura_Maths::FtoD(m_xAvPerFrameTime.GetMean()),
        Asura_Maths::FtoD((m_xAvPerFrameTime.GetMean() / m_fMaxPerFrameTime) * 100.0f),
        Asura_Maths::FtoD(m_xAvPerFrameTime.GetStdDev()));
    xTextPosition.y += Asura_Font_System::GetFontHeight();

    uColour = (m_xAvExecutionPeriodFraction.GetMean() > 1.15f) ? 0xFFFF0000 : 0xFF00FF00;
    Asura_Font_System::Print(xTextPosition.x, xTextPosition.y, 1.0f, uColour, 0x1002, "Execution period: average %f%%, stddev %f",
        Asura_Maths::FtoD(m_xAvExecutionPeriodFraction.GetMean() * 100.0f),
        Asura_Maths::FtoD(m_xAvExecutionPeriodFraction.GetStdDev() * 100.0f));
    xTextPosition.y += Asura_Font_System::GetFontHeight();

    uColour = 0xFFFFFFFF;
    Asura_Font_System::Print(xTextPosition.x, xTextPosition.y, 1.0f, uColour, 0x1002, "Average time between scheduler updates: %f",
        Asura_Maths::FtoD(m_fAvScaledUpdatePeriod));
    xTextPosition.y += Asura_Font_System::GetFontHeight();
}

// match: 0x00CD6460
// Asura_Scheduler::AddToSchedulerLog
void __cdecl Asura_Scheduler::AddToSchedulerLog(const char *szFormat, ...)
{
    if (m_szPerFrameLogFile == NULL) {
        return;
    }

    if (m_uAccumulatedLogLength + 256 >= 32768) {
        FlushSchedulerLog(false);
    }

    va_list xArgs;
    va_start(xArgs, szFormat);
    m_uAccumulatedLogLength += Asura_PrintfToBfr(m_szAccumulatedLog + m_uAccumulatedLogLength, szFormat, xArgs, 256, true);
    va_end(xArgs);
}

// match: 0x00CD6520
// Asura_Scheduler::FlushSchedulerLog
void Asura_Scheduler::FlushSchedulerLog(bool bLeaveEmpty)
{
    if (m_szPerFrameLogFile != NULL && m_uAccumulatedLogLength != 0 && m_szAccumulatedLog != NULL) {
        __Asura_Logfile_Retail_PreFormatted(m_szPerFrameLogFile, m_szAccumulatedLog, m_uAccumulatedLogLength);
        m_uAccumulatedLogLength = 0;

        if (!bLeaveEmpty) {
            const char *szFLUSH_MSG = "\n************\nLOG FLUSHED!\n************\n\n";
            strcpy(m_szAccumulatedLog, szFLUSH_MSG);
            m_uAccumulatedLogLength = Asura_StringUtil::GetLength(m_szAccumulatedLog);
        }
    }
}



























































// match: 0x00CD6600
// Asura_Scheduler::SetPerFrameLogFile
void Asura_Scheduler::SetPerFrameLogFile(const char *szPerFrameLogFile)
{
    if (szPerFrameLogFile == m_szPerFrameLogFile) {
        return;
    }

    FlushSchedulerLog(true);
    m_szPerFrameLogFile = szPerFrameLogFile;

    if (m_szPerFrameLogFile != NULL) {
        if (m_szAccumulatedLog == NULL) {




            m_szAccumulatedLog = new char[32768];
            m_uAccumulatedLogLength = 0;
        }
    } else {
        if (m_szAccumulatedLog != NULL) {
            delete[] m_szAccumulatedLog;
            m_szAccumulatedLog = NULL;
            m_uAccumulatedLogLength = 0;
        }
    }
}
