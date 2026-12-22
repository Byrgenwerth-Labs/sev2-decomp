#include "Network/Asura_NetDebug.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_NetConnection.h"
#include "Network/Asura_ReliableSocket.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Online/Asura_Lobby.h"
#include "Collections/Asura_Collection_Map.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Time_System.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_StringBuffer.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_Version.h"
#include "Debugging/Asura_DebugText.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include <stdarg.h>
#include <stdio.h>

// data: 0x01979B40
static const float fASURA_NETDEBUG_TRAFFICSTATS_WINDOW_BORDER = 32.0f;
// data: 0x01979B44
static const float fASURA_NETDEBUG_TRAFFICSTATS_BAR_HEIGHT = 32.0f;
// data: 0x01979B48
static const float fASURA_NETDEBUG_TRAFFICSTATS_BAR_SPACING = 10.0f;
// data: 0x01979B4C
static const float fASURA_NETDEBUG_TRAFFICSTATS_BAR_PEAK_WIDTH = 0.005f;
// data: 0x01979B50
static const float fASURA_NETDEBUG_TRAFFICSTATS_LABEL_BORDER = 384.0f;
// data: 0x01979B54
static const float fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER = 32.0f;
// data: 0x01979B58
static const float fASURA_NETDEBUG_TRAFFICSTATS_SHADOW_OFFSET = 8.0f;

// data: 0x01979B60
static const Asura_NetDebug_Mode_Info axASURA_NETDEBUG_MODE_INFO[Asura_NetDebug_TrafficStats::DISPLAY_MODE_MAX] =
{
    { "Real time data graphing by message type and entity class", "", "", Asura_NetDebug_PeakPacketStat::NUM_VALUES },
    { "Mean data per frame, by message type", "Bytes / Frame", "", Asura_NetDebug_PeakPacketStat::VALUE_DATA_PER_FRAME },
    { "Mean data per frame, by entity type", "Bytes / Frame", "", Asura_NetDebug_PeakPacketStat::VALUE_DATA_PER_FRAME },
    { "Mean data per second, by message type", "Bytes / Second", "logfiles\\NetworkStats_DataByMessageType.csv", Asura_NetDebug_PeakPacketStat::VALUE_DATA_PER_SECOND },
    { "Mean data per second, by entity type", "Bytes / Second", "logfiles\\NetworkStats_DataByEntityType.csv", Asura_NetDebug_PeakPacketStat::VALUE_DATA_PER_SECOND },
    { "Mean message size and range per message, by message type", "Bytes / Message", "", Asura_NetDebug_PeakPacketStat::NUM_VALUES },
    { "Mean message size and range per message, by entity class", "Bytes / Message", "", Asura_NetDebug_PeakPacketStat::NUM_VALUES },
    { "Mean messages per frame, by message type", "Messages / Frame", "", Asura_NetDebug_PeakPacketStat::VALUE_MESSAGES_PER_FRAME },
    { "Mean messages per frame, by entity class", "Messages / Frame", "", Asura_NetDebug_PeakPacketStat::VALUE_MESSAGES_PER_FRAME },
    { "Mean messages per second, by message type", "Messages / Second", "logfiles\\NetworkStats_NumberByMessageType.csv", Asura_NetDebug_PeakPacketStat::VALUE_MESSAGES_PER_SECOND },
    { "Mean messages per second, by entity class", "Messages / Second", "logfiles\\NetworkStats_NumberByEntityType.csv", Asura_NetDebug_PeakPacketStat::VALUE_MESSAGES_PER_SECOND },
    { "Total and per machine bandwidth", "Kbits / Second", "logfiles\\NetworkStats_BandwidthPerMachine.csv", Asura_NetDebug_PeakPacketStat::NUM_VALUES },
    { "Latency per machine", "Msecs", "logfiles\\NetworkStats_LatencyPerMachine.csv", Asura_NetDebug_PeakPacketStat::NUM_VALUES },
    { "Packetloss per machine", "Percent", "logfiles\\NetworkStats_PacketlossPerMachine.csv", Asura_NetDebug_PeakPacketStat::NUM_VALUES },
    { "Outgoing buffer usage, by machine", "Percent", "logfiles\\NetworkStats_BufferUsagePerMachine.csv", Asura_NetDebug_PeakPacketStat::NUM_VALUES },
};

// data: 0x01BAEEE8
static char g_acScratchBuffer[64];

// data: 0x01A2F0DC
float Asura_NetDebug::s_fScaleBytes = 0.1f;
// data: 0x01A2F0E0
float Asura_NetDebug::s_fScaleBytesPerSec = 0.01f;
// data: 0x01A2F0E4
float Asura_NetDebug::s_fScalePixelsPerSec = 1.0f;
// data: 0x01A2F0E8
float Asura_NetDebug::s_fScaleGuaranteedFraction = 0.05f;
// data: 0x01A2F0EC
float Asura_NetDebug::s_fLeftHandScale = 1.0f;
// data: 0x01A2F0F0
float Asura_NetDebug::s_fRightHandScale = 1.0f;
// data: 0x01BC8570
float Asura_NetDebug::s_fOriginXFraction = 0.0f;
// data: 0x01BC8574
float Asura_NetDebug::s_fOriginYFraction = 0.0f;
// data: 0x01BC8578
float Asura_NetDebug::s_fWidthFraction = 0.0f;
// data: 0x01BC857C
float Asura_NetDebug::s_fHeightFraction = 0.0f;
// data: 0x01BC8580
float Asura_NetDebug::s_fIndentX = 0.0f;
// data: 0x01BC8584
float Asura_NetDebug::s_fIndentY = 0.0f;
// data: 0x01BC8588
float Asura_NetDebug::s_fWidth = 0.0f;
// data: 0x01BC858C
float Asura_NetDebug::s_fHeight = 0.0f;
// data: 0x01BC8590
unsigned int Asura_NetDebug::s_uIndentX = 0;
// data: 0x01BC8594
unsigned int Asura_NetDebug::s_uIndentY = 0;
// data: 0x01BC8598
unsigned int Asura_NetDebug::s_uWidth = 0;
// data: 0x01BC859C
unsigned int Asura_NetDebug::s_uHeight = 0;
// data: 0x01A2F0F4
unsigned int Asura_NetDebug::s_uColourBox = 0xFF00FF00;
// data: 0x01A2F0F8
unsigned int Asura_NetDebug::s_uColourBar = 0xF0FFFFFF;
// data: 0x01A2F0FC
unsigned int Asura_NetDebug::s_uColourAll = 0xC0108010;
// data: 0x01A2F100
unsigned int Asura_NetDebug::s_uColourAverage = 0xC0FF8000;
// data: 0x01A2F104
unsigned int Asura_NetDebug::s_uColourGuaranteed = 0xC0FF0000;
// data: 0x01BC85A0
unsigned int Asura_NetDebug::s_uNumDataStore = 0;
// data: 0x01BC85A4
unsigned int Asura_NetDebug::s_uCurrentDataStore = 0;
// data: 0x01A2F108
float Asura_NetDebug::s_fMonitorPeriod = 0.25f;
// data: 0x01BC85A8
unsigned int Asura_NetDebug::s_uNumTrackedMessages = 0;
// data: 0x01BC85B4
Asura_NetDebug_TrackedMessage *Asura_NetDebug::s_pxTrackedMessages = NULL;
// data: 0x01A2F10C
float Asura_NetDebug::s_fFontScale = 0.5f;
// data: 0x01A2F110
bool Asura_NetDebug::s_bShowKey = true;
// data: 0x01BC85AC
bool Asura_NetDebug::s_bStaticData = false;
// data: 0x01BC85B0
ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE Asura_NetDebug::s_eTransportMode = ASURA_NETDEBUG_MESSAGE_UDP;
// data: 0x01A2F111
bool Asura_NetDebug::s_bRemoveInactiveTrackedMessages = true;
// data: 0x01BAEF30
Asura_NetDebugData Asura_NetDebug::s_xFrameDataStore[2000];

// data: 0x01BC85AD
bool Asura_NetDebug_TrafficStats::s_bTrafficStatsEnabled = false;
// data: 0x01BC85AE
bool Asura_NetDebug_TrafficStats::s_bAllocatedStores = false;
// data: 0x01BC85AF
bool Asura_NetDebug_TrafficStats::s_bUpdateIsPaused = false;
// data: 0x01BC85B8
bool Asura_NetDebug_TrafficStats::s_bLoggingEnabled = false;
// data: 0x01BC85BC
Asura_NetDebug_TrafficStats::DISPLAY_MODE Asura_NetDebug_TrafficStats::s_eDisplayMode = Asura_NetDebug_TrafficStats::DISPLAY_TOOL;
// data: 0x01A2F114
float Asura_NetDebug_TrafficStats::s_fIgnoreThreshold = 0.01f;
// data: 0x01A2F118
float Asura_NetDebug_TrafficStats::s_fTargetBandwidth = 128.0f;
// data: 0x01BC85C0
unsigned int Asura_NetDebug_TrafficStats::s_uCaptureFramesCount = 0;
// data: 0x01BC85C4
float Asura_NetDebug_TrafficStats::s_fTimeOfLastExternalLog = 0.0f;
// data: 0x01BC85C8
float Asura_NetDebug_TrafficStats::s_fWindowLeft = 0.0f;
// data: 0x01A2F11C
float Asura_NetDebug_TrafficStats::s_fWindowRight = 800.0f;
// data: 0x01BC85CC
float Asura_NetDebug_TrafficStats::s_fWindowTop = 0.0f;
// data: 0x01A2F120
float Asura_NetDebug_TrafficStats::s_fWindowBottom = 600.0f;
// data: 0x01BC85D0
float Asura_NetDebug_TrafficStats::s_fBarYPos = 0.0f;
// data: 0x01BC85D4
unsigned int Asura_NetDebug_TrafficStats::s_uActiveBufferIndex = 0;
// data: 0x01BAEF28
Asura_NetDebug_TrafficStats::MsgLogSettings Asura_NetDebug_TrafficStats::s_xPreviousMsgLogSettings;

// data: 0x01BC85F4
Asura_Collection_Map<unsigned int, Asura_NetDebug_PacketStatContainer> Asura_NetDebug_TrafficStats::s_xPacketStoreByMessageType;
// data: 0x01BC8610
Asura_Collection_Map<unsigned int, Asura_NetDebug_PacketStatContainer> Asura_NetDebug_TrafficStats::s_xPacketStoreByEntityType;
// data: 0x01BC862C
Asura_NetDebug_CaptureMetrics Asura_NetDebug_TrafficStats::s_axCaptureMetrics[2];
// data: 0x01BC865C
Asura_Collection_Vector<unsigned int> Asura_NetDebug_TrafficStats::s_xFixedMessageList;
// data: 0x01BC866C
Asura_Collection_Vector<unsigned int> Asura_NetDebug_TrafficStats::s_xFixedEntityList;

























// match: 0x010452E0
static float ConvertBytesToKilobits(unsigned int uSent, unsigned int uReceived)
{
    float fValue = 0.0f;
    if (Asura_Network::GetMsgLogSent()) { fValue += static_cast<float>(uSent); }
    if (Asura_Network::GetMsgLogReceived()) { fValue += static_cast<float>(uReceived); }
    fValue *= 8.0f;
    fValue /= 1000.0f;


    ASURA_ASSERT(fValue >= 0.0f, "Negative value.");
    return fValue;
}




// match: 0x01041DA0
static const char *GetBuildStamp()
{
    ASURA_ASSERT(Asura_Thread_System::IsMainThread(), "This fn is not multithread safe");
    Asura_StringUtil::Copy(g_acScratchBuffer, szASURA_VERSION_STRING ? szASURA_VERSION_STRING : Asura_BuildTimeAndDate, sizeof(g_acScratchBuffer));
    Asura_StringUtil::ReplaceAllChars(g_acScratchBuffer, ',', ' ');
    return g_acScratchBuffer;
}





// match: 0x01041EB0
static const char *GetCurrentDateAndTimeString()
{
    ASURA_ASSERT(Asura_Thread_System::IsMainThread(), "This fn is not multithread safe");
    const wchar_t *wszTime = Asura_Time_System::GetCurrentTimeString(true);
    const wchar_t *wszDate = Asura_Time_System::GetCurrentDateString(ASURA_DATE_SHORT);
    Asura_PrintfToBfr(g_acScratchBuffer, "%S %S", sizeof(g_acScratchBuffer), true, wszTime, wszDate);
    Asura_StringUtil::ReplaceAllChars(g_acScratchBuffer, ',', ' ');
    return g_acScratchBuffer;
}




// match: 0x0103D0C0
float GetExternalMonitorPeriod()
{
    float fResult = 0.0f;
    if (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP)
    {
        fResult = Asura_NetTransport_System::GetTimeBetweenBandwidthCalculations();
    }
    else
    {
        fResult = static_cast<float>(Asura_ReliableSocket_Info::GetTimeBetweenUpdates()) / 1000.0f;
    }
    return fResult;
}






