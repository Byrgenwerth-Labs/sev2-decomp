#pragma once

#include "Network/Asura_Platform_NetSocket.h"

// guess: Asura_NetSim_Settings: read by 3 modules; narrowest common header (7 readers)
// pdbx: 0x181E8, 12 bytes
class Asura_NetSim_Settings {
public:
    /* 0x0000 */ unsigned int m_uLatencyMean;
    /* 0x0004 */ unsigned int m_uLatencyStddev;
    /* 0x0008 */ float m_fDropPercent;
};

// pdbx: 0x181E6, 1 bytes
class Asura_InternetSimulation {
public:
    static void Initialise();
    static void Shutdown();
    static void AddConsoleCmdsAndVars();
    // match: 0x01036560
    static void SetEnabled(bool bEnabled) { s_bEnabled = bEnabled; }
    // match: 0x010365A0
    static bool IsEnabled() { return s_bEnabled; }
    static void SetLatencyMean(unsigned int uLatencyMean);
    static void SetLatencyStandardDeviation(unsigned int uLatencyStddev);
    static void SetDropPercent(float fDropPercent);
    // match: 0x010365E0
    static unsigned int GetLatencyMean() { return s_xCurrentSettings.m_uLatencyMean; }
    // match: 0x01036620
    static unsigned int GetLatencyStandardDeviation() { return s_xCurrentSettings.m_uLatencyStddev; }
    // match: 0x01036660
    static float GetDropPercent() { return s_xCurrentSettings.m_fDropPercent; }
    static void SetSettings(const Asura_NetSim_Settings &xSettings);
    static const Asura_NetSim_Settings &GetSettings() { return s_xCurrentSettings; } // match: 0x0106C3F0
    static void Update(void *pInstance, bool (__cdecl *pfCallback)(void *, const char *, int, Asura_NetAddress, unsigned short));
    static bool AddToBuffer(const char *pcMessage, int iLength, Asura_NetAddress xAddress, unsigned short usPort);
    static void SetMultithreadSafety(bool bSafe);
private:
    static bool ConsoleCmd_NetSim(bool bEnable, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_NetSim_Latency(unsigned int uLatencyMean, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_NetSim_LatencyStdDev(unsigned int uLatencyStdDev, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_NetSim_PacketLoss(float fPacketLossPercent, bool bInterrogate, bool bHelp);
    static unsigned int GetAddedLatency();
    static bool ShouldDrop();
    static bool s_bEnabled;
    static Asura_NetSim_Settings s_xCurrentSettings;
};
