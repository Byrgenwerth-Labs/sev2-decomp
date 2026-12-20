#pragma once

#include "Core/Asura_String.h"
#include "Core/Memory/Asura_Mem.h"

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

// vtable: 0x0192D7C8
class Asura_DSP_Params {
public:
    // match: 0x011754A0
    // Asura_DSP_Params::Asura_DSP_Params
    Asura_DSP_Params() { }
    // match: 0x00C5A6E0
    // Asura_DSP_Params::~Asura_DSP_Params
    virtual ~Asura_DSP_Params() { }

    static Asura_DSP_Params *CreateEffect(const Asura_Audio_DSPType eType);

    virtual Asura_Audio_DSPType GetType() const = 0;
    virtual const void *GetParams() const = 0;
    virtual unsigned int GetParamSize() const = 0;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const = 0;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream) = 0;
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xRHS) = 0;
};

// vtable: 0x0199A814
class Asura_DSP_Params_SimpleFilter : public Asura_DSP_Params {
public:
    static const unsigned int uCHUNK_VERSION = 3;

    struct Params {
        /* 0x0000 */ float m_fLowFreqBand;
        /* 0x0004 */ float m_fHighFreqBand;
        /* 0x0008 */ float m_fGain[3];
        /* 0x0014 */ float m_fOutputGain;
    };

    Asura_DSP_Params_SimpleFilter();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x011754F0
    // Asura_DSP_Params_SimpleFilter::GetType
    virtual Asura_Audio_DSPType GetType() const { return ASURA_DSP_SIMPLE_FILTER; }
    // match: 0x01175530
    // Asura_DSP_Params_SimpleFilter::GetParams
    virtual const void *GetParams() const { return &m_xParams; }
    // match: 0x01175570
    // Asura_DSP_Params_SimpleFilter::GetParamSize
    virtual unsigned int GetParamSize() const { return sizeof(Params); }
    // match: 0x011755B0
    // Asura_DSP_Params_SimpleFilter::operator=
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xRHS) { Asura_Mem::Copy(&m_xParams, &static_cast<const Asura_DSP_Params_SimpleFilter &>(xRHS).m_xParams, sizeof(Params)); return *this; }

    /* 0x0004 */ Params m_xParams;
};

// vtable: 0x0199A888
class Asura_DSP_Params_AddNoise : public Asura_DSP_Params {
public:
    enum ASURA_DSP_NOISE_COLOUR {
        ASURA_DSP_NOISE_COLOUR_WHITE = 0,
        ASURA_DSP_NOISE_COLOUR_PINK = 1,
        ASURA_DSP_NOISE_COLOUR_BROWN = 2,
    };

    static const unsigned int uCHUNK_VERSION = 1;

    struct Params {
        /* 0x0000 */ int m_iColour;
        /* 0x0004 */ float m_fAmplitude;
        /* 0x0008 */ float m_fGain;
    };

    Asura_DSP_Params_AddNoise();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x01175B00
    // Asura_DSP_Params_AddNoise::GetType
    virtual Asura_Audio_DSPType GetType() const { return ASURA_DSP_ADD_NOISE; }
    // match: 0x01175B40
    // Asura_DSP_Params_AddNoise::GetParams
    virtual const void *GetParams() const { return &m_xParams; }
    // match: 0x01175B80
    // Asura_DSP_Params_AddNoise::GetParamSize
    virtual unsigned int GetParamSize() const { return sizeof(Params); }
    // match: 0x01175BC0
    // Asura_DSP_Params_AddNoise::operator=
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xRHS) { Asura_Mem::Copy(&m_xParams, &static_cast<const Asura_DSP_Params_AddNoise &>(xRHS).m_xParams, sizeof(Params)); return *this; }

    /* 0x0004 */ Params m_xParams;
};

// vtable: 0x0199A8EC
class Asura_DSP_Params_Flanger : public Asura_DSP_Params {
public:
    static const unsigned int uCHUNK_VERSION = 2;

    struct Params {
        /* 0x0000 */ float m_fSweepDepth;
        /* 0x0004 */ float m_fWetDry;
        /* 0x0008 */ float m_fGain;
        /* 0x000C */ float m_fFeedback;
    };

