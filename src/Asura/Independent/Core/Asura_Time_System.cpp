#include "Core/Asura_Time_System.h"
#include <string.h>
























// data: 0x01A2CEB4
int Asura_Time_System::s_aiDaysInMonthsNormal[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
// data: 0x01A2CEE4
int Asura_Time_System::s_aiDaysInMonthsLeap[12] = { 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };


// data: 0x01B9A258
Asura_Time Asura_Time_System::s_xTime;
// data: 0x01B9A1D0
wchar_t Asura_Time_System::s_wszDateBuffer[64];
// data: 0x01B9A150
wchar_t Asura_Time_System::s_wszDateAndTimeBuffer[64];
// data: 0x01B9A130
wchar_t Asura_Time_System::s_wszTimeBuffer[16];



// match: 0x00CF5070
const Asura_Time &Asura_Time_System::GetCurrentDateAndTime()
{
    Platform_GetCurrentDateAndTime();

    return s_xTime;
}






// match: 0x00CF50C0
const wchar_t *Asura_Time_System::GetTimeString(const Asura_Time &xTime, const bool bWithSeconds)
{
    ASURA_TIME_FORMAT eTimeFormat = Project_GetTimeFormat();

    switch (eTimeFormat) {
    case ASURA_24_HOUR: {
        if (bWithSeconds) {

            Asura_PrintfToBfr(s_wszTimeBuffer, L"%.2d:%.2d:%.2d", 16, true,
                              xTime.m_ucHour, xTime.m_ucMinute, xTime.m_ucSecond);
        }
        else {
            Asura_PrintfToBfr(s_wszTimeBuffer, L"%.2d:%.2d", 16, true,
                              xTime.m_ucHour, xTime.m_ucMinute);
        }
        break;
    }
    case ASURA_12_HOUR: {




        if (bWithSeconds) {
            Asura_PrintfToBfr(s_wszTimeBuffer, L"%d:%.2d:%.2d%s", 16, true, (xTime.m_ucHour + 11) % 12 + 1,
                              xTime.m_ucMinute, xTime.m_ucSecond, xTime.m_ucHour / 12 ? L"pm" : L"am");
        }
        else {
            Asura_PrintfToBfr(s_wszTimeBuffer, L"%d:%.2d%s", 16, true, (xTime.m_ucHour + 11) % 12 + 1,
                              xTime.m_ucMinute, xTime.m_ucHour / 12 ? L"pm" : L"am");
        }
        break;
    }


    default: {
        ASURA_ASSERT(false, "Unrecognised time format");
        break;
    }
    }

    return s_wszTimeBuffer;
}





// match: 0x00CF5330
// stop: MATCH? repeated ucIgnore statics (tool gap)
const wchar_t *Asura_Time_System::GetDateString(const Asura_Time &xTime, ASURA_DATE_STRING_FORMAT eStringFormat)
{
    ASURA_DATE_FORMAT eFormat = Project_GetDateFormat();

    switch (eStringFormat) {


    case ASURA_DATE_MINIMAL: {

        switch (eFormat) {

        case ASURA_DATE_DDMMYY: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%.2d/%.2d/%.2d", 64, true,
                              xTime.m_ucDayOfMonth + 1, xTime.m_ucMonth + 1, xTime.m_usYear % 100);
            break;
        }

        case ASURA_DATE_DDMMYYYY: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%.2d/%.2d/%.4d", 64, true,
                              xTime.m_ucDayOfMonth + 1, xTime.m_ucMonth + 1, xTime.m_usYear);
            break;
        }

        case ASURA_DATE_MMDDYY: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%.2d/%.2d/%.2d", 64, true,
                              xTime.m_ucMonth + 1, xTime.m_ucDayOfMonth + 1, xTime.m_usYear % 100);
            break;
        }

        case ASURA_DATE_MMDDYYYY: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%.2d/%.2d/%.4d", 64, true,
                              xTime.m_ucMonth + 1, xTime.m_ucDayOfMonth + 1, xTime.m_usYear);
            break;
        }

        case ASURA_DATE_YYMMDD: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%.2d/%.2d/%.2d", 64, true,
                              xTime.m_usYear % 100, xTime.m_ucMonth + 1, xTime.m_ucDayOfMonth + 1);
            break;
        }

        case ASURA_DATE_YYYYMMDD: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%.4d/%.2d/%.2d", 64, true,
                              xTime.m_usYear, xTime.m_ucMonth + 1, xTime.m_ucDayOfMonth + 1);
            break;
        }


        default: {
            ASURA_ASSERT(false, "Unrecognised date format");
            break;
        }
        }

        break;
    }


    case ASURA_DATE_SHORT: {

        switch (eFormat) {

        case ASURA_DATE_DDMMYY: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%s %.2d/%.2d/%.2d", 64, true,
                              Project_GetDayOfWeekShortName(GetDayOfWeek(xTime)), xTime.m_ucDayOfMonth + 1, xTime.m_ucMonth + 1, xTime.m_usYear % 100);
            break;
        }

        case ASURA_DATE_DDMMYYYY: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%s %.2d/%.2d/%.4d", 64, true,
                              Project_GetDayOfWeekShortName(GetDayOfWeek(xTime)), xTime.m_ucDayOfMonth + 1, xTime.m_ucMonth + 1, xTime.m_usYear);
            break;
        }

        case ASURA_DATE_MMDDYY: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%s %.2d/%.2d/%.2d", 64, true,
                              Project_GetDayOfWeekShortName(GetDayOfWeek(xTime)), xTime.m_ucMonth + 1, xTime.m_ucDayOfMonth + 1, xTime.m_usYear % 100);
            break;
        }

        case ASURA_DATE_MMDDYYYY: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%s %.2d/%.2d/%.4d", 64, true,
                              Project_GetDayOfWeekShortName(GetDayOfWeek(xTime)), xTime.m_ucMonth + 1, xTime.m_ucDayOfMonth + 1, xTime.m_usYear);
            break;
        }

        case ASURA_DATE_YYMMDD: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%s %.2d/%.2d/%.2d", 64, true,
                              Project_GetDayOfWeekShortName(GetDayOfWeek(xTime)), xTime.m_usYear % 100, xTime.m_ucMonth + 1, xTime.m_ucDayOfMonth + 1);
            break;
        }

        case ASURA_DATE_YYYYMMDD: {
            Asura_PrintfToBfr(s_wszDateBuffer, L"%s %.4d/%.2d/%.2d", 64, true,
                              Project_GetDayOfWeekShortName(GetDayOfWeek(xTime)), xTime.m_usYear, xTime.m_ucMonth + 1, xTime.m_ucDayOfMonth + 1);
            break;
        }


        default: {
            ASURA_ASSERT(false, "Unrecognised date format");
            break;
        }
        }

        break;
    }

    case ASURA_DATE_LONG: {
        Asura_PrintfToBfr(s_wszDateBuffer, L"%s %.2d %s, %.4d", 64, true,
                          Project_GetDayOfWeekName(GetDayOfWeek(xTime)), xTime.m_ucDayOfMonth + 1,
                          Project_GetMonthName(xTime.m_ucMonth), xTime.m_usYear);

        break;
    }


    default: {
        ASURA_ASSERT(false, "Unrecognised date string format");
        break;
    }
    }
    return s_wszDateBuffer;
}







