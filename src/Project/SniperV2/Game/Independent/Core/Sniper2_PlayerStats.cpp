#include "Core/Sniper2_PlayerStats.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Encrypt.h"
#include "Core/Asura_Hash.h"
#include "Core/Memory/Asura_Mem.h"
#include "Core/Asura_Maths.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Camera/Asura_Camera.h"
#include "Network/Sniper2_Player.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Camera/Sniper2_Spectator_Camera.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"













// data: 0x01E636A0
Sniper2_PlayerStats Sniper2_PlayerStats_System::s_xSessionStats;
// data: 0x01E63760
Sniper2_PlayerStats Sniper2_PlayerStats_System::s_xPreviousLocalStats;
// match: 0x015053B0
void Sniper2_PlayerStats_System::IncrementStat(SNIPER2_STATS_DISCRETE eStat, unsigned int uDelta)
{
    GetPreviousLocalStats() = GetLocalStats();

    GetLocalStats().IncrementStat(eStat, uDelta);

    Sniper2_Rewards_System::HandleEvent(0x6B455C24, eStat);

    GetSessionStats().IncrementStat(eStat, uDelta);
}
// match: 0x01505450
void Sniper2_PlayerStats_System::IncrementStat(SNIPER2_STATS_CONTINUOUS eStat, float fDelta)
{
    GetPreviousLocalStats() = GetLocalStats();

    GetLocalStats().IncrementStat(eStat, fDelta);

    Sniper2_Rewards_System::HandleEvent(0x3642F45, eStat);

    GetSessionStats().IncrementStat(eStat, fDelta);
}
// match: 0x01505500
void Sniper2_PlayerStats_System::UpdateStatIfGreater(SNIPER2_STATS_DISCRETE eStat, unsigned int uValue)
{
    if (uValue > GetLocalStats().GetStat(eStat))
    {
        GetPreviousLocalStats() = GetLocalStats();

        GetLocalStats().SetStat(eStat, uValue);

        Sniper2_Rewards_System::HandleEvent(0x6B455C24, eStat);
    }

    if (uValue > GetSessionStats().GetStat(eStat))
    {
        GetSessionStats().SetStat(eStat, uValue);
    }
}
// match: 0x015055E0
void Sniper2_PlayerStats_System::UpdateStatIfGreater(SNIPER2_STATS_CONTINUOUS eStat, float fValue)
{
    if (fValue > GetLocalStats().GetStat(eStat))
    {
        GetPreviousLocalStats() = GetLocalStats();

        GetLocalStats().SetStat(eStat, fValue);

        Sniper2_Rewards_System::HandleEvent(0x3642F45, eStat);
    }

    if (fValue > GetSessionStats().GetStat(eStat))
    {
        GetSessionStats().SetStat(eStat, fValue);
    }
}
// match: 0x015056D0
Sniper2_PlayerStats &Sniper2_PlayerStats_System::GetLocalStats()
{
    return Sniper2_Settings::GetPlayerProfile().GetLocalStats();
}
// match: 0x01505760
Sniper2_PlayerStats &Sniper2_PlayerStats_System::GetPreviousLocalStats()
{
    return s_xPreviousLocalStats;
}
// match: 0x015057A0
Sniper2_PlayerStats &Sniper2_PlayerStats_System::GetSessionStats()
{
    return s_xSessionStats;
}

