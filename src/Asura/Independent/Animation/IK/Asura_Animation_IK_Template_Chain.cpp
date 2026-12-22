#include "Animation/IK/Asura_Animation_IK_Template_Chain.h"
#include "Animation/IK/Asura_Animation_IK_Chain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"





















// match: 0x00BDD8C0
// Asura_Animation_IK_Template_Chain::Asura_Animation_IK_Template_Chain
Asura_Animation_IK_Template_Chain::Asura_Animation_IK_Template_Chain()
    : m_uFlags(0), m_uBoneArraySize(0), m_piBoneArray(NULL), m_piTwistBoneArray(NULL)
{
    m_fPosSmoothingSpeed = 2.0f;
    m_fOriSmoothingSpeed = Asura_Maths::Deg180;
    m_fDistanceFadeStart = 15.0f;
    m_fDistanceFadeEnd = 30.0f;
    m_fDistanceFadeBaseFOVDeg = 46.7f;
    m_fExtendLimit = 0.05f;
    m_fMoveLimit = 0.5f;
    m_uHashID = 0;
    m_bUsePosSmoothing = true;
    m_bUseOriSmoothing = true;
}

// match: 0x00BDDA70
// Asura_Animation_IK_Template_Chain::~Asura_Animation_IK_Template_Chain
Asura_Animation_IK_Template_Chain::~Asura_Animation_IK_Template_Chain()
{
    delete[] m_piBoneArray;
    delete[] m_piTwistBoneArray;
}

// match: 0x00BDDB10
// Asura_Animation_IK_Template_Chain::SetupChain
void Asura_Animation_IK_Template_Chain::SetupChain(Asura_Animation_IK_Chain *pxChain) const
{
    pxChain->SetIsRootBoneMover(m_bRootBoneMover);
    pxChain->SetPosSmoothing(m_bUsePosSmoothing);
    pxChain->SetPosSmoothingSpeed(m_fPosSmoothingSpeed);
    pxChain->SetOriSmoothing(m_bUseOriSmoothing);
    pxChain->SetOriSmoothingSpeed(m_fOriSmoothingSpeed);
    pxChain->SetDistanceFadeRange(m_fDistanceFadeStart, m_fDistanceFadeEnd);
    pxChain->SetDistanceFadeBaseVerticalFieldOfView(Asura_Maths::DegToRad(m_fDistanceFadeBaseFOVDeg));
    pxChain->SetExtendLimit(m_fExtendLimit);
    pxChain->SetMoveLimit(m_fMoveLimit);
}









































// match: 0x00BDDF70
// Asura_Animation_IK_Template_Chain::ReadFromChunkStream
bool Asura_Animation_IK_Template_Chain::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 5)
    {
        ASURA_ASSERTF(0, "Unrecognised chunk version %d for IK chain template", iVersion);
        return false;
    }

    xStream >> m_uBoneArraySize;
    xStream >> m_uFlags;


    m_piBoneArray = new int[m_uBoneArraySize];
    for (unsigned int i = 0; i < m_uBoneArraySize; ++i)
    {
        xStream >> m_piBoneArray[i];
    }
    if (m_bHasTwistBones)
    {


        m_piTwistBoneArray = new int[m_uBoneArraySize];

        for (unsigned int i = 0; i < m_uBoneArraySize; ++i)
        {
            xStream >> m_piTwistBoneArray[i];
        }
    }

    xStream >> m_fPosSmoothingSpeed;
    xStream >> m_fOriSmoothingSpeed;

    if (iVersion >= 1)
    {
        xStream >> m_fDistanceFadeStart;
        xStream >> m_fDistanceFadeEnd;
    }

    if (iVersion >= 5)
    {
        xStream >> m_fDistanceFadeBaseFOVDeg;
    }

    if (iVersion >= 3)
    {
        xStream >> m_fExtendLimit;
        xStream >> m_fMoveLimit;
    }

    if (iVersion >= 2)
    {
        xStream >> m_uHashID;
    }

    xStream.SkipString();

    for (unsigned int i = 0; i < GetNumBones(); ++i)
    {
        xStream.SkipString();
    }

    if (m_bHasTwistBones)
    {
        for (unsigned int i = 0; i < GetNumBones(); ++i)
        {
            xStream.SkipString();
        }
    }

    if (iVersion == 3)
    {
        m_fExtendLimit = 0.05f;
        m_fMoveLimit = 0.5f;
    }

    return true;
}
