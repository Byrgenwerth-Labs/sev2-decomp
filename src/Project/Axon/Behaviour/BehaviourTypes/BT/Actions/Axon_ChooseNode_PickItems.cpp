#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_PickItems.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_ScoreItems.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_SortAndSearch.h"
#include "Debugging/Asura_Assert.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_Scheduler.h"
#include "Entity/Asura_Entity_Property.h"
#include "Rendering/Asura_Colour.h"
#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Core/Axon_System.h"




























// match: 0x01829380
static int SortODScoresLargestToSmallest(const void *pOne, const void *pTwo)
{
    const Axon_ChooseNode_ObjectData *pxOne = static_cast<const Axon_ChooseNode_ObjectData *>(pOne);
    const Axon_ChooseNode_ObjectData *pxTwo = static_cast<const Axon_ChooseNode_ObjectData *>(pTwo);

    if (pxOne->GetScore() < pxTwo->GetScore()) {
        return 1;
    } else if (pxOne->GetScore() > pxTwo->GetScore()) {
        return -1;
    } else {
        return 0;
    }
}











// match: 0x01828080
Axon_ChooseNode_PickItem::Axon_ChooseNode_PickItem(const unsigned int uType) : m_uType(uType)
{
}

// match: 0x01828210
Axon_ChooseNode_PickItem::Axon_ChooseNode_PickItem(const Axon_ChooseNode_PickItem &xRHS) : m_uType(xRHS.m_uType)
{
}
// match: 0x01828270
void Axon_ChooseNode_PickItem::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_PickItem::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}


// match: 0x01828390
void Axon_ChooseNode_PickItem::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
}

// match: 0x018283F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_ChooseNode_PickItem *Axon_ChooseNode_PickItem::Create(const unsigned int uType)
{
    Axon_ChooseNode_PickItem *pxPickItem = Project_Create(uType);
    if (pxPickItem != NULL) {

        return pxPickItem;
    }

    switch (uType) {
    case 0:
    {

        return new Axon_ChooseNode_PickItem_Best;
    }
    case 1:
    {

        return new Axon_ChooseNode_PickItem_TopX;
    }
    case 2:
    {

        return new Axon_ChooseNode_PickItem_TopXPercent;
    }
    case 3:
    {

        return new Axon_ChooseNode_PickItem_TopXScorePercent;
    }
    default:
    {

        ASURA_ASSERTF(false, "Axon_ChooseNode_PickItem::Create - unhandled item type (%u)", uType);
        return NULL;
    }
    }
}
// match: 0x018286B0
void Axon_ChooseNode_PickItem::Destroy(Axon_ChooseNode_PickItem *pxPickItem)
{
    delete pxPickItem;
}






































// match: 0x01828750
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Axon_ChooseNode_PickItem &xValue)
{
    xValue.ReadFromChunkStream(xStream);
    return xStream;
}
// match: 0x018287C0
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Axon_ChooseNode_PickItem &xValue)
{
    xValue.WriteToChunkStream(xStream);
    return xStream;
}







// match: 0x01828830
Axon_ChooseNode_PickItem_Best::Axon_ChooseNode_PickItem_Best() : PARENT(0)
{
}

// match: 0x01828A00
Axon_ChooseNode_PickItem_Best::Axon_ChooseNode_PickItem_Best(const Axon_ChooseNode_PickItem_Best &xRHS) : PARENT(xRHS)
{
}
// match: 0x01828A70
void Axon_ChooseNode_PickItem_Best::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return;
    }
    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x01828B30
void Axon_ChooseNode_PickItem_Best::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01828BA0
bool Axon_ChooseNode_PickItem_Best::Pick(Axon_ChooseNode_ObjectData *const axODs, const unsigned int uNumODs, unsigned int &uChosenIndex)
{
    float fBestScore = -1.0f;
    unsigned int uNumBestNodes = 0;

    for (unsigned int uODIndex = 0; uODIndex < uNumODs; ++uODIndex) {
        const Axon_ChooseNode_ObjectData &xOD = axODs[uODIndex];
        if (xOD.GetScore() > fBestScore) {
            fBestScore = xOD.GetScore();
            uNumBestNodes = 0;
            axODs[uNumBestNodes++] = xOD;
        } else if (xOD.GetScore() == fBestScore) {
            axODs[uNumBestNodes++] = xOD;
        }
    }

    if (uNumBestNodes == 1) {
        uChosenIndex = 0;
        return true;
    } else if (uNumBestNodes > 1) {
        uChosenIndex = Asura_Random::GetIntU(0, uNumBestNodes - 1);
        return true;
    }

    return false;
}





















// match: 0x01828D70
Axon_ChooseNode_PickItem_TopX::Axon_ChooseNode_PickItem_TopX()
    : PARENT(1)
    , m_xCount(5, Axon_MetaValue::METATYPE_CONSTANT)
    , m_iCount(5)
{
}
// match: 0x01828FB0
Axon_ChooseNode_PickItem_TopX::Axon_ChooseNode_PickItem_TopX(const Axon_ChooseNode_PickItem_TopX &xRHS)
    : PARENT(xRHS)
    , m_xCount(xRHS.m_xCount)
    , m_iCount(xRHS.m_iCount)
{
}
// match: 0x01829040
void Axon_ChooseNode_PickItem_TopX::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return;
    }
    PARENT::ReadFromChunkStream(xStream);
    xHelper.Read(0, m_xCount);
}



