#pragma once

template <typename T1, typename T2> class Asura_Collection_Map;
template <typename T> class Asura_Collection_Vector;
class Asura_Message;
class Asura_NetDebug_TrackedMessage;
class Asura_Vector_2;

// guess: ASURA_NETDEBUG_MESSAGE_DIRECTION_TYPE: read by 6 modules; narrowest common header (6 readers)
// pdbx: 0x16702, 4 bytes
enum ASURA_NETDEBUG_MESSAGE_DIRECTION_TYPE {
    ASURA_NETDEBUG_MESSAGE_SEND = 0,
    ASURA_NETDEBUG_MESSAGE_RECV = 1,
};

// guess: ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE: read by 6 modules; narrowest common header (6 readers)
// pdbx: 0x166E9, 4 bytes
enum ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE {
    ASURA_NETDEBUG_MESSAGE_UDP = 0,
    ASURA_NETDEBUG_MESSAGE_TCP = 1,
};

// pdbx: 0x166F9, 52 bytes
class Asura_NetDebugData {
public:













































    // match: 0x0103D360
    void Reset()
    {
        uNumAll = 0;
        uNumGuaranteed = 0;
        uSizeAll = 0;
        fTimeSlice = 0.0f;
        fAverage = 0.0f;
        for (unsigned int u = 0; u < 8; ++u)
        {
            uMessageByteCount[u] = 0;
        }
    }
    /* 0x0000 */ unsigned int uNumAll;
    /* 0x0004 */ unsigned int uNumGuaranteed;
    /* 0x0008 */ unsigned int uSizeAll;
    /* 0x000C */ float fTimeSlice;
    /* 0x0010 */ float fAverage;
    /* 0x0014 */ unsigned int uMessageByteCount[8];
};

// pdbx: 0x1671A, 1 bytes
class Asura_NetDebug {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    static void Render();
    static void AddConsoleCmdsAndVars();
    static void RecordMessageInfo(unsigned int uMsgID, unsigned int uClassification, unsigned int uBytes, bool bGuaranteed, bool bNetMsg, ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE eType, ASURA_NETDEBUG_MESSAGE_DIRECTION_TYPE eDirection);
    static bool AddTrackedMessage(unsigned int uMsgID, unsigned int uClassification, unsigned int uARGB, ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE eType);
    static void RemoveTrackedMessage(unsigned int);


























    // match: 0x01042A80
    static bool GetRemoveInactiveTrackedMessages() { return s_bRemoveInactiveTrackedMessages; }
    static void SetDisplayParameters(float fOriginX, float fOriginY, float fWidth, float fHeight);
    static void SetScaling(float fScaleBytes, float fScaleBytesPerSec, float fScalePixelsPerSec, float fScaleGuaranteed);
    static void SetMonitorPeriod(float fSeconds);



    // match: 0x01040970
    static float GetMonitorPeriod() { return s_fMonitorPeriod; }
    static bool IsActive();