// match: 0x015057E0
Sniper2_PlayerStats::Sniper2_PlayerStats()
{
    Reset();
}
// match: 0x01505840
void Sniper2_PlayerStats::Reset()
{
    for (unsigned int u = 0; u < SNIPER2_STATS_NUM_DISCRETE; ++u)
    {
        m_auDiscreteStats[u] = 0;
    }
    for (unsigned int u = 0; u < SNIPER2_STATS_NUM_CONTINUOUS; ++u)
    {
        m_afContinuousStats[u] = 0.0f;
    }
}
// match: 0x015058F0
void Sniper2_PlayerStats::SetStat(SNIPER2_STATS_DISCRETE eStat, unsigned int uValue)
{
    if (eStat >= SNIPER2_STATS_NUM_DISCRETE)
    {
        ASURA_ASSERT(0, "unknown stat");
        return;
    }
    m_auDiscreteStats[eStat] = uValue;
}
// match: 0x015059B0
void Sniper2_PlayerStats::SetStat(SNIPER2_STATS_CONTINUOUS eStat, float fValue)
{
    if (eStat >= SNIPER2_STATS_NUM_CONTINUOUS)
    {
        ASURA_ASSERT(0, "unknown stat");
        return;
    }
    m_afContinuousStats[eStat] = fValue;
}
// match: 0x01505A80
void Sniper2_PlayerStats::IncrementStat(SNIPER2_STATS_DISCRETE eStat, unsigned int uDelta)
{
    if (eStat >= SNIPER2_STATS_NUM_DISCRETE)
    {
        ASURA_ASSERT(0, "unknown stat");
        return;
    }
    m_auDiscreteStats[eStat] += uDelta;
}
// match: 0x01505B50
void Sniper2_PlayerStats::IncrementStat(SNIPER2_STATS_CONTINUOUS eStat, float fDelta)
{
    if (eStat >= SNIPER2_STATS_NUM_CONTINUOUS)
    {
        ASURA_ASSERT(0, "unknown stat");
        return;
    }
    m_afContinuousStats[eStat] += fDelta;
}
// match: 0x01505C30
unsigned int Sniper2_PlayerStats::GetStat(SNIPER2_STATS_DISCRETE eStat)
{
    if (eStat >= SNIPER2_STATS_NUM_DISCRETE)
    {
        ASURA_ASSERT(0, "unknown stat");
        return 0;
    }
    return m_auDiscreteStats[eStat];
}
// match: 0x01505CF0
float Sniper2_PlayerStats::GetStat(SNIPER2_STATS_CONTINUOUS eStat)
{
    if (eStat >= SNIPER2_STATS_NUM_CONTINUOUS)
    {
        ASURA_ASSERT(0, "unknown stat");
        return 0.0f;
    }
    return m_afContinuousStats[eStat];
}
// match: 0x01505DC0
void Sniper2_PlayerStats::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    const unsigned int uDiscreteStatsBufferSize = SNIPER2_STATS_NUM_DISCRETE * sizeof(unsigned int);
    const unsigned int uContinuousStatsBufferSize = SNIPER2_STATS_NUM_CONTINUOUS * sizeof(float);
    const unsigned int uHeaderSize = 2 * sizeof(unsigned int);
    const unsigned int uDataSize = ((uHeaderSize + uDiscreteStatsBufferSize + uContinuousStatsBufferSize) / 8 + 1) * 8;

    xStream << uDataSize;

    char *pBuffer = new char[uDataSize];
    if (pBuffer == NULL)
    {
        ASURA_ASSERT(false, "Out of memory");
        return;
    }

    Asura_Mem::Set(pBuffer, 0, uDataSize);
    Asura_Chunk_Memory_Stream xUnEncryptedSteam(uDataSize, pBuffer);




    xUnEncryptedSteam << static_cast<unsigned int>(SNIPER2_STATS_NUM_DISCRETE);
    xUnEncryptedSteam << static_cast<unsigned int>(SNIPER2_STATS_NUM_CONTINUOUS);
    for (unsigned int u = 0; u < SNIPER2_STATS_NUM_DISCRETE; ++u)
    {
        xUnEncryptedSteam << m_auDiscreteStats[u];
    }
    for (unsigned int u = 0; u < SNIPER2_STATS_NUM_CONTINUOUS; ++u)
    {
        xUnEncryptedSteam << m_afContinuousStats[u];
    }


    unsigned int uDataHash = Asura_GetHashID_Binary(pBuffer, uDataSize);

    Asura_Encrypt::TEA_Encrypt(pBuffer, uDataSize, false);

    xStream.Write(uDataSize, pBuffer);
    xStream << uDataHash;

    delete[] pBuffer;
}
// match: 0x015060B0
void Sniper2_PlayerStats::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Reset();

    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERT(0, "unexpected stats chunk version");
        return;
    }

    unsigned int uDataSize;
    xStream >> uDataSize;

    char *pBuffer = new char[uDataSize];
    if (pBuffer == NULL)
    {
        ASURA_ASSERT(false, "Out of memory");
        return;
    }

    xStream.Read(uDataSize, pBuffer);

    unsigned int uSavedDataHash;
    xStream >> uSavedDataHash;

    if (uVersion >= 1)
    {
        Asura_Encrypt::TEA_Decrypt(pBuffer, uDataSize);
        const unsigned int uDecryptedDataHash = Asura_GetHashID_Binary(pBuffer, uDataSize);

        if (uDecryptedDataHash == uSavedDataHash)
        {
            Asura_Chunk_Memory_Stream xUnEncryptedSteam(uDataSize, pBuffer);
            unsigned int uNumDiscrete;
            unsigned int uNumContinuous;
            xUnEncryptedSteam >> uNumDiscrete;
            xUnEncryptedSteam >> uNumContinuous;
            for (unsigned int u = 0; u < uNumDiscrete; ++u)
            {
                if (u < SNIPER2_STATS_NUM_DISCRETE)
                {
                    xUnEncryptedSteam >> m_auDiscreteStats[u];
                }
                else
                {
                    unsigned int uTemp;
                    xUnEncryptedSteam >> uTemp;
                }
            }
            for (unsigned int u = 0; u < uNumContinuous; ++u)
            {
                if (u < SNIPER2_STATS_NUM_CONTINUOUS)
                {
                    xUnEncryptedSteam >> m_afContinuousStats[u];
                }
                else
                {
                    float fTemp;
                    xUnEncryptedSteam >> fTemp;
                }
            }
        }
        else
        {
            ASURA_ASSERT(false, "Stats hash is invalid, ignoring data read from chunk stream");
        }
    }

    delete[] pBuffer;
}
