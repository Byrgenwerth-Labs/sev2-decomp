#include "Axon_Behaviour_BT_Base.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

































// match: 0x01813200
Axon_Behaviour_BT_Base::Axon_Behaviour_BT_Base(const unsigned int uBehaviourType, Axon_Brain &xBrain) : Axon_Behaviour(uBehaviourType, xBrain), m_uBehaviourParamsUniqueID(0u), m_uBTHashID(0u), m_pxParams(NULL)
{
}
// match: 0x01813310
void Axon_Behaviour_BT_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BT_Base::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) {

        xStream >> m_uBehaviourParamsUniqueID;
        xStream >> m_uBTHashID;
    }
    else if (uVersion == 1) {

        xStream >> m_uBehaviourParamsUniqueID;
        xStream >> m_uBTHashID;
        unsigned int uDummy;
        xStream >> uDummy;
        int iDummy;
        xStream >> iDummy;
    }
}
// match: 0x018134E0
void Axon_Behaviour_BT_Base::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uBehaviourParamsUniqueID;
    xStream << m_uBTHashID;
}
// match: 0x01813570
bool Axon_Behaviour_BT_Base::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BT_BASE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018135F0
void Axon_Behaviour_BT_Base::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    if (pxParams != NULL) {

        m_pxParams = pxParams;
        m_uBehaviourParamsUniqueID = m_pxParams->GetPerTreeUniqueID();
        SetRequestUpdateOnFinish(m_pxParams->ShouldRequestUpdateOnFinish());


        m_xName = m_pxParams->GetName();
    }

}
// match: 0x018136B0
const Axon_BehaviourParams &Axon_Behaviour_BT_Base::GetParams() const
{
    if (m_pxParams != NULL) {

        return *m_pxParams;

    } else {



        Axon_BehaviourTree *pxTree = Axon_BehaviourTree_System::GetBT(m_uBTHashID);
        if (pxTree != NULL) {

            m_pxParams = pxTree->GetNodeByID(m_uBehaviourParamsUniqueID);
        }
        if (m_pxParams != NULL) {


            m_xName = m_pxParams->GetName();


        } else {

            m_pxParams = &Axon_BehaviourParams::s_xEmptyParams;
        }
        return *m_pxParams;
    }
}

// match: 0x01813790
const char *Axon_Behaviour_BT_Base::GetName() const
{
    return GetParams().GetName();
}
