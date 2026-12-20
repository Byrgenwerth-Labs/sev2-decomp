#include "SpecialFX/EffectVolume/Asura_EffectVolume_Camera_EntityData.h"
#include "Entity/Triggers/EffectVolume/Asura_ClientEntity_EffectVolume.h"
#include "Entity/Triggers/EffectVolume/Asura_EffectVolume_EntityParameters.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"

// data: 0x019A39CC
const unsigned int Asura_EffectVolume_Camera_EntityData::s_uChunkVersion = 1u;






































// match: 0x0121DD50
Asura_EffectVolume_Camera_EntityData::Asura_EffectVolume_Camera_EntityData()
    : m_uGuid(0u), m_uPriority(5u)
{
    m_fCurrentStrength = 0.0f;
    m_bKeepAlive = true;
}

// match: 0x0121DE40
Asura_EffectVolume_Camera_EntityData::~Asura_EffectVolume_Camera_EntityData()
{
}

// match: 0x0121DE80
void Asura_EffectVolume_Camera_EntityData::Update(const Asura_Vector_3 &xPosition)
{
    Asura_ClientEntity_EffectVolume *pxEntity = Asura_ClientEntity_EffectVolume::FindEntity(m_uGuid);
    if (pxEntity == NULL) {
        m_fCurrentStrength = 0.0f;
        m_bKeepAlive = false;
        return;
    }
    Asura_EffectVolume_EntityParameters *xData = &pxEntity->GetData();

    bool bIsWithinVolume = false;
    bool bIsWithinTransitionVolume = false;

    if (pxEntity->IsEntityActive()) {
        bIsWithinVolume = xData->IsPositionWithinVolume(xPosition);
        bIsWithinTransitionVolume = xData->IsPositionWithinTransitionVolume(xPosition);
    }
    UpdateCurrentStrength(bIsWithinVolume, bIsWithinTransitionVolume, xData, xPosition);
    if (m_fCurrentStrength == 0.0f && !bIsWithinVolume && !bIsWithinTransitionVolume) {
        m_bKeepAlive = false;
    }
}

// match: 0x0121DFC0
void Asura_EffectVolume_Camera_EntityData::UpdateCurrentStrength(bool bIsWithinVolume, bool bIsWithinTransitionVolume, const Asura_EffectVolume_EntityParameters *xData, const Asura_Vector_3 &xPosition)
{
    float fAimedStrength;
    if (bIsWithinTransitionVolume) {
        fAimedStrength = xData->CalculateStrengthFromTransitionVolume(xPosition);
    } else {
        fAimedStrength = bIsWithinVolume ? 1.0f : 0.0f;
    }

    if (fAimedStrength > m_fCurrentStrength) {
        if (xData->GetFadeInDuration() == 0.0f) {
            m_fCurrentStrength = fAimedStrength;
        } else {
            m_fCurrentStrength += (1.0f / xData->GetFadeInDuration()) * Asura_Timers::GetGameTimeSlice();
            if (m_fCurrentStrength > fAimedStrength) {
                m_fCurrentStrength = fAimedStrength;
            }
        }
    } else if (m_fCurrentStrength > fAimedStrength) {
        if (xData->GetFadeOutDuration() == 0.0f) {
            m_fCurrentStrength = fAimedStrength;
        } else {
            m_fCurrentStrength -= (1.0f / xData->GetFadeOutDuration()) * Asura_Timers::GetGameTimeSlice();
            if (fAimedStrength > m_fCurrentStrength) {
                m_fCurrentStrength = fAimedStrength;
            }
        }
    }
}



















































// match: 0x0121E220
bool Asura_EffectVolume_Camera_EntityData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > s_uChunkVersion) {


        ASURA_ASSERT(false, "Unexpected Asura_EffectVolume_Camera_EntityData chunk version");
        return false;
    }

    xStream >> m_uGuid;
    xStream >> m_uPriority;
    xStream >> m_fCurrentStrength;

    return true;
}

// match: 0x0121E360
void Asura_EffectVolume_Camera_EntityData::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;

    xStream << m_uGuid;
    xStream << m_uPriority;
    xStream << m_fCurrentStrength;
}
