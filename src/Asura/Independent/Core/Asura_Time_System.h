#pragma once

enum ASURA_DATE_STRING_FORMAT {
    ASURA_DATE_MINIMAL = 0,
    ASURA_DATE_SHORT = 1,
    ASURA_DATE_LONG = 2
};

enum ASURA_DATE_FORMAT {
    ASURA_DATE_DDMMYY = 0,
    ASURA_DATE_DDMMYYYY = 1,
    ASURA_DATE_MMDDYY = 2,
    ASURA_DATE_MMDDYYYY = 3,
    ASURA_DATE_YYMMDD = 4,
    ASURA_DATE_YYYYMMDD = 5
};

enum ASURA_TIME_FORMAT {
    ASURA_24_HOUR = 0,
    ASURA_12_HOUR = 1
};

class Asura_Time {
public:













































    // match: 0x00CF6FE0
    Asura_Time() {}

    // match: 0x00CF60B0
    Asura_Time(unsigned short usYear, unsigned char ucMonth, unsigned char ucDay,
               unsigned char ucHour, unsigned char ucMinute, unsigned char ucSecond)
        : m_usYear(usYear), m_ucMonth(ucMonth),
          m_ucDayOfMonth(ucDay), m_ucHour(ucHour),
          m_ucMinute(ucMinute),
          m_ucSecond(ucSecond)
    {
    }

    // match: 0x00CF6F30
    void FillFromLibCTime(unsigned int uLibCTime)
    {
        Platform_FillFromLibCTime(uLibCTime);
    }

    void ConvertUTCToLocalTime();
    // match: 0x00CF6860
    bool operator==(const Asura_Time &xTime) const
    {
        return (
            m_usYear == xTime.m_usYear &&
            m_ucMonth == xTime.m_ucMonth &&
            m_ucDayOfMonth == xTime.m_ucDayOfMonth &&
            m_ucHour == xTime.m_ucHour &&
            m_ucMinute == xTime.m_ucMinute &&
            m_ucSecond == xTime.m_ucSecond
        );
    }
    // match: 0x00CF6940
    bool operator>(const Asura_Time &xTime) const
    {
        if (m_usYear < xTime.m_usYear) { return false; }
        else if (m_usYear > xTime.m_usYear) { return true; }
        else if (m_ucMonth < xTime.m_ucMonth) { return false; }
        else if (m_ucMonth > xTime.m_ucMonth) { return true; }
        else if (m_ucDayOfMonth < xTime.m_ucDayOfMonth) { return false; }
        else if (m_ucDayOfMonth > xTime.m_ucDayOfMonth) { return true; }
        else if (m_ucHour < xTime.m_ucHour) { return false; }
        else if (m_ucHour > xTime.m_ucHour) { return true; }
        else if (m_ucMinute < xTime.m_ucMinute) { return false; }
        else if (m_ucMinute > xTime.m_ucMinute) { return true; }
        else if (m_ucSecond <= xTime.m_ucSecond) { return false; }
        return true;
    }

    unsigned short m_usYear;
    unsigned char m_ucMonth;
    unsigned char m_ucDayOfMonth;
    unsigned char m_ucDayOfWeek;
    unsigned char m_ucHour;
    unsigned char m_ucMinute;
    unsigned char m_ucSecond;

private:
    void Platform_FillFromLibCTime(unsigned int uLibCTime);
};

class Asura_Time_System {
public:
    static const Asura_Time &GetCurrentDateAndTime();
    static const wchar_t *GetDateAndTimeString(const Asura_Time &, ASURA_DATE_STRING_FORMAT);
    static const wchar_t *GetTimeString(const Asura_Time &, const bool);
    static const wchar_t *GetDateString(const Asura_Time &, ASURA_DATE_STRING_FORMAT);
    static const wchar_t *GetCurrentDateAndTimeString(ASURA_DATE_STRING_FORMAT);
    static const wchar_t *GetCurrentDateString(ASURA_DATE_STRING_FORMAT);
    static const wchar_t *GetCurrentTimeString(const bool);
    static unsigned int GetDaysSince(const Asura_Time &, const Asura_Time &);
    static unsigned int GetHoursSince(const Asura_Time &, const Asura_Time &);
    static unsigned int GetMinutesSince(const Asura_Time &, const Asura_Time &);
    static unsigned int GetSecondsSince(const Asura_Time &, const Asura_Time &);
    static bool GetTimeFromAsctimeDate(const char *, Asura_Time &);
    static bool GetTimeFromAsctimeTime(const char *, Asura_Time &);

















    // match: 0x00CF6F90
    static int GetTimeZoneBias() { return Platform_GetTimeZoneBias(); }

private:
    friend class Asura_Time;

    static ASURA_DATE_FORMAT Project_GetDateFormat();
    static ASURA_TIME_FORMAT Project_GetTimeFormat();
    static const wchar_t *Project_GetDayOfWeekName(int);
    static const wchar_t *Project_GetMonthName(int);
    static const wchar_t *Project_GetDayOfWeekShortName(int);
    static int GetDayOfWeek(const Asura_Time &);
    static int GetDayNumber(const Asura_Time &);
    static int GetNextLeapYear(const Asura_Time &);
    static int GetPrevLeapYear(const Asura_Time &);
    static int GetLeapYearNumber(unsigned short);
    static int GetDaysSoFarInYear(const Asura_Time &, bool);
    static bool IsLeapYear(unsigned short);
    static void Platform_GetCurrentDateAndTime();
    static int Platform_GetTimeZoneBias();

    static int s_aiDaysInMonthsNormal[12];
    static int s_aiDaysInMonthsLeap[12];
    static Asura_Time s_xTime;
    static wchar_t s_wszDateBuffer[64];
    static wchar_t s_wszDateAndTimeBuffer[64];
    static wchar_t s_wszTimeBuffer[16];
};
