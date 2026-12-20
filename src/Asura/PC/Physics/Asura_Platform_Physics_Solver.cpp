#include "Physics/Asura_Physics_Solver.h"
#include "Core/Threads/Asura_Task_System.h"
#include "Core/Asura_Multithread.h"

static const unsigned int uSOLVER_BUFFER_SIZE = 128 * 1024;










// data: 0x01A31360
static unsigned int g_uNumberOfBuffers = 2;
// data: 0x01E61C80
static unsigned char *g_pucSolverMem = NULL;
// data: 0x01E61C84
static bool *g_pbSolverAvailable = NULL;

// data: 0x01E61C90
static Asura_Mutex g_xGetBuffer;
// match: 0x014236F0
void Asura_Physics_Solver::Platform_Initialise()
{


    g_uNumberOfBuffers = Asura_Task_System::GetNumberOfWorkerThreads() + 1;

    g_pucSolverMem = static_cast<unsigned char *>(Asura_AllocateAlign(g_uNumberOfBuffers * uSOLVER_BUFFER_SIZE, ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0));

    g_pbSolverAvailable = new bool[g_uNumberOfBuffers];

    for (unsigned int u = 0; u < g_uNumberOfBuffers; ++u)
    {
        g_pbSolverAvailable[u] = true;
    }
}
// match: 0x014237F0
void Asura_Physics_Solver::Platform_Shutdown()
{
    if (g_pucSolverMem != NULL)
    {
        Asura_DeallocateAlign(g_pucSolverMem, __FILE__, __LINE__);
        g_pucSolverMem = NULL;
    }
    delete[] g_pbSolverAvailable;
    g_pbSolverAvailable = NULL;
}
// match: 0x014238A0
void Asura_Physics_Solver::Platform_Begin()
{

}
// match: 0x014238D0
void Asura_Physics_Solver::Platform_End()
{
}
// match: 0x01423900
void Asura_Physics_Solver::Platform_BeginFrame()
{

}

// match: 0x01423930
void Asura_Physics_Solver::Platform_EndFrame()
{

}
// match: 0x01423960
unsigned char *Asura_Physics_Solver::Platform_GetSolverBuffer()
{



    g_xGetBuffer.Lock();
    unsigned int uSolverToUse = 0;

    for (unsigned int u = 0; u < g_uNumberOfBuffers; ++u)
    {
        if (g_pbSolverAvailable[u])
        {
            g_pbSolverAvailable[u] = false;
            uSolverToUse = u;
            break;
        }
    }
    g_xGetBuffer.Unlock();


    return g_pucSolverMem + uSolverToUse * uSOLVER_BUFFER_SIZE;
}
// match: 0x01423A20
unsigned int Asura_Physics_Solver::Platform_GetSolverBufferSize()
{
    return uSOLVER_BUFFER_SIZE;
}

// match: 0x01423A60
bool Asura_Physics_Solver::Platform_SolveAllContacts(Asura_Physics_Solver_Data *pxTask)
{
    Reference_SolveAllContacts(pxTask);

    unsigned int uSolverToUse = static_cast<unsigned int>(static_cast<unsigned char *>(static_cast<void *>(pxTask)) - g_pucSolverMem) / uSOLVER_BUFFER_SIZE;

    g_pbSolverAvailable[uSolverToUse] = true;

    return true;
}
