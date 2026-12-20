#include "Animation/IK/Asura_Animation_IK_Template_Chain_MarkerPoint.h"
#include "Animation/IK/Asura_Animation_IK_Chain_MarkerPoint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Hash.h"

















// match: 0x00BDED00
Asura_Animation_IK_Template_Chain_MarkerPoint::Asura_Animation_IK_Template_Chain_MarkerPoint() : m_uMarkerPointHash(0), m_uMarkerPointFlags(0) {}

// match: 0x00BDEE80
Asura_Animation_IK_Chain *Asura_Animation_IK_Template_Chain_MarkerPoint::CreateChainFromTemplate(Asura_Animation *pxAnim) const
{
    Asura_Animation_IK_Chain *pxChain = new Asura_Animation_IK_Chain_MarkerPoint(GetBoneArray(), GetTwistBoneArray(), m_uMarkerPointHash, pxAnim, m_bUseOri);
    SetupChain(pxChain);
    return pxChain;
}

// match: 0x00BDEF90
void Asura_Animation_IK_Template_Chain_MarkerPoint::SetMarkerPoint(const char *szName)
{
    m_uMarkerPointHash = Asura_GetHashID(szName);
}



// match: 0x00BDEFF0
bool Asura_Animation_IK_Template_Chain_MarkerPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > 0)
    {


        ASURA_ASSERTF(0, "Unrecognised chunk version %d for Marker point IK chain template", iVersion);
        return false;
    }

    if (!PARENT::ReadFromChunkStream(xStream))
    {
        return false;
    }

    xStream >> m_uMarkerPointHash;
    xStream >> m_uMarkerPointFlags;
    xStream.SkipString();

    return true;
}