// match: 0x01829110
void Axon_ChooseNode_PickItem_TopX::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xCount;
}


// match: 0x01829190
bool Axon_ChooseNode_PickItem_TopX::PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
    if (!PARENT::PrePickInitialise(xOwnerBehaviour)) {
        return false;
    }

    Asura_Any_Type xValue;
    return m_xCount.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) && xValue.CopyTo(m_iCount);
}


// match: 0x018292C0
bool Axon_ChooseNode_PickItem_TopX::Pick(Axon_ChooseNode_ObjectData *const axODs, const unsigned int uNumODs, unsigned int &uChosenIndex)
{
    Asura_SortAndSearch::Quicksort(axODs, uNumODs, SortODScoresLargestToSmallest);
    const unsigned int uPickCount = Asura_Maths::ClampToRange<unsigned int>(m_iCount, 1, uNumODs);
    uChosenIndex = Asura_Random::GetIntU(0, uPickCount - 1);
    return true;
}


























































































// match: 0x01829440
Axon_ChooseNode_PickItem_TopXPercent::Axon_ChooseNode_PickItem_TopXPercent()
    : PARENT(2)
    , m_xPercent(10.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_fPercent(10.0f)
{
}
// match: 0x01829690
Axon_ChooseNode_PickItem_TopXPercent::Axon_ChooseNode_PickItem_TopXPercent(const Axon_ChooseNode_PickItem_TopXPercent &xRHS)
    : PARENT(xRHS)
    , m_xPercent(xRHS.m_xPercent)
    , m_fPercent(xRHS.m_fPercent)
{
}
// match: 0x01829720
void Axon_ChooseNode_PickItem_TopXPercent::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return;
    }
    PARENT::ReadFromChunkStream(xStream);
    xHelper.Read(0, m_xPercent);
}



// match: 0x018297F0
void Axon_ChooseNode_PickItem_TopXPercent::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xPercent;
}


// match: 0x01829870
bool Axon_ChooseNode_PickItem_TopXPercent::PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
    if (!PARENT::PrePickInitialise(xOwnerBehaviour)) {
        return false;
    }

    Asura_Any_Type xValue;
    return m_xPercent.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) && xValue.CopyTo(m_fPercent);
}


// match: 0x018299A0
bool Axon_ChooseNode_PickItem_TopXPercent::Pick(Axon_ChooseNode_ObjectData *const axODs, const unsigned int uNumODs, unsigned int &uChosenIndex)
{
    Asura_SortAndSearch::Quicksort(axODs, uNumODs, SortODScoresLargestToSmallest);
    const float fPickPercent = Asura_Maths::ClampToRange<float>(m_fPercent, 1.0f, 100.0f);
    const unsigned int uPickCount = Asura_Maths::ClampToRange<unsigned int>(Asura_Maths::FloatToInt_Near(fPickPercent * 0.01f * uNumODs), 1, uNumODs);
    uChosenIndex = Asura_Random::GetIntU(0, uPickCount - 1);
    return true;
}





























































































// match: 0x01829B70
Axon_ChooseNode_PickItem_TopXScorePercent::Axon_ChooseNode_PickItem_TopXScorePercent()
    : PARENT(3)
    , m_xPercent(10.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_fPercent(10.0f)
{
}
// match: 0x01829DC0
Axon_ChooseNode_PickItem_TopXScorePercent::Axon_ChooseNode_PickItem_TopXScorePercent(const Axon_ChooseNode_PickItem_TopXScorePercent &xRHS)
    : PARENT(xRHS)
    , m_xPercent(xRHS.m_xPercent)
    , m_fPercent(xRHS.m_fPercent)
{
}
// match: 0x01829E50
void Axon_ChooseNode_PickItem_TopXScorePercent::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return;
    }
    PARENT::ReadFromChunkStream(xStream);
    xHelper.Read(0, m_xPercent);
}



// match: 0x01829F20
void Axon_ChooseNode_PickItem_TopXScorePercent::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xPercent;
}


// match: 0x01829FA0
bool Axon_ChooseNode_PickItem_TopXScorePercent::PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
    if (!PARENT::PrePickInitialise(xOwnerBehaviour)) {
        return false;
    }

    Asura_Any_Type xValue;
    return m_xPercent.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) && xValue.CopyTo(m_fPercent);
}


// match: 0x0182A0D0
bool Axon_ChooseNode_PickItem_TopXScorePercent::Pick(Axon_ChooseNode_ObjectData *const axODs, const unsigned int uNumODs, unsigned int &uChosenIndex)
{
    Asura_SortAndSearch::Quicksort(axODs, uNumODs, SortODScoresLargestToSmallest);
    const float fPickPercent = Asura_Maths::ClampToRange<float>(m_fPercent, 0.0f, 100.0f);
    const float fTopScore = axODs[0].GetScore();
    const float fPassScore = (100.0f - fPickPercent) * 0.01f * fTopScore;

    unsigned int uODIndex = 1;
    while (uODIndex < uNumODs && axODs[uODIndex].GetScore() >= fPassScore) {
        ++uODIndex;
    }

    uChosenIndex = Asura_Random::GetIntU(0, uODIndex - 1);
    return true;
}