// match: 0x0103D220
void Asura_NetDebug::Initialise()
{
    Asura_NetDebug_TrafficStats::Initialise();
    AddConsoleCmdsAndVars();
    ClearData();
    SetDisplayParameters(0.05f, 0.05f, 0.9f, 0.9f);
    SetScaling(0.1f, 0.01f, 1.0f, 0.1f);
}







// match: 0x0103D2F0
void Asura_NetDebug::ClearData()
{
    s_uNumDataStore = 0;
    s_uCurrentDataStore = 0;
    s_xFrameDataStore[0].Reset();
}
// match: 0x0103D420
void Asura_NetDebug::AddConsoleCmdsAndVars()
{
    Asura_NetDebug_TrafficStats::AddConsoleCmdsAndVars();
    Asura_CommandConsole::AddVar(L"Network.Stats.Tool.TimeScale", &s_fScalePixelsPerSec, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Network.Stats.Tool.RightHandScale", &s_fRightHandScale, 0.1f, 10.0f);
    Asura_CommandConsole::AddVar(L"Network.Stats.Tool.LeftHandScale", &s_fLeftHandScale, 0.1f, 10.0f);
    Asura_CommandConsole::AddVar(L"Network.Stats.Tool.ShowKey", &s_bShowKey);
    Asura_CommandConsole::AddVar(L"Network.Stats.Tool.RenderDataStatic", &s_bStaticData);
    Asura_CommandConsole::AddCmd(L"Network.Stats.Tool.AddTrackedMessage", ConsoleCmd_AddTrackedMessage);
    Asura_CommandConsole::AddCmd(L"Network.Stats.SetMonitorPeriod", ConsoleCmd_SetMonitorPeriod);
    Asura_CommandConsole::AddCmd(L"Network.Stats.SetExternalMonitorPeriod", ConsoleCmd_SetExternalMonitorPeriod);
    Asura_CommandConsole::AddVar(L"Network.Stats.RemoveInactiveTrackedMessages", &s_bRemoveInactiveTrackedMessages);
    Asura_CommandConsole::AddCmd(L"Network.Stats.ToggleTransportType", ConsoleCmd_ToggleTransportType);
}





// match: 0x0103D590
void Asura_NetDebug::Shutdown()
{
    Asura_NetDebug_TrafficStats::Shutdown();

    Asura_Deallocate(s_pxTrackedMessages, __FILE__, __LINE__);
    s_uNumTrackedMessages = 0;
}
// match: 0x0103D610
void Asura_NetDebug::Reset()
{
    Asura_NetDebug_TrafficStats::Reset();
}

// match: 0x0103D660
void Asura_NetDebug::SetMonitorPeriod(float fSeconds)
{
    if (fSeconds > 0.0f)
    {
        Asura_NetDebug_TrafficStats::ClearAllStats();
        s_fMonitorPeriod = fSeconds;
    }
}
// match: 0x0103D6D0
void Asura_NetDebug::SetDisplayParameters(float fOriginX, float fOriginY, float fWidth, float fHeight)
{
    s_fOriginXFraction = fOriginX;
    s_fOriginYFraction = fOriginY;
    s_fWidthFraction = fWidth;
    s_fHeightFraction = fHeight;
}
// match: 0x0103D740
void Asura_NetDebug::SetScaling(float fScaleBytes, float fScaleBytesPerSec, float fScalePixelsPerSec, float fScaleGuaranteed)
{
    s_fScaleBytes = fScaleBytes;
    s_fScaleBytesPerSec = fScaleBytesPerSec;
    s_fScalePixelsPerSec = fScalePixelsPerSec;
    s_fScaleGuaranteedFraction = fScaleGuaranteed;


    ASURA_ASSERT(Asura_Maths::FloatToInt_Near(s_fScaleBytes / s_fScaleBytesPerSec) == 10 && (s_fScaleBytesPerSec < s_fScaleBytes), "Right hand visual scale will be incorrect");
}
// match: 0x0103D8E0
bool Asura_NetDebug::IsActive()
{
    return Asura_NetDebug_TrafficStats::GetDisplayMode() == Asura_NetDebug_TrafficStats::DISPLAY_TOOL && Asura_NetDebug_TrafficStats::IsEnabled();
}

// match: 0x0103D9E0
void Asura_NetDebug::DrawLineScreen(Asura_Vector_2 xStart, Asura_Vector_2 xEnd, unsigned int uARGB)
{
    if (xStart == xEnd)
    {
        return;
    }
    Asura_Vector_2 xIndent;
    xIndent.x = static_cast<float>(s_uIndentX);
    xIndent.y = static_cast<float>(s_uIndentY);
    xStart += xIndent;
    xEnd += xIndent;
    Asura_Render::Render2DLine(xStart, xEnd, uARGB);
}
// match: 0x0103DB90
void Asura_NetDebug::Label(float fX, float fY, unsigned int uColour, const char *pszLabel, ...)
{
    Asura_Vector_2 xStart(fX, fY);
    char pszText[256];
    va_list ap;
    va_start(ap, pszLabel);
    Asura_PrintfToBfr(pszText, pszLabel, ap, sizeof(pszText), true);
    va_end(ap);

    Asura_Vector_2 xIndent;
    xIndent.x = static_cast<float>(s_uIndentX);
    xIndent.y = static_cast<float>(s_uIndentY);
    xStart += xIndent;
    Asura_Font_System::Print(xStart.x, xStart.y, s_fFontScale, uColour, 0, pszText);
}
// match: 0x0103DD60
void Asura_NetDebug::RenderTicks(unsigned int uValueInterval, float fTickInterval, unsigned int uTickSubdivisions, float fTickScale, float fX, const char *szLabel)
{
    uTickSubdivisions = Asura_Maths::Max<unsigned int>(uTickSubdivisions, 1);
    unsigned int uValue = uValueInterval;
    unsigned int uInterval = uTickSubdivisions;
    const float fTickYInterval = fTickInterval * fTickScale * s_fHeight;
    float fTickY = s_fHeight;
    while ((fTickY -= fTickYInterval / static_cast<float>(uTickSubdivisions)) >= 0.0f)
    {
        if (--uInterval != 0)
        {
            Asura_Vector_2 xScaleTickStart(fX + -10.0f, fTickY);
            Asura_Vector_2 xScaleTickEnd(fX + -1.0f, fTickY);
            DrawLineScreen(xScaleTickStart, xScaleTickEnd, s_uColourBox);
        }
        else
        {
            Asura_Vector_2 xScaleTickStart(fX + -20.0f, fTickY);
            Asura_Vector_2 xScaleTickEnd(fX + -1.0f, fTickY);
            DrawLineScreen(xScaleTickStart, xScaleTickEnd, s_uColourBox);
            Label(fX + -25.0f, fTickY, 0xFFFFFFFF, "%d", uValue);
            uValue += uValueInterval;
            uInterval = uTickSubdivisions;
        }
    }
    Label(fX, -20.0f, 0xFFFFFFFF, szLabel);
}





// match: 0x0103E090
void Asura_NetDebug::Update()
{
    Asura_NetDebug_TrafficStats::Update();
    if (!IsActive()) return;




    static float ls_fLastTime = 0.0f;
    static unsigned int ls_uTotal = 0;
    static float ls_fTime = 0.0f;

    const float fLocalTime = GetLocalTime();
    float fFrameTime = fLocalTime - ls_fLastTime;
    s_xFrameDataStore[s_uCurrentDataStore].fTimeSlice = fFrameTime;
    ls_fLastTime = fLocalTime;

    ls_uTotal += s_xFrameDataStore[s_uCurrentDataStore].uSizeAll;
    ls_fTime += s_xFrameDataStore[s_uCurrentDataStore].fTimeSlice;

    if (ls_fTime > s_fMonitorPeriod)
    {
        s_xFrameDataStore[s_uCurrentDataStore].fAverage = static_cast<float>(ls_uTotal) / ls_fTime;
        ls_fTime = 0.0f;
        ls_uTotal = 0;
    }
    else
    {
        s_xFrameDataStore[s_uCurrentDataStore].fAverage = 0.0f;
    }

    ++s_uCurrentDataStore;
    if (s_uNumDataStore < s_uCurrentDataStore)
    {
        s_uNumDataStore = s_uCurrentDataStore;
    }
    if (s_uCurrentDataStore == 2000)
    {
        s_uCurrentDataStore = 0;
    }
    if (static_cast<float>(s_uCurrentDataStore) * s_fScalePixelsPerSec >= static_cast<float>(s_uWidth))
    {
        s_uNumDataStore = s_uCurrentDataStore - 1;
        s_uCurrentDataStore = 0;
    }
    s_xFrameDataStore[s_uCurrentDataStore].Reset();
}



















// match: 0x0103E2F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_NetDebug::Render()
{
    Asura_NetDebug_TrafficStats::Render();
    if (!IsActive())
    {
        return;
    }

    const int iCurrentFont = Asura_Font_System::GetCurrentFontHandle();
    Asura_Font_System::SetFontToDefault();

    const float fLocalTime = GetLocalTime();
    const float fScreenHeight = static_cast<float>(Asura_Viewport::GetHeight());
    const float fScreenWidth = static_cast<float>(Asura_Viewport::GetWidth());
    s_fHeight = fScreenHeight * s_fHeightFraction;
    s_fWidth = fScreenWidth * s_fWidthFraction;
    s_fIndentY = fScreenHeight * s_fOriginYFraction;
    s_fIndentX = fScreenWidth * s_fOriginXFraction;

    if (s_bShowKey)
    {
        s_fWidth *= 0.9f;
    }

    s_uHeight = Asura_Maths::FloatToInt(s_fHeight);
    s_uWidth = Asura_Maths::FloatToInt(s_fWidth);
    s_uIndentY = Asura_Maths::FloatToInt(s_fIndentY);
    s_uIndentX = Asura_Maths::FloatToInt(s_fIndentX);

    Asura_Vector_2 xStart;
    Asura_Vector_2 xEnd;
    Asura_Vector_2 xAveLast(0.0f, s_fHeight - 1.0f);
    Asura_Vector_2 xAveThis(0.0f, s_fHeight - 1.0f);
    Asura_Vector_2 xGLast(0.0f, s_fHeight - 1.0f);
    Asura_Vector_2 xGThis(0.0f, s_fHeight - 1.0f);

    unsigned int uMaxGuaranteed = 0;
    unsigned int uMaxGuaranteedIndex = 0;
    unsigned int uMaxSize = 0;
    unsigned int uMaxSizeIndex = 0;

    Asura_Vector_2 xX0Y0(-1.0f, -1.0f);
    Asura_Vector_2 xX0Y1(-1.0f, s_fHeight);
    Asura_Vector_2 xX1Y1(s_fWidth, s_fHeight);
    Asura_Vector_2 xX1Y0(s_fWidth, -1.0f);
    DrawLineScreen(xX0Y0, xX0Y1, s_uColourBox);
    DrawLineScreen(xX0Y1, xX1Y1, s_uColourBox);
    DrawLineScreen(xX1Y1, xX1Y0, s_uColourBox);
    DrawLineScreen(xX1Y0, xX0Y0, s_uColourBox);

    RenderTicks(1, 1.0f, 0, s_fScaleGuaranteedFraction * s_fLeftHandScale, 0.0f, "(A) Msgs");
    RenderTicks(1, 1000.0f, 10, (s_fScaleBytes * s_fRightHandScale) / s_fHeight, s_fWidth, "(B)KB\n(C)10 KB/s");

    if (s_bShowKey)
    {
        const float fKeySpacing = Asura_Font_System::GetFontHeight() * s_fFontScale * 1.1f;
        const float fKeyX = s_fWidth + 15.0f;
        float fKeyY = fKeySpacing;
        Label(fKeyX, fKeyY, s_uColourBox, "Period: %.2fs\n\n-Logging-\nReceived: %s\nSent: %s\nType: %s",
            s_fMonitorPeriod,
            Asura_Network::GetMsgLogReceived() ? "YES" : "NO",
            Asura_Network::GetMsgLogSent() ? "YES" : "NO",
            s_eTransportMode == ASURA_NETDEBUG_MESSAGE_UDP ? "UDP" : "TCP");
        fKeyY += 4.0f * fKeySpacing;
        Label(fKeyX, fKeyY, s_uColourAverage, "(C) Average");
        fKeyY += fKeySpacing;
        Label(fKeyX, fKeyY, s_uColourGuaranteed, "(A) Guaranteed");
        fKeyY += fKeySpacing;
        Label(fKeyX, fKeyY, s_uColourAll, "(B) Frame Total");
        fKeyY += fKeySpacing;
        for (unsigned int uTracked = 0; uTracked < s_uNumTrackedMessages; ++uTracked)
        {
            Asura_NetDebug_TrackedMessage &xTracked = s_pxTrackedMessages[uTracked];
            if (xTracked.s_eType != s_eTransportMode)
            {
                continue;
            }
            const char *szEntity = (xTracked.s_uMsgID == 0xFFFFFFFF) ? "<Any>" : GetMessageDescription(xTracked.s_uMsgID);
            const char *szClass = (xTracked.s_uClassification == 0xFFFFFFFF) ? "<Any>" : Asura_Network::GetEntityClassificationDesc(static_cast<unsigned short>(xTracked.s_uClassification));
            Label(fKeyX, fKeyY, xTracked.s_uARGB, "(B) %s", szEntity);
            fKeyY += fKeySpacing;
            Label(fKeyX, fKeyY, xTracked.s_uARGB, "    %s", szClass);
            fKeyY += fKeySpacing;
        }
    }

    float fTotalTime = 0.0f;
    const float fTimeInterval = 1.0f;
    float fTimeToNextInterval = Asura_Maths::FloatMod(fLocalTime, fTimeInterval);
    bool bFirstAverage = true;

    for (unsigned int u = 0; u < s_uNumDataStore && (static_cast<float>(u) * s_fScalePixelsPerSec) < s_fWidth; ++u)
    {
        float fH = 0.0f;
        int uARGB = 0;
        float fX = static_cast<float>(u) * s_fScalePixelsPerSec;
        unsigned int uOldU = u;
        if (!s_bStaticData)
        {
            if (u <= s_uCurrentDataStore)
            {
                u = s_uCurrentDataStore - u;
            }
            else
            {
                u = s_uNumDataStore - (u - s_uCurrentDataStore);
            }
            fX = s_fWidth - fX;
        }

        Asura_NetDebugData &xData = s_xFrameDataStore[u];

        if (xData.uNumGuaranteed >= uMaxGuaranteed)
        {
            uMaxGuaranteed = xData.uNumGuaranteed;
            uMaxGuaranteedIndex = u;
        }

        if (xData.uSizeAll >= uMaxSize)
        {
            uMaxSize = xData.uSizeAll;
            uMaxSizeIndex = u;
        }

        if (u == s_uCurrentDataStore)
        {
            fH = s_bStaticData ? 10000.0f : 0.0f;
            uARGB = s_uColourBar;
        }
        else
        {
            fH = static_cast<float>(xData.uSizeAll) * s_fScaleBytes * s_fRightHandScale;
            uARGB = s_uColourAll;
        }

        if (fH >= s_fHeight)
        {
            fH = s_fHeight;
        }

        xStart = Asura_Vector_2(fX, s_fHeight - 1.0f);
        xEnd = Asura_Vector_2(fX, s_fHeight - fH - 1.0f);
        DrawLineScreen(xStart, xEnd, uARGB);

        if (xData.fAverage > 0.0f)
        {
            fH = xData.fAverage * s_fScaleBytesPerSec * s_fRightHandScale;
            if (fH >= s_fHeight)
            {
                fH = s_fHeight;
            }
            xAveLast = xAveThis;
            xAveThis = Asura_Vector_2(fX, s_fHeight - fH - 1.0f);
            if (bFirstAverage)
            {
                bFirstAverage = false;
            }
            else
            {
                DrawLineScreen(xAveLast, xAveThis, s_uColourAverage);
            }
        }

        fH = static_cast<float>(xData.uNumGuaranteed) * s_fScaleGuaranteedFraction * s_fLeftHandScale * s_fHeight;
        if (fH >= s_fHeight)
        {
            fH = s_fHeight;
        }
        xGLast = xGThis;
        xGThis = Asura_Vector_2(fX, s_fHeight - fH - 1.0f);
        DrawLineScreen(xGLast, xGThis, s_uColourGuaranteed);

        float fY = s_fHeight - 1.0f;
        float fYLast = s_fHeight - 1.0f;
        for (unsigned int i = 0; i < s_uNumTrackedMessages; ++i)
        {
            Asura_NetDebug_TrackedMessage &xTracked = s_pxTrackedMessages[i];
            if (xTracked.s_eType != s_eTransportMode)
            {
                continue;
            }
            fH = static_cast<float>(xData.uMessageByteCount[i]) * s_fScaleBytes * s_fRightHandScale;
            uARGB = xTracked.s_uARGB;
            fY -= fH;
            if (fY < 0.0f)
            {
                fY = 0.0f;
            }
            xStart = Asura_Vector_2(fX, fYLast);
            xEnd = Asura_Vector_2(fX, fY - 1.0f);
            fYLast = fY;
            DrawLineScreen(xStart, xEnd, uARGB);
        }

        if (!s_bStaticData)
        {
            fTimeToNextInterval -= xData.fTimeSlice;
            if (fTimeToNextInterval <= 0.0f)
            {
                fTimeToNextInterval = fTimeInterval;
                xStart.y = s_fHeight;
                DrawLineScreen(xStart, xStart + Asura_Vector_2(0.0f, 10.0f), s_uColourBox);
                Label(xStart.x, xStart.y + 5.0f, 0xFFFFFFFF, "%.0f", fLocalTime - fTotalTime);
            }
            fTotalTime += xData.fTimeSlice;
            u = uOldU;
        }
    }

    if (uMaxGuaranteed != 0)
    {
        float fX = static_cast<float>(uMaxGuaranteedIndex) * s_fScalePixelsPerSec;
        float fY = s_fHeight * 0.5f;
        Label(fX, fY, 0xFFFFFFFF, "Guaranteed %d", uMaxGuaranteed);
    }
    if (uMaxSize != 0)
    {
        float fX = static_cast<float>(uMaxSizeIndex) * s_fScalePixelsPerSec;
        float fY = s_fHeight * 0.4f;
        Label(fX, fY, 0xFFFFFFFF, "Peak %d", uMaxSize);
    }

    Asura_Font_System::SetFont(iCurrentFont);
}













































// match: 0x0103F9E0
void Asura_NetDebug::RecordMessageInfo(unsigned int uMsgID, unsigned int uClassification, unsigned int uBytes, bool bGuaranteed, bool bNetMsg, ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE eType, ASURA_NETDEBUG_MESSAGE_DIRECTION_TYPE eDirection)
{
    if ((!Asura_Network::GetMsgLogReceived() && eDirection == ASURA_NETDEBUG_MESSAGE_RECV) ||
        (!Asura_Network::GetMsgLogSent() && eDirection == ASURA_NETDEBUG_MESSAGE_SEND))
    {
        return;
    }
    if (s_eTransportMode != eType)
    {
        return;
    }

    Asura_NetDebug_TrafficStats::RecordMessageInfo(uMsgID, uClassification, uBytes, bGuaranteed, bNetMsg);
    if (!IsActive())
    {
        return;
    }
    if (uMsgID == 154)
    {
        return;
    }

    Asura_NetDebugData &xData = s_xFrameDataStore[s_uCurrentDataStore];
    ++xData.uNumAll;
    if (bGuaranteed)
    {
        ++xData.uNumGuaranteed;
    }
    xData.uSizeAll += uBytes;

    for (unsigned int u = 0; u < s_uNumTrackedMessages; ++u)
    {
        const Asura_NetDebug_TrackedMessage &xTracked = s_pxTrackedMessages[u];
        if (xTracked.s_eType != s_eTransportMode)
        {
            continue;
        }
        bool bTrack = false;
        if (xTracked.s_uClassification == 0xFFFFFFFF)
        {
            if (xTracked.s_uMsgID == uMsgID)
            {
                bTrack = true;
            }
        }
        else if (xTracked.s_uMsgID == 0xFFFFFFFF)
        {
            if (xTracked.s_uClassification == uClassification)
            {
                bTrack = true;
            }
        }
        else if (xTracked.s_uMsgID == uMsgID && xTracked.s_uClassification == uClassification)
        {
            bTrack = true;
        }

        if (bTrack)
        {
            xData.uMessageByteCount[u] += uBytes;
            return;
        }
    }

















    ASURA_ASSERT(xData.uSizeAll >= xData.uMessageByteCount[0], "BUG");
}
// match: 0x0103FC50
bool Asura_NetDebug::AddTrackedMessage(unsigned int uMsgID, unsigned int uClassification, unsigned int uARGB, ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE eType)
{
    if (s_uNumTrackedMessages + 1 >= 8)
    {
        return false;
    }


    Asura_NetDebug_TrackedMessage *pxNewArray = static_cast<Asura_NetDebug_TrackedMessage *>(Asura_Allocate((s_uNumTrackedMessages + 1) * sizeof(Asura_NetDebug_TrackedMessage), __FILE__, __LINE__, 0));
    Asura_Mem::Copy(pxNewArray, s_pxTrackedMessages, s_uNumTrackedMessages * sizeof(Asura_NetDebug_TrackedMessage));
    Asura_Deallocate(s_pxTrackedMessages, __FILE__, __LINE__);
    s_pxTrackedMessages = pxNewArray;

    s_pxTrackedMessages[s_uNumTrackedMessages].s_uClassification = uClassification;
    s_pxTrackedMessages[s_uNumTrackedMessages].s_uMsgID = uMsgID;
    s_pxTrackedMessages[s_uNumTrackedMessages].s_uARGB = uARGB;
    s_pxTrackedMessages[s_uNumTrackedMessages].s_eType = eType;
    ++s_uNumTrackedMessages;
    return true;
}

// match: 0x0103FDB0
bool Asura_NetDebug::ConsoleCmd_SetMonitorPeriod(float fMonitorPeriod, bool bInterrogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Sets the number of frames over which to collect stats");
        Asura_CommandConsole::Printf(L"Operates on Modes 0-%d, for others use SetExternalMonitorPeriod", 10);
        Asura_CommandConsole::Printf(L"Syntax: Network.Stats.SetMonitorPeriod <num frames>");
    }
    else
    {
        if (!bInterrogate)
        {
            SetMonitorPeriod(fMonitorPeriod);
        }
        Asura_CommandConsole::Printf(L"Monitor period: %.2f", s_fMonitorPeriod);
    }
    return true;
}