    Asura_DSP_Params_Flanger();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x01175FA0
    // Asura_DSP_Params_Flanger::GetType
    virtual Asura_Audio_DSPType GetType() const { return ASURA_DSP_FLANGER; }
    // match: 0x01175FE0
    // Asura_DSP_Params_Flanger::GetParams
    virtual const void *GetParams() const { return &m_xParams; }
    // match: 0x01176020
    // Asura_DSP_Params_Flanger::GetParamSize
    virtual unsigned int GetParamSize() const { return sizeof(Params); }
    // match: 0x01176060
    // Asura_DSP_Params_Flanger::operator=
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xRHS) { Asura_Mem::Copy(&m_xParams, &static_cast<const Asura_DSP_Params_Flanger &>(xRHS).m_xParams, sizeof(Params)); return *this; }

    /* 0x0004 */ Params m_xParams;
};

// vtable: 0x0199A950
class Asura_DSP_Params_Chorus : public Asura_DSP_Params {
public:
    static const unsigned int uCHUNK_VERSION = 1;

    struct Params {
        /* 0x0000 */ float m_fDelay;
        /* 0x0004 */ float m_fSweepDepth;
        /* 0x0008 */ float m_fWetDry;
        /* 0x000C */ float m_fGain;
        /* 0x0010 */ float m_fFeedback;
    };

    Asura_DSP_Params_Chorus();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x011764A0
    // Asura_DSP_Params_Chorus::GetType
    virtual Asura_Audio_DSPType GetType() const { return ASURA_DSP_CHORUS; }
    // match: 0x011764E0
    // Asura_DSP_Params_Chorus::GetParams
    virtual const void *GetParams() const { return &m_xParams; }
    // match: 0x01176520
    // Asura_DSP_Params_Chorus::GetParamSize
    virtual unsigned int GetParamSize() const { return sizeof(Params); }
    // match: 0x01176560
    // Asura_DSP_Params_Chorus::operator=
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xRHS) { Asura_Mem::Copy(&m_xParams, &static_cast<const Asura_DSP_Params_Chorus &>(xRHS).m_xParams, sizeof(Params)); return *this; }

    /* 0x0004 */ Params m_xParams;
};

// vtable: 0x0199A9B4
class Asura_DSP_Params_Compressor : public Asura_DSP_Params {
public:
    static const unsigned int uCHUNK_VERSION = 2;

    struct Params {
        /* 0x0000 */ bool m_bCompressUp;
        /* 0x0004 */ float m_fThreshold;
        /* 0x0008 */ float m_fRatio;
        /* 0x000C */ float m_fAttack;
        /* 0x0010 */ float m_fRelease;
        /* 0x0014 */ float m_fInputGain;
        /* 0x0018 */ float *m_pfSidechain;
    };

    Asura_DSP_Params_Compressor();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x011769B0
    // Asura_DSP_Params_Compressor::GetType
    virtual Asura_Audio_DSPType GetType() const { return ASURA_DSP_COMPRESSOR; }
    static void LerpParams(const Params &xA, const Params &xB, float fT, Params &xOut);
    static void GetDefaultParams(Params &xParams);
    // match: 0x011769F0
    // Asura_DSP_Params_Compressor::GetParams
    virtual const void *GetParams() const { return &m_xParams; }
    // match: 0x01176A30
    // Asura_DSP_Params_Compressor::GetParamSize
    virtual unsigned int GetParamSize() const { return sizeof(Params); }
    // match: 0x01176A70
    // Asura_DSP_Params_Compressor::operator=
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xRHS) { Asura_Mem::Copy(&m_xParams, &static_cast<const Asura_DSP_Params_Compressor &>(xRHS).m_xParams, sizeof(Params)); return *this; }

    /* 0x0004 */ Params m_xParams;
};

// vtable: 0x0199AA20
class Asura_DSP_Params_Reverb : public Asura_DSP_Params {
public:
    static const unsigned int uCHUNK_VERSION = 1;

    struct Params {
        /* 0x0000 */ float m_fAllPassGain;
        /* 0x0004 */ float m_fCombGain;
        /* 0x0008 */ float m_fFinalGain;
        /* 0x000C */ float m_fWetDry;
    };