// match: 0x00CF5A10
const wchar_t *Asura_Time_System::GetDateAndTimeString(const Asura_Time &xTime, ASURA_DATE_STRING_FORMAT eStringFormat)
{
    Asura_PrintfToBfr(s_wszDateAndTimeBuffer, L"%s %s", 64, true, GetTimeString(xTime, false), GetDateString(xTime, eStringFormat));

    return s_wszDateAndTimeBuffer;
}






// match: 0x00CF5AA0
const wchar_t *Asura_Time_System::GetCurrentTimeString(const bool bWithSeconds)
{
    return GetTimeString(GetCurrentDateAndTime(), bWithSeconds);
}






// match: 0x00CF5B00
const wchar_t *Asura_Time_System::GetCurrentDateString(ASURA_DATE_STRING_FORMAT eStringFormat)
{
    return GetDateString(GetCurrentDateAndTime(), eStringFormat);
}






// match: 0x00CF5B60
const wchar_t *Asura_Time_System::GetCurrentDateAndTimeString(ASURA_DATE_STRING_FORMAT eStringFormat)
{
    return GetDateAndTimeString(GetCurrentDateAndTime(), eStringFormat);
}













// match: 0x00CF5BC0
int Asura_Time_System::GetNextLeapYear(const Asura_Time &xTime)
{
    unsigned short usYear = xTime.m_usYear;
    bool bBefore29th = false;

    // The comparison uses 29 even though the day of the month is zero-based.
    if (xTime.m_ucMonth < 1 || (xTime.m_ucMonth == 1 && xTime.m_ucDayOfMonth < 29)) {
        bBefore29th = true;
    }

    if (!bBefore29th) { ++usYear; }

    while (!IsLeapYear(usYear)) { ++usYear; }

    return usYear;
}






