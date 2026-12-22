#include "Sniper2_Sense_Vision.h"
#include "Animation/Asura_Hierarchy.h"
#include "Blackboard/Asura_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"





























// data: 0x01E626F0
static ValueAndName s_xKnowledgeTypes[Sniper2_Sense_Vision::MAX_TYPE_INFOS] = {
    { Sniper2_Sense_Vision::TYPE_INFO_NOT_SET, "Unknown" },
    { Sniper2_Sense_Vision::TYPE_INFO_ENEMY, "Enemy" },
    { Sniper2_Sense_Vision::TYPE_INFO_ALLY, "Ally" },
    { Sniper2_Sense_Vision::TYPE_INFO_DEAD, "Dead" },
};



// match: 0x014CE840
const Asura_String &Sniper2_Sense_Vision::GetTypeString(unsigned int uType)
{
    for (unsigned int u = 0; u <= TYPE_INFO_DEAD; ++u) {
        if (s_xKnowledgeTypes[u].m_uValue == uType) {
            return s_xKnowledgeTypes[u].m_xName;
        }
    }
    return s_xKnowledgeTypes[0].m_xName;
}







// match: 0x014CE8C0
Sniper2_Sense_Vision::Sniper2_Sense_Vision(Sniper2_Knowledge_System *pxKnowledgeSystem)
    : PARENT(pxKnowledgeSystem)
    , m_fRange(0.0f)
    , m_fTanFovX(1.0f)
    , m_fTanFovYUp(1.0f)
    , m_fTanFovYDown(1.0f)
    , m_fRangeModifier(1.0f)
    , m_xVisionList(4, false)
{
}
// match: 0x014CEB50
Sniper2_Sense_Vision::~Sniper2_Sense_Vision()
{
    DestroyAllKnowledge();
}
// match: 0x014CEBD0
void Sniper2_Sense_Vision::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion;
    xStream >> uChunkVersion;

    if (uChunkVersion > uCURRENT_CHUNK_VERSION) {



        ASURA_ASSERTF(false, "Sniper2_Sense_Vision::ReadFromChunkStream - unhandled chunk version (%u)", uChunkVersion);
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
            Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
            if (pxKnowledge != NULL) {
                pxKnowledge->ReadFromChunkStream(xStream);
                m_xVisionList.AddToList(pxKnowledge, true);
            } else {
                return;
            }
        }
    } else if (uChunkVersion == 0) {
        xStream >> m_fRangeModifier;
    }
}







// match: 0x014CEE20
void Sniper2_Sense_Vision::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_fRange;
    xStream << m_fTanFovX;
    xStream << m_fTanFovYUp;
    xStream << m_fTanFovYDown;
    xStream << m_fRangeModifier;
    xStream << m_xVisionList.GetNumEntries();

    for (Asura_Hashed_List_ConstIt<Sniper2_Knowledge> xKnowledgeIter(&m_xVisionList, true); !xKnowledgeIter.Done(); xKnowledgeIter.Next()) {
        xKnowledgeIter.GetCurrent()->WriteToChunkStream(xStream);
    }
}





// match: 0x014CEFA0
bool Sniper2_Sense_Vision::IsPointInFrustum(const Asura_Vector_3 &xPoint)
{
    if (xPoint.z < 0.0f) {
        return false;
    }

    const float fZX = xPoint.z * m_fTanFovX;
    if (xPoint.x - fZX > 0.0f || -xPoint.x - fZX > 0.0f) {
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
















// match: 0x014CF0F0
void Sniper2_Sense_Vision::DestroyAllKnowledge()
{
    Asura_Hashed_List_Deleter_It<Sniper2_Knowledge> xVisionListIter(&m_xVisionList);
    while (!xVisionListIter.Done()) {
        Sniper2_Knowledge *pxToDelete = xVisionListIter.GetCurrent();
        if (pxToDelete != NULL) {
            xVisionListIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxToDelete);
        }
    }
}


// match: 0x014CF1F0
Sniper2_Knowledge *Sniper2_Sense_Vision::GetKnowledgeByID(unsigned int uKnowledgeID)
{
    Asura_Hashed_List_It<Sniper2_Knowledge> xIt(&m_xVisionList, true);
    while (!xIt.Done()) {
        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();
        if (pxKnowledge != NULL && pxKnowledge->m_uKnowledgeID == uKnowledgeID) {
            return pxKnowledge;
        }
        xIt.Next();
    }
    return NULL;
}
































































































// match: 0x014CF300
bool Sniper2_Sense_Vision::DoesHaveMoreRecentKnowledgeOf(unsigned int uGuid, float fAge)
{
    Asura_Hashed_List_ConstIt<Sniper2_Knowledge> xVisionIter(GetList(), true);
    while (!xVisionIter.Done()) {
        const Sniper2_Knowledge *pxKnowledge = xVisionIter.GetCurrent();
        if (pxKnowledge->GetGuid() == uGuid) {
            if (pxKnowledge->m_fAge < fAge) {
                return true;
            }
        }
        xVisionIter.Next();
    }
    return false;
}