    Asura_DSP_Params_Reverb();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x011772B0
    // Asura_DSP_Params_Reverb::GetType
    virtual Asura_Audio_DSPType GetType() const { return ASURA_DSP_REVERB; }
    // match: 0x011772F0
    // Asura_DSP_Params_Reverb::GetParams
    virtual const void *GetParams() const { return &m_xParams; }
    // match: 0x01177330
    // Asura_DSP_Params_Reverb::GetParamSize
    virtual unsigned int GetParamSize() const { return sizeof(Params); }
    // match: 0x01177370
    // Asura_DSP_Params_Reverb::operator=
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xRHS) { Asura_Mem::Copy(&m_xParams, &static_cast<const Asura_DSP_Params_Reverb &>(xRHS).m_xParams, sizeof(Params)); return *this; }

    /* 0x0004 */ Params m_xParams;
};

// vtable: 0x0199AA44
class Asura_DSP_Params_ParametricEQ : public Asura_DSP_Params {
public:
    static const unsigned int uCHUNK_VERSION = 0;
    static const unsigned int uNUM_FILTERS = 8;

    struct Params {
        struct PeakingEQ {
            /* 0x0000 */ float m_fCentreFreq;
            /* 0x0004 */ float m_fQFactor;
            /* 0x0008 */ float m_fGain;
        };
        /* 0x0000 */ PeakingEQ m_xPeak[8];
        /* 0x0060 */ int m_iNumFilters;
        /* 0x0064 */ float m_fFinalGain;
    };

    Asura_DSP_Params_ParametricEQ();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x011777B0
    // Asura_DSP_Params_ParametricEQ::GetType
    virtual Asura_Audio_DSPType GetType() const { return ASURA_DSP_PARAMETRICEQ; }
    // match: 0x011777F0
    // Asura_DSP_Params_ParametricEQ::GetParams
    virtual const void *GetParams() const { return &m_xParams; }
    // match: 0x01177830
    // Asura_DSP_Params_ParametricEQ::GetParamSize
    virtual unsigned int GetParamSize() const { return sizeof(Params); }
    // match: 0x01177870
    // Asura_DSP_Params_ParametricEQ::operator=
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xRHS) { Asura_Mem::Copy(&m_xParams, &static_cast<const Asura_DSP_Params_ParametricEQ &>(xRHS).m_xParams, sizeof(Params)); return *this; }

    /* 0x0004 */ Params m_xParams;
};

// vtable: 0x0199AAB0
class Asura_DSP_Params_Limiter : public Asura_DSP_Params {
public:
    static const unsigned int uCHUNK_VERSION = 0;

    struct Params {
        /* 0x0000 */ float m_fCeiling;
        /* 0x0004 */ float m_fLookAhead;
        /* 0x0008 */ float m_fRelease;
        /* 0x000C */ float m_fGain;
    };

    Asura_DSP_Params_Limiter();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x01177D00
    // Asura_DSP_Params_Limiter::GetType
    virtual Asura_Audio_DSPType GetType() const { return ASURA_DSP_LIMITER; }
    static void GetDefaultParams(Params &xParams);
    static void LerpParams(const Params &xA, const Params &xB, float fT, Params &xOut);
    // match: 0x01177D40
    // Asura_DSP_Params_Limiter::GetParams
    virtual const void *GetParams() const { return &m_xParams; }
    // match: 0x01177D80
    // Asura_DSP_Params_Limiter::GetParamSize
    virtual unsigned int GetParamSize() const { return sizeof(Params); }
    // match: 0x01177DC0
    // Asura_DSP_Params_Limiter::operator=
    virtual Asura_DSP_Params &operator=(const Asura_DSP_Params &xRHS) { Asura_Mem::Copy(&m_xParams, &static_cast<const Asura_DSP_Params_Limiter &>(xRHS).m_xParams, sizeof(Params)); return *this; }

    /* 0x0004 */ Params m_xParams;
};

class Asura_Audio_DSPChain {
public:
    Asura_Audio_DSPChain();
    ~Asura_Audio_DSPChain();
    void AddEffect(const Asura_Audio_DSPType eType);
    void Clear();
    Asura_Audio_DSPChain &operator=(const Asura_Audio_DSPChain &xRhs);
    /* 0x0000 */ unsigned int m_uNumEffects;
    /* 0x0004 */ Asura_DSP_Params **m_ppxEffects;
    /* 0x0008 */ Asura_String m_xName;
};