// match: 0x0103FE80
bool Asura_NetDebug::ConsoleCmd_SetExternalMonitorPeriod(float fMonitorPeriod, bool bInterrogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Sets the number of frames over which to collect stats");
        Asura_CommandConsole::Printf(L"Operates on Modes %d+, for others use SetMonitorPeriod", 11);
        Asura_CommandConsole::Printf(L"Syntax: Network.Stats.SetExternalMonitorPeriod <num frames>");
    }
    else
    {
        if (!bInterrogate)
        {
            if (GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP)
            {
                Asura_NetTransport_System::SetTimeBetweenBandwidthCalculations(fMonitorPeriod);
            }
            else
            {
                Asura_ReliableSocket_Info::SetTimeBetweenUpdates(Asura_Maths::FloatToInt_Chop(fMonitorPeriod * 1000.0f));
            }
        }
        Asura_CommandConsole::Printf(L"Monitor period: %.2f", GetExternalMonitorPeriod());
    }
    return true;
}




// match: 0x01040000
bool Asura_NetDebug::ConsoleCmd_AddTrackedMessage(const wchar_t *wszInput, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate)
    {
        Asura_CommandConsole::PrintRaw(L"Adds a tracked message to the netdebug system.");
        Asura_CommandConsole::PrintRaw(L"Usage: <MsgID> <Clasification> <ColourInHex>");
        Asura_CommandConsole::PrintRaw(L"Use -1 for Any message ID or any classification");
        Asura_CommandConsole::PrintRaw(L"I.e.: 10 -1 0xFFFFFFFF");
    }
    else
    {
        unsigned int uMsgID = 0xFFFFFFFF;
        unsigned int uClassification = 0xFFFFFFFF;
        unsigned int uColour = 0xFFFFFFFF;
        if (swscanf(wszInput, L"%d %d %x", &uMsgID, &uClassification, &uColour) > 0)
        {
            if (AddTrackedMessage(uMsgID, uClassification, uColour, s_eTransportMode))
            {
                Asura_CommandConsole::Printf(L"Added MsgID: %d, Classification: %d, Colour 0x%08x", uMsgID, uClassification, uColour);
                Asura_CommandConsole::Printf(L"Now %d tracked message(s)", s_uNumTrackedMessages);
            }
            else
            {
                Asura_CommandConsole::Printf("Could not add tracked message, maximum of %d reached. Consider increasing ASURA_NETDEBUG_MAXTRACKEDMESSAGES", 8);
            }
        }
        else
        {
            Asura_CommandConsole::PrintRaw(L"Invalid argument(s)");
            ConsoleCmd_AddTrackedMessage(NULL, true, true);
        }
    }
    return true;
}




// match: 0x01040200
const char *Asura_NetDebug::GetMessageDescription(unsigned int uMsgID)
{
    if (GetTransportMode() == ASURA_NETDEBUG_MESSAGE_TCP)
    {
        return Asura_Lobby_System::GetMessageDebugText(uMsgID);
    }
    else
    {
        return Asura_Network::GetMsgIDDesc(uMsgID);
    }
}




// match: 0x01040270
float Asura_NetDebug::GetLocalTime()
{
    return static_cast<float>(Asura_Timers::GetMSecsSinceStart_Continuous()) / 1000.0f;
}





