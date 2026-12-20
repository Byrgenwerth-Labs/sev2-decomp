#include "Core/Asura_Time_System.h"
































// match: 0x014E5380
const wchar_t *Asura_Time_System::Project_GetDayOfWeekName(int iWeekDay)
{
    ASURA_ASSERT(iWeekDay >= 0 && iWeekDay < 7, "invalid week day");
    const wchar_t *aszDays[7] = { L"Sunday", L"Monday", L"Tuesday", L"Wednesday", L"Thursday", L"Friday", L"Saturday" };
    return aszDays[iWeekDay];
}
// match: 0x014E54B0
const wchar_t *Asura_Time_System::Project_GetMonthName(int iMonth)
{
    ASURA_ASSERT(iMonth >= 0 && iMonth < 12, "invalid week day");
    const wchar_t *aszMonths[12] = { L"January", L"February", L"March", L"April", L"May", L"June",
                                     L"July", L"August", L"September", L"October", L"November", L"December" };
    return aszMonths[iMonth];
}
// match: 0x014E5610
const wchar_t *Asura_Time_System::Project_GetDayOfWeekShortName(int iWeekDay)
{
    ASURA_ASSERT(iWeekDay >= 0 && iWeekDay < 7, "invalid week day");
    const wchar_t *aszDays[7] = { L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat" };
    return aszDays[iWeekDay];
}
// match: 0x014E5740
ASURA_DATE_FORMAT Asura_Time_System::Project_GetDateFormat()
{
    return ASURA_DATE_DDMMYYYY;
}
// match: 0x014E5780
ASURA_TIME_FORMAT Asura_Time_System::Project_GetTimeFormat()
{
    return ASURA_12_HOUR;
}
