#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Network/Sniper2_Stats.h"

// data: 0x01A365F8
float dbg_fOverLoadTimeout = 3.0f;

// data: 0x01A365FC
unsigned int g_auFixedStats[4][3] = {
    { 1011, 1012, 1014 },
    { 1004, 1024, 1026 },
    { 1011, 1031, 0 },
    { 1011, 1020, 0 }
};












// match: 0x01627DF0
// Sniper2_PlayerInfo_Stats::Sniper2_PlayerInfo_Stats
Sniper2_PlayerInfo_Stats::Sniper2_PlayerInfo_Stats(unsigned int uPlayerGuid)
    : m_pxShotScoreTracker(NULL)
    , m_uPlayerGuid(uPlayerGuid)
    , m_ePlayerSlot(SNIPER2_NUM_PLAYERSLOTS)
    , m_eMultiplayerTeam(Sniper2_Settings::SNIPER2_NUM_TEAMS)
{
    m_awszPlayerName[0] = 0;
    Reset();
}
// match: 0x01627E90
Sniper2_PlayerInfo_Stats::~Sniper2_PlayerInfo_Stats()
{
    delete m_pxShotScoreTracker;
}
// match: 0x01627F00
void Sniper2_PlayerInfo_Stats::Reset()
{
    Asura_PrintfToBfr(m_awszLevelName, L"%S", 64u, false, Sniper2_Settings::GetLevelName());
}
// match: 0x01627F70
// Sniper2_PlayerInfo_Stats::SetPlayerSlot
void Sniper2_PlayerInfo_Stats::SetPlayerSlot(PlayerSlot ePlayerSlot)
{
    ASURA_ASSERT(ePlayerSlot < SNIPER2_NUM_PLAYERSLOTS, "Invalid player slot");
    m_ePlayerSlot = ePlayerSlot;
}


// match: 0x01628030
// Sniper2_PlayerInfo_Stats::SetMultiplayerTeam
void Sniper2_PlayerInfo_Stats::SetMultiplayerTeam(Sniper2_Settings::Team eMultiplayerTeam)
{
    if (GetMultiplayerTeam() != eMultiplayerTeam) {
        if (GetMultiplayerTeam() < Sniper2_Settings::SNIPER2_NUM_TEAMS) {
            Sniper2_Multiplayer_Game::RemovePlayerFromTeam(GetMultiplayerTeam(), GetGuid());
        }
        m_eMultiplayerTeam = eMultiplayerTeam;
        Sniper2_Multiplayer_Game::AddPlayerToTeam(GetMultiplayerTeam(), GetGuid());
    }
}
// match: 0x016280F0
// Sniper2_PlayerInfo_Stats::SetPlayerName
void Sniper2_PlayerInfo_Stats::SetPlayerName(const wchar_t *pwszPlayerName)
{
    if (pwszPlayerName != NULL) {
        Asura_StringUtil::Copy(m_awszPlayerName, pwszPlayerName, 64u);
    }
}
// match: 0x01628160
// Sniper2_PlayerInfo_Stats::Update
void Sniper2_PlayerInfo_Stats::Update()
{
}
// match: 0x016281A0
void Sniper2_PlayerInfo_Stats::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
}
// match: 0x01628200
// stop: relocation CRC 0x6E579EBD vs 0x599E15FA (data CRC and all instructions/referents identical)
void Sniper2_PlayerInfo_Stats::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= uCURRENT_CHUNK_VERSION, "Invalid player info chunk version.");
    if (uVersion == 2u) {
        return;
    }
    if (uVersion == 1u) {
        unsigned int uGarbage;
        xStream >> uGarbage;
    }
}


