#include "Animation/IK/Asura_Animation_IK_Template_Chain_Tail.h"
#include "Animation/IK/Asura_Animation_IK_Chain_Tail.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"













// match: 0x00BDF160
// Asura_Animation_IK_Template_Chain_Tail::Asura_Animation_IK_Template_Chain_Tail
Asura_Animation_IK_Template_Chain_Tail::Asura_Animation_IK_Template_Chain_Tail()
{
    m_fAnimAttraction = 0.5f;
    m_fDrag = 0.65f;
    m_fGravity = 0.01f;
    m_fSpringBack = 0.2f;
    m_fSpringShare = 0.5f;
    m_fBoneRadius = 0.05f;
    m_bDoCollisions = false;
}
// match: 0x00BDF340
// Asura_Animation_IK_Template_Chain_Tail::CreateChainFromTemplate
Asura_Animation_IK_Chain *Asura_Animation_IK_Template_Chain_Tail::CreateChainFromTemplate(Asura_Animation *pxAnim) const
{
    Asura_Animation_IK_Chain_Tail *pxChain = new Asura_Animation_IK_Chain_Tail(GetBoneArray(), GetTwistBoneArray());
    pxChain->SetAnimAttraction(m_fAnimAttraction);
    pxChain->SetDrag(m_fDrag);
    pxChain->SetGravity(m_fGravity);
    pxChain->SetSpringBack(m_fSpringBack);
    pxChain->SetSpringShare(m_fSpringShare);
    pxChain->SetBoneCollisionRadius(m_fBoneRadius);
    pxChain->SetDoCollisionConstraints(m_bDoCollisions);
    SetupChain(pxChain);
    return pxChain;
}

// match: 0x00BDF710
// Asura_Animation_IK_Template_Chain_Tail::ReadFromChunkStream
bool Asura_Animation_IK_Template_Chain_Tail::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    int iVersion;
    xStream >> iVersion;

    if (iVersion > 4)
    {
        ASURA_ASSERTF(0, "Unrecognised chunk version %d for Marker point IK chain template", iVersion);
        return false;
    }

    if (!Asura_Animation_IK_Template_Chain::ReadFromChunkStream(xStream))
    {
        return false;
    }

    if (iVersion < 3)
    {
        unsigned int uDummy;
        xStream >> uDummy;
    }

    if (iVersion >= 1)
    {
        xStream >> m_fAnimAttraction;
        xStream >> m_fDrag;
    }

    if (iVersion >= 2)
    {
        xStream >> m_fGravity;
        xStream >> m_fSpringBack;
        xStream >> m_fSpringShare;
    }

    if (iVersion >= 4)
    {
        xStream >> m_fBoneRadius;
        xStream >> m_bDoCollisions;
    }

    return true;
}
