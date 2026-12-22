#pragma once

#include "Volume/Asura_VolumeGroup.h"
#include "Entity/Triggers/EffectVolume/Asura_EffectVolume_Effect.h"
class Asura_Chunk_Stream;
class Asura_EffectVolume_Effect;
class Asura_Vector_3;

































class Asura_EffectVolume_EntityParameters {
public:
    void SetFadeInDuration(float);
    void SetFadeOutDuration(float);

    // match: 0x0121E1A0
    float GetFadeInDuration() const { return m_fFadeInDuration; }
    // match: 0x0121E1E0
    float GetFadeOutDuration() const { return m_fFadeOutDuration; }

    // match: 0x01219350
    unsigned int GetPriority() const { return m_uPriority; }
    void SetPriority(unsigned int);

    // match: 0x00E9A180
    unsigned int GetNumOfEffects() const { return m_uNumEffects; }

    // match: 0x01219390
    bool IsPositionWithinVolume(const Asura_Vector_3 &xPosition) const { return m_pxVolumeGroup->Contains(xPosition); }
    // match: 0x012193F0
    bool IsPositionWithinTransitionVolume(const Asura_Vector_3 &xPosition) const { return m_pxTransitionVolumeGroup->Contains(xPosition); }
    float CalculateStrengthFromTransitionVolume(const Asura_Vector_3 &xPosition) const;

    void AddNewEffect(Asura_EffectVolume_Effect *pxNewEffect);
    void RemoveEffect(unsigned int uNumOfEffectToRemove);
    Asura_EffectVolume_Effect *GetEffect(unsigned int uNumOfEffectToGet);
    void RemoveAllEffects();

    Asura_VolumeGroup *GetVolume();
    Asura_VolumeGroup *GetTransitionVolume();
    void Clear();
    Asura_EffectVolume_EntityParameters();
    ~Asura_EffectVolume_EntityParameters();

    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);

private:
    static const unsigned int s_uChunkVersion;
    float m_fFadeInDuration;
    float m_fFadeOutDuration;
    unsigned int m_uPriority;
    unsigned int m_uNumEffects;
    Asura_EffectVolume_Effect **m_pxEffects;
    Asura_VolumeGroup *m_pxVolumeGroup;
    Asura_VolumeGroup *m_pxTransitionVolumeGroup;
};
