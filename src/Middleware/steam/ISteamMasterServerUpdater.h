#pragma once

class ISteamMasterServerUpdater {
public:
    virtual void SetActive(bool) = 0; // vtable +0x00
    virtual void SetHeartbeatInterval(int) = 0; // vtable +0x04
    virtual bool HandleIncomingPacket(const void *, int, unsigned int, unsigned short) = 0; // vtable +0x08
    virtual int GetNextOutgoingPacket(void *, int, unsigned int *, unsigned short *) = 0; // vtable +0x0C
    virtual void SetBasicServerData(unsigned short, bool, const char *, const char *, unsigned short, bool, const char *) = 0; // vtable +0x10
    virtual void ClearAllKeyValues() = 0; // vtable +0x14
    virtual void SetKeyValue(const char *, const char *) = 0; // vtable +0x18
    virtual void NotifyShutdown() = 0; // vtable +0x1C
    virtual bool WasRestartRequested() = 0; // vtable +0x20
    virtual void ForceHeartbeat() = 0; // vtable +0x24
    virtual bool AddMasterServer(const char *) = 0; // vtable +0x28
    virtual bool RemoveMasterServer(const char *) = 0; // vtable +0x2C
    virtual int GetNumMasterServers() = 0; // vtable +0x30
    virtual int GetMasterServerAddress(int, char *, int) = 0; // vtable +0x34
};