    // match: 0x0103D160
    static ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE GetTransportMode() { return s_eTransportMode; }
    static const char *GetMessageDescription(unsigned int uMsgID);
    static float GetLocalTime();
private:
    static void DrawLineScreen(Asura_Vector_2 xStart, Asura_Vector_2 xEnd, unsigned int uARGB);
    static void RenderTicks(unsigned int uValueInterval, float fTickInterval, unsigned int uTickSubdivisions, float fTickScale, float fX, const char *szLabel);
    static void Label(float fX, float fY, unsigned int uColour, const char *pszLabel, ...);
    static void ClearData();
    static bool ConsoleCmd_SetMonitorPeriod(float fMonitorPeriod, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_SetExternalMonitorPeriod(float fMonitorPeriod, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AddTrackedMessage(const wchar_t *wszInput, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ToggleTransportType(bool bHelp);
    static float s_fScaleBytes;
    static float s_fScaleBytesPerSec;
    static float s_fScalePixelsPerSec;
    static float s_fScaleGuaranteedFraction;
    static float s_fLeftHandScale;
    static float s_fRightHandScale;
    static float s_fOriginXFraction;
    static float s_fOriginYFraction;
    static float s_fWidthFraction;
    static float s_fHeightFraction;
    static float s_fIndentX;
    static float s_fIndentY;
    static float s_fWidth;
    static float s_fHeight;
    static unsigned int s_uIndentX;
    static unsigned int s_uIndentY;
    static unsigned int s_uWidth;
    static unsigned int s_uHeight;
    static unsigned int s_uColourBox;
    static unsigned int s_uColourBar;
    static unsigned int s_uColourAll;
    static unsigned int s_uColourAverage;
    static unsigned int s_uColourGuaranteed;
    static unsigned int s_uNumDataStore;
    static unsigned int s_uCurrentDataStore;
    static float s_fMonitorPeriod;
    static unsigned int s_uNumTrackedMessages;
    static Asura_NetDebug_TrackedMessage *s_pxTrackedMessages;
    static float s_fFontScale;
    static bool s_bShowKey;
    static bool s_bStaticData;
    static ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE s_eTransportMode;
    static bool s_bRemoveInactiveTrackedMessages;
    static Asura_NetDebugData s_xFrameDataStore[2000];
};

// pdbx: 0x16724, 24 bytes
struct Asura_NetDebug_CaptureMetrics {



















    // match: 0x0104CAD0
    Asura_NetDebug_CaptureMetrics()
    {
        Reset();
    }

    // match: 0x010431A0
    void Reset()
    {
        m_uTotalPacketSize = 0;
        m_uTotalPacketCount = 0;
        m_uCaptureStartFrame = 0;
        m_uCaptureEndFrame = 0;
        m_fCaptureStartTime = 0.0f;
        m_fCaptureEndTime = 0.0f;
    }
    // match: 0x01042C70
    float GetTimePeriod() const
    {
        return m_fCaptureEndTime - m_fCaptureStartTime;
    }
    // match: 0x01042CC0
    unsigned int GetNumberOfFrames() const
    {
        return m_uCaptureEndFrame - m_uCaptureStartFrame;
    }
    /* 0x0000 */ unsigned int m_uTotalPacketSize;
    /* 0x0004 */ unsigned int m_uTotalPacketCount;
    /* 0x0008 */ unsigned int m_uCaptureStartFrame;
    /* 0x000C */ unsigned int m_uCaptureEndFrame;
    /* 0x0010 */ float m_fCaptureStartTime;
    /* 0x0014 */ float m_fCaptureEndTime;
};

// pdbx: 0x1672F, 16 bytes
class Asura_NetDebug_PacketStat {
public:




    // match: 0x01040D20
    Asura_NetDebug_PacketStat() {}
    void ClearStats();
    void RecordMessageInfo(unsigned int uSizeInBytes, bool bGuaranteed);



    // match: 0x01042D10
    unsigned int GetPacketCount() const { return m_uPacketCount; }
    // match: 0x01042D50
    unsigned int GetTotalSize() const { return m_uTotalSize; }
    // match: 0x01044B30
    float GetMeanSize() const { return (m_uPacketCount > 0) ? (static_cast<float>(m_uTotalSize) / static_cast<float>(m_uPacketCount)) : 0.0f; }
    // match: 0x01044BE0
    unsigned int GetMinSize() const { return m_uMinSize; }
    // match: 0x01044C20
    unsigned int GetMaxSize() const { return m_uMaxSize; }
private:
    /* 0x0000 */ unsigned int m_uPacketCount;
    /* 0x0004 */ unsigned int m_uTotalSize;
    /* 0x0008 */ unsigned int m_uMinSize;
    /* 0x000C */ unsigned int m_uMaxSize;
};
// pdbx: 0x1673A, 8 bytes
class Asura_NetDebug_PeakPacketStatValue {
public:
    // match: 0x01040DC0
    Asura_NetDebug_PeakPacketStatValue() {}
    // match: 0x01040F40
    void ClearStats()
    {
        m_fValue = 0.0f;
        m_fTimestamp = 0.0f;
    }
    // match: 0x010430B0
    float GetValue() const { return m_fValue; }
    // match: 0x01042F40
    void RemoveInactive(float fOtherValue, float fThreshold)
    {
        if (fOtherValue == 0.0f || (m_fValue / fOtherValue) < fThreshold)
        {
            m_fValue = 0.0f;
        }
    }
    // match: 0x01042D90
    void Update(float fStat, float fMetric, bool bScale)
    {
        static const float fPAUSE = 1.0f;
        static const float fSCALE = 0.8f;

        float fNewDataPerFrame = fStat / fMetric;
        float fOldDataPerFrame = m_fValue;
        if (bScale && fOldDataPerFrame > 0.0f)
        {
            if (m_fTimestamp + fPAUSE < Asura_NetDebug::GetLocalTime())
            {
                fOldDataPerFrame *= fSCALE;
            }
        }
        if (fNewDataPerFrame > fOldDataPerFrame)
        {
            m_fValue = fNewDataPerFrame;
            m_fTimestamp = Asura_NetDebug::GetLocalTime();
        }
        else
        {
            m_fValue = fOldDataPerFrame;
        }
    }
private:
    /* 0x0000 */ float m_fValue;
    /* 0x0004 */ float m_fTimestamp;
};

// pdbx: 0x1674C, 32 bytes
class Asura_NetDebug_PeakPacketStat {
public:
    enum VALUE {
        VALUE_DATA_PER_FRAME = 0,
        VALUE_MESSAGES_PER_FRAME = 1,
        VALUE_DATA_PER_SECOND = 2,
        VALUE_MESSAGES_PER_SECOND = 3,
        NUM_VALUES = 4,
    };
    // match: 0x01040D60
    Asura_NetDebug_PeakPacketStat() {}

    // match: 0x01040EC0
    void ClearStats()
    {
        for (unsigned int u = 0; u < NUM_VALUES; ++u)
        {
            m_axValues[u].ClearStats();
        }
    }
    // match: 0x01042AC0
    void Update(const Asura_NetDebug_PacketStat &xStat, const Asura_NetDebug_CaptureMetrics &xMetric, bool bScale)
    {
        m_axValues[VALUE_DATA_PER_FRAME].Update(static_cast<float>(xStat.GetTotalSize()), static_cast<float>(xMetric.GetNumberOfFrames()), bScale);
        m_axValues[VALUE_MESSAGES_PER_FRAME].Update(static_cast<float>(xStat.GetPacketCount()), static_cast<float>(xMetric.GetNumberOfFrames()), bScale);
        m_axValues[VALUE_DATA_PER_SECOND].Update(static_cast<float>(xStat.GetTotalSize()), xMetric.GetTimePeriod(), bScale);
        m_axValues[VALUE_MESSAGES_PER_SECOND].Update(static_cast<float>(xStat.GetPacketCount()), xMetric.GetTimePeriod(), bScale);
    }
    // match: 0x01042EA0
    void RemoveInactive(const Asura_NetDebug_PeakPacketStat &xToCompare, float fThreshold)
    {
        for (unsigned int u = 0; u < NUM_VALUES; ++u)
        {
            m_axValues[u].RemoveInactive(xToCompare.GetValue(static_cast<VALUE>(u)), fThreshold);
        }
    }
    // match: 0x01042FC0
    float GetValue(Asura_NetDebug_PeakPacketStat::VALUE eValue) const
    {
        if (eValue >= NUM_VALUES)
        {
            ASURA_ASSERTF(false, "Invalid value %d. Using default.", eValue);
            eValue = VALUE_DATA_PER_FRAME;
        }
        return m_axValues[eValue].GetValue();
    }
private:
    /* 0x0000 */ Asura_NetDebug_PeakPacketStatValue m_axValues[4];
};

// pdbx: 0x1675D, 100 bytes
class Asura_NetDebug_PacketStatContainer {
public:
    enum {
        PEAK = 0,
        PEAK_ABSOLUTE = 1,
        NUM_PEAKS = 2,
    };
private:
    static const unsigned int uNUM_BUFFERS = 2;
public:

    // match: 0x01040C90
    Asura_NetDebug_PacketStatContainer()
    {
        ClearAllStats();
    }

    // match: 0x01042910
    void SwitchBuffer(unsigned int uBuffer, const Asura_NetDebug_CaptureMetrics *pxMetrics, float fRemoveThreshold)
    {
        if (uBuffer >= uNUM_BUFFERS)
        {
            ASURA_ASSERTF(false, "Invalid Buffer %d", uBuffer);
        }

        unsigned int uOldBuffer = uBuffer ^ 1;
        for (int uPeak = 0; uPeak < NUM_PEAKS; ++uPeak)
        {
            m_axPeaks[uPeak].Update(m_axStats[uOldBuffer], pxMetrics[uOldBuffer], uPeak == PEAK);
        }

        if (Asura_NetDebug::GetRemoveInactiveTrackedMessages())
        {
            m_axPeaks[PEAK].RemoveInactive(m_axPeaks[PEAK_ABSOLUTE], fRemoveThreshold);
        }

        m_axStats[uBuffer].ClearStats();
    }

    // match: 0x01040E00
    void ClearAllStats()
    {
        for (unsigned int uBuffer = 0; uBuffer < uNUM_BUFFERS; ++uBuffer)
        {
            m_axStats[uBuffer].ClearStats();
        }
        for (unsigned int uPeak = 0; uPeak < NUM_PEAKS; ++uPeak)
        {
            m_axPeaks[uPeak].ClearStats();
        }
        m_bIncludesNetMsgData = false;
        m_bIncludesGuaranteedData = false;
    }


    // match: 0x01040FA0
    void RecordMessageInfo(unsigned int uBuffer, unsigned int uSizeInBytes, bool bGuaranteed, bool bNetMsg)
    {
        if (uBuffer >= uNUM_BUFFERS)
        {
            ASURA_ASSERTF(false, "Invalid Buffer %d", uBuffer);
        }
        else
        {
            m_axStats[uBuffer].RecordMessageInfo(uSizeInBytes, bGuaranteed);
        }
        m_bIncludesNetMsgData = m_bIncludesNetMsgData | bNetMsg;
        m_bIncludesGuaranteedData = m_bIncludesGuaranteedData | bGuaranteed;
    }

    // match: 0x01044C60
    bool GetIncludesNetMsgData() const { return m_bIncludesNetMsgData; }
    // match: 0x01044CA0
    bool GetIncludesGuaranteedData() const { return m_bIncludesGuaranteedData; }
    // match: 0x01047220
    const Asura_NetDebug_PeakPacketStat &GetAbsolutePeakData() const { return m_axPeaks[PEAK_ABSOLUTE]; }
    // match: 0x01044CE0
    const Asura_NetDebug_PeakPacketStat &GetPeakData() const { return m_axPeaks[PEAK]; }
    // match: 0x01044D20
    const Asura_NetDebug_PacketStat &GetBuffer(unsigned int uBuffer) const
    { if (uBuffer >= uNUM_BUFFERS) { ASURA_ASSERTF(false, "Invalid Buffer %d", uBuffer); uBuffer = 0; }
        return m_axStats[uBuffer];
    }
private:
    /* 0x0000 */ Asura_NetDebug_PacketStat m_axStats[2];
    /* 0x0020 */ Asura_NetDebug_PeakPacketStat m_axPeaks[2];
    /* 0x0060 */ bool m_bIncludesNetMsgData;
    /* 0x0061 */ bool m_bIncludesGuaranteedData;
};

// pdbx: 0x16847, 1 bytes
class Asura_NetDebug_TrafficStats {
public:
    enum DISPLAY_MODE {
        DISPLAY_TOOL = 0,
        DISPLAY_MEAN_DATA_PER_FRAME_BY_MESSAGE_TYPE = 1,
        DISPLAY_MEAN_DATA_PER_FRAME_BY_ENTITY_TYPE = 2,
        DISPLAY_MEAN_DATA_PER_SECOND_BY_MESSAGE_TYPE = 3,
        DISPLAY_MEAN_DATA_PER_SECOND_BY_ENTITY_TYPE = 4,
        DISPLAY_MEAN_SIZE_PER_MESSAGE_BY_MESSAGE_TYPE = 5,
        DISPLAY_MEAN_SIZE_PER_MESSAGE_BY_ENTITY_TYPE = 6,
        DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_MESSAGE_TYPE = 7,
        DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_ENTITY_TYPE = 8,
        DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_MESSAGE_TYPE = 9,
        DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_ENTITY_TYPE = 10,
        DISPLAY_TOTAL_BANDWIDTH_PLUS_PER_MACHINE = 11,
        DISPLAY_LATENCY_PER_MACHINE = 12,
        DISPLAY_PACKETLOSS_PER_MACHINE = 13,
        DISPLAY_OUTGOING_BUFFER_USAGE_PER_MACHINE = 14,
        DISPLAY_MODE_MAX = 15,
    };
    struct MsgLogSettings {





































































































        // match: 0x01040590
        void Reset()
        {
            m_bValid = false;
        }
        /* 0x0000 */ bool m_bValid;
        /* 0x0001 */ bool m_bLogSent;
        /* 0x0002 */ bool m_bLogReceived;
        /* 0x0004 */ unsigned int m_uLogLevel;
    };
    typedef Asura_Collection_Map<unsigned int,Asura_NetDebug_PacketStatContainer> Collection_Map_PacketStat;
    typedef Asura_Collection_Vector<unsigned int> Collection_Vector_Identifier;
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    static void Render();
    static void RecordMessageInfo(unsigned int uMsgID, unsigned int uEntityClass, unsigned int uSizeInBytes, bool bGuaranteed, bool bNetMsg);
    static void AddConsoleCmdsAndVars();
    static bool ConsoleCmd_EnableTrafficStats(bool bEnable, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_EnableTrafficLogging(bool bEnable, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_SetDisplayMode(unsigned int uMode, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_NextDisplayMode(bool bHelp);
    static bool ConsoleCmd_PauseUpdate(bool bPause, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_SetTargetBandwidth(float fBandwidth, bool bInterrogate, bool bHelp);
    // match: 0x0103D960
    static Asura_NetDebug_TrafficStats::DISPLAY_MODE GetDisplayMode() { return s_eDisplayMode; }
    // match: 0x0103D9A0
    static bool IsEnabled() { return s_bTrafficStatsEnabled; }
    // match: 0x010403C0
    static bool IsLogging() { return s_bLoggingEnabled; }
    static void EnableTrafficStats(bool bEnable);
    static void EnableTrafficLogging(bool bEnable);
    static void StartWritingLogs();
    static void StopWritingLogs();
    static void SetDisplayMode(Asura_NetDebug_TrafficStats::DISPLAY_MODE eMode);
    static void NextDisplayMode();
    static void SetIgnoreThreshold(float fIgnoreThreshold);
    static void SetTargetBandwidth(float);
    static void ClearAllStats();
private:
    static void CheckNetworkMsgLogSettings();
    static void AllocPacketStores();
    static void FreePacketStores();
    static void BeginRecording();
    static void SwitchBuffer(Asura_Collection_Map<unsigned int,Asura_NetDebug_PacketStatContainer> &xPacketStore);
    static void RenderScale(float fMin, float fMax, float fMonitorPeriod, const char *szScaleUnits, const char *szScaleName);
    static void RenderBar(float fScaleMin, float fScaleMax, float fMinVal, float fMaxVal, const char *szLabel, unsigned int uARGB, float fPeakVal);
    static void RenderBarWithMinMax(float fScaleMin, float fScaleMax, float fValue, float fMin, float fMax, const char *szLabel, unsigned int uARGB);
    static void LogStats();
    static Asura_Collection_Map<unsigned int,Asura_NetDebug_PacketStatContainer> &GetPacketStore(Asura_NetDebug_TrafficStats::DISPLAY_MODE eMode);
    static Asura_Collection_Vector<unsigned int> &GetFixedList(Asura_NetDebug_TrafficStats::DISPLAY_MODE eMode);
    static const char *GetDescription(unsigned int uKey, Asura_NetDebug_TrafficStats::DISPLAY_MODE eMode);
    static float GetDataValue(Asura_NetDebug_PeakPacketStat::VALUE eValue, const Asura_NetDebug_PacketStat &xStat, const Asura_NetDebug_CaptureMetrics &xMetrics);
    static void RecordMessageInfo_Internal(Asura_Collection_Map<unsigned int,Asura_NetDebug_PacketStatContainer> &xPacketStore, Asura_Collection_Vector<unsigned int> &xFixedList, unsigned int uValue, unsigned int uSizeInBytes, bool bGuaranteed, bool bNetMsg);
    static float GetAbsolutePeak(const Asura_Collection_Map<unsigned int,Asura_NetDebug_PacketStatContainer> &xPacketStore, Asura_NetDebug_PeakPacketStat::VALUE eValue);
    static float GetMaxMaxSizePerMessageID();
    static float GetMaxMaxSizePerEntityClass();
    static bool s_bTrafficStatsEnabled;
    static bool s_bAllocatedStores;
    static bool s_bUpdateIsPaused;
    static bool s_bLoggingEnabled;
    static Asura_NetDebug_TrafficStats::DISPLAY_MODE s_eDisplayMode;
    static float s_fIgnoreThreshold;
    static float s_fTargetBandwidth;
    static unsigned int s_uCaptureFramesCount;
    static float s_fTimeOfLastExternalLog;
    static float s_fWindowLeft;
    static float s_fWindowRight;
    static float s_fWindowTop;
    static float s_fWindowBottom;
    static float s_fBarYPos;
    static unsigned int s_uActiveBufferIndex;
    static Asura_Collection_Map<unsigned int,Asura_NetDebug_PacketStatContainer> s_xPacketStoreByMessageType;
    static Asura_Collection_Map<unsigned int,Asura_NetDebug_PacketStatContainer> s_xPacketStoreByEntityType;
    static Asura_Collection_Vector<unsigned int> s_xFixedMessageList;
    static Asura_Collection_Vector<unsigned int> s_xFixedEntityList;
    static Asura_NetDebug_CaptureMetrics s_axCaptureMetrics[2];
public:
private:
    static Asura_NetDebug_TrafficStats::MsgLogSettings s_xPreviousMsgLogSettings;
};

// guess: Asura_Message_Node: read by 1 modules; narrowest common header (6 readers)
// pdbx: 0x1D54A, 8 bytes
class Asura_Message_Node {
public:
    /* 0x0000 */ Asura_Message *Message;
    /* 0x0004 */ Asura_Message_Node *Next;
};

// guess: Asura_NetDebug_Mode_Info: read by 1 modules; narrowest common header (6 readers)
// pdbx: 0x1D765, 16 bytes
struct Asura_NetDebug_Mode_Info {
    /* 0x0000 */ const char *m_szName;
    /* 0x0004 */ const char *m_szScale;
    /* 0x0008 */ const char *m_szLogFileName;
    /* 0x000C */ Asura_NetDebug_PeakPacketStat::VALUE m_eScale;
};

// guess: Asura_NetDebug_TrackedMessage: read by 1 modules; narrowest common header (6 readers)
// pdbx: 0x166FE, 16 bytes
class Asura_NetDebug_TrackedMessage {
public:
    void Reset();
    /* 0x0000 */ unsigned int s_uMsgID;
    /* 0x0004 */ unsigned int s_uClassification;
    /* 0x0008 */ unsigned int s_uARGB;
    /* 0x000C */ ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE s_eType;
};

// guess: Asura_Network_PlayerInfo: read by 1 modules; narrowest common header (6 readers)
// pdbx: 0x1D54B, 4 bytes
class Asura_Network_PlayerInfo {
public:
    /* 0x0000 */ unsigned int m_uGuid;
};
