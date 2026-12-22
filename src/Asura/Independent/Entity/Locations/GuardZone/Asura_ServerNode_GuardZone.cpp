#include "Entity/Locations/GuardZone/Asura_ServerNode_GuardZone.h"
#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"
#include "Core/Asura_OrientedVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"


























// match: 0x00DD8FD0
// Asura_ServerNode_GuardZone::Asura_ServerNode_GuardZone
Asura_ServerNode_GuardZone::Asura_ServerNode_GuardZone(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Node(usClassification, uGuid), m_iNumGuardPoints(0), m_puGuardPointGuids(NULL)
{
    m_fRadius = 5.0f;
    m_bUseAdvancedVolumes = false;
    m_iNumVolumes = 0;
    m_pxVolumes = NULL;
}

// match: 0x00DD9100
// Asura_ServerNode_GuardZone::~Asura_ServerNode_GuardZone
Asura_ServerNode_GuardZone::~Asura_ServerNode_GuardZone()
{
    delete[] m_puGuardPointGuids;
    delete[] m_pxVolumes;
}
// match: 0x00DD91A0
Asura_Entity *Asura_ServerNode_GuardZone::Create(unsigned int uGuid)
{
    return new Asura_ServerNode_GuardZone(AsuraEntityClass_GuardZone, uGuid);
}
// match: 0x00DD9250
void Asura_ServerNode_GuardZone::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerNode_GuardZone *const pxGuardZone = new Asura_ServerNode_GuardZone(AsuraEntityClass_GuardZone, uGuid);
    if (pxGuardZone != NULL) {
        pxGuardZone->ReadFromChunkStream(xStream);
    }
}
// match: 0x00DD9320
// stop: relocation CRC (bytes exact, ucIgnore/$LN label numbering differs)
void Asura_ServerNode_GuardZone::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    Asura_ServerEntity_Node::ReadFromChunkStream(xStream);

    if (iVersion == 2) {
        xStream >> m_iNumGuardPoints;






        if (m_iNumGuardPoints > 0) {
            m_puGuardPointGuids = new unsigned int[m_iNumGuardPoints];
            for (int i = 0; i < m_iNumGuardPoints; i++)
                xStream >> m_puGuardPointGuids[i];

        }

        xStream >> m_fRadius;

        {
            unsigned int uUseAdvancedVolumes;
            xStream >> uUseAdvancedVolumes;
            m_bUseAdvancedVolumes = (uUseAdvancedVolumes != 0) ? true : false;
        }

        xStream >> m_iNumVolumes;



        if (m_iNumVolumes > 0) {
            m_pxVolumes = new Asura_OrientedVolume[m_iNumVolumes];
            for (int i = 0; i < m_iNumVolumes; i++) {
                xStream >> m_pxVolumes[i].m_xBox;
                xStream >> m_pxVolumes[i].m_xOrient;
            }
        }
        return;
    }
    if (iVersion == 1) {
        xStream >> m_iNumGuardPoints;



        if (m_iNumGuardPoints > 0) {
            m_puGuardPointGuids = new unsigned int[m_iNumGuardPoints];
            for (int i = 0; i < m_iNumGuardPoints; i++)
                xStream >> m_puGuardPointGuids[i];

        }

        xStream >> m_fRadius;
        xStream >> m_bUseAdvancedVolumes;

        xStream >> m_iNumVolumes;




        if (m_iNumVolumes > 0) {
            m_pxVolumes = new Asura_OrientedVolume[m_iNumVolumes];
            for (int i = 0; i < m_iNumVolumes; i++) {
                xStream >> m_pxVolumes[i].m_xBox;
                xStream >> m_pxVolumes[i].m_xOrient;
            }
        }
        return;
    }
    if (iVersion == 0) {
        xStream >> m_iNumGuardPoints;



        if (m_iNumGuardPoints > 0) {
            m_puGuardPointGuids = new unsigned int[m_iNumGuardPoints];
            for (int i = 0; i < m_iNumGuardPoints; i++)
                xStream >> m_puGuardPointGuids[i];

        }

        xStream >> m_fRadius;
        return;
    }


    ASURA_ASSERTF(false, "Asura_ServerNode_GuardZone::ReadFromChunkStream - unhandled chunk version (%d)", iVersion);
}

// match: 0x00DD9970
// Asura_ServerNode_GuardZone::WriteToChunkStream
void Asura_ServerNode_GuardZone::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);
    Asura_ServerEntity_Node::WriteToChunkStream(xStream);

    xStream << m_iNumGuardPoints;
    for (int i = 0; i < m_iNumGuardPoints; i++) {
        xStream << m_puGuardPointGuids[i];
    }

    xStream << m_fRadius;
    xStream << static_cast<unsigned int>(m_bUseAdvancedVolumes ? 1 : 0);

    int iNumOfVolumesToWriteOut = m_bUseAdvancedVolumes ? m_iNumVolumes : 0;
    xStream << iNumOfVolumesToWriteOut;
    for (int i = 0; i < iNumOfVolumesToWriteOut; i++) {
        xStream << m_pxVolumes[i].m_xBox;
        xStream << m_pxVolumes[i].m_xOrient;
    }
}










// match: 0x00DD9B00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_ServerNode_OrientedNode *Asura_ServerNode_GuardZone::GetRandomUnoccupiedGuardPoint() const
{
    Asura_ServerNode_OrientedNode **apxOrientedNodes = new Asura_ServerNode_OrientedNode *[m_iNumGuardPoints];
    if (apxOrientedNodes == NULL) {
        return NULL;
    }
    Asura_Mem::Set(apxOrientedNodes, 0, sizeof(Asura_ServerNode_OrientedNode *) * m_iNumGuardPoints);

    int iNumUnoccupiedGPs = 0;
    for (int i = 0; i < m_iNumGuardPoints; i++) {
        Asura_ServerNode_OrientedNode *pxGuardPoint = static_cast<Asura_ServerNode_OrientedNode *>(Asura_ServerEntity_Node::FindEntity(m_puGuardPointGuids[i]));
        if (pxGuardPoint != NULL && pxGuardPoint->IsAvailable()) {
            apxOrientedNodes[i] = pxGuardPoint;
            iNumUnoccupiedGPs++;
        }

    }

    if (iNumUnoccupiedGPs == 0) {
        delete[] apxOrientedNodes;
        return NULL;
    }
    int iRandomUnoccupiedGP = Asura_Random::GetInt(0, iNumUnoccupiedGPs - 1);
    for (int i = 0; i < m_iNumGuardPoints; i++) {
        if (apxOrientedNodes[i] != NULL && iRandomUnoccupiedGP-- == 0) {
            Asura_ServerNode_OrientedNode *pxGuardPoint = apxOrientedNodes[i];
            delete[] apxOrientedNodes;
            return pxGuardPoint;
        }
    }



    ASURA_ASSERT(false, "Asura_ServerNode_GuardZone::GetRandomUnoccupiedGuardPoint - algorithm error");
    delete[] apxOrientedNodes;
    return NULL;
}

// match: 0x00DD9E20
// Asura_ServerNode_GuardZone::IsBaseOrDerivativeOf
bool Asura_ServerNode_GuardZone::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == AsuraEntityClass_GuardZone) {
        return true;
    }
    return Asura_ServerEntity_Node::IsBaseOrDerivativeOf(usClassification);
}
