#pragma once

#include "Core/Asura_String.h"

class Asura_Chunk_Stream;

enum Asura_Audio_DSPType {
    ASURA_DSP_SIMPLE_FILTER = 0,
    ASURA_DSP_ADD_NOISE = 1,
    ASURA_DSP_FLANGER = 2,
    ASURA_DSP_CHORUS = 3,
    ASURA_DSP_COMPRESSOR = 4,
    ASURA_DSP_REVERB = 5,
    ASURA_DSP_PARAMETRICEQ = 6,
    ASURA_DSP_LIMITER = 7,
    ASURA_DSP_NUM_TYPES = 8
};

class Asura_DSP_Params {
public:
    Asura_DSP_Params();
    // match: 0x00C5A6E0
    virtual ~Asura_DSP_Params() {}

    static Asura_DSP_Params *CreateEffect(const Asura_Audio_DSPType eType);

    virtual Asura_Audio_DSPType GetType() const = 0;
    virtual const void *GetParams() const = 0;
    virtual unsigned int GetParamSize() const = 0;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const = 0;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream) = 0;
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xOther) = 0;
};

class Asura_DSP_Params_Limiter : public Asura_DSP_Params {
public:
    static const unsigned int uCHUNK_VERSION;

    struct Params {
        float m_fCeiling;
        float m_fLookAhead;
        float m_fRelease;
        float m_fGain;
    };

    Asura_DSP_Params_Limiter();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual Asura_Audio_DSPType GetType() const;
    static void GetDefaultParams(Params &xParams);
    static void LerpParams(const Params &xA, const Params &xB, float fT, Params &xOut);
    virtual const void *GetParams() const;
    virtual unsigned int GetParamSize() const;
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xOther);

    Params m_xParams;
};

class Asura_DSP_Params_Compressor : public Asura_DSP_Params {
public:
    static const unsigned int uCHUNK_VERSION;

    struct Params {
        bool m_bCompressUp;
        float m_fThreshold;
        float m_fRatio;
        float m_fAttack;
        float m_fRelease;
        float m_fInputGain;
        float *m_pfSidechain;
    };

    Asura_DSP_Params_Compressor();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual Asura_Audio_DSPType GetType() const;
    static void LerpParams(const Params &xA, const Params &xB, float fT, Params &xOut);
    static void GetDefaultParams(Params &xParams);
    virtual const void *GetParams() const;
    virtual unsigned int GetParamSize() const;
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xOther);

    Params m_xParams;
};

class Asura_Audio_DSPChain {
public:
    Asura_Audio_DSPChain();
    ~Asura_Audio_DSPChain();
    void AddEffect(const Asura_Audio_DSPType eType);
    void Clear();
    Asura_Audio_DSPChain &operator=(const Asura_Audio_DSPChain &xOther);

    unsigned int m_uNumEffects;
    Asura_DSP_Params **m_ppxEffects;
    Asura_String m_xName;
};
