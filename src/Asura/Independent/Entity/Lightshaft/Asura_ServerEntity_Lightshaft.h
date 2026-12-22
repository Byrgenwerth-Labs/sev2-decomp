#pragma once

#include "Entity/Asura_Entity.h"
#include "Rendering/Asura_Colour.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Vector_3;

// pdbx: 0x157F0, 208 bytes
class Asura_LightShaft_Parameters {
public:
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x0030 */ unsigned int m_uFlags;
    /* 0x0034 */ float m_afRadii[2];
    /* 0x003C */ float m_afDistances[2];
    /* 0x0044 */ Asura_RGBA m_axColours[2];
    /* 0x0064 */ unsigned int m_axTextureIDs[2];
    /* 0x006C */ Asura_String m_axTextureNames[2];
    /* 0x0084 */ float m_afTextureUScales[2];
    /* 0x008C */ float m_afTextureScrollRates[2];
    /* 0x0094 */ float m_fFadeoutStart;
    /* 0x0098 */ float m_fFadeoutDist;
    /* 0x009C */ float m_fFadeCloseStart;
    /* 0x00A0 */ float m_fFadeCloseDist;
    /* 0x00A4 */ unsigned int m_xCoronaTextureID;
    /* 0x00A8 */ Asura_String m_xCoronaTextureName;
    /* 0x00B4 */ float m_fCoronaSize;
    /* 0x00B8 */ float m_fCoronaAngleRange;
    /* 0x00BC */ float m_fCoronaDepth;
    /* 0x00C0 */ Asura_RGBA m_xCoronaColour;
    Asura_LightShaft_Parameters();
    Asura_LightShaft_Parameters(const Asura_LightShaft_Parameters &);
    void SetDefaults();
    Asura_LightShaft_Parameters &operator=(const Asura_LightShaft_Parameters &xParams);
    void CopyToThis(const Asura_LightShaft_Parameters &xParams);
};

// vtable: 0x0194C098
class Asura_ServerEntity_LightShaft : public Asura_Entity_Server {
public:
    Asura_ServerEntity_LightShaft(unsigned short usClassification, unsigned int uGuid);
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static void ExtractParamsFromChunkStream(Asura_LightShaft_Parameters &xParams, Asura_Chunk_Stream &xStream, unsigned int uVersion);
    // match: 0x0160EB20
    const Asura_LightShaft_Parameters &GetParams() const { return m_xParams; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00DD41B0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ in Asura_ServerEntity_Lightshaft.obj
    virtual bool CanBeSavedToChunk() const { return true; }
    static Asura_ServerEntity_LightShaft *FindEntity(unsigned int);
    // match: 0x00D86C30
    static const Asura_Hashed_List<Asura_ServerEntity_LightShaft> *GetList() { return &s_xList; }
    // match: 0x00D8FFD0
    float CalculateSquaredDistanceTo(const Asura_Vector_3 &xPosition) const { Asura_Vector_3 xDistance = m_xParams.m_xPosition - xPosition; return xDistance.MagnitudeSquared(); }
    // match: 0x00DD41F0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ in Asura_ServerEntity_Lightshaft.obj
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    virtual void MakeClientUpdateMessage();
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    /* 0x0028 */ Asura_LightShaft_Parameters m_xParams;
    static const unsigned int LIGHTSHAFT_CHUNK_VERSION = 4;
    static void WriteParamsToChunkStream(const Asura_LightShaft_Parameters &xParams, Asura_Chunk_Stream &xStream);
protected:
    virtual ~Asura_ServerEntity_LightShaft();
private:
    static Asura_Hashed_List<Asura_ServerEntity_LightShaft> s_xList;
public:
    typedef Asura_Entity_Server PARENT;
};

// match: 0x00DD2490
inline Asura_LightShaft_Parameters::Asura_LightShaft_Parameters()
{

    SetDefaults();
}

// match: 0x00DD2560
inline void Asura_LightShaft_Parameters::SetDefaults()
{
    m_xPosition.Zero();
    m_xOrientation.Identity();
    m_uFlags = 0u;

    m_afRadii[0] = 1.0f;
    m_afRadii[1] = 2.0f;

    m_afDistances[0] = 0.0f;
    m_afDistances[1] = 5.0f;

    m_axColours[0] = Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f);
    m_axColours[1] = Asura_RGBA(0.0f, 0.0f, 0.0f, 1.0f);

    m_axTextureIDs[0] = 0u;
    m_axTextureIDs[1] = 0u;
    m_axTextureNames[0] = "";
    m_axTextureNames[1] = "";
    m_afTextureUScales[0] = 1.0f;
    m_afTextureUScales[1] = 1.0f;
    m_afTextureScrollRates[0] = 0.0f;
    m_afTextureScrollRates[1] = 0.0f;

    m_fFadeoutStart = 100.0f;
    m_fFadeoutDist = 50.0f;

    m_fFadeCloseStart = 0.0f;
    m_fFadeCloseDist = 10.0f;

    m_xCoronaTextureID = 0u;
    m_xCoronaTextureName = "";
    m_fCoronaSize = 3.0f;
    m_fCoronaAngleRange = 0.6f;
    m_fCoronaDepth = 2.0f;
    m_xCoronaColour = Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f);
}

// match: 0x00DD3360
inline Asura_LightShaft_Parameters &Asura_LightShaft_Parameters::operator=(const Asura_LightShaft_Parameters &xParams)
{
    CopyToThis(xParams);
    return *this;
}

// match: 0x00DD33C0
inline void Asura_LightShaft_Parameters::CopyToThis(const Asura_LightShaft_Parameters &xParams)
{
    m_xPosition = xParams.m_xPosition;
    m_xOrientation = xParams.m_xOrientation;
    m_uFlags = xParams.m_uFlags;
    for (unsigned int u = 0u; u < 2u; u++) {
        m_afRadii[u] = xParams.m_afRadii[u];
        m_afDistances[u] = xParams.m_afDistances[u];
        m_axColours[u] = xParams.m_axColours[u];
        m_axTextureIDs[u] = xParams.m_axTextureIDs[u];
        m_axTextureNames[u] = xParams.m_axTextureNames[u];
        m_afTextureUScales[u] = xParams.m_afTextureUScales[u];
        m_afTextureScrollRates[u] = xParams.m_afTextureScrollRates[u];
    }
    m_fFadeoutStart = xParams.m_fFadeoutStart;
    m_fFadeoutDist = xParams.m_fFadeoutDist;
    m_fFadeCloseStart = xParams.m_fFadeCloseStart;
    m_fFadeCloseDist = xParams.m_fFadeCloseDist;
    m_xCoronaTextureID = xParams.m_xCoronaTextureID;
    m_xCoronaTextureName = xParams.m_xCoronaTextureName;
    m_fCoronaSize = xParams.m_fCoronaSize;
    m_fCoronaAngleRange = xParams.m_fCoronaAngleRange;
    m_fCoronaDepth = xParams.m_fCoronaDepth;
    m_xCoronaColour = xParams.m_xCoronaColour;
}
