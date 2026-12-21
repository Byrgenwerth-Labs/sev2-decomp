#pragma once

#include "Camera/Asura_Camera.h"
#include "Rendering/Asura_Fog.h"

class Asura_Chunk_Stream;
class Asura_EffectVolume_EffectState;
template <typename T> class Asura_LinkList;

// guess: names for the type hashes in the effect stream.
#define ASURA_EFFECTVOLUME_EFFECT_FOG      0xABAB24E5u
#define ASURA_EFFECTVOLUME_EFFECT_FSFX     0xC9BB4ED6u
#define ASURA_EFFECTVOLUME_EFFECT_HDRBLOOM 0x85E30304u
#define ASURA_EFFECTVOLUME_EFFECT_WEATHER  0xB341AEDDu
#define ASURA_EFFECTVOLUME_EFFECT_SHELTER  0xE4FC33CEu
#define ASURA_EFFECTVOLUME_EFFECT_PFX      0xA27104ABu















// vtable: 0x01959FF8
class Asura_EffectVolume_Effect {
public:
    unsigned int m_uEffectTypeHash;
    unsigned int m_uBlueprintHash;

    // match: 0x00E96400
    // Asura_EffectVolume_Effect::Asura_EffectVolume_Effect
    Asura_EffectVolume_Effect(unsigned int uEffectTypeHash)
        : m_uEffectTypeHash(uEffectTypeHash), m_uBlueprintHash(0)
    {
    }
    // match: 0x00E964D0
    virtual ~Asura_EffectVolume_Effect() { }
    // match: 0x00E985B0
    unsigned int GetEffectTypeHash() const { return m_uEffectTypeHash; }

    virtual Asura_EffectVolume_EffectState *CreateEffectState() = 0;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

private:
    static const unsigned int s_uChunkVersion;
};









// vtable: 0x0195A310
class Asura_EffectVolume_Effect_Fog : public Asura_EffectVolume_Effect {
public:
    // match: 0x00E97FA0
    // Asura_EffectVolume_Effect_Fog::Asura_EffectVolume_Effect_Fog
    Asura_EffectVolume_Effect_Fog()
        : PARENT(ASURA_EFFECTVOLUME_EFFECT_FOG)
    {
    }
    Asura_Fog_Parameters m_xFogParamteres;
    Asura_Fog_Parameters &GetFogParameters();
    virtual Asura_EffectVolume_EffectState *CreateEffectState();
    // match: 0x00E98090
    // Asura_EffectVolume_Effect_Fog::~Asura_EffectVolume_Effect_Fog
    virtual ~Asura_EffectVolume_Effect_Fog() { }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

private:
    static const unsigned int s_uChunkVersion;
    typedef Asura_EffectVolume_Effect PARENT;
};











class Asura_FSFXTemplate_Parameters {
public:
    // match: 0x0121E6F0
    unsigned int GetTemplateHash() { return m_uTemplateHash; }
    void SetTemplateHash(unsigned int);

    // match: 0x0121E5B0
    float GetStrength() { return m_fStrength; }
    // match: 0x0121E5F0
    void SetStrength(float fStrength) { m_fStrength = fStrength; }
    void Clear();
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;


    // match: 0x00E98180
    // Asura_FSFXTemplate_Parameters::Asura_FSFXTemplate_Parameters
    Asura_FSFXTemplate_Parameters() { Clear(); }

private:
    unsigned int m_uTemplateHash;
    float m_fStrength;
    static const unsigned int s_uChunkVersion;
};




// vtable: 0x0195A324
class Asura_EffectVolume_Effect_FSFX : public Asura_EffectVolume_Effect {
public:
    // match: 0x00E98100
    // Asura_EffectVolume_Effect_FSFX::Asura_EffectVolume_Effect_FSFX
    Asura_EffectVolume_Effect_FSFX()
        : PARENT(ASURA_EFFECTVOLUME_EFFECT_FSFX)
    {
    }
    virtual Asura_EffectVolume_EffectState *CreateEffectState();
    // match: 0x00E98250
    virtual ~Asura_EffectVolume_Effect_FSFX() { }
    Asura_FSFXTemplate_Parameters &GetParameters();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

private:
    Asura_FSFXTemplate_Parameters m_xFSFXTemplateParameters;
    static const unsigned int s_uChunkVersion;
    typedef Asura_EffectVolume_Effect PARENT;
};










// vtable: 0x01959FE4
class Asura_EffectVolume_Effect_HDRBloom : public Asura_EffectVolume_Effect {
public:
    Asura_EffectVolume_Effect_HDRBloom();
    // match: 0x00E96580
    virtual ~Asura_EffectVolume_Effect_HDRBloom() { }
    virtual Asura_EffectVolume_EffectState *CreateEffectState();
    Asura_CameraData::HDRSettings &GetSettings();
    void SetSettings(Asura_CameraData::HDRSettings &);
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

private:
    Asura_CameraData::HDRSettings m_xSettings;
    static const unsigned int s_uChunkVersion;
    typedef Asura_EffectVolume_Effect PARENT;
};









// vtable: 0x0195A0A8
class Asura_EffectVolume_Effect_Weather : public Asura_EffectVolume_Effect {
public:
    Asura_EffectVolume_Effect_Weather();
    virtual Asura_EffectVolume_EffectState *CreateEffectState();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetWeatherEffectHash();
    void SetWeatherEffectHash(unsigned int);

private:
    unsigned int m_uWeatherEffectHash;
    static const unsigned int s_uChunkVersion;
    typedef Asura_EffectVolume_Effect PARENT;
};










// vtable: 0x0195A338
class Asura_EffectVolume_Effect_Shelter : public Asura_EffectVolume_Effect {
public:
    // match: 0x00E982B0
    // Asura_EffectVolume_Effect_Shelter::Asura_EffectVolume_Effect_Shelter
    Asura_EffectVolume_Effect_Shelter()
        : PARENT(ASURA_EFFECTVOLUME_EFFECT_SHELTER)
    {
    }
    virtual Asura_EffectVolume_EffectState *CreateEffectState();
    typedef Asura_EffectVolume_Effect PARENT;
};





// vtable: 0x0195A18C
class Asura_EffectVolume_Effect_PFX : public Asura_EffectVolume_Effect {
public:
    // match: 0x00E983E0
    // Asura_EffectVolume_Effect_PFX::Asura_EffectVolume_Effect_PFX
    Asura_EffectVolume_Effect_PFX()
        : PARENT(ASURA_EFFECTVOLUME_EFFECT_PFX), m_uPFXGuid(999)
    {
    }
    virtual ~Asura_EffectVolume_Effect_PFX();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetGuid();
    void SetGuid(unsigned int);
    virtual Asura_EffectVolume_EffectState *CreateEffectState();
    static bool PFXIsActivatedByEffectVolume(unsigned int);

private:
    unsigned int m_uPFXGuid;
    static const unsigned int s_uChunkVersion;
    static Asura_LinkList<unsigned int> s_xPFXGuidList;
    typedef Asura_EffectVolume_Effect PARENT;
};
