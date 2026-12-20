#pragma once

#include "Core/Asura_Multithread.h"

class Asura_ProducerConsumerQueue {
public:
    Asura_ProducerConsumerQueue(unsigned int uMaxQueueSize, unsigned int uNumberOfThreads, const ASURA_MULTITHREAD_STACK_SIZE xStackSize, const char *szThreadsName);
    ~Asura_ProducerConsumerQueue();
    bool TryToAddToQueue(void (__cdecl *pfTaskFunction)(void *, unsigned int), void *pData, unsigned int uSizeOfData);
    void AddToQueue(void (__cdecl *pfTaskFunction)(void *, unsigned int), void *pData, unsigned int uSizeOfData);
    unsigned int GetMaxQueueSize() const;

    struct TaskDataPacket {
        void (__cdecl *m_pfTaskFunction)(void *, unsigned int);
        void *m_pData;
        unsigned int m_uSizeOfData;
    };

private:
    void AddToQueue_Internal(void (__cdecl *pfTaskFunction)(void *, unsigned int), void *pData, unsigned int uSizeOfData);
    bool GetFromQueue(Asura_ProducerConsumerQueue::TaskDataPacket &xPacket);
    static void ConsumerThreadMain(const void *pQueue);

    // match: 0x00CF97D0
    // Asura_ProducerConsumerQueue::ShouldTerminate
    bool ShouldTerminate() const { return m_bShouldTerminate; }

    Asura_Semaphore m_xWorkAvailableSemaphore;
    Asura_Semaphore m_xFreeSpaceSemaphore;
    Asura_Semaphore m_xThreadsTerminated;
    Asura_ProducerConsumerQueue::TaskDataPacket *m_pxQueueHead;
    unsigned int m_uNumberOfThreads;
    unsigned int m_uMaxQueueSize;
    volatile unsigned int m_uNextFree;
    volatile unsigned int m_uNextTask;
    Asura_Mutex m_xAddMutex;
    Asura_Mutex m_xGetMutex;
    bool m_bShouldTerminate;
};
