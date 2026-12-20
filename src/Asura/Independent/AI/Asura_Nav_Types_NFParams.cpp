#include "Asura_Nav_Types_NFParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x0191CD0C
const float Asura_Navigation::FromToCombinedNFParams::s_fMaxOCDistance = 30.0f;
// data: 0x0191CD10
const float Asura_Navigation::AwayFromCombinedNFParams::s_fMaxOCDistance = 30.0f;























// match: 0x00B6C360
// Asura_Navigation::NavigationFunctorParams::~NavigationFunctorParams
Asura_Navigation::NavigationFunctorParams::~NavigationFunctorParams()
{
}
// pdbx: overlap: the first line entry of Asura_Navigation::NavigationFunctorParams::operator= is line 38, but line 35 is the first free one
// match: 0x00B6C3A0
// Asura_Navigation::NavigationFunctorParams::operator=
Asura_Navigation::NavigationFunctorParams &Asura_Navigation::NavigationFunctorParams::operator=(const Asura_Navigation::NavigationFunctorParams &xRHS)
{
    if (this != &xRHS) {
        m_iType = xRHS.m_iType;
    }
    return *this;
}
// pdbx: overlap: the first line entry of Asura_Navigation::NavigationFunctorParams::ReadFromChunkStream is line 48, but line 45 is the first free one
// match: 0x00B6C400
// Asura_Navigation::NavigationFunctorParams::ReadFromChunkStream
void Asura_Navigation::NavigationFunctorParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    xReadHelper.ReadAndCheckVersion(0u);
} // pdbx: the closing brace's line entry is line 51
// pdbx: overlap: the first line entry of Asura_Navigation::NavigationFunctorParams::WriteToChunkStream is line 54, but line 53 is the first free one
// match: 0x00B6C4B0
// Asura_Navigation::NavigationFunctorParams::WriteToChunkStream
void Asura_Navigation::NavigationFunctorParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
} // pdbx: the closing brace's line entry is line 56
// pdbx: overlap: the first line entry of Asura_Navigation::NavigationFunctorParams::IsBaseOrDerivativeOf is line 59, but line 60 is the first free one
// match: 0x00B6C510
// Asura_Navigation::NavigationFunctorParams::IsBaseOrDerivativeOf
bool Asura_Navigation::NavigationFunctorParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return iNavFunctorParamsType == m_iType;
} // pdbx: the closing brace's line entry is line 61



