// match: 0x010402E0
bool Asura_NetDebug::ConsoleCmd_ToggleTransportType(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::PrintRaw(L"Toggles between displaying TCP and UDP statistics");
    }
    else
    {
        if (Asura_NetDebug_TrafficStats::IsLogging())
        {
            Asura_CommandConsole::PrintRaw(L"Can't change transport type while logging. Use 'Network.Stats.EnableLogging 0'");
        }
        else
        {
            s_eTransportMode = static_cast<ASURA_NETDEBUG_MESSAGE_TRANSPORT_TYPE>(s_eTransportMode ^ 1);
            ClearData();
            Asura_NetDebug_TrafficStats::ClearAllStats();
        }
    }

    Asura_CommandConsole::Printf("Logging %s data.", s_eTransportMode == ASURA_NETDEBUG_MESSAGE_TCP ? "TCP" : "UDP");
    return true;
}







// match: 0x01040400
void Asura_NetDebug_PacketStat::ClearStats()
{
    m_uPacketCount = 0;
    m_uTotalSize = 0;
    m_uMinSize = 0xFFFFFFFF;
    m_uMaxSize = 0;
}
// match: 0x01040470
void Asura_NetDebug_PacketStat::RecordMessageInfo(unsigned int uSizeInBytes, bool /*bGuaranteed*/)
{
    ++m_uPacketCount;
    m_uTotalSize += uSizeInBytes;
    m_uMinSize = (uSizeInBytes < m_uMinSize) ? uSizeInBytes : m_uMinSize;
    m_uMaxSize = (uSizeInBytes > m_uMaxSize) ? uSizeInBytes : m_uMaxSize;
}




// match: 0x01040540
void Asura_NetDebug_TrafficStats::Initialise()
{
    s_xPreviousMsgLogSettings.Reset();
}



// match: 0x010405D0
void Asura_NetDebug_TrafficStats::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"Network.Stats.Enable", ConsoleCmd_EnableTrafficStats);
    Asura_CommandConsole::AddCmd(L"Network.Stats.EnableLogging", ConsoleCmd_EnableTrafficLogging);
    Asura_CommandConsole::AddCmd(L"Network.Stats.DisplayMode", ConsoleCmd_SetDisplayMode);
    Asura_CommandConsole::AddCmd(L"Network.Stats.NextDisplayMode", ConsoleCmd_NextDisplayMode);
    Asura_CommandConsole::AddCmd(L"Network.Stats.Pause", ConsoleCmd_PauseUpdate);
}


// match: 0x01040680
void Asura_NetDebug_TrafficStats::Shutdown()
{
    EnableTrafficLogging(false);
    if (s_bAllocatedStores)
    {
        FreePacketStores();
    }
}


// match: 0x010406E0
void Asura_NetDebug_TrafficStats::Reset()
{
    if (s_xFixedEntityList.GetSize() || s_xFixedMessageList.GetSize())
    {
        if (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP)
        {
            EnableTrafficLogging(false);
        }
    }

    if (s_bAllocatedStores)
    {
        FreePacketStores();
        if (s_bTrafficStatsEnabled || s_bLoggingEnabled)
        {
            AllocPacketStores();
        }
    }
}
// match: 0x01040790
void Asura_NetDebug_TrafficStats::Update()
{
    if (!s_bTrafficStatsEnabled && !s_bLoggingEnabled)
    {
        return;
    }

    ++s_uCaptureFramesCount;
    const float fLocalTime = Asura_NetDebug::GetLocalTime();
    const float fElapsedTime = fLocalTime - s_axCaptureMetrics[s_uActiveBufferIndex].m_fCaptureStartTime;
    if (fElapsedTime >= Asura_NetDebug::GetMonitorPeriod())
    {
        const unsigned int uFrameNumber = Asura_Timers::GetFrameNumber();
        if (!s_bUpdateIsPaused)
        {
            s_axCaptureMetrics[s_uActiveBufferIndex].m_fCaptureEndTime = fLocalTime;
            s_axCaptureMetrics[s_uActiveBufferIndex].m_uCaptureEndFrame = uFrameNumber;
            s_uActiveBufferIndex ^= 1;
            s_axCaptureMetrics[s_uActiveBufferIndex].m_fCaptureStartTime = fLocalTime;
            s_axCaptureMetrics[s_uActiveBufferIndex].m_fCaptureEndTime = 0.0f;
            s_axCaptureMetrics[s_uActiveBufferIndex].m_uCaptureStartFrame = uFrameNumber;
            s_axCaptureMetrics[s_uActiveBufferIndex].m_uCaptureEndFrame = 0;

            if (s_bLoggingEnabled)
            {
                LogStats();
            }
        }

        SwitchBuffer(s_xPacketStoreByMessageType);
        SwitchBuffer(s_xPacketStoreByEntityType);

        s_axCaptureMetrics[s_uActiveBufferIndex].m_uTotalPacketSize = 0;
        s_axCaptureMetrics[s_uActiveBufferIndex].m_uTotalPacketCount = 0;
        s_uCaptureFramesCount = 0;
    }
}







// match: 0x010409B0
void Asura_NetDebug_TrafficStats::RecordMessageInfo(unsigned int uMsgID, unsigned int uEntityClass, unsigned int uSizeInBytes, bool bGuaranteed, bool bNetMsg)
{
    if (!s_bTrafficStatsEnabled && !s_bLoggingEnabled)
    {
        return;
    }
    if (uMsgID == 154)
    {
        return;
    }

    RecordMessageInfo_Internal(s_xPacketStoreByMessageType, s_xFixedMessageList, uMsgID, uSizeInBytes, bGuaranteed, bNetMsg);
    if (bGuaranteed)
    {
        RecordMessageInfo_Internal(s_xPacketStoreByMessageType, s_xFixedMessageList, 0xFFFFFFFF, uSizeInBytes, bGuaranteed, bNetMsg);
    }

    if (uMsgID == 155 && uEntityClass == 0)
    {
        uEntityClass = 0xFFFFFFFE;
    }

    RecordMessageInfo_Internal(s_xPacketStoreByEntityType, s_xFixedEntityList, uEntityClass, uSizeInBytes, bGuaranteed, false);

    s_axCaptureMetrics[s_uActiveBufferIndex].m_uTotalPacketSize += uSizeInBytes;
    ++s_axCaptureMetrics[s_uActiveBufferIndex].m_uTotalPacketCount;
}





// match: 0x01040B20
void Asura_NetDebug_TrafficStats::RecordMessageInfo_Internal(Asura_Collection_Map<unsigned int, Asura_NetDebug_PacketStatContainer> &xPacketStore, Asura_Collection_Vector<unsigned int> &xFixedList, unsigned int uValue, unsigned int uSizeInBytes, bool bGuaranteed, bool bNetMsg)
{
    Collection_Map_PacketStat::Iterator xIterator = xPacketStore.FindIterator(uValue);
    if (xIterator.IsValid())
    {
        xIterator.GetData().RecordMessageInfo(s_uActiveBufferIndex, uSizeInBytes, bGuaranteed, bNetMsg);
    }
    else
    {
        Asura_NetDebug_PacketStatContainer xNewPacketStatContainer;
        xNewPacketStatContainer.RecordMessageInfo(s_uActiveBufferIndex, uSizeInBytes, bGuaranteed, bNetMsg);
        xPacketStore.Insert(uValue, xNewPacketStatContainer);

        if (!xFixedList.Contains(uValue))
        {
            xFixedList.PushBack(uValue);
        }
    }
}






// match: 0x010410C0
bool Asura_NetDebug_TrafficStats::ConsoleCmd_EnableTrafficStats(bool bEnable, bool bInterrogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Enables or disables the NetDebug Traffic Stats");
        Asura_CommandConsole::Printf(L"Syntax: Network.Stats.Enable <true | false>");
    }
    else
    {
        if (!bInterrogate)
        {
            EnableTrafficStats(bEnable);
        }
        Asura_CommandConsole::Printf(L"Traffic Stats: %ls", s_bTrafficStatsEnabled ? L"Enabled" : L"Disabled");
        Asura_CommandConsole::Printf(L"%d / %d machines.", Asura_Network::GetNumberOfMachines(), Asura_Network::GetMaxNumberOfMachines());
    }
    return true;
}



// match: 0x010411B0
bool Asura_NetDebug_TrafficStats::ConsoleCmd_EnableTrafficLogging(bool bEnable, bool bInterrogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Enables or disables the logging of traffic stats");
        Asura_CommandConsole::Printf(L"Syntax: Network.Stats.LoggingEnable <true | false>");
    }
    else
    {
        if (!bInterrogate)
        {
            EnableTrafficLogging(bEnable);
        }
        Asura_CommandConsole::Printf(L"Traffic logging: %ls", s_bLoggingEnabled ? L"Enabled" : L"Disabled");
    }
    return true;
}



// match: 0x01041280
bool Asura_NetDebug_TrafficStats::ConsoleCmd_SetDisplayMode(unsigned int uMode, bool bInterrogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Sets the network traffic stats display mode.");
        Asura_CommandConsole::Printf(L"Syntax: Network.Stats.DisplayMode <0-%d>", DISPLAY_MODE_MAX - 1);
        Asura_CommandConsole::Printf(L"Where modes are:");
        for (int i = 0; i < DISPLAY_MODE_MAX; ++i)
        {
            Asura_CommandConsole::Printf(L"  %d - %s", i, axASURA_NETDEBUG_MODE_INFO[i].m_szName);
        }
    }
    else
    {
        if (!bInterrogate)
        {
            if (uMode < DISPLAY_MODE_MAX)
            {
                SetDisplayMode(static_cast<DISPLAY_MODE>(uMode));
            }
            else
            {
                Asura_CommandConsole::Printf(L"Couldn't set display mode, %d is out of range.", uMode);
                Asura_CommandConsole::Printf(L"Syntax: Network.Stats.DisplayMode <0-%d>", DISPLAY_MODE_MAX);
            }
        }
        Asura_CommandConsole::Printf(L"Traffic Stats display mode is: %d", s_eDisplayMode);
    }
    return true;
}



// match: 0x010413B0
bool Asura_NetDebug_TrafficStats::ConsoleCmd_NextDisplayMode(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Selects the next diplay mode for network traffic stats.");
        Asura_CommandConsole::Printf(L"Syntax: Network.Stats.NextDisplayMode");
    }
    else
    {
        NextDisplayMode();
        Asura_CommandConsole::Printf(L"Traffic Stats: %ud", s_eDisplayMode);
    }
    return true;
}



// match: 0x01041440
bool Asura_NetDebug_TrafficStats::ConsoleCmd_PauseUpdate(bool bPause, bool bInterrogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Pauses or unpauses the stats update. Useful if you wish to keep some important stats on screen.");
        Asura_CommandConsole::Printf(L"Syntax: Network.Stats.Pause <true | false>");
    }
    else
    {
        if (!bInterrogate)
        {
            s_bUpdateIsPaused = bPause;
        }
        Asura_CommandConsole::Printf(L"Traffic stats are: %ls", s_bUpdateIsPaused ? L"PAUSED" : L"ACTIVE");
    }
    return true;
}



// match: 0x01041510
bool Asura_NetDebug_TrafficStats::ConsoleCmd_SetTargetBandwidth(float fBandwidth, bool bInterrogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Set the target bandwidth for badnwidth prediction graph, in Kbits/sec.");
    }
    else
    {
        if (!bInterrogate)
        {
            s_fTargetBandwidth = fBandwidth;
        }
        Asura_CommandConsole::Printf(L"Target bandiwdth is now: %2.2f Kbits/sec", s_fTargetBandwidth);
    }
    return true;
}



// match: 0x010415B0
void Asura_NetDebug_TrafficStats::BeginRecording()
{
    if (!s_bAllocatedStores)
    {
        AllocPacketStores();
        ClearAllStats();
        s_axCaptureMetrics[s_uActiveBufferIndex].m_fCaptureStartTime = Asura_NetDebug::GetLocalTime();
        s_axCaptureMetrics[s_uActiveBufferIndex].m_uCaptureStartFrame = Asura_Timers::GetFrameNumber();
    }
}


// match: 0x01041640
void Asura_NetDebug_TrafficStats::EnableTrafficStats(bool bEnable)
{
    if (bEnable == s_bTrafficStatsEnabled)
    {
        return;
    }

    if (bEnable)
    {
        BeginRecording();
        const float fScreenHeight = static_cast<float>(Asura_Viewport::GetHeight());
        const float fScreenWidth = static_cast<float>(Asura_Viewport::GetWidth());
        s_fWindowLeft = fASURA_NETDEBUG_TRAFFICSTATS_WINDOW_BORDER;
        s_fWindowTop = fASURA_NETDEBUG_TRAFFICSTATS_WINDOW_BORDER;
        s_fWindowRight = fScreenWidth - fASURA_NETDEBUG_TRAFFICSTATS_WINDOW_BORDER;
        s_fWindowBottom = fScreenHeight - fASURA_NETDEBUG_TRAFFICSTATS_WINDOW_BORDER;
    }

    s_bTrafficStatsEnabled = bEnable;
    CheckNetworkMsgLogSettings();
}

