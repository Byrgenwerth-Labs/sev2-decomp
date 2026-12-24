#include "Entity/Triggers/Sniper2_ServerEntity_StateTrigger.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"






















// data: 0x01E640D8
Asura_Hashed_List<Sniper2_ServerEntity_StateTrigger> Sniper2_ServerEntity_StateTrigger::s_xList(3u, false);

// match: 0x01529DC0
Sniper2_ServerEntity_StateTrigger::Sniper2_ServerEntity_StateTrigger(unsigned int uGuid)
    : Asura_ServerEntity_Trigger(32793, uGuid), m_uStateFlags(0u)
{
    s_xList.AddToList(this, true);
}


// match: 0x01529EC0
Sniper2_ServerEntity_StateTrigger::~Sniper2_ServerEntity_StateTrigger()
{
    s_xList.RemoveFromList(this);
}


// match: 0x01529F30
void Sniper2_ServerEntity_StateTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const int iVersion = 0;
    xStream << iVersion;
    Asura_ServerEntity_Trigger::WriteToChunkStream(xStream);

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xBitfieldWrapper(m_uStateFlags);
    xBitfieldWrapper.Add(m_bOnlySP, 1u);
    xBitfieldWrapper.Add(m_bOnlyCoop, 1u);
    xBitfieldWrapper.Add(m_bOnlyCompCoop, 1u);
    xBitfieldWrapper.Add(m_bOnlyAsymCoop, 1u);
    xBitfieldWrapper.Add(m_bWhenTutorialsAreEnabled, 1u);
    xBitfieldWrapper.Add(m_bOnlyEasyWeapon, 1u);
    xBitfieldWrapper.Add(m_bOnlyMediumWeapon, 1u);
    xBitfieldWrapper.Add(m_bOnlyHardWeapon, 1u);
    xBitfieldWrapper.Add(m_bOnlyEasyAI, 1u);
    xBitfieldWrapper.Add(m_bOnlyMediumAI, 1u);
    xBitfieldWrapper.Add(m_bOnlyHardAI, 1u);
    xBitfieldWrapper.Add(m_bOnlyEasyTactical, 1u);
    xBitfieldWrapper.Add(m_bOnlyMediumTactical, 1u);
    xBitfieldWrapper.Add(m_bOnlyHardTactical, 1u);
    xBitfieldWrapper.Add(m_bOnlyBulletDrop, 1u);
    xStream << xBitfieldWrapper;
}


// match: 0x0152A1B0
void Sniper2_ServerEntity_StateTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= uCURRENT_CHUNK_VERSION, "Unexpected version for Sniper2 state trigger");

    Asura_ServerEntity_Trigger::ReadFromChunkStream(xStream);

    xStream >> m_uStateFlags;
}

// match: 0x0152A2C0
bool Sniper2_ServerEntity_StateTrigger::ShouldTrigger()
{
    bool bReturn = true;
    if (m_bOnlySP && !Sniper2_Settings::IsSinglePlayer()) {
        bReturn = false;
    }
    if (m_bOnlyCoop && !Sniper2_Settings::IsCoop()) {
        bReturn = false;
    }
    if (m_bOnlyCompCoop && !Sniper2_Settings::IsCompetitiveCoop()) {
        bReturn = false;
    }
    if (m_bOnlyAsymCoop && !Sniper2_Settings::IsAsymmetricalCoop()) {
        bReturn = false;
    }
    if (m_bWhenTutorialsAreEnabled && !Sniper2_Settings::GetPlayerProfile().TutorialsEnabled()) {
        bReturn = false;
    }

    if (Sniper2_Settings::GetDifficultyBPWeapon()) {
        if (m_bOnlyEasyWeapon && Sniper2_Settings::GetDifficultyBPWeapon()->GetHashID() != 0x2F6402) {
            bReturn = false;
        }
        if (m_bOnlyMediumWeapon && Sniper2_Settings::GetDifficultyBPWeapon()->GetHashID() != 0xBFBE8F75) {
            bReturn = false;
        }
        if (m_bOnlyHardWeapon && Sniper2_Settings::GetDifficultyBPWeapon()->GetHashID() != 0x30C0EB) {
            bReturn = false;
        }
    } else if (m_bOnlyEasyWeapon || m_bOnlyMediumWeapon || m_bOnlyHardWeapon) {
        return false;
    }

    if (Sniper2_Settings::GetDifficultyBPAI()) {
        if (m_bOnlyEasyAI && Sniper2_Settings::GetDifficultyBPAI()->GetHashID() != 0x2F6402) {
            bReturn = false;
        }
        if (m_bOnlyMediumAI && Sniper2_Settings::GetDifficultyBPAI()->GetHashID() != 0xBFBE8F75) {
            bReturn = false;
        }
        if (m_bOnlyHardAI && Sniper2_Settings::GetDifficultyBPAI()->GetHashID() != 0x30C0EB) {
            bReturn = false;
        }
    } else if (m_bOnlyEasyAI || m_bOnlyMediumAI || m_bOnlyHardAI) {
        return false;
    }

    if (Sniper2_Settings::GetDifficultyBPTactical()) {
        if (m_bOnlyEasyTactical && Sniper2_Settings::GetDifficultyBPTactical()->GetHashID() != 0x2F6402) {
            bReturn = false;
        }
        if (m_bOnlyMediumTactical && Sniper2_Settings::GetDifficultyBPTactical()->GetHashID() != 0xBFBE8F75) {
            bReturn = false;
        }
        if (m_bOnlyHardTactical && Sniper2_Settings::GetDifficultyBPTactical()->GetHashID() != 0x30C0EB) {
            bReturn = false;
        }
    } else if (m_bOnlyEasyTactical || m_bOnlyMediumTactical || m_bOnlyHardTactical) {
        return false;
    }

    if (m_bOnlyBulletDrop && !Sniper2_Blueprint_Helpers::GetParameterAsBool(Sniper2_Settings::GetDifficultyBPWeapon(), 0xA5344705, true)) {
        bReturn = false;
    }

    SetEntityActive(false);
    return bReturn;
}