// match: 0x00B6C560
// Asura_Navigation::FromToCombinedNFParams::FromToCombinedNFParams
Asura_Navigation::FromToCombinedNFParams::FromToCombinedNFParams()
    : Asura_Navigation::NavigationFunctorParams(10)
    , m_bUseLOF(false)
    , m_fLOFWeight(1.0f)
    , m_bHasLOF(false)
    , m_xLOFToPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
    , m_bUseOpenClosed(false)
    , m_fOCWeight(1.0f)
    , m_fOCIdealDistance(0.0f)
    , m_bUseAvoid(false)
    , m_fAvoidWeight(1.0f)
    , m_xAvoidRange(0.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xAvoidPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
{
}
// pdbx: overlap: the first line entry of Asura_Navigation::FromToCombinedNFParams::operator= is line 95, but line 99 is the first free one
// match: 0x00B6C8B0
// Asura_Navigation::FromToCombinedNFParams::operator=
Asura_Navigation::FromToCombinedNFParams &Asura_Navigation::FromToCombinedNFParams::operator=(const Asura_Navigation::FromToCombinedNFParams &xRHS)
{
    Asura_Navigation::NavigationFunctorParams::operator=(xRHS);
    if (this != &xRHS) {
        m_bUseLOF = xRHS.m_bUseLOF;
        m_fLOFWeight = xRHS.m_fLOFWeight;
        m_bHasLOF = xRHS.m_bHasLOF;
        m_xLOFToPosition = xRHS.m_xLOFToPosition;
        m_bUseOpenClosed = xRHS.m_bUseOpenClosed;
        m_fOCWeight = xRHS.m_fOCWeight;
        m_fOCIdealDistance = xRHS.m_fOCIdealDistance;
        m_bUseAvoid = xRHS.m_bUseAvoid;
        m_fAvoidWeight = xRHS.m_fAvoidWeight;
        m_xAvoidRange = xRHS.m_xAvoidRange;
        m_xAvoidPosition = xRHS.m_xAvoidPosition;
    }
    return *this;
} // pdbx: the closing brace's line entry is line 114
// pdbx: overlap: the first line entry of Asura_Navigation::FromToCombinedNFParams::ReadFromChunkStream is line 117, but line 120 is the first free one
// match: 0x00B6C9E0
// Asura_Navigation::FromToCombinedNFParams::ReadFromChunkStream
void Asura_Navigation::FromToCombinedNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {
        return;
    }
    Asura_Navigation::NavigationFunctorParams::ReadFromChunkStream(xStream);
    xReadHelper.Read<bool>(0u, m_bUseLOF);
    if (m_bUseLOF) {
        xReadHelper.Read<float>(0u, m_fLOFWeight);
        xReadHelper.Read<bool>(0u, m_bHasLOF);
        m_xLOFToPosition.ReadFromChunkStream(xStream);
    }
    xReadHelper.Read<bool>(0u, m_bUseOpenClosed);
    if (m_bUseOpenClosed) {
        xReadHelper.Read<float>(0u, m_fOCWeight);
        xReadHelper.Read<float>(0u, m_fOCIdealDistance);
    }
    xReadHelper.Read<bool>(0u, m_bUseAvoid);
    if (m_bUseAvoid) {
        xReadHelper.Read<float>(0u, m_fAvoidWeight);
        m_xAvoidRange.ReadFromChunkStream(xStream);
        m_xAvoidPosition.ReadFromChunkStream(xStream);
    }
}
// pdbx: overlap: the first line entry of Asura_Navigation::FromToCombinedNFParams::WriteToChunkStream is line 151, but line 148 is the first free one
// match: 0x00B6CBB0
// Asura_Navigation::FromToCombinedNFParams::WriteToChunkStream
void Asura_Navigation::FromToCombinedNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Navigation::NavigationFunctorParams::WriteToChunkStream(xStream);
    xStream << m_bUseLOF;
    if (m_bUseLOF) {

        xStream << m_fLOFWeight;
        xStream << m_bHasLOF;
        m_xLOFToPosition.WriteToChunkStream(xStream);
    }

    xStream << m_bUseOpenClosed;
    if (m_bUseOpenClosed) {

        xStream << m_fOCWeight;
        xStream << m_fOCIdealDistance;
    }

    xStream << m_bUseAvoid;
    if (m_bUseAvoid) {

        xStream << m_fAvoidWeight;
        m_xAvoidRange.WriteToChunkStream(xStream);
        m_xAvoidPosition.WriteToChunkStream(xStream);
    }
}
// pdbx: overlap: the first line entry of Asura_Navigation::FromToCombinedNFParams::IsBaseOrDerivativeOf is line 181, but line 178 is the first free one
// match: 0x00B6CD20
// Asura_Navigation::FromToCombinedNFParams::IsBaseOrDerivativeOf
bool Asura_Navigation::FromToCombinedNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == 10) ? true : Asura_Navigation::NavigationFunctorParams::IsBaseOrDerivativeOf(iNavFunctorParamsType);
} // pdbx: the closing brace's line entry is line 183






















































































































































































