// match: 0x01041740
// stop: 0 bytes differ, relocation CRC ($LN/ucIgnore)
void Asura_NetDebug_TrafficStats::StartWritingLogs()
{
    s_fTimeOfLastExternalLog = 0.0f;
    Asura_StringBuffer<2048> xOutput;
    for (int iMode = 0; iMode < DISPLAY_MODE_MAX; ++iMode)
    {
        const Asura_NetDebug_Mode_Info &xMode = axASURA_NETDEBUG_MODE_INFO[iMode];
        xOutput.MakeBlank();
        if (xMode.m_szLogFileName != NULL)
        {
            xOutput += "NetStats Logfile";
            xOutput += "\n\nData, ";
            xOutput += xMode.m_szName;
            xOutput += "\nScale, ";
            xOutput += xMode.m_szScale;
            xOutput += "\n\nTransport, ";
            xOutput += (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP) ? "UDP" : "TCP";
            if (iMode < DISPLAY_LATENCY_PER_MACHINE)
            {
                xOutput += "\nSent, ";
                xOutput += Asura_Network::GetMsgLogSent() ? "YES" : "NO";
                xOutput += "\nReceived, ";
                xOutput += Asura_Network::GetMsgLogReceived() ? "YES" : "NO";
                return;
            }

            xOutput += "\n\nBuild, ";
            xOutput += GetBuildStamp();
            xOutput += "\n\nLocal Start Time, ";
            xOutput += GetCurrentDateAndTimeString();

            switch (iMode)
            {
            case DISPLAY_MEAN_DATA_PER_SECOND_BY_MESSAGE_TYPE:
            case DISPLAY_MEAN_DATA_PER_SECOND_BY_ENTITY_TYPE:
            case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_MESSAGE_TYPE:
            case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_ENTITY_TYPE:
                xOutput += "\n\n[Copy and paste column headers here from last column, below]";
                break;
            case DISPLAY_TOTAL_BANDWIDTH_PLUS_PER_MACHINE:
            case DISPLAY_LATENCY_PER_MACHINE:
            case DISPLAY_PACKETLOSS_PER_MACHINE:
            case DISPLAY_OUTGOING_BUFFER_USAGE_PER_MACHINE:
                {
                    xOutput += "\n\n";
                    xOutput += "ServerTime";
                    xOutput += ",";
                    xOutput += "Frame";
                    xOutput += ",";
                    if (iMode == DISPLAY_TOTAL_BANDWIDTH_PLUS_PER_MACHINE)
                    {
                        xOutput += "Total,";
                    }

                    unsigned int uNumMachines = Asura_NetTransport_System::IsGameNetworkingInitialised() ? Asura_NetTransport_System::GetMaxNumberOfMachines() : 18;
                    for (unsigned int uMachine = 0; uMachine < uNumMachines; ++uMachine)
                    {
                        xOutput += "Machine ";
                        switch (Asura_NetDebug::GetTransportMode())
                        {
                        case ASURA_NETDEBUG_MESSAGE_UDP:
                            xOutput += uMachine;
                            break;
                        case ASURA_NETDEBUG_MESSAGE_TCP:
                            {
                                char acMachine[2];
                                acMachine[0] = static_cast<char>('A' + uMachine);
                                acMachine[1] = '\0';
                                xOutput += acMachine;
                            }
                            break;
                        default:





























                            ASURA_ASSERT(false, "");
                            break;
                        }
                        xOutput += ",";
                    }
                }
                break;
            }

            if (xOutput.GetLength() != 0)
            {
                __Asura_LogfileOutput(xMode.m_szLogFileName, "%s\n", xOutput.GetString());
            }
        }
    }
}


// match: 0x01041FC0
// stop: 0 bytes differ, relocation CRC ($LN)
void Asura_NetDebug_TrafficStats::StopWritingLogs()
{
    Asura_StringBuffer<2048> xOutput;
    for (int iMode = 0; iMode < DISPLAY_MODE_MAX; ++iMode)
    {
        const Asura_NetDebug_Mode_Info &xMode = axASURA_NETDEBUG_MODE_INFO[iMode];
        xOutput.MakeBlank();
        if (xMode.m_szLogFileName != NULL)
        {
            switch (iMode)
            {
            case DISPLAY_MEAN_DATA_PER_SECOND_BY_MESSAGE_TYPE:
            case DISPLAY_MEAN_DATA_PER_SECOND_BY_ENTITY_TYPE:
            case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_MESSAGE_TYPE:
            case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_ENTITY_TYPE:
                {
                    const Collection_Vector_Identifier &xFixedList = GetFixedList(static_cast<DISPLAY_MODE>(iMode));
                    const char *szFilename = axASURA_NETDEBUG_MODE_INFO[iMode].m_szLogFileName;
                    if (szFilename != NULL)
                    {
                        xOutput += "ServerTime";
                        xOutput += ",";
                        xOutput += "Frame";
                        xOutput += ",";
                        for (Collection_Vector_Identifier::ConstIterator xListIt = xFixedList.BeginIteration(); !xListIt.IsDone(); xListIt.Next())
                        {
                            const char *szDesc = GetDescription(xListIt.GetData(), static_cast<DISPLAY_MODE>(iMode));
                            if (szDesc != NULL)
                            {
                                xOutput += szDesc;
                            }
                            xOutput += ",";
                        }
                    }
                }
                break;
            }

            xOutput += "\n\nLocal End Time, ";
            xOutput += GetCurrentDateAndTimeString();
            __Asura_LogfileOutput(xMode.m_szLogFileName, "%s\n", xOutput.GetString());
        }
    }
}













// match: 0x010422E0
void Asura_NetDebug_TrafficStats::EnableTrafficLogging(bool bEnable)
{
    if (bEnable != s_bLoggingEnabled)
    {
        if (bEnable)
        {
            BeginRecording();
            StartWritingLogs();
        }
        else
        {
            StopWritingLogs();
        }
        s_bLoggingEnabled = bEnable;
        CheckNetworkMsgLogSettings();
    }
}



// match: 0x01042360
void Asura_NetDebug_TrafficStats::CheckNetworkMsgLogSettings()
{
    if ((s_bLoggingEnabled || s_bTrafficStatsEnabled) && !s_xPreviousMsgLogSettings.m_bValid)
    {
        s_xPreviousMsgLogSettings.m_bValid = true;
        s_xPreviousMsgLogSettings.m_bLogSent = Asura_Network::GetMsgLogSent();
        s_xPreviousMsgLogSettings.m_bLogReceived = Asura_Network::GetMsgLogReceived();
        s_xPreviousMsgLogSettings.m_uLogLevel = Asura_Network::GetMsgLogLevel();
        Asura_Network::SetMsgLogLevel(Asura_Network::MSG_LOG_LEVEL_EXPAND_NETMSG_CONTENTS, true, false);
    }
    else if (!s_bLoggingEnabled && !s_bTrafficStatsEnabled && s_xPreviousMsgLogSettings.m_bValid)
    {
        Asura_Network::SetMsgLogLevel(static_cast<Asura_Network::MSG_LOG_LEVEL>(s_xPreviousMsgLogSettings.m_uLogLevel), s_xPreviousMsgLogSettings.m_bLogSent, s_xPreviousMsgLogSettings.m_bLogReceived);
        s_xPreviousMsgLogSettings.Reset();
    }
}







// match: 0x010424B0
void Asura_NetDebug_TrafficStats::SetDisplayMode(Asura_NetDebug_TrafficStats::DISPLAY_MODE eMode)
{
    if (eMode >= DISPLAY_TOOL && eMode < DISPLAY_MODE_MAX)
    {
        s_eDisplayMode = eMode;
    }
}
// match: 0x01042500
void Asura_NetDebug_TrafficStats::NextDisplayMode()
{
    unsigned int uModeInt = static_cast<unsigned int>(s_eDisplayMode);
    ++uModeInt;
    uModeInt %= DISPLAY_MODE_MAX;
    s_eDisplayMode = static_cast<DISPLAY_MODE>(uModeInt);
}


// match: 0x01042560
void Asura_NetDebug_TrafficStats::SetIgnoreThreshold(float fIgnoreThreshold)
{
    if (fIgnoreThreshold >= 0.0f && fIgnoreThreshold <= 1.0f)
    {
        s_fIgnoreThreshold = fIgnoreThreshold;
    }
}
// match: 0x010425D0
void Asura_NetDebug_TrafficStats::AllocPacketStores()
{
    ASURA_ASSERT(s_xPacketStoreByMessageType.GetCapacity() == 0, "Message store already appears to be allocated!");
    ASURA_ASSERT(s_xPacketStoreByEntityType.GetCapacity() == 0, "Entity store already appears to be allocated!");
    s_xPacketStoreByEntityType.Reserve(25);
    s_xPacketStoreByMessageType.Reserve(25);
    s_xFixedEntityList.Reserve(25);
    s_xFixedMessageList.Reserve(25);
    s_bAllocatedStores = true;
}



// match: 0x01042720
void Asura_NetDebug_TrafficStats::FreePacketStores()
{
    ASURA_ASSERT(s_bAllocatedStores, "No stores allocated");
    s_xPacketStoreByEntityType.Clear();
    s_xPacketStoreByMessageType.Clear();
    s_xFixedEntityList.Clear();
    s_xFixedMessageList.Clear();
    s_xPacketStoreByEntityType.Release();
    s_xPacketStoreByMessageType.Release();
    s_xFixedEntityList.Release();
    s_xFixedMessageList.Release();
    s_bAllocatedStores = false;
}





// match: 0x01042830
void Asura_NetDebug_TrafficStats::SwitchBuffer(Asura_Collection_Map<unsigned int, Asura_NetDebug_PacketStatContainer> &xPacketStore)
{
    for (Collection_Map_PacketStat::Iterator xIterator = xPacketStore.BeginIteration(); !xIterator.IsDone(); xIterator.Next())
    {
        Asura_NetDebug_PacketStatContainer &xContainer = xIterator.GetData();
        xContainer.SwitchBuffer(s_uActiveBufferIndex, s_axCaptureMetrics, s_fIgnoreThreshold);
    }
}



// match: 0x010430F0
void Asura_NetDebug_TrafficStats::ClearAllStats()
{
    s_uCaptureFramesCount = 0;
    s_uActiveBufferIndex = 0;
    s_xPacketStoreByMessageType.Clear();
    s_xPacketStoreByEntityType.Clear();
    for (int i = 0; i < 2; ++i)
    {
        s_axCaptureMetrics[i].Reset();
    }
}