// match: 0x00CF5C90
int Asura_Time_System::GetPrevLeapYear(const Asura_Time &xTime)
{
    unsigned short usYear = xTime.m_usYear;
    bool bBefore29th = false;

    if (xTime.m_ucMonth < 1 || (xTime.m_ucMonth == 1 && xTime.m_ucDayOfMonth < 29)) {
        bBefore29th = true;
    }

    if (bBefore29th) { --usYear; }

    while (!IsLeapYear(usYear)) { --usYear; }

    return usYear;
}






// match: 0x00CF5D60
bool Asura_Time_System::IsLeapYear(unsigned short usYear)
{
    bool bDiv4 = usYear % 4 == 0;
    bool bDiv100 = usYear % 100 == 0;
    bool bDiv400 = usYear % 400 == 0;

    if (bDiv4 && (!bDiv100 || (bDiv100 && bDiv400))) { return true; }

    return false;
}






// match: 0x00CF5E20
int Asura_Time_System::GetLeapYearNumber(unsigned short usYear)
{
    return usYear / 4 - usYear / 100 + usYear / 400;
}







// match: 0x00CF5E90
int Asura_Time_System::GetDaysSoFarInYear(const Asura_Time &xTime, bool bIncludeLeap)
{
    int iMonth = xTime.m_ucMonth;
    int iDays = 0;

    if (iMonth > 11) { iMonth = 11; }

    if (bIncludeLeap && IsLeapYear(xTime.m_usYear)) {

        for (int i = 0; i < iMonth; ++i) {

            iDays += s_aiDaysInMonthsLeap[i];
        }
    }
    else {

        for (int i = 0; i < iMonth; ++i) {

            iDays += s_aiDaysInMonthsNormal[i];
        }
    }

    iDays += xTime.m_ucDayOfMonth;

    return iDays;
}







// match: 0x00CF5FA0
// stop: MATCH? static xRefTime guard $S1 unresolved in .bss (tool gap)
int Asura_Time_System::GetDayNumber(const Asura_Time &xTime)
{

    static Asura_Time xRefTime(1970, 0, 0, 0, 0, 0);

    int iFirstLeap = GetLeapYearNumber(static_cast<unsigned short>(GetNextLeapYear(xRefTime)));
    int iLastLeap = GetLeapYearNumber(static_cast<unsigned short>(GetPrevLeapYear(xTime)));
    int iLeaps = iLastLeap - iFirstLeap + 1;

    int iYears = xTime.m_usYear - xRefTime.m_usYear;

    int iDays = iYears * 365 + iLeaps + GetDaysSoFarInYear(xTime, false);

    return iDays;
}





// match: 0x00CF6130
// stop: MATCH? static xRefTime guard $S2 unresolved in .bss (tool gap)
int Asura_Time_System::GetDayOfWeek(const Asura_Time &xTime)
{

    static Asura_Time xRefTime(2004, 0, 0, 0, 0, 0);
    int iRefDayNumber = GetDayNumber(xRefTime);

    int iDayNumber = GetDayNumber(xTime);

    if (iDayNumber > iRefDayNumber) {

        return (iDayNumber + 4 - iRefDayNumber) % 7;
    }
    else {

        return (7 - (iRefDayNumber + 3 - iDayNumber) % 7) % 7;
    }

}







// match: 0x00CF6230
bool Asura_Time_System::GetTimeFromAsctimeDate(const char *szString, Asura_Time &xOutput)
{
    static const char *mon_name[12] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };






    int iToken = 0;
    char szTempString[256];
    Asura_StringUtil::Copy(szTempString, szString, sizeof(szTempString));



    char *szWorkString = strtok(szTempString, " ");
    while (szWorkString) {

        if (iToken == 0) {

            unsigned char ucMonth;
            for (ucMonth = 0; ucMonth < 12; ++ucMonth) {

                if (stricmp(szWorkString, mon_name[ucMonth]) == 0) {

                    xOutput.m_ucMonth = ucMonth;
                    break;
                }
            }

            if (ucMonth >= 12) { return false; }
        }
        else {

            int iTemp = 0;
            if (!Asura_StringUtil::GetIntValue(szWorkString, &iTemp, false)) {
                return false;
            }

            if (iToken == 1) {
                xOutput.m_ucDayOfMonth = static_cast<unsigned char>(iTemp);
            }
            else if (iToken == 2) {
                xOutput.m_usYear = static_cast<unsigned short>(iTemp);
            }
            else {
                return false;
            }
        }









        ++iToken;
        szWorkString = strtok(NULL, " ");
    }

    return true;
}