// match: 0x00B6CDA0
// Asura_Navigation::FromToWithRangeNFParams::FromToWithRangeNFParams
Asura_Navigation::FromToWithRangeNFParams::FromToWithRangeNFParams()
    : Asura_Navigation::NavigationFunctorParams(11), m_xBasePos(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
{
    m_fIdealRange = 5.0f;
    m_fSmallerThanRangeMultiplier = 1.0f;
    m_fLargerThanRangeMultiplier = 1.0f;
} // pdbx: the closing brace's line entry is line 405
// pdbx: overlap: the first line entry of Asura_Navigation::FromToWithRangeNFParams::operator= is line 408, but line 408 is the first free one
// match: 0x00B6CF50
// Asura_Navigation::FromToWithRangeNFParams::operator=
Asura_Navigation::FromToWithRangeNFParams &Asura_Navigation::FromToWithRangeNFParams::operator=(const Asura_Navigation::FromToWithRangeNFParams &xRHS)
{
    Asura_Navigation::NavigationFunctorParams::operator=(xRHS);
    if (this != &xRHS) {
        m_xBasePos = xRHS.m_xBasePos;
        m_fIdealRange = xRHS.m_fIdealRange;
        m_fSmallerThanRangeMultiplier = xRHS.m_fSmallerThanRangeMultiplier;
        m_fLargerThanRangeMultiplier = xRHS.m_fLargerThanRangeMultiplier;
    }
    return *this;
} // pdbx: the closing brace's line entry is line 420
// pdbx: overlap: the first line entry of Asura_Navigation::FromToWithRangeNFParams::ReadFromChunkStream is line 423, but line 422 is the first free one
// match: 0x00B6D000
// Asura_Navigation::FromToWithRangeNFParams::ReadFromChunkStream
void Asura_Navigation::FromToWithRangeNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {
        return;
    }
    Asura_Navigation::NavigationFunctorParams::ReadFromChunkStream(xStream);
    m_xBasePos.ReadFromChunkStream(xStream);
    xReadHelper.Read<float>(0u, m_fIdealRange);
    xReadHelper.Read<float>(0u, m_fSmallerThanRangeMultiplier);
    xReadHelper.Read<float>(0u, m_fLargerThanRangeMultiplier);
} // pdbx: the closing brace's line entry is line 436
// pdbx: overlap: the first line entry of Asura_Navigation::FromToWithRangeNFParams::WriteToChunkStream is line 439, but line 437 is the first free one
// match: 0x00B6D120
// Asura_Navigation::FromToWithRangeNFParams::WriteToChunkStream
void Asura_Navigation::FromToWithRangeNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Navigation::NavigationFunctorParams::WriteToChunkStream(xStream);
    m_xBasePos.WriteToChunkStream(xStream);
    xStream << m_fIdealRange;
    xStream << m_fSmallerThanRangeMultiplier;
    xStream << m_fLargerThanRangeMultiplier;
} // pdbx: the closing brace's line entry is line 448
// pdbx: overlap: the first line entry of Asura_Navigation::FromToWithRangeNFParams::IsBaseOrDerivativeOf is line 451, but line 449 is the first free one
// match: 0x00B6D1E0
// Asura_Navigation::FromToWithRangeNFParams::IsBaseOrDerivativeOf
bool Asura_Navigation::FromToWithRangeNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == 11) ? true : Asura_Navigation::NavigationFunctorParams::IsBaseOrDerivativeOf(iNavFunctorParamsType);
} // pdbx: the closing brace's line entry is line 453





































































// match: 0x00B6D260
// Asura_Navigation::AwayFromNFParams::AwayFromNFParams
Asura_Navigation::AwayFromNFParams::AwayFromNFParams(const int iType)
    : Asura_Navigation::NavigationFunctorParams(iType), m_xAwayFromPos(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
{
    m_fDist = 20.0f;
} // pdbx: the closing brace's line entry is line 531
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromNFParams::operator= is line 534, but line 532 is the first free one
// match: 0x00B6D3F0
// Asura_Navigation::AwayFromNFParams::operator=
Asura_Navigation::AwayFromNFParams &Asura_Navigation::AwayFromNFParams::operator=(const Asura_Navigation::AwayFromNFParams &xRHS)
{
    Asura_Navigation::NavigationFunctorParams::operator=(xRHS);
    if (this != &xRHS) {
        m_xAwayFromPos = xRHS.m_xAwayFromPos;
        m_fDist = xRHS.m_fDist;
    }
    return *this;
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromNFParams::ReadFromChunkStream is line 547, but line 544 is the first free one
// match: 0x00B6D480
// Asura_Navigation::AwayFromNFParams::ReadFromChunkStream
void Asura_Navigation::AwayFromNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {
        return;
    }
    Asura_Navigation::NavigationFunctorParams::ReadFromChunkStream(xStream);

    m_xAwayFromPos.ReadFromChunkStream(xStream);
    xReadHelper.Read<float>(0u, m_fDist);
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromNFParams::WriteToChunkStream is line 561, but line 558 is the first free one
// match: 0x00B6D570
// Asura_Navigation::AwayFromNFParams::WriteToChunkStream
void Asura_Navigation::AwayFromNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Navigation::NavigationFunctorParams::WriteToChunkStream(xStream);
    m_xAwayFromPos.WriteToChunkStream(xStream);
    xStream << m_fDist;
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromNFParams::IsBaseOrDerivativeOf is line 571, but line 568 is the first free one
// match: 0x00B6D600
// Asura_Navigation::AwayFromNFParams::IsBaseOrDerivativeOf
bool Asura_Navigation::AwayFromNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == 50) ? true : Asura_Navigation::NavigationFunctorParams::IsBaseOrDerivativeOf(iNavFunctorParamsType);
} // pdbx: the closing brace's line entry is line 573












































































