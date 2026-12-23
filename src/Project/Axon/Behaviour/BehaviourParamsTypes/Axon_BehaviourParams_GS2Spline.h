#pragma once
#include "Behaviour/Axon_BehaviourParams.h"
class Asura_Chunk_Stream;

// guess: Axon_GS2_SplineTraverseMode: its type record is just before this class, which has m_iTraverseMode
// pdbx: 0x7E3B, 4 bytes
enum Axon_GS2_SplineTraverseMode {
    AXON_GS2_STM_ANIM_MOVEMENT = 0,
    AXON_GS2_STM_SPLINE_PATH_ANIM_SPEED = 1,
    AXON_GS2_STM_SPLINE_PATH_SPLINE_SPEED = 2,
    AXON_GS2_STM_FREE_MOVEMENT = 3,
    AXON_GS2_STM_NUM_CORE_TRAVERSE_MODES = 4,
    AXON_GS2_STM_FIRST_PROJECT_SPECIFIC = 1000,
};

// vtable: 0x01A1C6E0
class Axon_BehaviourParams_GS2Spline : public Axon_BehaviourParams {
public:
    typedef Axon_BehaviourParams PARENT;
    Axon_BehaviourParams_GS2Spline(const Axon_BehaviourParams_GS2Spline &xSplineParams);
    Axon_BehaviourParams_GS2Spline(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x01858490
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x018584E0
    static const char *GetTypeNameStatic() { return "GS2 Spline"; }
    // match: 0x018081C0
    unsigned int GetAnimSet() const { return m_uAnimSet; }
    // match: 0x01808200
    int GetTraverseMode() const { return m_iTraverseMode; }
    // match: 0x01808240
    float GetDestinationOffset() const { return m_bUseDestinationOffset ? m_fDestinationOffset : 0.0f; }
    // match: 0x018082C0
    bool ShouldMoveExactlyToDestination() const { return m_bMoveExactlyToDestination; }
    // match: 0x01808300
    bool ShouldPreserveMomentumPostGS2() const { return m_bPreserveMomentumPostGS2; }
    // match: 0x01808340
    int GetNumMovementAttemptsBeforeTeleport() const { return m_iNumMovementAttemptsBeforeTeleport; }
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0020 */ unsigned int m_uAnimSet;
    /* 0x0024 */ int m_iTraverseMode;
    /* 0x0028 */ float m_fDestinationOffset;
    /* 0x002C */ bool m_bPreserveMomentumPostGS2;
    /* 0x002D */ bool m_bUseDestinationOffset;
    /* 0x002E */ bool m_bMoveExactlyToDestination;
    /* 0x0030 */ int m_iNumMovementAttemptsBeforeTeleport;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 5;
};
