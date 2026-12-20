#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_ModifyPathFind.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "AI/Asura_Nav_Types_NFParams.h"
#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"
















































// match: 0x0186DD90
// Axon_BehaviourParams_BTD_ModifyPathFind::Axon_BehaviourParams_BTD_ModifyPathFind
Axon_BehaviourParams_BTD_ModifyPathFind::Axon_BehaviourParams_BTD_ModifyPathFind(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_MODIFY_PATH_FIND, uBehaviourType), m_iPathFindFunctorType(10), m_iPathFindFunctorParamsType(0), m_pxPFFParams(NULL), m_iRefineFunctorType(511)
{
}
// match: 0x0186DF30
Axon_BehaviourParams_BTD_ModifyPathFind::~Axon_BehaviourParams_BTD_ModifyPathFind()
{
    Asura_AI_Navigation_System::GetInstance()->DestroyNavigationFunctorParams(m_pxPFFParams);
}
// match: 0x0186DFB0
bool Axon_BehaviourParams_BTD_ModifyPathFind::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_MODIFY_PATH_FIND) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186E030
void Axon_BehaviourParams_BTD_ModifyPathFind::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_ModifyPathFind::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 3u)
    {
        xStream >> m_iPathFindFunctorType;
        xStream >> m_iPathFindFunctorParamsType;
        m_pxPFFParams = Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(m_iPathFindFunctorParamsType);
        if (m_pxPFFParams != NULL)
        {
            m_pxPFFParams->ReadFromChunkStream(xStream);
        }

        xStream >> m_iRefineFunctorType;
    }
    else if (uVersion == 2u)
    {
        Asura_Navigation::NavigationFunctor *pxNavFunctor;
        m_iPathFindFunctorType = 11;
        pxNavFunctor = CreateNavigationFunctor(m_iPathFindFunctorType);
        if (pxNavFunctor != NULL)
        {
            m_pxPFFParams = pxNavFunctor->GetNFParams();
            DestroyNavigationFunctor(pxNavFunctor);
        }
        if (m_pxPFFParams != NULL)
        {
            m_iPathFindFunctorParamsType = m_pxPFFParams->GetType();

            if (m_pxPFFParams->IsBaseOrDerivativeOf(10))
            {

                Asura_Navigation::FromToCombinedNFParams *pxFTCNFParams = static_cast<Asura_Navigation::FromToCombinedNFParams *>(m_pxPFFParams);

                xStream >> pxFTCNFParams->m_bUseLOF;
                xStream >> pxFTCNFParams->m_fLOFWeight;
                xStream >> pxFTCNFParams->m_bHasLOF;
                pxFTCNFParams->m_xLOFToPosition.ReadFromChunkStream(xStream);

                xStream >> pxFTCNFParams->m_bUseOpenClosed;
                xStream >> pxFTCNFParams->m_fOCWeight;
                xStream >> pxFTCNFParams->m_fOCIdealDistance;

                xStream >> pxFTCNFParams->m_bUseAvoid;
                xStream >> pxFTCNFParams->m_fAvoidWeight;
                pxFTCNFParams->m_xAvoidRange.ReadFromChunkStream(xStream);
                pxFTCNFParams->m_xAvoidPosition.ReadFromChunkStream(xStream);
            }
        }
    }
    else if (uVersion == 1u)
    {
        Asura_Navigation::NavigationFunctor *pxNavFunctor;
        m_iPathFindFunctorType = 11;
        pxNavFunctor = CreateNavigationFunctor(m_iPathFindFunctorType);
        if (pxNavFunctor != NULL)
        {
            m_pxPFFParams = pxNavFunctor->GetNFParams();
            DestroyNavigationFunctor(pxNavFunctor);
        }
        if (m_pxPFFParams != NULL)
        {
            m_iPathFindFunctorParamsType = m_pxPFFParams->GetType();

            if (m_pxPFFParams->IsBaseOrDerivativeOf(10))
            {

                Asura_Navigation::FromToCombinedNFParams *pxFTCNFParams = static_cast<Asura_Navigation::FromToCombinedNFParams *>(m_pxPFFParams);

                xStream >> pxFTCNFParams->m_bUseLOF;
                xStream >> pxFTCNFParams->m_bHasLOF;
                pxFTCNFParams->m_xLOFToPosition.ReadFromChunkStream(xStream);

                xStream >> pxFTCNFParams->m_bUseOpenClosed;
                xStream >> pxFTCNFParams->m_fOCIdealDistance;

                xStream >> pxFTCNFParams->m_bUseAvoid;
                pxFTCNFParams->m_xAvoidRange.ReadFromChunkStream(xStream);
                pxFTCNFParams->m_xAvoidPosition.ReadFromChunkStream(xStream);
            }
        }
    }
    else if (uVersion == 0u)
    {
        int iModifyPathFindType;

        xStream >> iModifyPathFindType;
    }
}
// match: 0x0186E610
void Axon_BehaviourParams_BTD_ModifyPathFind::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_iPathFindFunctorType;
    xStream << m_iPathFindFunctorParamsType;
    if (m_pxPFFParams != NULL)
    {
        m_pxPFFParams->WriteToChunkStream(xStream);
    }

    xStream << m_iRefineFunctorType;
}
// match: 0x0186E6E0
Asura_Navigation::NavigationFunctor *Axon_BehaviourParams_BTD_ModifyPathFind::CreateNavigationFunctor(const int iType)
{
    Asura_Navigation::NavigationFunctor *pxNavFunctor = NULL;

































    if (pxNavFunctor == NULL)
    {

        pxNavFunctor = Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctor(m_iPathFindFunctorType);
    }

    return pxNavFunctor;
}
// match: 0x0186E760
void Axon_BehaviourParams_BTD_ModifyPathFind::DestroyNavigationFunctor(Asura_Navigation::NavigationFunctor *pxFunctor)
{

































    if (pxFunctor != NULL)
    {
        Asura_AI_Navigation_System::GetInstance()->DestroyNavigationFunctor(pxFunctor);
    }
}