// match: 0x00B6D680
// Asura_Navigation::AwayFromCombinedNFParams::AwayFromCombinedNFParams
Asura_Navigation::AwayFromCombinedNFParams::AwayFromCombinedNFParams()
    : Asura_Navigation::AwayFromNFParams(51)
    , m_bUseLOF(false)
    , m_fLOFWeight(1.0f)
    , m_bHasLOF(false)
    , m_xLOFToPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
    , m_bUseOpenClosed(false)
    , m_fOCWeight(1.0f)
    , m_fOCIdealDistance(0.0f)
    , m_bUseAvoid(false)
    , m_fAvoidWeight(1.0f)
    , m_xAvoidRange(0.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xAvoidPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
{
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromCombinedNFParams::operator= is line 662, but line 666 is the first free one
// match: 0x00B6D910
// Asura_Navigation::AwayFromCombinedNFParams::operator=
Asura_Navigation::AwayFromCombinedNFParams &Asura_Navigation::AwayFromCombinedNFParams::operator=(const Asura_Navigation::AwayFromCombinedNFParams &xRHS)
{
    Asura_Navigation::AwayFromNFParams::operator=(xRHS);
    if (this != &xRHS) {
        m_bUseLOF = xRHS.m_bUseLOF;
        m_fLOFWeight = xRHS.m_fLOFWeight;
        m_bHasLOF = xRHS.m_bHasLOF;
        m_xLOFToPosition = xRHS.m_xLOFToPosition;
        m_bUseOpenClosed = xRHS.m_bUseOpenClosed;
        m_fOCWeight = xRHS.m_fOCWeight;
        m_fOCIdealDistance = xRHS.m_fOCIdealDistance;
        m_bUseAvoid = xRHS.m_bUseAvoid;
        m_fAvoidWeight = xRHS.m_fAvoidWeight;
        m_xAvoidRange = xRHS.m_xAvoidRange;
        m_xAvoidPosition = xRHS.m_xAvoidPosition;
    }
    return *this;
} // pdbx: the closing brace's line entry is line 681
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromCombinedNFParams::ReadFromChunkStream is line 684, but line 687 is the first free one
// match: 0x00B6DA40
// Asura_Navigation::AwayFromCombinedNFParams::ReadFromChunkStream
void Asura_Navigation::AwayFromCombinedNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {
        return;
    }
    Asura_Navigation::AwayFromNFParams::ReadFromChunkStream(xStream);
    xReadHelper.Read<bool>(0u, m_bUseLOF);
    if (m_bUseLOF) {
        xReadHelper.Read<float>(0u, m_fLOFWeight);
        xReadHelper.Read<bool>(0u, m_bHasLOF);
        m_xLOFToPosition.ReadFromChunkStream(xStream);
    }
    xReadHelper.Read<bool>(0u, m_bUseOpenClosed);
    if (m_bUseOpenClosed) {
        xReadHelper.Read<float>(0u, m_fOCWeight);
        xReadHelper.Read<float>(0u, m_fOCIdealDistance);
    }
    xReadHelper.Read<bool>(0u, m_bUseAvoid);
    if (m_bUseAvoid) {
        xReadHelper.Read<float>(0u, m_fAvoidWeight);
        m_xAvoidRange.ReadFromChunkStream(xStream);
        m_xAvoidPosition.ReadFromChunkStream(xStream);
    }
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromCombinedNFParams::WriteToChunkStream is line 718, but line 715 is the first free one
// match: 0x00B6DC20
// Asura_Navigation::AwayFromCombinedNFParams::WriteToChunkStream
void Asura_Navigation::AwayFromCombinedNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Navigation::AwayFromNFParams::WriteToChunkStream(xStream);
    xStream << m_bUseLOF;
    if (m_bUseLOF) {

        xStream << m_fLOFWeight;
        xStream << m_bHasLOF;
        m_xLOFToPosition.WriteToChunkStream(xStream);
    }

    xStream << m_bUseOpenClosed;
    if (m_bUseOpenClosed) {

        xStream << m_fOCWeight;
        xStream << m_fOCIdealDistance;
    }

    xStream << m_bUseAvoid;
    if (m_bUseAvoid) {

        xStream << m_fAvoidWeight;
        m_xAvoidRange.WriteToChunkStream(xStream);
        m_xAvoidPosition.WriteToChunkStream(xStream);
    }
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromCombinedNFParams::IsBaseOrDerivativeOf is line 748, but line 745 is the first free one
// match: 0x00B6DDA0
// Asura_Navigation::AwayFromCombinedNFParams::IsBaseOrDerivativeOf
bool Asura_Navigation::AwayFromCombinedNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == 51) ? true : Asura_Navigation::AwayFromNFParams::IsBaseOrDerivativeOf(iNavFunctorParamsType);
} // pdbx: the closing brace's line entry is line 750






















































































































































































































