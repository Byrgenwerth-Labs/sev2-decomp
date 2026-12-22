#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2Spline.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
























































// match: 0x018583C0
// Axon_BehaviourParams_GS2Spline::Axon_BehaviourParams_GS2Spline
Axon_BehaviourParams_GS2Spline::Axon_BehaviourParams_GS2Spline(const Axon_BehaviourParams_GS2Spline &xSplineParams)
    : PARENT(xSplineParams), m_uAnimSet(xSplineParams.m_uAnimSet), m_iTraverseMode(xSplineParams.m_iTraverseMode), m_fDestinationOffset(xSplineParams.m_fDestinationOffset), m_bPreserveMomentumPostGS2(xSplineParams.m_bPreserveMomentumPostGS2), m_bUseDestinationOffset(xSplineParams.m_bUseDestinationOffset), m_bMoveExactlyToDestination(xSplineParams.m_bMoveExactlyToDestination), m_iNumMovementAttemptsBeforeTeleport(xSplineParams.m_iNumMovementAttemptsBeforeTeleport)
{
}












// match: 0x018585E0
// Axon_BehaviourParams_GS2Spline::Axon_BehaviourParams_GS2Spline
Axon_BehaviourParams_GS2Spline::Axon_BehaviourParams_GS2Spline(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_GS2_SPLINE, uBehaviourType), m_uAnimSet(0xFFFFFFFF), m_iTraverseMode(3), m_fDestinationOffset(0.0f), m_bPreserveMomentumPostGS2(false), m_bUseDestinationOffset(false), m_bMoveExactlyToDestination(false), m_iNumMovementAttemptsBeforeTeleport(1)
{
    SetRequestUpdateOnFinish(true);
}
// match: 0x018586B0
bool Axon_BehaviourParams_GS2Spline::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_GS2_SPLINE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01858730
void Axon_BehaviourParams_GS2Spline::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_GS2Spline::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read<unsigned int>(0u, m_uAnimSet);
    xReadHelper.Read<int>(0u, m_iTraverseMode);
    xReadHelper.Read<float>(0u, m_fDestinationOffset);
    xReadHelper.Read<bool>(1u, m_bPreserveMomentumPostGS2);
    xReadHelper.Read<bool>(2u, m_bUseDestinationOffset, m_fDestinationOffset > 0.005f);
    xReadHelper.Read<int>(3u, m_iNumMovementAttemptsBeforeTeleport);
    xReadHelper.Read<bool>(4u, m_bMoveExactlyToDestination, false);

    if (xReadHelper.GetVersion() < uCURRENT_CHUNK_VERSION) {


        SetRequestUpdateOnFinish(true);
    }
}
// match: 0x01858960
void Axon_BehaviourParams_GS2Spline::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uAnimSet;
    xStream << m_iTraverseMode;
    xStream << m_fDestinationOffset;
    xStream << m_bPreserveMomentumPostGS2;
    xStream << m_bUseDestinationOffset;
    xStream << m_iNumMovementAttemptsBeforeTeleport;
    xStream << m_bMoveExactlyToDestination;
}