// match: 0x01043230
void Asura_NetDebug_TrafficStats::Render()
{
    if (!s_bTrafficStatsEnabled) return;
    if (s_eDisplayMode == DISPLAY_TOOL) return;






    const unsigned int uBufferIndex = s_uActiveBufferIndex ^ 1;
    float fMin;
    float fMax;
    unsigned int uARGB = 0xFFFFFFFF;

    Asura_Render::Overlay.SetRectXY(s_fWindowLeft, s_fWindowTop, s_fWindowRight - s_fWindowLeft, s_fWindowBottom - s_fWindowTop);
    Asura_Render::Overlay.Colour = 0x7F000000;
    Asura_Render::Overlay.TextureIndex = -1;
    Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
    Asura_Render::Overlay.Render(true);

    Asura_Render::Render2DLine(s_fWindowLeft, s_fWindowTop, s_fWindowRight, s_fWindowTop, uARGB);
    Asura_Render::Render2DLine(s_fWindowLeft, s_fWindowBottom, s_fWindowRight, s_fWindowBottom, uARGB);
    Asura_Render::Render2DLine(s_fWindowLeft, s_fWindowTop, s_fWindowLeft, s_fWindowBottom, uARGB);
    Asura_Render::Render2DLine(s_fWindowRight, s_fWindowTop, s_fWindowRight, s_fWindowBottom, uARGB);

    s_fBarYPos = s_fWindowTop + fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER;

    const char *const szLogReceived = Asura_Network::GetMsgLogReceived() ? "Y" : "N";
    const char *const szLogSent = Asura_Network::GetMsgLogSent() ? "Y" : "N";
    const bool bUsesSendRecv = (s_eDisplayMode < DISPLAY_LATENCY_PER_MACHINE);
    char acLoggingDetails[64];
    Asura_PrintfToBfr(acLoggingDetails, "Lvl:%d/3, Recv:%s Sent:%s Type:%s", sizeof(acLoggingDetails), true,
        Asura_Network::GetMsgLogLevel(),
        bUsesSendRecv ? szLogReceived : "N/A",
        bUsesSendRecv ? szLogSent : "N/A",
        (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP) ? "UDP" : "TCP");
    Asura_DebugText::AddTextBlock(static_cast<unsigned int>((s_fWindowRight - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER) / 10.0f) - Asura_StringUtil::GetLength(acLoggingDetails), static_cast<unsigned int>(s_fBarYPos / 14.0f), uARGB, 0, "%s", acLoggingDetails);

    switch (s_eDisplayMode)
    {
    case DISPLAY_TOOL:
        break;
    case DISPLAY_MEAN_DATA_PER_FRAME_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_DATA_PER_FRAME_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_DATA_PER_SECOND_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_DATA_PER_SECOND_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_ENTITY_TYPE:
        {
            const Collection_Map_PacketStat &xPacketStore = GetPacketStore(s_eDisplayMode);
            Asura_NetDebug_PeakPacketStat::VALUE eScale = axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_eScale;
            const float fPeriodForDisplay = Asura_NetDebug::GetMonitorPeriod();
            fMin = 0.0f;
            fMax = GetAbsolutePeak(xPacketStore, eScale);
            fMax *= 1.1f;
            RenderScale(fMin, fMax, fPeriodForDisplay, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szScale, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szName);
            if (fMax > fMin)
            {
                for (Collection_Map_PacketStat::ConstIterator xIterator = xPacketStore.BeginIteration(); !xIterator.IsDone(); xIterator.Next())
                {
                    const Asura_NetDebug_PacketStatContainer &xData = xIterator.GetData();
                    unsigned int uKey = xIterator.GetKey();
                    float fValue = GetDataValue(eScale, xData.GetBuffer(uBufferIndex), s_axCaptureMetrics[uBufferIndex]);
                    float fPeak = xData.GetPeakData().GetValue(eScale);
                    if (fPeak > 0.0f)
                    {
                        const char uChars = 64;
                        char acDesc[64];
                        const char *szDesc = GetDescription(uKey, s_eDisplayMode);
                        Asura_PrintfToBfr(acDesc, "%s%s", uChars, true, szDesc ? szDesc : "UNKNOWN", xData.GetIncludesGuaranteedData() ? "*" : "");
                        const unsigned int uColour = xData.GetIncludesNetMsgData() ? 0xFFAAAAAA : 0xFFFFFFFF;
                        RenderBar(fMin, fMax, 0.0f, fValue, acDesc, uColour, fPeak);
                    }
                }
            }
        }
        break;
    case DISPLAY_MEAN_SIZE_PER_MESSAGE_BY_MESSAGE_TYPE:
        {
            fMin = 0.0f;
            fMax = GetMaxMaxSizePerMessageID();
            const float fPeriodForDisplay = Asura_NetDebug::GetMonitorPeriod();
            RenderScale(fMin, fMax, fPeriodForDisplay, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szScale, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szName);
            if (fMax > fMin)
            {
                for (Collection_Map_PacketStat::ConstIterator xIterator = s_xPacketStoreByMessageType.BeginIteration(); !xIterator.IsDone(); xIterator.Next())
                {
                    const Asura_NetDebug_PacketStat &xData = xIterator.GetData().GetBuffer(uBufferIndex);
                    unsigned int uKey = xIterator.GetKey();
                    float fValue = xData.GetMeanSize();
                    if (fValue >= s_fIgnoreThreshold * fMax)
                    {
                        float fMinSize = static_cast<float>(xData.GetMinSize());
                        float fMaxSize = static_cast<float>(xData.GetMaxSize());
                        RenderBarWithMinMax(fMin, fMax, fValue, fMinSize, fMaxSize, Asura_NetDebug::GetMessageDescription(uKey), 0xFFFFFFFF);
                    }
                }
            }
        }
        break;
    case DISPLAY_MEAN_SIZE_PER_MESSAGE_BY_ENTITY_TYPE:
        {
            if (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_TCP)
            {
                break;
            }
            fMin = 0.0f;
            fMax = GetMaxMaxSizePerEntityClass();
            const float fPeriodForDisplay = Asura_NetDebug::GetMonitorPeriod();
            RenderScale(fMin, fMax, fPeriodForDisplay, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szScale, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szName);
            if (fMax > fMin)
            {
                for (Collection_Map_PacketStat::ConstIterator xIterator = s_xPacketStoreByEntityType.BeginIteration(); !xIterator.IsDone(); xIterator.Next())
                {
                    const Asura_NetDebug_PacketStat &xData = xIterator.GetData().GetBuffer(uBufferIndex);
                    unsigned int uKey = xIterator.GetKey();
                    float fValue = xData.GetMeanSize();
                    if (fValue >= s_fIgnoreThreshold * fMax)
                    {
                        const char *szDesc;
                        float fMinSize = static_cast<float>(xData.GetMinSize());
                        float fMaxSize = static_cast<float>(xData.GetMaxSize());
                        Asura_Network::GetEntityClassificationDesc(static_cast<unsigned short>(uKey), &szDesc);
                        RenderBarWithMinMax(fMin, fMax, fValue, fMinSize, fMaxSize, szDesc, 0xFFFFFFFF);
                    }
                }
            }
        }
        break;
    case DISPLAY_TOTAL_BANDWIDTH_PLUS_PER_MACHINE:
        {
            bool bUDP = (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP);
            unsigned int uBandwidthSent = 0;
            unsigned int uBandwidthRecv = 0;
            if (bUDP)
            {
                Asura_NetTransport_System::GetNetworkBandwidthUsage(uBandwidthSent, uBandwidthRecv);
            }
            else
            {
                const Asura_ReliableSocket_Info::Data *pxData = Asura_ReliableSocket_Info::GetTotals();
                uBandwidthSent = pxData[0].GetDataRate();
                uBandwidthRecv = pxData[1].GetDataRate();
            }
            float fBandwidth = ConvertBytesToKilobits(uBandwidthSent, uBandwidthRecv);

            if (bUDP)
            {
                Asura_NetTransport_System::GetPeakNetworkBandwidthUsage(uBandwidthSent, uBandwidthRecv);
            }
            else
            {
                const Asura_ReliableSocket_Info::Data *pxData = Asura_ReliableSocket_Info::GetTotals();
                uBandwidthSent = pxData[0].GetPeakDataRate();
                uBandwidthRecv = pxData[1].GetPeakDataRate();
            }
            float fPeakBandwidth = ConvertBytesToKilobits(uBandwidthSent, uBandwidthRecv);

            fMin = 0.0f;
            fMax = Asura_Maths::Max<float>(s_fTargetBandwidth, fBandwidth) * 1.1f;
            const float fPeriodForDisplay = GetExternalMonitorPeriod();
            RenderScale(fMin, fMax, fPeriodForDisplay, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szScale, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szName);

            if (fMax > fMin)
            {
                if (fMax > s_fTargetBandwidth)
                {
                    float fBarLeft = s_fWindowLeft + fASURA_NETDEBUG_TRAFFICSTATS_LABEL_BORDER;
                    float fBarRight = s_fWindowRight - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER;
                    float fBandwidthPercent = (s_fTargetBandwidth - fMin) / (fMax - fMin);
                    Asura_Render::Render2DLine((fBarRight - fBarLeft) * fBandwidthPercent + fBarLeft, s_fBarYPos, (fBarRight - fBarLeft) * fBandwidthPercent + fBarLeft, s_fWindowBottom - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER, 0xFFFF0000);
                }

                RenderBar(fMin, fMax, 0.0f, fBandwidth, "Average Total Bandwidth", 0xFFFFFFFF, fPeakBandwidth);

                if (bUDP)
                {
                    for (unsigned int uMachine = 0; uMachine < Asura_NetTransport_System::GetMaxNumberOfMachines(); ++uMachine)
                    {
                        Asura_Network_MachineInfo *pxMachine = Asura_NetTransport_System::GetMachineInfoFromIndex(uMachine);
                        if (pxMachine && pxMachine->IsValid())
                        {
                            pxMachine->GetNetworkBandwidthUsage(uBandwidthSent, uBandwidthRecv);
                            float fMachineBandwidth = ConvertBytesToKilobits(uBandwidthSent, uBandwidthRecv);
                            pxMachine->GetPeakNetworkBandwidthUsage(uBandwidthSent, uBandwidthRecv);
                            float fMachinePeakBandwidth = ConvertBytesToKilobits(uBandwidthSent, uBandwidthRecv);
                            const Asura_StringBuffer<64> xMachineName("Machine %d", ASURA_FORMATSTRING, uMachine);
                            RenderBar(fMin, fMax, 0.0f, fMachineBandwidth, xMachineName.GetString(), 0xFFAAAAAA, fMachinePeakBandwidth);
                        }
                    }
                }
                else
                {
                    for (Asura_ReliableSocket_Info::Collection_Map_Machine::ConstIterator xIt = Asura_ReliableSocket_Info::GetMachineIterator(); !xIt.IsDone(); xIt.Next())
                    {
                        Asura_NetAddress xMachineAddress = xIt.GetKey();
                        const Asura_ReliableSocket_Info::Machine &xMachine = xIt.GetData();
                        const Asura_ReliableSocket_Info::Data *pxData = xMachine.GetData();
                        float fMachineBandwidth = ConvertBytesToKilobits(pxData[0].GetDataRate(), pxData[1].GetDataRate());
                        float fMachinePeakBandwidth = ConvertBytesToKilobits(pxData[0].GetPeakDataRate(), pxData[1].GetPeakDataRate());
                        const char *szMachineName = Asura_NetTransport_System::GetStringFromAddress(xMachineAddress, 0);
                        RenderBar(fMin, fMax, 0.0f, fMachineBandwidth, szMachineName, 0xFFAAAAAA, fMachinePeakBandwidth);
                    }
                }
            }
        }
        break;
    case DISPLAY_LATENCY_PER_MACHINE:
    case DISPLAY_PACKETLOSS_PER_MACHINE:
    case DISPLAY_OUTGOING_BUFFER_USAGE_PER_MACHINE:
        {
            if (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_TCP) break;




            fMin = 0.0f;
            switch (s_eDisplayMode)
            {
            case DISPLAY_LATENCY_PER_MACHINE:
                fMax = 1000.0f;
                break;
            default:
                fMax = 100.0f;
                break;
            }
            RenderScale(fMin, fMax, -1.0f, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szScale, axASURA_NETDEBUG_MODE_INFO[s_eDisplayMode].m_szName);
            for (unsigned int uMachine = 0; uMachine < Asura_NetTransport_System::GetMaxNumberOfMachines(); ++uMachine)
            {
                Asura_Network_MachineInfo *pxMachine = Asura_NetTransport_System::GetMachineInfoFromIndex(uMachine);
                if (pxMachine && pxMachine->IsValid())
                {
                    const Asura_StringBuffer<64> xMachineName("Machine %d", ASURA_FORMATSTRING, uMachine);
                    switch (s_eDisplayMode)
                    {
                    case DISPLAY_LATENCY_PER_MACHINE:
                        {
                            float fLatency = static_cast<float>(pxMachine->GetPing());
                            if (fLatency < fMin)
                            {
                                fLatency = fMax;
                            }
                            if (fLatency > fMax)
                            {
                                fLatency = fMax;
                            }
                            RenderBar(fMin, fMax, 0.0f, fLatency, xMachineName.GetString(), 0xFFFFFFFF, -1.0f);
                        }
                        break;
                    case DISPLAY_PACKETLOSS_PER_MACHINE:
                        {
                            float fPacketLoss = pxMachine->GetPacketLossPercent();
                            fPacketLoss = Asura_Maths::ClampToRange<float>(fPacketLoss, fMin, fMax);
                            RenderBar(fMin, fMax, 0.0f, fPacketLoss, xMachineName.GetString(), 0xFFFFFFFF, -1.0f);
                        }
                        break;
                    case DISPLAY_OUTGOING_BUFFER_USAGE_PER_MACHINE:
                        {
                            Asura_NetConnection *pxConnection = pxMachine->GetConnectionHandle();
                            if (pxConnection)
                            {
                                const Asura_Network_Buffer &xOutgoing = pxConnection->GetOutgoingBuffer();
                                const float fUsage = xOutgoing.GetBufferUsage() * 100.0f;
                                const float fPeakUsage = xOutgoing.GetPeakBufferUsage(false) * 100.0f;
                                RenderBar(fMin, fMax, 0.0f, fUsage, xMachineName.GetString(), 0xFFFFFFFF, fPeakUsage);
                            }
                        }
                        break;
                    default:


































































































                        ASURA_ASSERT(false, "unknown case");
                        break;
                    }
                }
            }
        }
        break;
    default:
        {

        ASURA_ASSERT(0, "Bad stats display mode.");
        }
        break;
    }

    Asura_Render::FlushDisplay();
}