// match: 0x00B6DE20
// Asura_Navigation::AwayFromInDirNFParams::AwayFromInDirNFParams
Asura_Navigation::AwayFromInDirNFParams::AwayFromInDirNFParams()
    : Asura_Navigation::AwayFromNFParams(52), m_xDirection(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
{
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromInDirNFParams::operator= is line 973, but line 970 is the first free one
// match: 0x00B6DF90
// Asura_Navigation::AwayFromInDirNFParams::operator=
Asura_Navigation::AwayFromInDirNFParams &Asura_Navigation::AwayFromInDirNFParams::operator=(const Asura_Navigation::AwayFromInDirNFParams &xRHS)
{
    Asura_Navigation::AwayFromNFParams::operator=(xRHS);
    if (this != &xRHS) {
        m_xDirection = xRHS.m_xDirection;
    }

    return *this;
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromInDirNFParams::ReadFromChunkStream is line 985, but line 982 is the first free one
// match: 0x00B6E010
// Asura_Navigation::AwayFromInDirNFParams::ReadFromChunkStream
void Asura_Navigation::AwayFromInDirNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {
        return;
    }
    Asura_Navigation::AwayFromNFParams::ReadFromChunkStream(xStream);

    xReadHelper.Read<Axon_MetaValue>(0u, m_xDirection);
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromInDirNFParams::WriteToChunkStream is line 998, but line 995 is the first free one
// match: 0x00B6E0F0
// Asura_Navigation::AwayFromInDirNFParams::WriteToChunkStream
void Asura_Navigation::AwayFromInDirNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Navigation::AwayFromNFParams::WriteToChunkStream(xStream);
    xStream << m_xDirection;
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromInDirNFParams::IsBaseOrDerivativeOf is line 1007, but line 1004 is the first free one
// match: 0x00B6E170
// Asura_Navigation::AwayFromInDirNFParams::IsBaseOrDerivativeOf
bool Asura_Navigation::AwayFromInDirNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == 52) ? true : Asura_Navigation::AwayFromNFParams::IsBaseOrDerivativeOf(iNavFunctorParamsType);
} // pdbx: the closing brace's line entry is line 1009





























































// match: 0x00B6E1F0
// Asura_Navigation::AwayFromInRangeNFParams::AwayFromInRangeNFParams
Asura_Navigation::AwayFromInRangeNFParams::AwayFromInRangeNFParams()
    : Asura_Navigation::AwayFromNFParams(53)
    , m_fMaxDistanceFromCenter(20.0f)
    , m_xCentralPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
{
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromInRangeNFParams::operator= is line 1081, but line 1079 is the first free one
// match: 0x00B6E370
// Asura_Navigation::AwayFromInRangeNFParams::operator=
Asura_Navigation::AwayFromInRangeNFParams &Asura_Navigation::AwayFromInRangeNFParams::operator=(const Asura_Navigation::AwayFromInRangeNFParams &xRHS)
{
    Asura_Navigation::AwayFromNFParams::operator=(xRHS);
    if (this != &xRHS) {
        m_fMaxDistanceFromCenter = xRHS.m_fMaxDistanceFromCenter;
        m_xCentralPosition = xRHS.m_xCentralPosition;
    }
    return *this;
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromInRangeNFParams::ReadFromChunkStream is line 1094, but line 1091 is the first free one
// match: 0x00B6E400
// Asura_Navigation::AwayFromInRangeNFParams::ReadFromChunkStream
void Asura_Navigation::AwayFromInRangeNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {
        return;
    }
    Asura_Navigation::AwayFromNFParams::ReadFromChunkStream(xStream);

    xReadHelper.Read<float>(0u, m_fMaxDistanceFromCenter);
    xReadHelper.Read<Axon_MetaValue>(0u, m_xCentralPosition);
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromInRangeNFParams::WriteToChunkStream is line 1108, but line 1105 is the first free one
// match: 0x00B6E4F0
// Asura_Navigation::AwayFromInRangeNFParams::WriteToChunkStream
void Asura_Navigation::AwayFromInRangeNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Navigation::AwayFromNFParams::WriteToChunkStream(xStream);
    xStream << m_fMaxDistanceFromCenter;
    xStream << m_xCentralPosition;
}
// pdbx: overlap: the first line entry of Asura_Navigation::AwayFromInRangeNFParams::IsBaseOrDerivativeOf is line 1118, but line 1115 is the first free one
// match: 0x00B6E590
// Asura_Navigation::AwayFromInRangeNFParams::IsBaseOrDerivativeOf
bool Asura_Navigation::AwayFromInRangeNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == 53) ? true : Asura_Navigation::AwayFromNFParams::IsBaseOrDerivativeOf(iNavFunctorParamsType);
} // pdbx: the closing brace's line entry is line 1120

































