// match: 0x01628330
// Sniper2_PlayerInfo_Stats::RecordScore
void Sniper2_PlayerInfo_Stats::RecordScore(unsigned int uTicket, float fScore, unsigned int uKills, bool bIsScoped)
{
    if (m_pxShotScoreTracker == NULL) {

        m_pxShotScoreTracker = new Sniper2_ShotScoreTracker;
    }
    m_pxShotScoreTracker->RecordScore(uTicket, fScore, uKills, bIsScoped);
}
// match: 0x01628410
// Sniper2_ShotScoreTracker::Sniper2_ShotScoreTracker
Sniper2_ShotScoreTracker::Sniper2_ShotScoreTracker()
    : m_uNextNode(0u)
{
}
// match: 0x01628480
// Sniper2_ShotScoreTracker::RecordScore
void Sniper2_ShotScoreTracker::RecordScore(unsigned int uTicket, float fScore, unsigned int uKills, bool bIsScoped)
{
    float fOldScore = 0.0f;
    if (uTicket != 0u) {
        unsigned int uIndex = 0u;
        bool bFoundExisting = false;
        for (unsigned int u = 0u; u < uSIZE && !bFoundExisting; ++u) {
            uIndex = (m_uNextNode + (uSIZE - 1) - u) % uSIZE;
            if (m_axData[uIndex].m_uShotTicket == uTicket) {
                bFoundExisting = true;
            }
        }
        if (bFoundExisting) {
            fOldScore = m_axData[uIndex].m_fScore;
            fScore += m_axData[uIndex].m_fScore / Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForMultiKill(m_axData[uIndex].m_uKills);
            uKills += m_axData[uIndex].m_uKills;
            bIsScoped |= m_axData[uIndex].m_bIsScoped;
        } else {
            uIndex = m_uNextNode;
            m_uNextNode = (m_uNextNode + 1) % uSIZE;
        }
        fScore *= Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForMultiKill(uKills);
        m_axData[uIndex].m_uShotTicket = uTicket;
        m_axData[uIndex].m_fScore = fScore;
        m_axData[uIndex].m_uKills = uKills;
        m_axData[uIndex].m_bIsScoped = bIsScoped;
        m_axData[uIndex].m_fTimeStamp = Asura_Timers::GetLocalScaledTime();
    }

    float fScoreStep = Sniper2_InventoryWeapon_RangedWeapon::GetScoreStep();
    unsigned int uOldScore = Asura_Maths::FloatToInt_Near(fOldScore / fScoreStep) * Asura_Maths::FloatToInt(fScoreStep);
    unsigned int uScore = Asura_Maths::FloatToInt_Near(fScore / fScoreStep) * Asura_Maths::FloatToInt(fScoreStep);
    Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TOTALPOINTS, uScore - uOldScore);
    Sniper2_PlayerStats_System::UpdateStatIfGreater(SNIPER2_SD_BESTPOINTS, uScore);
    if (bIsScoped) {
        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_SNIPETOTALPOINTS, uScore - uOldScore);
        Sniper2_PlayerStats_System::UpdateStatIfGreater(SNIPER2_SD_SNIPEBESTPOINTS, uScore);
    }
    Sniper2_InventoryWeapon_RangedWeapon::SetupScoreBreakdown(uScore, uTicket);
}












// match: 0x01628890
// Sniper2_ShotScoreTracker::GetNode
const Sniper2_ShotScoreTracker::Node *Sniper2_ShotScoreTracker::GetNode(unsigned int uRelativeIndex) const
{
    if (uRelativeIndex >= uSIZE) {

        ASURA_ASSERT(0, "shot score tracker - node index out of range");
        return NULL;
    }

    unsigned int uIndex = (m_uNextNode + (uSIZE - 1) - uRelativeIndex) % uSIZE;
    if (m_axData[uIndex].m_uShotTicket != 0u) {
        return &m_axData[uIndex];
    }
    return NULL;
}
// match: 0x01628990
// Sniper2_ShotScoreTracker::Node::Node
Sniper2_ShotScoreTracker::Node::Node()
    : m_uShotTicket(0u)
    , m_fScore(0.0f)
    , m_uKills(0u)
    , m_bIsScoped(false)
    , m_fTimeStamp(0.0f)
{
}