// match: 0x01045520
void Asura_NetDebug_TrafficStats::RenderScale(float fMin, float fMax, float fMonitorPeriod, const char *szScaleUnits, const char *szScaleName)
{
    float fBarLeft = s_fWindowLeft + fASURA_NETDEBUG_TRAFFICSTATS_LABEL_BORDER;
    float fBarRight = s_fWindowRight - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER;
    unsigned int uARGB = 0xFFFFFFFF;

    if (fMonitorPeriod >= 0.0f)
    {
        Asura_DebugText::AddTextBlock(static_cast<unsigned int>(s_fWindowLeft / 10.0f) + 15, static_cast<unsigned int>(s_fBarYPos / 14.0f) + 2, uARGB, 0, "Period: %.2fs", fMonitorPeriod);
    }

    Asura_DebugText::AddTextBlock(static_cast<unsigned int>(s_fWindowLeft / 10.0f) + 15, static_cast<unsigned int>(s_fBarYPos / 14.0f), uARGB, 0, szScaleName);
    Asura_DebugText::AddTextBlock(static_cast<unsigned int>(fBarLeft / 10.0f) + 1, static_cast<unsigned int>(s_fBarYPos / 14.0f) + 2, uARGB, 0, "%2.2f %s", fMin, szScaleUnits);
    Asura_DebugText::AddTextBlock(static_cast<unsigned int>(fBarRight / 10.0f) - 20, static_cast<unsigned int>(s_fBarYPos / 14.0f) + 2, uARGB, 0, "%2.2f %s", fMax, szScaleUnits);

    s_fBarYPos += fASURA_NETDEBUG_TRAFFICSTATS_BAR_HEIGHT + fASURA_NETDEBUG_TRAFFICSTATS_BAR_SPACING;

    Asura_Render::Render2DLine(fBarLeft, s_fBarYPos, fBarRight, s_fBarYPos, uARGB);
    Asura_Render::Render2DLine(fBarLeft, s_fWindowBottom - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER, fBarRight, s_fWindowBottom - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER, uARGB);
    Asura_Render::Render2DLine(fBarLeft, s_fBarYPos, fBarLeft, s_fWindowBottom - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER, uARGB);
    Asura_Render::Render2DLine(fBarRight, s_fBarYPos, fBarRight, s_fWindowBottom - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER, uARGB);

    uARGB = 0x3FFFFFFF;
    Asura_Render::Render2DLine((fBarRight - fBarLeft) * 0.25f + fBarLeft, s_fBarYPos, (fBarRight - fBarLeft) * 0.25f + fBarLeft, s_fWindowBottom - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER, uARGB);
    Asura_Render::Render2DLine((fBarRight - fBarLeft) * 0.5f + fBarLeft, s_fBarYPos, (fBarRight - fBarLeft) * 0.5f + fBarLeft, s_fWindowBottom - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER, uARGB);
    Asura_Render::Render2DLine((fBarRight - fBarLeft) * 0.75f + fBarLeft, s_fBarYPos, (fBarRight - fBarLeft) * 0.75f + fBarLeft, s_fWindowBottom - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER, uARGB);

    s_fBarYPos += fASURA_NETDEBUG_TRAFFICSTATS_BAR_SPACING;
}






























// match: 0x01045BB0
void Asura_NetDebug_TrafficStats::RenderBar(float fScaleMin, float fScaleMax, float fMinVal, float fMaxVal, const char *szLabel, unsigned int uARGB, float fPeakVal)
{
    const float fBarHeight = fASURA_NETDEBUG_TRAFFICSTATS_BAR_HEIGHT;
    float fBarLeft = s_fWindowLeft + fASURA_NETDEBUG_TRAFFICSTATS_LABEL_BORDER;
    float fBarRight = s_fWindowRight - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER;
    float fMinValPercent = (fMinVal - fScaleMin) / (fScaleMax - fScaleMin);
    float fMaxValPercent = (fMaxVal - fScaleMin) / (fScaleMax - fScaleMin);
    float fPeakLeft = 0.0f;
    char szBuffer[256];

    if (szLabel == NULL)
    {
        szLabel = "UNKNOWN";
    }

    Asura_Render::Overlay.SetRectXY((fBarRight - fBarLeft) * fMinValPercent + fBarLeft + fASURA_NETDEBUG_TRAFFICSTATS_SHADOW_OFFSET, s_fBarYPos + fASURA_NETDEBUG_TRAFFICSTATS_SHADOW_OFFSET, (fBarRight - fBarLeft) * (fMaxValPercent - fMinValPercent), fBarHeight);
    Asura_Render::Overlay.Colour = 0x7F000000;
    Asura_Render::Overlay.TextureIndex = -1;
    Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
    Asura_Render::Overlay.Render(true);

    Asura_Render::Overlay.SetRectXY((fBarRight - fBarLeft) * fMinValPercent + fBarLeft, s_fBarYPos, (fBarRight - fBarLeft) * (fMaxValPercent - fMinValPercent), fBarHeight);
    Asura_Render::Overlay.Colour = 0x7F000000 | (static_cast<unsigned int>(255.0f * fMaxValPercent) << 16) | (static_cast<unsigned int>((1.0f - fMaxValPercent) * 255.0f) << 8);
    Asura_Render::Overlay.TextureIndex = -1;
    Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
    Asura_Render::Overlay.Render(true);

    if (fPeakVal > 0.0f)
    {
        float fMinPeakPercent = (fPeakVal - fScaleMin) / (fScaleMax - fScaleMin);
        float fMaxPeakPercent = (fPeakVal - fScaleMin) / (fScaleMax - fScaleMin) + fASURA_NETDEBUG_TRAFFICSTATS_BAR_PEAK_WIDTH;
        fMaxPeakPercent = Asura_Maths::ClampToRange<float>(fMaxPeakPercent, 0.0f, 1.0f);
        fPeakLeft = (fBarRight - fBarLeft) * fMinPeakPercent + fBarLeft;
        Asura_Render::Overlay.SetRectXY(fPeakLeft, s_fBarYPos, (fBarRight - fBarLeft) * (fMaxPeakPercent - fMinPeakPercent), fBarHeight);
        Asura_Render::Overlay.Colour = 0xFFFFFFFF;
        Asura_Render::Overlay.TextureIndex = -1;
        Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
        Asura_Render::Overlay.Render(true);
    }

    Asura_Render::Render2DLine((fBarRight - fBarLeft) * fMinValPercent + fBarLeft, s_fBarYPos, (fBarRight - fBarLeft) * fMaxValPercent + fBarLeft, s_fBarYPos, uARGB);
    Asura_Render::Render2DLine((fBarRight - fBarLeft) * fMinValPercent + fBarLeft, s_fBarYPos + fBarHeight, (fBarRight - fBarLeft) * fMaxValPercent + fBarLeft, s_fBarYPos + fBarHeight, uARGB);
    Asura_Render::Render2DLine((fBarRight - fBarLeft) * fMinValPercent + fBarLeft, s_fBarYPos, (fBarRight - fBarLeft) * fMinValPercent + fBarLeft, s_fBarYPos + fBarHeight, uARGB);
    Asura_Render::Render2DLine((fBarRight - fBarLeft) * fMaxValPercent + fBarLeft, s_fBarYPos, (fBarRight - fBarLeft) * fMaxValPercent + fBarLeft, s_fBarYPos + fBarHeight, uARGB);

    Asura_DebugText::AddTextBlock(static_cast<unsigned int>(s_fWindowLeft / 10.0f) + 2, static_cast<unsigned int>(s_fBarYPos / 14.0f) + 1, uARGB, 8, szLabel);

    Asura_PrintfToBfr(szBuffer, "%2.2f", sizeof(szBuffer), true, fMaxVal);
    Asura_DebugText::AddTextBlock(static_cast<unsigned int>(fBarLeft / 10.0f) - 6, static_cast<unsigned int>(s_fBarYPos / 14.0f) + 1, uARGB, 0, szBuffer);

    if (fPeakLeft != 0.0f)
    {
        Asura_PrintfToBfr(szBuffer, "%2.2f", sizeof(szBuffer), true, fPeakVal);
        Asura_DebugText::AddTextBlock(static_cast<unsigned int>(fPeakLeft / 10.0f) + 2, static_cast<unsigned int>(s_fBarYPos / 14.0f) + 1, uARGB, 0, szBuffer);
    }

    s_fBarYPos += fBarHeight + fASURA_NETDEBUG_TRAFFICSTATS_BAR_SPACING;
}

































// match: 0x01046510
void Asura_NetDebug_TrafficStats::RenderBarWithMinMax(float fScaleMin, float fScaleMax, float fValue, float fMin, float fMax, const char *szLabel, unsigned int uARGB)
{
    float fBarYSave = s_fBarYPos;
    float fBarLeft = s_fWindowLeft + fASURA_NETDEBUG_TRAFFICSTATS_LABEL_BORDER;
    float fBarRight = s_fWindowRight - fASURA_NETDEBUG_TRAFFICSTATS_GRAPH_BORDER;
    const float fBarHeight = fASURA_NETDEBUG_TRAFFICSTATS_BAR_HEIGHT;

    RenderBar(fScaleMin, fScaleMax, 0.0f, fValue, szLabel, uARGB, -1.0f);

    float fMinValPercent = fMin / (fScaleMax - fScaleMin);
    float fMaxValPercent = fMax / (fScaleMax - fScaleMin);
    if (fMaxValPercent - fMinValPercent > s_fIgnoreThreshold)
    {
        Asura_Render::Overlay.SetRectXY((fBarRight - fBarLeft) * fMinValPercent + fBarLeft + fASURA_NETDEBUG_TRAFFICSTATS_SHADOW_OFFSET, fBarHeight * 0.5f + fBarYSave + fASURA_NETDEBUG_TRAFFICSTATS_SHADOW_OFFSET, (fBarRight - fBarLeft) * (fMaxValPercent - fMinValPercent), fBarHeight * 0.5f);
        Asura_Render::Overlay.Colour = 0x7F000000;
        Asura_Render::Overlay.TextureIndex = -1;
        Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
        Asura_Render::Overlay.Render(true);

        Asura_Render::Overlay.SetRectXY((fBarRight - fBarLeft) * fMinValPercent + fBarLeft, fBarHeight * 0.5f + fBarYSave, (fBarRight - fBarLeft) * (fMaxValPercent - fMinValPercent), fBarHeight * 0.5f);
        Asura_Render::Overlay.Colour = 0x7F7F7F7F;
        Asura_Render::Overlay.TextureIndex = -1;
        Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
        Asura_Render::Overlay.Render(true);

        Asura_Render::Render2DLine((fBarRight - fBarLeft) * fMinValPercent + fBarLeft, fBarYSave, (fBarRight - fBarLeft) * fMinValPercent + fBarLeft, fBarYSave + fBarHeight, uARGB);
        Asura_Render::Render2DLine((fBarRight - fBarLeft) * fMaxValPercent + fBarLeft, fBarYSave, (fBarRight - fBarLeft) * fMaxValPercent + fBarLeft, fBarYSave + fBarHeight, uARGB);
        Asura_Render::Render2DLine((fBarRight - fBarLeft) * fMinValPercent + fBarLeft, fBarHeight * 0.5f + fBarYSave, (fBarRight - fBarLeft) * fMaxValPercent + fBarLeft, fBarHeight * 0.5f + fBarYSave, uARGB);
        Asura_Render::Render2DLine((fBarRight - fBarLeft) * fMinValPercent + fBarLeft, fBarYSave + fBarHeight, (fBarRight - fBarLeft) * fMaxValPercent + fBarLeft, fBarYSave + fBarHeight, uARGB);
    }
}
















