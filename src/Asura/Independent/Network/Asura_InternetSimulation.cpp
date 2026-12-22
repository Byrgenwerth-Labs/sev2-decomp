#include "Network/Asura_InternetSimulation.h"
#include "Core/Asura_MemHeap.h"
#include "Core/Asura_Timers.h"
#include "Interface/Asura_CommandConsole.h"
#include <math.h>

struct Asura_NetSim_PacketHeader {
    unsigned int m_uDeliveryTime;
    int m_iLength;
    Asura_NetAddress m_xAddress;
    unsigned short m_usPort;
    unsigned short m_usPadding;
    Asura_NetSim_PacketHeader *m_pxNext;
    Asura_NetSim_PacketHeader *m_pxPrev;
};

// data: 0x01BAED29
bool Asura_InternetSimulation::s_bEnabled;
// data: 0x01BAED10
Asura_NetSim_Settings Asura_InternetSimulation::s_xCurrentSettings;

// data: 0x01BAED1C
static Asura_MemHeap *g_pxMemHeap = NULL;
// data: 0x01BAED20
static void *g_pBuffer = NULL;
// data: 0x01BAED24
static Asura_NetSim_PacketHeader *g_pxPacketHead = NULL;
// data: 0x01BAED28
static bool g_bInUpdate = false;

static const unsigned int uNETSIM_BUFFER_SIZE = 0x20000;


































// match: 0x01035690
void Asura_InternetSimulation::Initialise()
{
    s_bEnabled = false;
    s_xCurrentSettings.m_uLatencyMean = 30;
    s_xCurrentSettings.m_uLatencyStddev = 3;
    s_xCurrentSettings.m_fDropPercent = 5.0f;


    ASURA_ASSERT(!g_pBuffer, "already initialised");
    g_pBuffer = Asura_Allocate(uNETSIM_BUFFER_SIZE, __FILE__, __LINE__, 0);
    if (g_pBuffer) {

        g_pxMemHeap = new Asura_MemHeap(g_pBuffer, uNETSIM_BUFFER_SIZE);
    }
    g_pxPacketHead = NULL;
    g_bInUpdate = false;
}
// match: 0x01035830
void Asura_InternetSimulation::Shutdown()
{
    if (g_pxMemHeap) {
        g_pxMemHeap->Wipe();
    }
    delete g_pxMemHeap;
    g_pxMemHeap = NULL;


    Asura_Deallocate(g_pBuffer, __FILE__, __LINE__);
    g_pBuffer = NULL;
    g_pxPacketHead = NULL;
}

// match: 0x01035990
void Asura_InternetSimulation::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"Network.NetSim.Enable", ConsoleCmd_NetSim);
    Asura_CommandConsole::AddCmd(L"Network.NetSim.Latency", ConsoleCmd_NetSim_Latency);
    Asura_CommandConsole::AddCmd(L"Network.NetSim.LatencyStdDev", ConsoleCmd_NetSim_LatencyStdDev);
    Asura_CommandConsole::AddCmd(L"Network.NetSim.PacketLoss", ConsoleCmd_NetSim_PacketLoss);
}

// match: 0x01035A30
void Asura_InternetSimulation::SetMultithreadSafety(bool bSafe)
{
    if (g_pxMemHeap) {
        if (bSafe) {
            g_pxMemHeap->EnableThreadSafety();
        } else {
            g_pxMemHeap->DisableThreadSafety();
        }
    }
}

// match: 0x01035AB0
void Asura_InternetSimulation::SetLatencyMean(unsigned int uLatencyMean)
{
    s_xCurrentSettings.m_uLatencyMean = uLatencyMean;
}

// match: 0x01035AF0
void Asura_InternetSimulation::SetLatencyStandardDeviation(unsigned int uLatencyStddev)
{
    s_xCurrentSettings.m_uLatencyStddev = uLatencyStddev;
}



// match: 0x01035B30
void Asura_InternetSimulation::SetDropPercent(float fDropPercent)
{
    ASURA_ASSERT(fDropPercent >= 0.0f && fDropPercent <= 100.0f, "invalid percentage");
    s_xCurrentSettings.m_fDropPercent = fDropPercent;
}
// match: 0x01035C00
void Asura_InternetSimulation::SetSettings(const Asura_NetSim_Settings &xSettings)
{
    ASURA_ASSERT(xSettings.m_fDropPercent >= 0.0f && xSettings.m_fDropPercent <= 100.0f, "invalid percentage");
    s_xCurrentSettings = xSettings;
}
// match: 0x01035CF0
bool Asura_InternetSimulation::AddToBuffer(const char *pcMessage, int iLength, Asura_NetAddress xAddress, unsigned short usPort)
{
    if (!s_bEnabled) {
        return false;
    }

    if (ShouldDrop()) {
        return true;
    }

    if (!g_pxMemHeap) {
        return false;
    }

    if (g_bInUpdate) {







        ASURA_ASSERT(false, "unexpected: AddToBuffer() called while doing Update()");
        return false;
    }

    unsigned int uAddedLatency = GetAddedLatency();
    if (uAddedLatency == 0) {
        return false;
    }

    void *pMem = g_pxMemHeap->Alloc(iLength + sizeof(Asura_NetSim_PacketHeader));
    if (!pMem) {
        return false;
    }

    Asura_NetSim_PacketHeader *pxNewHdr = static_cast<Asura_NetSim_PacketHeader *>(pMem);
    Asura_Mem::Copy(pxNewHdr + 1, pcMessage, iLength);

    unsigned int uDeliveryTime = Asura_Timers::GetMSecsSinceStart_Continuous() + uAddedLatency;
    {
        Asura_NetSim_PacketHeader *pxNextHdr = g_pxPacketHead;
        Asura_NetSim_PacketHeader *pxPrevHdr = NULL;
        while (pxNextHdr) {
            if (pxNextHdr->m_uDeliveryTime > uDeliveryTime) {
                break;
            } else {
                pxPrevHdr = pxNextHdr;
                pxNextHdr = pxNextHdr->m_pxNext;
            }
        }

        pxNewHdr->m_pxPrev = pxPrevHdr;
        pxNewHdr->m_pxNext = pxNextHdr;
        if (pxPrevHdr) {
            pxPrevHdr->m_pxNext = pxNewHdr;
        }
        if (pxNextHdr) {
            pxNextHdr->m_pxPrev = pxNewHdr;
        }
        if (pxNextHdr == g_pxPacketHead) {
            g_pxPacketHead = pxNewHdr;
        }
    }
    pxNewHdr->m_uDeliveryTime = uDeliveryTime;
    pxNewHdr->m_iLength = iLength;
    pxNewHdr->m_xAddress = xAddress;
    pxNewHdr->m_usPort = usPort;

    return true;
}