// match: 0x00B6E610
// Asura_Navigation::BreadthFirstNFParams::BreadthFirstNFParams
Asura_Navigation::BreadthFirstNFParams::BreadthFirstNFParams(const int iType)
    : Asura_Navigation::NavigationFunctorParams(iType)
{
    m_fRange = 20.0f;
} // pdbx: the closing brace's line entry is line 1193
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstNFParams::operator= is line 1196, but line 1194 is the first free one
// match: 0x00B6E750
// Asura_Navigation::BreadthFirstNFParams::operator=
Asura_Navigation::BreadthFirstNFParams &Asura_Navigation::BreadthFirstNFParams::operator=(const Asura_Navigation::BreadthFirstNFParams &xRHS)
{
    Asura_Navigation::NavigationFunctorParams::operator=(xRHS);
    if (this != &xRHS) {
        m_fRange = xRHS.m_fRange;
    }
    return *this;
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstNFParams::ReadFromChunkStream is line 1208, but line 1205 is the first free one
// match: 0x00B6E7D0
// Asura_Navigation::BreadthFirstNFParams::ReadFromChunkStream
void Asura_Navigation::BreadthFirstNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {
        return;
    }
    Asura_Navigation::NavigationFunctorParams::ReadFromChunkStream(xStream);

    xReadHelper.Read<float>(0u, m_fRange);
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstNFParams::WriteToChunkStream is line 1221, but line 1218 is the first free one
// match: 0x00B6E8B0
// Asura_Navigation::BreadthFirstNFParams::WriteToChunkStream
void Asura_Navigation::BreadthFirstNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Navigation::NavigationFunctorParams::WriteToChunkStream(xStream);
    xStream << m_fRange;
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstNFParams::IsBaseOrDerivativeOf is line 1230, but line 1227 is the first free one
// match: 0x00B6E930
// Asura_Navigation::BreadthFirstNFParams::IsBaseOrDerivativeOf
bool Asura_Navigation::BreadthFirstNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == 100) ? true : Asura_Navigation::NavigationFunctorParams::IsBaseOrDerivativeOf(iNavFunctorParamsType);
} // pdbx: the closing brace's line entry is line 1232


















