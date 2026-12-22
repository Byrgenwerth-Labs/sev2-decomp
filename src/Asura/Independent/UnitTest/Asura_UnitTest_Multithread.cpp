#include "UnitTest/Asura_UnitTest.h"
#include "Core/Asura_Multithread.h"

// data: 0x01E5C9F4
bool evilg_Asura_UnitTest_Multithread;

// data: 0x01E5C9BC
static Asura_Mutex *g_pxUnitTestMutex = NULL;
// data: 0x01E5C9B8
static Asura_Semaphore *g_pxUnitTestSemaphore = NULL;
// data: 0x01E5C9B4
static Asura_Semaphore *g_pxUnitTestSemaphore2 = NULL;
// data: 0x01E5C9B0
static Asura_Semaphore *g_pxUnitTestSemaphoreWaitForThreadsToStart = NULL;

// data: 0x01E5C9C0
static int g_iSum = 0;
// data: 0x01E5C9CC
static int g_aiQueue[10];
// data: 0x01E5C9C8
static unsigned int g_uQueuePos = 0;
// data: 0x01E5C9C4
static unsigned int g_uQueueSize = 0;
// data: 0x01A30DA4
static volatile bool g_bRunning = true;

// match: 0x013947C0
static void AddNumbers(const void *)
{
    g_pxUnitTestSemaphoreWaitForThreadsToStart->Signal();

    while (g_bRunning)
    {
        g_pxUnitTestSemaphore->Wait();
        if (!g_bRunning)
        {
            break;
        }

        g_pxUnitTestMutex->Lock();
        if (g_uQueuePos >= g_uQueueSize)
        {
            g_bRunning = false;
            g_pxUnitTestMutex->Unlock();
            break;
        }

        int iNumberFromQueue = g_aiQueue[g_uQueuePos];
        g_iSum += iNumberFromQueue;
        g_uQueuePos++;
        if (g_uQueuePos == 10)
        {
            g_bRunning = false;
        }
        g_pxUnitTestMutex->Unlock();
    }

    g_pxUnitTestSemaphore2->Signal();
}

// vtable: 0x019B5EBC
class MutexAndSemaphoreMultithreadTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013948E0
    // MutexAndSemaphoreMultithreadTest::MutexAndSemaphoreMultithreadTest
    MutexAndSemaphoreMultithreadTest() : PARENT("MutexAndSemaphore: Multithread") { }
protected:
    virtual void PerformTest();
};

// data: 0x01E5C9F8
MutexAndSemaphoreMultithreadTest MutexAndSemaphoreMultithreadInstance;





// match: 0x013940F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)

void MutexAndSemaphoreMultithreadTest::PerformTest()
{

    g_pxUnitTestMutex = new Asura_Mutex();
    g_pxUnitTestSemaphore = new Asura_Semaphore("unittest_semaphore", 0, 256);
    g_pxUnitTestSemaphore2 = new Asura_Semaphore("unittest_semaphore2", 0, 256);
    g_pxUnitTestSemaphoreWaitForThreadsToStart = new Asura_Semaphore("unittest_semaphore3", 0, 256);

    int aiNumbers[10] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29 };
    int iExpectedSum = 0;
    for (unsigned int u = 0; u < 10; u++)
    {
        iExpectedSum += aiNumbers[u];
    }

    const unsigned int uThreadsToCreate = 4;
    for (unsigned int u = 0; u < uThreadsToCreate; u++)
    {
        Asura_Thread_System::CreateThread("unittest_worker", AddNumbers, NULL, ASURA_MULTITHREAD_STACK_SIZE_LARGE);


        g_pxUnitTestSemaphoreWaitForThreadsToStart->Wait();
    }


    ASURA_UNITTEST_CHECK(!g_pxUnitTestSemaphore2->TryWait());


    for (unsigned int u = 0; u < 10; u++)
    {


        g_pxUnitTestMutex->Lock();


        g_aiQueue[u] = aiNumbers[u];
        g_uQueueSize++;




        g_pxUnitTestSemaphore->Signal();


        g_pxUnitTestMutex->Unlock();
    }


    g_pxUnitTestSemaphore2->Wait();


    for (unsigned int u = 0; u < uThreadsToCreate - 1; u++)
    {
        g_pxUnitTestSemaphore->Signal();
    }


    for (unsigned int u = 0; u < uThreadsToCreate - 1; u++)
    {
        g_pxUnitTestSemaphore2->Wait();
    }


    delete g_pxUnitTestMutex;
    g_pxUnitTestMutex = NULL;
    delete g_pxUnitTestSemaphore;
    g_pxUnitTestSemaphore = NULL;
    delete g_pxUnitTestSemaphore2;
    g_pxUnitTestSemaphore2 = NULL;
    delete g_pxUnitTestSemaphoreWaitForThreadsToStart;
    g_pxUnitTestSemaphoreWaitForThreadsToStart = NULL;

    ASURA_UNITTEST_CHECK(g_iSum == iExpectedSum);
}