// match: 0x00CF6490
bool Asura_Time_System::GetTimeFromAsctimeTime(const char *szTimeString, Asura_Time &xOutput)
{
    char szTempString[256];

    Asura_PrintfToBfr(szTempString, "%s", sizeof(szTempString), true, szTimeString);
    char *szWorkString = strtok(szTempString, ":");

    int iToken = 0;

    while (szWorkString) {

        int iTemp = 0;
        if (!Asura_StringUtil::GetIntValue(szWorkString, &iTemp, false)) {
            return false;
        }




        if (iToken == 0) {

            xOutput.m_ucHour = static_cast<unsigned char>(iTemp);
        }
        else if (iToken == 1) {

            xOutput.m_ucMinute = static_cast<unsigned char>(iTemp);
        }
        else if (iToken == 2) {

            xOutput.m_ucSecond = static_cast<unsigned char>(iTemp);
        }
        else {

            return false;
        }

        ++iToken;
        szWorkString = strtok(NULL, ":");
    }

    return true;
}






// match: 0x00CF6690
unsigned int Asura_Time_System::GetDaysSince(const Asura_Time &xEndTime, const Asura_Time &xStartTime)
{
    ASURA_ASSERT(xEndTime > xStartTime, "Start time is before current time!");
    if (xStartTime > xEndTime || xStartTime == xEndTime) { return 0; }

    unsigned int uDaysSince = 0;

    unsigned short usYearsSince = xEndTime.m_usYear - xStartTime.m_usYear;
    if (usYearsSince > 0) {

        for (unsigned short usYear = 0; usYear < usYearsSince; ++usYear) {

            uDaysSince += IsLeapYear(xStartTime.m_usYear + usYear) ? 366 : 365;
        }

        uDaysSince += GetDaysSoFarInYear(xEndTime, true) - GetDaysSoFarInYear(xStartTime, true);
    }
    else {

        uDaysSince += GetDaysSoFarInYear(xEndTime, true) - GetDaysSoFarInYear(xStartTime, true);
    }

    return uDaysSince;
}








// match: 0x00CF6AF0
unsigned int Asura_Time_System::GetHoursSince(const Asura_Time &xEndTime, const Asura_Time &xStartTime)
{

    ASURA_ASSERT(xEndTime > xStartTime, "Start time is before current time!");
    if (xStartTime > xEndTime || xStartTime == xEndTime) { return 0; }


    unsigned int uDaysSince = GetDaysSince(xEndTime, xStartTime);



    unsigned int uHoursSince = uDaysSince * 24 + xEndTime.m_ucHour;
    uHoursSince -= xStartTime.m_ucHour;

    return uHoursSince;
}





// match: 0x00CF6C20
unsigned int Asura_Time_System::GetMinutesSince(const Asura_Time &xEndTime, const Asura_Time &xStartTime)
{

    ASURA_ASSERT(xEndTime > xStartTime, "Start time is before current time!");
    if (xStartTime > xEndTime || xStartTime == xEndTime) { return 0; }


    unsigned int uHoursSince = GetHoursSince(xEndTime, xStartTime);



    unsigned int uMinutesSince = uHoursSince * 60 + xEndTime.m_ucMinute;
    uMinutesSince -= xStartTime.m_ucMinute;

    return uMinutesSince;
}





// match: 0x00CF6D50
unsigned int Asura_Time_System::GetSecondsSince(const Asura_Time &xEndTime, const Asura_Time &xStartTime)
{

    ASURA_ASSERT(xEndTime > xStartTime, "Start time is before current time!");
    if (xStartTime > xEndTime || xStartTime == xEndTime) { return 0; }


    unsigned int uMinutesSince = GetMinutesSince(xEndTime, xStartTime);



    unsigned int uSecondsSince = uMinutesSince * 60 + xEndTime.m_ucSecond;
    uSecondsSince -= xStartTime.m_ucSecond;

    return uSecondsSince;
}













// match: 0x00CF6E80
void Asura_Time::ConvertUTCToLocalTime()
{



    int iBias = Asura_Time_System::GetTimeZoneBias();
    int iDaysSinceBaseTime = Asura_Time_System::GetDayNumber(*this);
    int iHours = iDaysSinceBaseTime * 24 + m_ucHour;
    int iMinutes = iHours * 60 + m_ucMinute - iBias;
    int iSecondsSinceBaseTime = iMinutes * 60;
    FillFromLibCTime(iSecondsSinceBaseTime);
}
