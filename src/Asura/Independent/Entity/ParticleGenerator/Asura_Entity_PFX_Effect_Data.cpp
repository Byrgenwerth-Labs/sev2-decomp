#include "Entity/ParticleGenerator/Asura_Entity_PFX_Effect_Data.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Spline.h"

static const unsigned int uASURA_ENTITY_PFX_EFFECT_DATA_VERSION = 1;
















// match: 0x00E0DB60
// Asura_Entity_PFX_Effect_Data::Asura_Entity_PFX_Effect_Data
Asura_Entity_PFX_Effect_Data::Asura_Entity_PFX_Effect_Data()
    : m_uEffectTemplateHash(0)
    , m_xCollisionPosition(Asura_Maths::ZeroVector3)
    , m_xCollisionDirection(Asura_Maths::ZeroVector3)
    , m_fMinRetriggerTime(0.0f)
    , m_fMaxRetriggerTime(0.0f)
    , m_pxSpline(NULL)
    , m_uFlags(0)
{
}

// match: 0x00E0DCB0
// Asura_Entity_PFX_Effect_Data::~Asura_Entity_PFX_Effect_Data
Asura_Entity_PFX_Effect_Data::~Asura_Entity_PFX_Effect_Data() { delete m_pxSpline; }
// match: 0x00E0DD70
// Asura_Entity_PFX_Effect_Data::operator=
Asura_Entity_PFX_Effect_Data &Asura_Entity_PFX_Effect_Data::operator=(const Asura_Entity_PFX_Effect_Data &xOriginal)
{
    m_uEffectTemplateHash = xOriginal.m_uEffectTemplateHash;
    m_xCollisionPosition = xOriginal.m_xCollisionPosition;
    m_xCollisionDirection = xOriginal.m_xCollisionDirection;
    m_xSourceVolume = xOriginal.m_xSourceVolume;
    m_fMinRetriggerTime = xOriginal.m_fMinRetriggerTime;
    m_fMaxRetriggerTime = xOriginal.m_fMaxRetriggerTime;
    if (xOriginal.m_pxSpline != NULL)
    {
        if (m_pxSpline == NULL)
        {
            m_pxSpline = new Asura_Spline<Asura_Vector_3>;
        }
        m_pxSpline->CopyFrom(xOriginal.m_pxSpline);
    }
    else
    {
        if (m_pxSpline != NULL)
        {
            delete m_pxSpline;
            m_pxSpline = NULL;
        }
    }
    m_uFlags = xOriginal.m_uFlags;
    return *this;
}
// match: 0x00E0DF50
// Asura_Entity_PFX_Effect_Data::ReadFromChunkStream
void Asura_Entity_PFX_Effect_Data::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri)
{

    unsigned int uChunkVersion;
    xStream >> uChunkVersion;
    ASURA_ASSERT(uChunkVersion <= uASURA_ENTITY_PFX_EFFECT_DATA_VERSION, "Unrecognised chunk version");

    xStream >> m_uEffectTemplateHash;
    xStream >> xPos;
    {
        Asura_Comp_Quat_Fast xCompQuat;
        Asura_Quat xTempQuat;
        xStream >> xCompQuat;
        xCompQuat.ToQuat(xTempQuat);
        xTempQuat.ToMatrix(xOri);
    }

    xStream >> m_xCollisionPosition;
    xStream >> m_xCollisionDirection;
    m_xSourceVolume.ReadFromChunkStream(xStream);
    xStream >> m_fMinRetriggerTime;
    xStream >> m_fMaxRetriggerTime;
    xStream >> m_uFlags;
    if (m_bUsesSpline)
    {
        m_pxSpline = new Asura_Spline<Asura_Vector_3>;
        m_pxSpline->ReadFromChunkStream(xStream); }
}
// match: 0x00E0E1F0
// Asura_Entity_PFX_Effect_Data::WriteToChunkStream
void Asura_Entity_PFX_Effect_Data::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri) const
{
    xStream << uASURA_ENTITY_PFX_EFFECT_DATA_VERSION;
    xStream << m_uEffectTemplateHash;
    xStream << xPos;
    {
        Asura_Quat xTempQuat;
        xTempQuat.FromMatrix(xOri);
        xStream << Asura_Comp_Quat_Fast(xTempQuat);
    }

    xStream << m_xCollisionPosition;
    xStream << m_xCollisionDirection;
    m_xSourceVolume.WriteToChunkStream(xStream);

    xStream << m_fMinRetriggerTime;
    xStream << m_fMaxRetriggerTime;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xFlagsBitfield.Add(m_bOldActiveFlag, 1);
    xFlagsBitfield.Add(m_bUnused1, 1);
    xFlagsBitfield.Add(m_bSkyboxEffect, 1);
    xFlagsBitfield.Add(m_bWaterDistorterEffect, 1);
    xFlagsBitfield.Add(m_bUsesSpline, 1);

    xStream << xFlagsBitfield;


    ASURA_ASSERT(!m_bUsesSpline || m_pxSpline, "Flagged to use spline but don't actually have one");
    if (m_bUsesSpline && m_pxSpline != NULL)
    {
        m_pxSpline->WriteToChunkStream(xStream);
    }
}
