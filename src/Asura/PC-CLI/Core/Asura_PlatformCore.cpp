#include <time.h>

#include "Core/Asura_Core.h"
#include "Core/Asura_Windows.h"
#include "Core/Asura_PC-CLI_BotSpawner.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_PC_PIX.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"



















// match: 0x013E4F60
// Asura_Core::Platform_EarlyInitialise
void Asura_Core::Platform_EarlyInitialise()
{
    Asura_PC_PIX::Initialise();



    unsigned long uProcessID = GetCurrentProcessId();
    unsigned int uSeed = static_cast<unsigned int>(time(NULL)) ^ uProcessID;
    Asura_Random::SetSeed(uSeed);


    Asura_CPUProfile_Renderer::Initialise();



    Asura_PC_Steamworks::Initialise(false);





    Asura_Windows::SetDefaultWindowsFunctionPointers();

    Asura_PCCLI_BotSpawner::Initialise();
}

// match: 0x013E5060
// Asura_Core::Platform_LateInitialise
void Asura_Core::Platform_LateInitialise()
{

}

// match: 0x013E5090
// Asura_Core::PlatformShutdown
void Asura_Core::PlatformShutdown()
{
    Asura_PCCLI_BotSpawner::Shutdown();
    Asura_CPUProfile_Renderer::Shutdown();






    Asura_PC_Steamworks::Shutdown();

}

// match: 0x013E50F0
// Asura_Core::PlatformReset
void Asura_Core::PlatformReset()
{
}

// match: 0x013E5120
// Asura_Core::Platform_IsMainThread
bool Asura_Core::Platform_IsMainThread()
{
    return Asura_Windows::IsMainThread();
}

// match: 0x013E5170
// Asura_Core::Platform_IsInputIntercepted
bool Asura_Core::Platform_IsInputIntercepted()
{
    return false;
}