// match: 0x00B6E9B0
// Asura_Navigation::BreadthFirstInDirNFParams::BreadthFirstInDirNFParams
Asura_Navigation::BreadthFirstInDirNFParams::BreadthFirstInDirNFParams(const int iType)
    : Asura_Navigation::BreadthFirstNFParams(iType), m_xDirection(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_CONSTANT)
{
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstInDirNFParams::operator= is line 1261, but line 1258 is the first free one
// match: 0x00B6EB20
// Asura_Navigation::BreadthFirstInDirNFParams::operator=
Asura_Navigation::BreadthFirstInDirNFParams &Asura_Navigation::BreadthFirstInDirNFParams::operator=(const Asura_Navigation::BreadthFirstInDirNFParams &xRHS)
{
    Asura_Navigation::BreadthFirstNFParams::operator=(xRHS);
    if (this != &xRHS) {
        m_xDirection = xRHS.m_xDirection;
    }

    return *this;
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstInDirNFParams::ReadFromChunkStream is line 1273, but line 1270 is the first free one
// match: 0x00B6EBA0
// Asura_Navigation::BreadthFirstInDirNFParams::ReadFromChunkStream
void Asura_Navigation::BreadthFirstInDirNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {
        return;
    }
    Asura_Navigation::BreadthFirstNFParams::ReadFromChunkStream(xStream);

    m_xDirection.ReadFromChunkStream(xStream);
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstInDirNFParams::WriteToChunkStream is line 1286, but line 1283 is the first free one
// match: 0x00B6EC80
// Asura_Navigation::BreadthFirstInDirNFParams::WriteToChunkStream
void Asura_Navigation::BreadthFirstInDirNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Navigation::BreadthFirstNFParams::WriteToChunkStream(xStream);
    m_xDirection.WriteToChunkStream(xStream);
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstInDirNFParams::IsBaseOrDerivativeOf is line 1295, but line 1292 is the first free one
// match: 0x00B6ED00
// Asura_Navigation::BreadthFirstInDirNFParams::IsBaseOrDerivativeOf
bool Asura_Navigation::BreadthFirstInDirNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == 101) ? true : Asura_Navigation::BreadthFirstNFParams::IsBaseOrDerivativeOf(iNavFunctorParamsType);
} // pdbx: the closing brace's line entry is line 1297




















































// match: 0x00B6ED80
// Asura_Navigation::BreadthFirstInDirToIdealNFParams::BreadthFirstInDirToIdealNFParams
Asura_Navigation::BreadthFirstInDirToIdealNFParams::BreadthFirstInDirToIdealNFParams()
    : Asura_Navigation::BreadthFirstInDirNFParams(102)
{
    m_fIdealDistance = 20.0f;
} // pdbx: the closing brace's line entry is line 1357
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstInDirToIdealNFParams::operator= is line 1360, but line 1358 is the first free one
// match: 0x00B6EEC0
// Asura_Navigation::BreadthFirstInDirToIdealNFParams::operator=
Asura_Navigation::BreadthFirstInDirToIdealNFParams &Asura_Navigation::BreadthFirstInDirToIdealNFParams::operator=(const Asura_Navigation::BreadthFirstInDirToIdealNFParams &xRHS)
{
    Asura_Navigation::BreadthFirstInDirNFParams::operator=(xRHS);
    if (this != &xRHS) {
        m_fIdealDistance = xRHS.m_fIdealDistance;
    }
    return *this;
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstInDirToIdealNFParams::ReadFromChunkStream is line 1372, but line 1369 is the first free one
// match: 0x00B6EF40
// Asura_Navigation::BreadthFirstInDirToIdealNFParams::ReadFromChunkStream
void Asura_Navigation::BreadthFirstInDirToIdealNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u)) {
        return;
    }
    Asura_Navigation::BreadthFirstInDirNFParams::ReadFromChunkStream(xStream);

    xReadHelper.Read<float>(0u, m_fIdealDistance);
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstInDirToIdealNFParams::WriteToChunkStream is line 1385, but line 1382 is the first free one
// match: 0x00B6F020
// Asura_Navigation::BreadthFirstInDirToIdealNFParams::WriteToChunkStream
void Asura_Navigation::BreadthFirstInDirToIdealNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Navigation::BreadthFirstInDirNFParams::WriteToChunkStream(xStream);
    xStream << m_fIdealDistance;
}
// pdbx: overlap: the first line entry of Asura_Navigation::BreadthFirstInDirToIdealNFParams::IsBaseOrDerivativeOf is line 1394, but line 1391 is the first free one
// match: 0x00B6F0A0
// Asura_Navigation::BreadthFirstInDirToIdealNFParams::IsBaseOrDerivativeOf
bool Asura_Navigation::BreadthFirstInDirToIdealNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == 102) ? true : Asura_Navigation::BreadthFirstInDirNFParams::IsBaseOrDerivativeOf(iNavFunctorParamsType);
} // pdbx: the closing brace's line entry is line 1396