// match: 0x010469B0
// stop: 0 bytes differ, relocation CRC ($LN/ucIgnore)
Asura_Collection_Map<unsigned int, Asura_NetDebug_PacketStatContainer> &Asura_NetDebug_TrafficStats::GetPacketStore(Asura_NetDebug_TrafficStats::DISPLAY_MODE eMode)
{
    switch (eMode)
    {
    case DISPLAY_MEAN_DATA_PER_FRAME_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_DATA_PER_SECOND_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_MESSAGE_TYPE:
        { return s_xPacketStoreByMessageType; }
    case DISPLAY_MEAN_DATA_PER_FRAME_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_DATA_PER_SECOND_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_ENTITY_TYPE:
        { return s_xPacketStoreByEntityType; }
    default:
        {






        ASURA_ASSERT(false, "No message store defined for this display mode, returning bymessage as default");
        return s_xPacketStoreByMessageType; } }
}
// match: 0x01046AD0
// stop: 0 bytes differ, relocation CRC ($LN/ucIgnore)
Asura_Collection_Vector<unsigned int> &Asura_NetDebug_TrafficStats::GetFixedList(Asura_NetDebug_TrafficStats::DISPLAY_MODE eMode) {
    switch (eMode)
    {
    case DISPLAY_MEAN_DATA_PER_FRAME_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_DATA_PER_SECOND_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_MESSAGE_TYPE:
        { return s_xFixedMessageList; }
    case DISPLAY_MEAN_DATA_PER_FRAME_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_DATA_PER_SECOND_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_ENTITY_TYPE:
        { return s_xFixedEntityList; }
    default:
        {






        ASURA_ASSERT(false, "No fixed list defined for this display mode, returning bymessage as default");
        return s_xFixedMessageList; }
    }
}
// match: 0x01046BF0
const char *Asura_NetDebug_TrafficStats::GetDescription(unsigned int uKey, Asura_NetDebug_TrafficStats::DISPLAY_MODE eMode) {
    static const unsigned int uDESC_LEN = 64;
    static char ls_acDesc[uDESC_LEN];
    const char *szDesc = NULL;

    switch (eMode)
    {
    case DISPLAY_MEAN_DATA_PER_FRAME_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_DATA_PER_SECOND_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_MESSAGE_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_MESSAGE_TYPE:
        {
        if (uKey == 0xFFFFFFFF)
        {
            szDesc = "[All Guaranteed]";
        }
        else if (uKey == 155)
        {
            Asura_PrintfToBfr(ls_acDesc, "%s\n%s", uDESC_LEN, true, Asura_NetDebug::GetMessageDescription(uKey), Asura_NetMsg_System::IsUsingLODUpdates() ? "NetMsg LOD On" : "NetMsg LOD Off");
            szDesc = ls_acDesc;
        }
        else
        {
            szDesc = Asura_NetDebug::GetMessageDescription(uKey);
        }
        }
        break;
    case DISPLAY_MEAN_DATA_PER_FRAME_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_DATA_PER_SECOND_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_FRAME_BY_ENTITY_TYPE:
    case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_ENTITY_TYPE:
        {
        if (uKey == 0xFFFFFFFE)
        {
            Asura_PrintfToBfr(ls_acDesc, "%s\n%s", uDESC_LEN, true, "[Packed NetMsg Data]", Asura_NetMsg_System::IsUsingLODUpdates() ? "NetMsg LOD On" : "NetMsg LOD Off");
            szDesc = ls_acDesc;
        }
        else
        {
            Asura_Network::GetEntityClassificationDesc(static_cast<unsigned short>(uKey), &szDesc);
        }
        }
        break;
    default:
        {










        ASURA_ASSERTF(false, "Unknown mode %d for description", eMode);
        }
        break;
    }

    return szDesc;
}
// match: 0x01046E80
float Asura_NetDebug_TrafficStats::GetDataValue(Asura_NetDebug_PeakPacketStat::VALUE eValue, const Asura_NetDebug_PacketStat &xStat, const Asura_NetDebug_CaptureMetrics &xMetrics)
{
    float fResult = 0.0f;
    const float fCaptureFramesPeriod = Asura_Maths::Max<float>(static_cast<float>(xMetrics.GetNumberOfFrames()), 1.0f);
    const float fCaptureTimePeriod = Asura_Maths::Max<float>(xMetrics.GetTimePeriod(), 0.001f);

    switch (eValue)
    {
    case Asura_NetDebug_PeakPacketStat::VALUE_DATA_PER_FRAME:
        { fResult = static_cast<float>(xStat.GetTotalSize()) / fCaptureFramesPeriod; }
        break;
    case Asura_NetDebug_PeakPacketStat::VALUE_MESSAGES_PER_FRAME:
        { fResult = static_cast<float>(xStat.GetPacketCount()) / fCaptureFramesPeriod; }
        break;
    case Asura_NetDebug_PeakPacketStat::VALUE_DATA_PER_SECOND:
        { fResult = static_cast<float>(xStat.GetTotalSize()) / fCaptureTimePeriod; }
        break;
    case Asura_NetDebug_PeakPacketStat::VALUE_MESSAGES_PER_SECOND:
        { fResult = static_cast<float>(xStat.GetPacketCount()) / fCaptureTimePeriod; }
        break;
    default:
        {









        ASURA_ASSERTF(false, "Scale type %d not implemented", eValue);
        }
        break;
    }

    return fResult;
}
// match: 0x01047100
float Asura_NetDebug_TrafficStats::GetAbsolutePeak(const Asura_Collection_Map<unsigned int, Asura_NetDebug_PacketStatContainer> &xPacketStore, Asura_NetDebug_PeakPacketStat::VALUE eValue)
{
    float fMax = 0.0f;
    for (Collection_Map_PacketStat::ConstIterator xIterator = xPacketStore.BeginIteration(); !xIterator.IsDone(); xIterator.Next())
    {
        fMax = Asura_Maths::Max<float>(fMax, xIterator.GetData().GetAbsolutePeakData().GetValue(eValue));
    }
    return fMax;
}
// match: 0x01047260
float Asura_NetDebug_TrafficStats::GetMaxMaxSizePerMessageID()
{
    unsigned int uBufferIndex = s_uActiveBufferIndex ^ 1;
    float fMax = 0.0f;
    for (Collection_Map_PacketStat::ConstIterator xIterator = s_xPacketStoreByMessageType.BeginIteration(); !xIterator.IsDone(); xIterator.Next())
    {
        const Asura_NetDebug_PacketStat &xData = xIterator.GetData().GetBuffer(uBufferIndex);
        if (static_cast<float>(xData.GetMaxSize()) > fMax)
        {
            fMax = static_cast<float>(xData.GetMaxSize());
        }
    }
    return fMax;
}


// match: 0x010473D0
float Asura_NetDebug_TrafficStats::GetMaxMaxSizePerEntityClass()
{
    unsigned int uBufferIndex = s_uActiveBufferIndex ^ 1;
    float fMax = 0.0f;
    for (Collection_Map_PacketStat::ConstIterator xIterator = s_xPacketStoreByEntityType.BeginIteration(); !xIterator.IsDone(); xIterator.Next())
    {
        const Asura_NetDebug_PacketStat &xData = xIterator.GetData().GetBuffer(uBufferIndex);
        if (static_cast<float>(xData.GetMaxSize()) > fMax)
        {
            fMax = static_cast<float>(xData.GetMaxSize());
        }
    }
    return fMax;
}







// match: 0x01047540
// stop: 0 bytes differ, relocation CRC ($LN/ucIgnore)
void Asura_NetDebug_TrafficStats::LogStats()
{
    const unsigned int uBufferIndex = s_uActiveBufferIndex ^ 1;
    Asura_StringBuffer<2048> xOutput;

    for (int iMode = 0; iMode < DISPLAY_MODE_MAX; ++iMode)
    {
        xOutput.MakeBlank();
        const Asura_NetDebug_Mode_Info &xMode = axASURA_NETDEBUG_MODE_INFO[iMode];

        if (iMode == DISPLAY_TOTAL_BANDWIDTH_PLUS_PER_MACHINE)
        {
            if (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP && !Asura_NetTransport_System::IsGameNetworkingInitialised())
            {
                return;
            }
            float fSyncTime = (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP) ? Asura_NetTransport_System::GetTimeOfLastBandwidthCalculation() : Asura_Timers::GetLocalUnscaledTime();
            float fSyncOffset = (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP) ? 0.1f : GetExternalMonitorPeriod();
            if (fSyncTime >= s_fTimeOfLastExternalLog)
            {
                s_fTimeOfLastExternalLog = fSyncTime + fSyncOffset;
            }
            else
            {
                return;
            }
        }

        if (xMode.m_szLogFileName != NULL)
        {
            xOutput += Asura_Timers::GetServerAbsoluteTime();
            xOutput += ",";
            xOutput += Asura_Timers::GetFrameNumber();
            xOutput += ",";

            switch (iMode)
            {
            case DISPLAY_MEAN_DATA_PER_SECOND_BY_MESSAGE_TYPE:
            case DISPLAY_MEAN_DATA_PER_SECOND_BY_ENTITY_TYPE:
            case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_MESSAGE_TYPE:
            case DISPLAY_MEAN_MESSAGES_PER_SECOND_BY_ENTITY_TYPE:
                {
                    const Collection_Map_PacketStat &xPacketStore = GetPacketStore(static_cast<DISPLAY_MODE>(iMode));
                    const Collection_Vector_Identifier &xFixedList = GetFixedList(static_cast<DISPLAY_MODE>(iMode));
                    Asura_NetDebug_PeakPacketStat::VALUE eScale = axASURA_NETDEBUG_MODE_INFO[iMode].m_eScale;
                    for (Collection_Vector_Identifier::ConstIterator xListIt = xFixedList.BeginIteration(); !xListIt.IsDone(); xListIt.Next())
                    {
                        Collection_Map_PacketStat::ConstIterator xIterator = xPacketStore.FindIterator(xListIt.GetData());
                        if (xIterator.IsValid())
                        {
                            const Asura_NetDebug_PacketStatContainer &xData = xIterator.GetData();
                            const float fValue = GetDataValue(eScale, xData.GetBuffer(uBufferIndex), s_axCaptureMetrics[uBufferIndex]);
                            xOutput += fValue;
                        }
                        xOutput += ",";
                    }
                }
                break;
            case DISPLAY_TOTAL_BANDWIDTH_PLUS_PER_MACHINE:
                {
                    bool bUDP = (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_UDP);
                    unsigned int uBandwidthSent = 0;
                    unsigned int uBandwidthRecv = 0;
                    if (bUDP)
                    {
                        Asura_NetTransport_System::GetNetworkBandwidthUsage(uBandwidthSent, uBandwidthRecv);
                    }
                    else
                    {
                        const Asura_ReliableSocket_Info::Data *pxData = Asura_ReliableSocket_Info::GetTotals();
                        uBandwidthSent = pxData[0].GetDataRate();
                        uBandwidthRecv = pxData[1].GetDataRate();
                    }
                    float fBandwidth = ConvertBytesToKilobits(uBandwidthSent, uBandwidthRecv);
                    xOutput += fBandwidth;
                    xOutput += ",";

                    if (bUDP)
                    {
                        for (unsigned int uMachine = 0; uMachine < Asura_NetTransport_System::GetMaxNumberOfMachines(); ++uMachine)
                        {
                            Asura_Network_MachineInfo *pxMachine = Asura_NetTransport_System::GetMachineInfoFromIndex(uMachine);
                            if (pxMachine && pxMachine->IsValid())
                            {
                                pxMachine->GetNetworkBandwidthUsage(uBandwidthSent, uBandwidthRecv);
                                float fMachineBandwidth = ConvertBytesToKilobits(uBandwidthSent, uBandwidthRecv);
                                xOutput += fMachineBandwidth;
                            }
                            xOutput += ",";
                        }
                    }
                    else
                    {
                        for (Asura_ReliableSocket_Info::Collection_Map_Machine::ConstIterator xIt = Asura_ReliableSocket_Info::GetMachineIterator(); !xIt.IsDone(); xIt.Next())
                        {
                            const Asura_ReliableSocket_Info::Machine &xMachine = xIt.GetData();
                            const Asura_ReliableSocket_Info::Data *pxData = xMachine.GetData();
                            float fMachineBandwidth = ConvertBytesToKilobits(pxData[0].GetDataRate(), pxData[1].GetDataRate());
                            xOutput += fMachineBandwidth;
                            xOutput += ",";
                        }
                    }
                }
                break;
            case DISPLAY_LATENCY_PER_MACHINE:
            case DISPLAY_PACKETLOSS_PER_MACHINE:
            case DISPLAY_OUTGOING_BUFFER_USAGE_PER_MACHINE:
                if (Asura_NetDebug::GetTransportMode() == ASURA_NETDEBUG_MESSAGE_TCP)
                {
                    xOutput.MakeBlank();
                }
                else
                {
                    const float fMin = 0.0f;
                    for (unsigned int uMachine = 0; uMachine < Asura_NetTransport_System::GetMaxNumberOfMachines(); ++uMachine)
                    {
                        Asura_Network_MachineInfo *pxMachine = Asura_NetTransport_System::GetMachineInfoFromIndex(uMachine);
                        if (pxMachine && pxMachine->IsValid())
                        {
                            switch (iMode)
                            {
                            case DISPLAY_LATENCY_PER_MACHINE:
                                {
                                    const float fMax = 1000.0f;
                                    float fLatency = static_cast<float>(pxMachine->GetPing());
                                    if (fLatency < fMin)
                                    {
                                        fLatency = fMax;
                                    }
                                    if (fLatency > fMax)
                                    {
                                        fLatency = fMax;
                                    }
                                    xOutput += fLatency;
                                }
                                break;
                            case DISPLAY_PACKETLOSS_PER_MACHINE:
                                {
                                    const float fMax = 100.0f;
                                    float fPacketLoss = pxMachine->GetPacketLossPercent();
                                    fPacketLoss = Asura_Maths::ClampToRange<float>(fPacketLoss, fMin, fMax);
                                    xOutput += fPacketLoss;
                                }
                                break;
                            case DISPLAY_OUTGOING_BUFFER_USAGE_PER_MACHINE:
                                {
                                    Asura_NetConnection *pxConnection = pxMachine->GetConnectionHandle();
                                    if (pxConnection)
                                    {
                                        const Asura_Network_Buffer &xOutgoing = pxConnection->GetOutgoingBuffer();
                                        const float fUsage = xOutgoing.GetPeakBufferUsage(true) * 100.0f;
                                        xOutput += fUsage;
                                    }
                                }
                                break;
                            default:

























































                                ASURA_ASSERT(false, "unknown case");
                                break;
                            }
                        }
                        xOutput += ",";
                    }
                }
                break;
            }

            if (xOutput.GetLength() != 0)
            {
                __Asura_LogfileOutput(xMode.m_szLogFileName, "%s\n", xOutput.GetString());
            }
        }
    }
}
