#pragma once

class Asura_Animation;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_RenderPhotonData;
class Asura_Vector_3;

// pdbx: 0x79C7, 16 bytes
class Asura_ShadowParameters {
public:
    enum ChunkData {
        CURRENT_VERSION = 1,
    };
    Asura_ShadowParameters();
    Asura_ShadowParameters(unsigned int uFlags, float fShadowStrength, float fVerticalOffset, float fShadowSoftness);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool operator==(const Asura_ShadowParameters &) const;
    /* 0x0000 */ unsigned int m_uFlags;
    /* 0x0004 */ float m_fShadowStrength;
    /* 0x0008 */ float m_fVerticalOffset;
    /* 0x000C */ float m_fShadowSoftness;
};

// pdbx: 0x79E3, 12 bytes
class Asura_Shadow_System_Config {
public:
    /* 0x0000 */ int m_iDebugLevel;
    /* 0x0004 */ float m_fMaxDistanceForShadowFiltering;
    /* 0x0008 */ bool m_bShowStats;
    Asura_Shadow_System_Config();
};

// guess: Asura_ShadowCaster: read by 1 modules; narrowest common header (289 readers)
// pdbx: 0x79DE, 44 bytes
class Asura_ShadowCaster {
public:
    Asura_ShadowCaster();
    void Set(Asura_Animation *, unsigned int);
    const Asura_Vector_3 &GetPosition() const;
    float GetRadius() const;
    Asura_Animation *GetAnimation() const;
    static void GetAABB(Asura_ShadowCaster &, Asura_Bounding_Box &);
    void GetAABB(Asura_Bounding_Box &);
    bool CastsVisibleShadow(const Asura_Vector_3 &, const float) const;
    void AddLight(Asura_RenderPhotonData *, float);
private:
    /* 0x0000 */ Asura_Animation *m_pxAnimation;
    /* 0x0004 */ unsigned int m_uMaxNumberOfShadows;
    /* 0x0008 */ unsigned int m_uNumberOfLightsCastingShadows;
    /* 0x000C */ float m_afLightPriorities[4];
    /* 0x001C */ Asura_RenderPhotonData *m_apxLights[4];
};