// match: 0x01035F40
void Asura_InternetSimulation::Update(void *pInstance, bool (__cdecl *pfCallback)(void *, const char *, int, Asura_NetAddress, unsigned short))
{
    if (!s_bEnabled) {
        return;
    }
    if (!g_pxMemHeap) {
        return;
    }

    g_bInUpdate = true;

    unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart_Continuous();
    Asura_NetSim_PacketHeader *pxCurHdr = g_pxPacketHead;
    while (pxCurHdr) {
        if (pxCurHdr->m_uDeliveryTime > uCurrentTime) {
            break;
        }
        char *pcData = static_cast<char *>(static_cast<void *>(pxCurHdr + 1));
        pfCallback(pInstance, pcData, pxCurHdr->m_iLength, pxCurHdr->m_xAddress, pxCurHdr->m_usPort);

        Asura_NetSim_PacketHeader *pxNextHdr = pxCurHdr->m_pxNext;
        g_pxMemHeap->Free(pxCurHdr);
        pxCurHdr = pxNextHdr;
    }

    if (pxCurHdr) {
        pxCurHdr->m_pxPrev = NULL;
    }
    g_pxPacketHead = pxCurHdr;

    g_bInUpdate = false;
}

// match: 0x01036090
unsigned int Asura_InternetSimulation::GetAddedLatency()
{
    float s, x1, v1;
    while (true) {
        v1 = Asura_Random::GetFloat(-1.0f, 1.0f);
        float v2 = Asura_Random::GetFloat(-1.0f, 1.0f);
        s = v1 * v1 + v2 * v2;
        if (s <= 1.0f) {
            break;
        }
    }
    x1 = v1 * Asura_Maths::Sqrt(-2.0f * logf(s) / s);
    int iLatency = Asura_Maths::FloatToInt(static_cast<float>(s_xCurrentSettings.m_uLatencyMean) + static_cast<float>(s_xCurrentSettings.m_uLatencyStddev) * x1);
    if (iLatency < 0) {
        iLatency = 0;
    }
    return iLatency;
}

// match: 0x01036390
bool Asura_InternetSimulation::ShouldDrop()
{
    return (Asura_Random::GetFloat() * 99.9999f) < s_xCurrentSettings.m_fDropPercent;
}

// match: 0x01036410
bool Asura_InternetSimulation::ConsoleCmd_NetSim(bool bEnable, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Network.NetSim.Enable: turns network packet simulator on/off. Also see other commands with Network.NetSim.Enableprefix.");
    } else if (bInterrogate) {
        Asura_CommandConsole::Printf(L"NetSim currently: %s", IsEnabled() ? L"on" : L"off");
    } else {
        SetEnabled(bEnable);
        Asura_CommandConsole::Printf(L"NetSim now: %s", bEnable ? L"on" : L"off");
        if (bEnable) {
            Asura_CommandConsole::Printf(L"  PacketLoss: %.1f%%, Latency Mean %u, Latency StdDev %u", Asura_Maths::FtoD(GetDropPercent()), GetLatencyMean(), GetLatencyStandardDeviation());
        }
    }
    return true;
}

// match: 0x010366E0
bool Asura_InternetSimulation::ConsoleCmd_NetSim_Latency(unsigned int uLatencyMean, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Network.NetSim.Latency: sets mean latency.");
    } else if (bInterrogate) {
        Asura_CommandConsole::Printf(L"Mean Latency currently: %u", GetLatencyMean());
    } else {
        SetLatencyMean(uLatencyMean);
    }
    return true;
}

// match: 0x01036780
bool Asura_InternetSimulation::ConsoleCmd_NetSim_LatencyStdDev(unsigned int uLatencyStdDev, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Network.NetSim.LatencyStdDev: sets standard deviation of latency.");
    } else if (bInterrogate) {
        Asura_CommandConsole::Printf(L"Latency standard deviation currently: %u", GetLatencyStandardDeviation());
    } else {
        SetLatencyStandardDeviation(uLatencyStdDev);
    }
    return true;
}

// match: 0x01036820
bool Asura_InternetSimulation::ConsoleCmd_NetSim_PacketLoss(float fPacketLossPercent, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Network.NetSim.PacketLoss: sets percentage of packets dropped.");
    } else if (bInterrogate) {
        Asura_CommandConsole::Printf(L"Packet loss currently: %.1f%%", Asura_Maths::FtoD(GetDropPercent()));
    } else {
        SetDropPercent(fPacketLossPercent);
    }
    return true;
}
