#pragma once

#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

namespace Asura_Navigation {
// pdbx: 0x73D9, 8 bytes, vtable 0x0191CD18
class NavigationFunctorParams {
public:
    NavigationFunctorParams(const int iType);
    virtual ~NavigationFunctorParams() = 0; // vtable +0x00
    Asura_Navigation::NavigationFunctorParams &operator=(const Asura_Navigation::NavigationFunctorParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const; // vtable +0x0C
    int GetType() const;
private:
    /* 0x0004 */ int m_iType;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::AwayFromNFParams: out-of-line functions in Asura_Nav_Types_NFParams.cpp (5)
namespace Asura_Navigation {
// pdbx: 0x22D1E, 44 bytes, vtable 0x0191CD54
class AwayFromNFParams : public Asura_Navigation::NavigationFunctorParams {
public:
    AwayFromNFParams(const int iType);
    Asura_Navigation::AwayFromNFParams &operator=(const Asura_Navigation::AwayFromNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x0008 */ Axon_MetaValue m_xAwayFromPos;
    /* 0x0028 */ float m_fDist;
    typedef Asura_Navigation::NavigationFunctorParams PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::AwayFromCombinedNFParams: out-of-line functions in Asura_Nav_Types_NFParams.cpp (5)
namespace Asura_Navigation {
// pdbx: 0x22D30, 172 bytes, vtable 0x0191CD68
class AwayFromCombinedNFParams : public Asura_Navigation::AwayFromNFParams {
public:
    AwayFromCombinedNFParams();
    Asura_Navigation::AwayFromCombinedNFParams &operator=(const Asura_Navigation::AwayFromCombinedNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x002C */ bool m_bUseLOF;
    /* 0x0030 */ float m_fLOFWeight;
    /* 0x0034 */ bool m_bHasLOF;
    /* 0x0038 */ Axon_MetaValue m_xLOFToPosition;
    /* 0x0058 */ bool m_bUseOpenClosed;
    /* 0x005C */ float m_fOCWeight;
    static const float s_fMaxOCDistance;
    /* 0x0060 */ float m_fOCIdealDistance;
    /* 0x0064 */ bool m_bUseAvoid;
    /* 0x0068 */ float m_fAvoidWeight;
    /* 0x006C */ Axon_MetaValue m_xAvoidRange;
    /* 0x008C */ Axon_MetaValue m_xAvoidPosition;
    typedef Asura_Navigation::AwayFromNFParams PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::AwayFromInDirNFParams: out-of-line functions in Asura_Nav_Types_NFParams.cpp (5)
namespace Asura_Navigation {
// pdbx: 0x22D42, 76 bytes, vtable 0x0191CD7C
class AwayFromInDirNFParams : public Asura_Navigation::AwayFromNFParams {
public:
    AwayFromInDirNFParams();
    Asura_Navigation::AwayFromInDirNFParams &operator=(const Asura_Navigation::AwayFromInDirNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x002C */ Axon_MetaValue m_xDirection;
    typedef Asura_Navigation::AwayFromNFParams PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::AwayFromInRangeNFParams: out-of-line functions in Asura_Nav_Types_NFParams.cpp (5)
namespace Asura_Navigation {
// pdbx: 0x22D54, 80 bytes, vtable 0x0191CD90
class AwayFromInRangeNFParams : public Asura_Navigation::AwayFromNFParams {
public:
    AwayFromInRangeNFParams();
    Asura_Navigation::AwayFromInRangeNFParams &operator=(const Asura_Navigation::AwayFromInRangeNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x002C */ float m_fMaxDistanceFromCenter;
    /* 0x0030 */ Axon_MetaValue m_xCentralPosition;
    typedef Asura_Navigation::AwayFromNFParams PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::BreadthFirstNFParams: out-of-line functions in Asura_Nav_Types_NFParams.cpp (5)
namespace Asura_Navigation {
// pdbx: 0xFF78, 12 bytes, vtable 0x0191CDA4
class BreadthFirstNFParams : public Asura_Navigation::NavigationFunctorParams {
public:
    BreadthFirstNFParams(const int iType);
    Asura_Navigation::BreadthFirstNFParams &operator=(const Asura_Navigation::BreadthFirstNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x0008 */ float m_fRange;
    typedef Asura_Navigation::NavigationFunctorParams PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::BreadthFirstInDirNFParams: out-of-line functions in Asura_Nav_Types_NFParams.cpp (5)
namespace Asura_Navigation {
// pdbx: 0x22D66, 44 bytes, vtable 0x0191CDB8
class BreadthFirstInDirNFParams : public Asura_Navigation::BreadthFirstNFParams {
public:
    BreadthFirstInDirNFParams(const int iType);
    Asura_Navigation::BreadthFirstInDirNFParams &operator=(const Asura_Navigation::BreadthFirstInDirNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x000C */ Axon_MetaValue m_xDirection;
    typedef Asura_Navigation::BreadthFirstNFParams PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::BreadthFirstInDirToIdealNFParams: out-of-line functions in Asura_Nav_Types_NFParams.cpp (5)
namespace Asura_Navigation {
// pdbx: 0x22D78, 48 bytes, vtable 0x0191CDCC
class BreadthFirstInDirToIdealNFParams : public Asura_Navigation::BreadthFirstInDirNFParams {
public:
    BreadthFirstInDirToIdealNFParams();
    Asura_Navigation::BreadthFirstInDirToIdealNFParams &operator=(const Asura_Navigation::BreadthFirstInDirToIdealNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x002C */ float m_fIdealDistance;
    typedef Asura_Navigation::BreadthFirstInDirNFParams PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::FromToCombinedNFParams: out-of-line functions in Asura_Nav_Types_NFParams.cpp (5)
namespace Asura_Navigation {
// pdbx: 0x7405, 136 bytes, vtable 0x0191CD2C
class FromToCombinedNFParams : public Asura_Navigation::NavigationFunctorParams {
public:
    FromToCombinedNFParams();
    Asura_Navigation::FromToCombinedNFParams &operator=(const Asura_Navigation::FromToCombinedNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x0008 */ bool m_bUseLOF;
    /* 0x000C */ float m_fLOFWeight;
    /* 0x0010 */ bool m_bHasLOF;
    /* 0x0014 */ Axon_MetaValue m_xLOFToPosition;
    /* 0x0034 */ bool m_bUseOpenClosed;
    /* 0x0038 */ float m_fOCWeight;
    static const float s_fMaxOCDistance;
    /* 0x003C */ float m_fOCIdealDistance;
    /* 0x0040 */ bool m_bUseAvoid;
    /* 0x0044 */ float m_fAvoidWeight;
    /* 0x0048 */ Axon_MetaValue m_xAvoidRange;
    /* 0x0068 */ Axon_MetaValue m_xAvoidPosition;
    typedef Asura_Navigation::NavigationFunctorParams PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::FromToWithRangeNFParams: out-of-line functions in Asura_Nav_Types_NFParams.cpp (5)
namespace Asura_Navigation {
// pdbx: 0x22D0C, 52 bytes, vtable 0x0191CD40
class FromToWithRangeNFParams : public Asura_Navigation::NavigationFunctorParams {
public:
    FromToWithRangeNFParams();
    Asura_Navigation::FromToWithRangeNFParams &operator=(const Asura_Navigation::FromToWithRangeNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x0008 */ Axon_MetaValue m_xBasePos;
    /* 0x0028 */ float m_fIdealRange;
    /* 0x002C */ float m_fSmallerThanRangeMultiplier;
    /* 0x0030 */ float m_fLargerThanRangeMultiplier;
    typedef Asura_Navigation::NavigationFunctorParams PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}
