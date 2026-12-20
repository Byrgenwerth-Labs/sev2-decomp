#pragma once

#include "Core/Sniper2_Settings.h"

class Asura_Chunk_Stream;
class Sniper2_ShotScoreTracker;

// pdbx: 0x247B6, 272 bytes
class Sniper2_PlayerInfo_Stats {
public:
    Sniper2_PlayerInfo_Stats(unsigned int uPlayerGuid);
    ~Sniper2_PlayerInfo_Stats();
    void Reset();
    void SetPlayerSlot(PlayerSlot ePlayerSlot);
    PlayerSlot GetPlayerSlot() const;
    void SetMultiplayerTeam(Sniper2_Settings::Team eMultiplayerTeam);
    // match: 0x01626850
    Sniper2_Settings::Team GetMultiplayerTeam() const { return m_eMultiplayerTeam; }
    unsigned int GetPlayerGuid() const;
    void SetPlayerGuid(unsigned int);
    void SetPlayerName(const wchar_t *pwszPlayerName);
    // match: 0x014F9D30
    unsigned int GetGuid() { return m_uPlayerGuid; }
    bool IsDestroyed();
    void Update();
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void RecordScore(unsigned int uTicket, float fScore, unsigned int uKills, bool bIsScoped);
    const Sniper2_ShotScoreTracker *GetShotScoreTracker() const;
protected:
    /* 0x0000 */ Sniper2_ShotScoreTracker *m_pxShotScoreTracker;
    /* 0x0004 */ unsigned int m_uPlayerGuid;
    /* 0x0008 */ wchar_t m_awszLevelName[64];
    /* 0x0088 */ wchar_t m_awszPlayerName[64];
    /* 0x0108 */ PlayerSlot m_ePlayerSlot;
    /* 0x010C */ Sniper2_Settings::Team m_eMultiplayerTeam;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};

// guess: Sniper2_ShotScoreTracker: out-of-line functions in Sniper2_PlayerInfo_Stats.cpp (4)
// pdbx: 0xBADC, 644 bytes
class Sniper2_ShotScoreTracker {
public:
    class Node {
    public:
        Node();
        /* 0x0000 */ unsigned int m_uShotTicket;
        /* 0x0004 */ float m_fScore;
        /* 0x0008 */ unsigned int m_uKills;
        /* 0x000C */ bool m_bIsScoped;
        /* 0x0010 */ float m_fTimeStamp;
    };
    Sniper2_ShotScoreTracker();
    void RecordScore(unsigned int uTicket, float fScore, unsigned int uKills, bool bIsScoped);
    const Sniper2_ShotScoreTracker::Node *GetNode(unsigned int uRelativeIndex) const;
    static const unsigned int uSIZE = 32;
private:
    /* 0x0000 */ Sniper2_ShotScoreTracker::Node m_axData[32];
    /* 0x0280 */ unsigned int m_uNextNode;
};

































// match: 0x01629300
inline PlayerSlot Sniper2_PlayerInfo_Stats::GetPlayerSlot() const { return m_ePlayerSlot; }

// match: 0x01626850
inline Sniper2_Settings::Team Sniper2_PlayerInfo_Stats::GetMultiplayerTeam() const { return m_eMultiplayerTeam; }





// match: 0x014F9D30
inline unsigned int Sniper2_PlayerInfo_Stats::GetGuid() { return m_uPlayerGuid; }







// match: 0x014F60F0
inline const Sniper2_ShotScoreTracker *Sniper2_PlayerInfo_Stats::GetShotScoreTracker() const { return m_pxShotScoreTracker; }