// pdbx: globals the PDB places in Asura_Nav_Types_NFParams.obj (their lines are not recorded):
//   0x0191CD0C  const float Asura_Navigation::FromToCombinedNFParams::s_fMaxOCDistance;
//   0x0191CD10  const float Asura_Navigation::AwayFromCombinedNFParams::s_fMaxOCDistance;

// pdbx: functions the PDB places in Asura_Nav_Types_NFParams.obj whose lines are in other files (or that have none):
//   0x00B6C700  Asura_Navigation::NavigationFunctorParams::NavigationFunctorParams  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types_nfparams.h:60
//   0x00B6F120  Asura_Chunk_Stream_ReadHelper<0>::ReadAndCheckVersion  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:913
//   0x00B6F350  Asura_Chunk_Stream_ReadHelper<0>::Read<bool>  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:924
//   0x00B6F3E0  Asura_Chunk_Stream_ReadHelper<0>::Read<float>  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:924
//   0x00B6F470  Asura_Chunk_Stream_ReadHelper<0>::Read<Axon_MetaValue>  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:924
//   0x00B6F1D0  Asura_Any_Type::Asura_Any_Type<Asura_Vector_3>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:204
//   0x00B6F290  Asura_Any_Type::Asura_Any_Type<float>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:204
//   0x00B6C760  Asura_Navigation::FromToCombinedNFParams::`scalar deleting destructor'  (no line entries)
//   0x00B6C7D0  Asura_Navigation::FromToCombinedNFParams::~FromToCombinedNFParams  (no line entries)
//   0x00B6C850  Axon_MetaValue::~Axon_MetaValue  (no line entries)
//   0x00B6CE80  Asura_Navigation::FromToWithRangeNFParams::`scalar deleting destructor'  (no line entries)
//   0x00B6CEF0  Asura_Navigation::FromToWithRangeNFParams::~FromToWithRangeNFParams  (no line entries)
//   0x00B6D320  Asura_Navigation::AwayFromNFParams::`scalar deleting destructor'  (no line entries)
//   0x00B6D390  Asura_Navigation::AwayFromNFParams::~AwayFromNFParams  (no line entries)
//   0x00B6D820  Asura_Navigation::AwayFromCombinedNFParams::`scalar deleting destructor'  (no line entries)
//   0x00B6D890  Asura_Navigation::AwayFromCombinedNFParams::~AwayFromCombinedNFParams  (no line entries)
//   0x00B6DEC0  Asura_Navigation::AwayFromInDirNFParams::`scalar deleting destructor'  (no line entries)
//   0x00B6DF30  Asura_Navigation::AwayFromInDirNFParams::~AwayFromInDirNFParams  (no line entries)
//   0x00B6E2A0  Asura_Navigation::AwayFromInRangeNFParams::`scalar deleting destructor'  (no line entries)
//   0x00B6E310  Asura_Navigation::AwayFromInRangeNFParams::~AwayFromInRangeNFParams  (no line entries)
//   0x00B6E690  Asura_Navigation::BreadthFirstNFParams::`scalar deleting destructor'  (no line entries)
//   0x00B6E700  Asura_Navigation::BreadthFirstNFParams::~BreadthFirstNFParams  (no line entries)
//   0x00B6EA50  Asura_Navigation::BreadthFirstInDirNFParams::`scalar deleting destructor'  (no line entries)
//   0x00B6EAC0  Asura_Navigation::BreadthFirstInDirNFParams::~BreadthFirstInDirNFParams  (no line entries)
//   0x00B6EE00  Asura_Navigation::BreadthFirstInDirToIdealNFParams::`scalar deleting destructor'  (no line entries)
//   0x00B6EE70  Asura_Navigation::BreadthFirstInDirToIdealNFParams::~BreadthFirstInDirToIdealNFParams  (no line entries)
