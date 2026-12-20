#include "FMV/Asura_FMV.h"
#include "Core/Asura_Windows.h"


































// match: 0x01423AD0
// Asura_FMV::Platform_Update
bool Asura_FMV::Platform_Update()
{
    Asura_Windows::CheckForWindowsMessages();





    return false;



}



// match: 0x01423B20
// Asura_FMV::Platform_CheckForFMVSkip
bool Asura_FMV::Platform_CheckForFMVSkip()
{

























    return false;
}



// match: 0x01423B50
// Asura_FMV::Platform_PrePlay
void Asura_FMV::Platform_PrePlay()
{
}



// match: 0x01423B80
// Asura_FMV::Platform_PostPlay
void Asura_FMV::Platform_PostPlay()
{
}
