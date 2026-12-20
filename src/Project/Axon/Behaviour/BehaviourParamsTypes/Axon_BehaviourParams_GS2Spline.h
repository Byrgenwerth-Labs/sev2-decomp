#pragma once

#include "Behaviour/Axon_BehaviourParams.h"

class Asura_Chunk_Stream;

// pdbx: 0x7E7B, 52 bytes, vtable 0x01A1C6E0
class Axon_BehaviourParams_GS2Spline : public Axon_BehaviourParams {
public:
    typedef Axon_BehaviourParams PARENT;
    Axon_BehaviourParams_GS2Spline(const Axon_BehaviourParams_GS2Spline &xSplineParams);
    Axon_BehaviourParams_GS2Spline(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    unsigned int GetAnimSet() const;
    int GetTraverseMode() const;
    float GetDestinationOffset() const;
    bool ShouldMoveExactlyToDestination() const;
    bool ShouldPreserveMomentumPostGS2() const;
    int GetNumMovementAttemptsBeforeTeleport() const;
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
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
