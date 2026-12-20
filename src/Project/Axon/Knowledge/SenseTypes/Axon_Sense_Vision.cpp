#include "Axon_Sense_Vision.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Axon_Knowledge.h"
#include "Knowledge/Axon_Knowledge_System.h"

























// match: 0x01891030
Axon_Sense_Vision::Axon_Sense_Vision(Axon_Knowledge_System<Axon_Knowledge> *pxKnowledgeSystem)
    : Axon_Sense<Axon_Knowledge>(pxKnowledgeSystem)
    , m_fRange(0.0f)
    , m_fTanFovX(1.0f)
    , m_fTanFovYUp(1.0f)
    , m_fTanFovYDown(1.0f)
    , m_fRangeModifier(1.0f)
    , m_xVisionList(4, false)
{
}

// match: 0x01891240
Axon_Sense_Vision::~Axon_Sense_Vision()
{
    DestroyAllKnowledge();
}

// match: 0x018912C0
// stop: relocation CRC 0xD8629629 vs 0x0251851A (data CRC and all instructions/referents identical; ucIgnore scope 5 vs 6)
void Axon_Sense_Vision::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion;
    xStream >> uChunkVersion;

    if (uChunkVersion > uCURRENT_CHUNK_VERSION) {



        ASURA_ASSERTF(false, "Axon_Sense_Vision::ReadFromChunkStream - unhandled chunk version (%u)", uChunkVersion);
        return;
    }

    if (uChunkVersion == 1) {
        xStream >> m_fRange;
        xStream >> m_fTanFovX;
        xStream >> m_fTanFovYUp;
        xStream >> m_fTanFovYDown;
        xStream >> m_fRangeModifier;

        int iNumKnowledgeEntries;
        xStream >> iNumKnowledgeEntries;

        for (int i = 0; i < iNumKnowledgeEntries; ++i) {
            Axon_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
            if (pxKnowledge != NULL) {
                pxKnowledge->ReadFromChunkStream(xStream);
                m_xVisionList.AddToList(pxKnowledge, true);
            } else {
                return;
            }
        }
        return;
    }

    if (uChunkVersion == 0) {
        xStream >> m_fRangeModifier;
    }
}

// match: 0x01891510
void Axon_Sense_Vision::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_fRange;
    xStream << m_fTanFovX;
    xStream << m_fTanFovYUp;
    xStream << m_fTanFovYDown;
    xStream << m_fRangeModifier;
    xStream << m_xVisionList.GetNumEntries();

    for (Asura_Hashed_List_ConstIt<Axon_Knowledge> xKnowledgeIter(&m_xVisionList, true); !xKnowledgeIter.Done(); xKnowledgeIter.Next()) {
        xKnowledgeIter.GetCurrent()->WriteToChunkStream(xStream);
    }
}

// match: 0x01891690
bool Axon_Sense_Vision::ShouldCullOnRange(const float fRange, const Asura_Vector_3 &xToEntity)
{
    return (fRange > m_fRange * m_fRangeModifier);
}

// match: 0x01891710
bool Axon_Sense_Vision::ShouldCullOnFOV(const float fRange, const Asura_Vector_3 &xToEntity)
{
    Asura_Matrix_3x3 xOrientMatrix;
    Asura_Maths::OrientationFromDirection(xOrientMatrix, m_xDirection);
    Asura_Vector_3 xLocalSpacePoint = xOrientMatrix.ApplyTranspose(xToEntity);
    return !IsPointInFrustum(xLocalSpacePoint);
}

// match: 0x01891830
bool Axon_Sense_Vision::IsPointInFrustum(const Asura_Vector_3 &xPoint)
{
    if (xPoint.z < 0.0f) {
        return false;
    }

    const float fZX = xPoint.z * m_fTanFovX;
    if ((xPoint.x - fZX > 0.0f) || (-xPoint.x - fZX > 0.0f)) {
        return false;
    }

    if (xPoint.y < 0.0f) {
        const float fZY = xPoint.z * m_fTanFovYUp;
        if (-xPoint.y - fZY > 0.0f) {
            return false;
        }
    } else {
        const float fZY = xPoint.z * m_fTanFovYDown;
        if (xPoint.y - fZY > 0.0f) {
            return false;
        }
    }

    return true;
}

// match: 0x01891980
void Axon_Sense_Vision::DestroyAllKnowledge()
{
    Asura_Hashed_List_Deleter_It<Axon_Knowledge> xVisionListIter(&m_xVisionList);
    while (!xVisionListIter.Done()) {
        Axon_Knowledge *pxToDelete = xVisionListIter.GetCurrent();
        if (pxToDelete != NULL) {
            xVisionListIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxToDelete);
        }
    }
}
