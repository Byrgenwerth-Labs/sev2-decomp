#include "Core/Asura_Time_System.h"

#include <time.h>



























// match: 0x013EE920
void Asura_Time_System::Platform_GetCurrentDateAndTime()
{
    SYSTEMTIME xST;

    GetLocalTime(&xST);

    s_xTime.m_ucSecond     = static_cast<unsigned char>(xST.wSecond);
    s_xTime.m_ucMinute     = static_cast<unsigned char>(xST.wMinute);
    s_xTime.m_ucHour       = static_cast<unsigned char>(xST.wHour);
    s_xTime.m_ucDayOfWeek  = static_cast<unsigned char>(xST.wDayOfWeek);
    s_xTime.m_ucDayOfMonth = static_cast<unsigned char>(xST.wDay - 1);
    s_xTime.m_ucMonth      = static_cast<unsigned char>(xST.wMonth - 1);
    s_xTime.m_usYear       = xST.wYear;
}

// match: 0x013EEA00
int Asura_Time_System::Platform_GetTimeZoneBias()
{
    TIME_ZONE_INFORMATION xTZ;
    GetTimeZoneInformation(&xTZ);
    return xTZ.Bias;
}













// match: 0x013EEAB0
void Asura_Time::Platform_FillFromLibCTime(unsigned int uLibCTime)
{
    time_t xTimeT = uLibCTime;
    const tm *pxLibCTimeBlock = gmtime(&xTimeT);
    m_usYear       = static_cast<unsigned short>(pxLibCTimeBlock->tm_year + 1900);
    m_ucMonth      = static_cast<unsigned char>(pxLibCTimeBlock->tm_mon);
    m_ucDayOfMonth = static_cast<unsigned char>(pxLibCTimeBlock->tm_mday - 1);
    m_ucHour       = static_cast<unsigned char>(pxLibCTimeBlock->tm_hour);
    m_ucMinute     = static_cast<unsigned char>(pxLibCTimeBlock->tm_min);
    m_ucSecond     = static_cast<unsigned char>(pxLibCTimeBlock->tm_sec);
}
