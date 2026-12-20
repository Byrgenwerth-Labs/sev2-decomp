#include "Core/Threads/Asura_ProducerConsumerQueue.h"













// match: 0x00CF9030
// stop: match.exe cannot resolve multiple function-local .bss statics named ucIgnore (data and reloc CRCs match)
// Asura_ProducerConsumerQueue::Asura_ProducerConsumerQueue
Asura_ProducerConsumerQueue::Asura_ProducerConsumerQueue(unsigned int uMaxQueueSize, unsigned int uNumberOfThreads, const ASURA_MULTITHREAD_STACK_SIZE xStackSize, const char *szThreadsName)
    : m_xWorkAvailableSemaphore("APCQ_WorkAvail", 0, uMaxQueueSize + uNumberOfThreads)
    , m_xFreeSpaceSemaphore("APCQ_FreeSpace", uMaxQueueSize, uMaxQueueSize)
    , m_xThreadsTerminated("APCQ_ThreadsTerminated", 0, uNumberOfThreads)
{
    ASURA_ASSERT(uMaxQueueSize != 0, "Code bug: Queue size can't be zero");
    ASURA_ASSERT(uNumberOfThreads != 0, "Code bug: Number of threads can't be zero");

    m_bShouldTerminate = false;

    m_uNumberOfThreads = uNumberOfThreads;

    m_pxQueueHead = new TaskDataPacket[uMaxQueueSize];




    for (unsigned int u = 0; u < uMaxQueueSize; u++)
    {
        m_pxQueueHead[u].m_pfTaskFunction = 0;
    }

    m_uNextFree = 0;
    m_uNextTask = 0;
    m_uMaxQueueSize = uMaxQueueSize;


    for (unsigned int uThread = 0; uThread < uNumberOfThreads; uThread++)
    {
        Asura_Thread_System::CreateThread(szThreadsName, ConsumerThreadMain, this, xStackSize);
    }
}
// match: 0x00CF92B0
// Asura_ProducerConsumerQueue::~Asura_ProducerConsumerQueue
Asura_ProducerConsumerQueue::~Asura_ProducerConsumerQueue() {
    m_bShouldTerminate = true;
    for (unsigned int u = 0; u < m_uNumberOfThreads; u++)
    {
        m_xWorkAvailableSemaphore.Signal();
    }


    for (unsigned int u = 0; u < m_uNumberOfThreads; u++)
    {
        m_xThreadsTerminated.Wait();
    }

    delete[] m_pxQueueHead;
}

// match: 0x00CF93D0
// Asura_ProducerConsumerQueue::TryToAddToQueue
bool Asura_ProducerConsumerQueue::TryToAddToQueue(void (__cdecl *pfTaskFunction)(void *, unsigned int), void *pData, unsigned int uSizeOfData)
{
    if (!m_xFreeSpaceSemaphore.TryWait())
    {
        return false;
    }
    AddToQueue_Internal(pfTaskFunction, pData, uSizeOfData);
    return true;
}

// match: 0x00CF9450
// Asura_ProducerConsumerQueue::AddToQueue
void Asura_ProducerConsumerQueue::AddToQueue(void (__cdecl *pfTaskFunction)(void *, unsigned int), void *pData, unsigned int uSizeOfData)
{
    m_xFreeSpaceSemaphore.Wait();
    AddToQueue_Internal(pfTaskFunction, pData, uSizeOfData);
}

// match: 0x00CF94C0
// Asura_ProducerConsumerQueue::AddToQueue_Internal
void Asura_ProducerConsumerQueue::AddToQueue_Internal(void (__cdecl *pfTaskFunction)(void *, unsigned int), void *pData, unsigned int uSizeOfData)
{
    unsigned int uEntry;



    m_xAddMutex.Lock();

    uEntry = m_uNextFree;
    m_uNextFree = (m_uNextFree + 1) % m_uMaxQueueSize;

    m_xAddMutex.Unlock();

    ASURA_ASSERT(m_pxQueueHead[ uEntry ].m_pfTaskFunction == 0, "Code bug: this slot isn't free");



    m_pxQueueHead[uEntry].m_pfTaskFunction = pfTaskFunction;
    m_pxQueueHead[uEntry].m_pData = pData;
    m_pxQueueHead[uEntry].m_uSizeOfData = uSizeOfData;

    m_xWorkAvailableSemaphore.Signal();
}
// match: 0x00CF9610
// Asura_ProducerConsumerQueue::GetMaxQueueSize
unsigned int Asura_ProducerConsumerQueue::GetMaxQueueSize() const {
    return m_uMaxQueueSize;
}
// match: 0x00CF9650
// stop: match.exe cannot resolve function-local .bss static ucIgnore with backreferenced parameter type (data and reloc CRCs match)
// Asura_ProducerConsumerQueue::GetFromQueue
bool Asura_ProducerConsumerQueue::GetFromQueue(Asura_ProducerConsumerQueue::TaskDataPacket &xPacket)
{
    unsigned int uEntry;
    if (ShouldTerminate())
    {
        return false;
    }

    m_xGetMutex.Lock();

    uEntry = m_uNextTask;
    m_uNextTask = (m_uNextTask + 1) % m_uMaxQueueSize;

    m_xGetMutex.Unlock();


    ASURA_ASSERT(m_pxQueueHead[ uEntry ].m_pfTaskFunction != 0, "Code bug: this slot isn't full");

    if (m_pxQueueHead[uEntry].m_pfTaskFunction != 0)
    {
        xPacket = m_pxQueueHead[uEntry];
        m_pxQueueHead[uEntry].m_pfTaskFunction = 0;
        m_xFreeSpaceSemaphore.Signal();
        return true;
    }

    return false;
}




// match: 0x00CF9810
// stop: match.exe cannot resolve multiple function-local .bss statics named ucIgnore (data and reloc CRCs match)
// Asura_ProducerConsumerQueue::ConsumerThreadMain
void Asura_ProducerConsumerQueue::ConsumerThreadMain(const void *pQueue)
{
    Asura_ProducerConsumerQueue *pxQueue = static_cast<Asura_ProducerConsumerQueue *>(const_cast<void *>(pQueue));



    ASURA_ASSERT(pxQueue, "Code bug: invalid pointer");



    do
    {
        TaskDataPacket xPacket;
        pxQueue->m_xWorkAvailableSemaphore.Wait();

        if (pxQueue->GetFromQueue(xPacket))
        {

            ASURA_ASSERT(xPacket.m_pfTaskFunction, "Code bug: null function pointer");
            xPacket.m_pfTaskFunction(xPacket.m_pData, xPacket.m_uSizeOfData);
        }
    } while (!pxQueue->ShouldTerminate());

    pxQueue->m_xThreadsTerminated.Signal();
}
