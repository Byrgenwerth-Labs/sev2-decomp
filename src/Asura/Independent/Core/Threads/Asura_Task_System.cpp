#include "Core/Threads/Asura_Task_System.h"
#include "Core/Threads/Asura_LockFreePipe.h"
#include "Core/Asura_StringBuffer.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x01B9A400
Asura_LockFreePipe<Asura_Task *> *Asura_Task_System::s_pxPipe = NULL;
// data: 0x01B9A404
Asura_Semaphore *Asura_Task_System::s_pxThreadsTerminated = NULL;
// data: 0x01B9A408
unsigned int Asura_Task_System::s_uNumberOfWorkerThreads = 0;
// data: 0x01B9A40C
// volatile: PDB lists volatile bool Asura_Task_System::s_bTerminateThreads
volatile bool Asura_Task_System::s_bTerminateThreads = false;
// data: 0x01B9A40D
bool Asura_Task_System::s_bExclusiveMode = false;

// data: 0x01A2CFC0
static bool dvs_bMultithreaded = true;










// match: 0x00CFAE20
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Task_System::Initialise()
{
    s_bTerminateThreads = false;

    ASURA_ASSERT(Asura_Thread_System::GetNumHardwareThreads(), "Code bug: can't be zero hardware threads");













    s_uNumberOfWorkerThreads = Asura_Thread_System::GetNumHardwareThreads() - 1;


    if (!s_uNumberOfWorkerThreads) return;

    s_pxPipe = new Asura_LockFreePipe<Asura_Task *>(64);

    s_pxThreadsTerminated = new Asura_Semaphore("ATS_ThreadsTerminated", 0, s_uNumberOfWorkerThreads);

    for (unsigned int uThread = 0; uThread < s_uNumberOfWorkerThreads; uThread++)
    {
        Asura_StringBuffer<32> xBuffer("Asura_Task_System_%d", ASURA_FORMATSTRING, uThread);
        Asura_Thread_System::CreateThread(xBuffer.GetString(), WorkerThreadFunction, NULL, ASURA_MULTITHREAD_STACK_SIZE_LARGE);
    }


    Asura_CommandConsole::AddVar(L"TaskSystem.Multithreaded", &dvs_bMultithreaded);


}

// match: 0x00CFB0F0
void Asura_Task_System::Reset()
{
}

// match: 0x00CFB120
void Asura_Task_System::Shutdown()
{
    s_bTerminateThreads = true;
    if (s_uNumberOfWorkerThreads != 0)
    {
        Asura_Task *pxNullTask = NULL;
        for (unsigned int uThread = 0; uThread < s_uNumberOfWorkerThreads; uThread++)
        {
            s_pxPipe->Add(pxNullTask);
        }
        for (unsigned int uThread = 0; uThread < s_uNumberOfWorkerThreads; uThread++)
        {
            s_pxThreadsTerminated->Wait();
        }
        delete s_pxThreadsTerminated;
        s_pxThreadsTerminated = NULL;
        delete s_pxPipe;
        s_pxPipe = NULL;
    }
}

// match: 0x00CFB350
unsigned int Asura_Task_System::GetNumberOfWorkerThreads()
{
    return s_uNumberOfWorkerThreads;
}





// match: 0x00CFB390
void Asura_Task_System::SubmitTask(Asura_Task *pxTask)
{

    if (!pxTask)
    {
        ASURA_ASSERT(pxTask, "Code bug: task pointer was null.");
        return;
    }





    if (pxTask->m_uActiveSubmissions)
    {
        pxTask->YieldUntilTaskFinished();
        return;
    }



    pxTask->OnSubmissionCallback();




    pxTask->m_bTerminate = false;



    if (s_bExclusiveMode || !dvs_bMultithreaded || !s_uNumberOfWorkerThreads)
    {
        pxTask->DoTaskCallback();
        return;
    }



    unsigned int uSubmissions = pxTask->GetNumberOfThreadsToUse();


    uSubmissions = Asura_Maths::Max<unsigned int>(uSubmissions, 1);
    uSubmissions = Asura_Maths::Min<unsigned int>(uSubmissions, s_uNumberOfWorkerThreads);

    for (unsigned int uThread = 0; uThread < uSubmissions; uThread++)
    {
        Asura_Atomic::Increment(pxTask->m_uActiveSubmissions);
        s_pxPipe->Add(pxTask);
    }
}

// match: 0x00CFB5E0
void Asura_Task_System::WorkerThreadFunction(const void *pData)
{
    do
    {
        Asura_Task *pxTask;
        s_pxPipe->Get(pxTask);
        if (!pxTask)
        {
            break;
        }
        if (!pxTask->GetShouldTerminate())
        {
            pxTask->DoTaskCallback();
        }
        if (pxTask->m_pxTaskFinished)
        {
            pxTask->m_pxTaskFinished->Signal();
        }
    } while (!s_bTerminateThreads);
    s_pxThreadsTerminated->Signal();
}
