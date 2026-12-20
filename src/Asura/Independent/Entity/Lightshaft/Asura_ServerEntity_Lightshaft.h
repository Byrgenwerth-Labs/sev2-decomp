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

// pdbx: 0x1580D, 248 bytes, vtable 0x0194C098
class Asura_ServerEntity_LightShaft : public Asura_Entity_Server {
public:
    Asura_ServerEntity_LightShaft(unsigned short usClassification, unsigned int uGuid);
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static void ExtractParamsFromChunkStream(Asura_LightShaft_Parameters &xParams, Asura_Chunk_Stream &xStream, unsigned int uVersion);
    static void WriteParamsToChunkStream(const Asura_LightShaft_Parameters &xParams, Asura_Chunk_Stream &xStream);
    const Asura_LightShaft_Parameters &GetParams() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00DD41B0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ in Asura_ServerEntity_Lightshaft.obj
    virtual bool CanBeSavedToChunk() const { return true; }
    static Asura_ServerEntity_LightShaft *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_LightShaft> *GetList();
    float CalculateSquaredDistanceTo(const Asura_Vector_3 &xPosition) const;
    // match: 0x00DD41F0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ in Asura_ServerEntity_Lightshaft.obj
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    virtual void MakeClientUpdateMessage();
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    /* 0x0028 */ Asura_LightShaft_Parameters m_xParams;
    static const unsigned int LIGHTSHAFT_CHUNK_VERSION = 4;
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
