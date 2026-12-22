#include "Zone/Asura_Zone_Controller.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_AABB_Tree.h"

#define ASURA_ZONE_CONTROLLER_VERSION 1

// data: 0x01E5CC8C
static float g_fFoundZonePriority;
// data: 0x01E5CC90
static int g_iFoundZoneIndex;
// data: 0x01E5CC94
static const Asura_Zone_Controller *g_pxCurrentZoneController;








// data: 0x01E5CCA0
static Asura_Vector_3 g_xTestPosition;




// match: 0x013BD740
Asura_Zone_Controller::Asura_Zone_Controller()
{
    Initialise();
}

// match: 0x013BD890
void Asura_Zone_Controller::Initialise()
{
    m_iNumberOfZones = 0;
    m_ppxZones = NULL;
    m_iPreviousZoneIndex = -1;
    m_pxVolumeTree = NULL;
    m_iNumberOfVolumes = 0;
}

// match: 0x013BD910
Asura_Zone_Controller::~Asura_Zone_Controller()
{
    Shutdown();
}

// match: 0x013BD970
void Asura_Zone_Controller::Shutdown()
{
    for (int i = 0; i < m_iNumberOfZones; ++i) {
        delete m_ppxZones[i];
    }
    delete[] m_ppxZones;
    delete m_pxVolumeTree;
}

// match: 0x013BDAC0
void Asura_Zone_Controller::Reset()
{
    Shutdown();
    Initialise();
}

// match: 0x013BDB20
const Asura_Zone *Asura_Zone_Controller::GetZoneFromPosition(const Asura_Vector_3 &xPos) const
{
    if (UseMostRecentZoneByDefault() && m_iPreviousZoneIndex >= 0 && m_iPreviousZoneIndex < m_iNumberOfZones) {
        if (m_ppxZones[m_iPreviousZoneIndex]->Contains(xPos)) {
            return m_ppxZones[m_iPreviousZoneIndex];
        }
    }

    if (m_pxVolumeTree) {
        g_xTestPosition = xPos;
        g_pxCurrentZoneController = this;
        g_iFoundZoneIndex = -1;
        g_fFoundZonePriority = 0.0f;

        Asura_Bounding_Box xTestBox;
        xTestBox.MinX = xTestBox.MaxX = g_xTestPosition.x;
        xTestBox.MinY = xTestBox.MaxY = g_xTestPosition.y;
        xTestBox.MinZ = xTestBox.MaxZ = g_xTestPosition.z;

        m_pxVolumeTree->TestTree(xTestBox, VolumeTreeCallback);

        g_pxCurrentZoneController = NULL;

        if (g_iFoundZoneIndex >= 0) {
            m_iPreviousZoneIndex = g_iFoundZoneIndex;
            return m_ppxZones[m_iPreviousZoneIndex];
        }
    }

    if (m_iNumberOfZones) {
        if (m_ppxZones[0]->IsDefaultZone()) {
            return m_ppxZones[0];
        }
    }

    return NULL;
}













// match: 0x013BDD90
const Asura_Zone *Asura_Zone_Controller::GetZoneByID(const unsigned int uZoneID) const
{
    for (int i = 0; i < m_iNumberOfZones; ++i) {
        if (m_ppxZones[i]->GetZoneID() == uZoneID) {
            return m_ppxZones[i];
        }
    }
    return NULL;
}

// match: 0x013BDE70
Asura_Zone *Asura_Zone_Controller::GetZoneByID(const unsigned int uZoneID)
{
    for (int i = 0; i < m_iNumberOfZones; ++i) {
        if (m_ppxZones[i]->GetZoneID() == uZoneID) {
            return m_ppxZones[i];
        }
    }
    return NULL;
}



// match: 0x013BDF10
const Asura_Zone *Asura_Zone_Controller::GetZoneByIndex(int iIndex) const
{
    ASURA_ASSERT(iIndex>=0 && iIndex<m_iNumberOfZones, "Invalid zone index");
    return m_ppxZones[iIndex];
}
// match: 0x013BDFD0
Asura_Zone *Asura_Zone_Controller::GetZoneByIndex(int iIndex)
{
    ASURA_ASSERT(iIndex>=0 && iIndex<m_iNumberOfZones, "Invalid zone index");
    return m_ppxZones[iIndex];
}
// match: 0x013BE090
void Asura_Zone_Controller::InitialiseFromChunkBuffer(const char *&pcChunkBuffer)
{
    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    Asura_Zone_Controller::ReadFromChunkStream(xStream);
}
// match: 0x013BE140
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Zone_Controller::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    ASURA_ASSERTF(iVersion<=ASURA_ZONE_CONTROLLER_VERSION, "Unknown chunk version %d in Asura_Zone_Controller", iVersion);

    int iNumberOfZones;
    xStream >> iNumberOfZones;

    if (iNumberOfZones) {

        m_ppxZones = new Asura_Zone *[iNumberOfZones];
        for (int i = 0; i < iNumberOfZones; ++i) {

            m_ppxZones[i] = AllocateZone(true);

            ASURA_ASSERT(m_ppxZones[i], "");
            m_ppxZones[i]->ReadFromChunkStream(xStream);
        }
    }
    m_iNumberOfZones = iNumberOfZones;

    if (iVersion >= 1) {

        int iNumberOfVolumes;
        xStream >> iNumberOfVolumes;
        if (iNumberOfVolumes) {




            Asura_AABB_Tree *pxTree = m_pxVolumeTree = new Asura_AABB_Tree;
            if (iNumberOfVolumes > 1) {


                pxTree->Nodes = new Asura_AABB_Tree_Node[iNumberOfVolumes - 1];
            } else {
                pxTree->Nodes = NULL;
            }
            xStream >> pxTree->RootBoundingBox;
            Asura_AABB_Tree_Node *pxNode = pxTree->Nodes;
            for (int i = 0; i < iNumberOfVolumes - 1; ++i, ++pxNode) {
                pxNode->ReadFromChunkStream(xStream);
            }
        }
        m_iNumberOfVolumes = iNumberOfVolumes;
    } else {








        ASURA_ASSERT(0, "Loading an old version of an Asura_Zone_Controller. The level will need to be re-exported");
    }
}




































































































// match: 0x013BE5D0
bool Asura_Zone_Controller::VolumeTreeCallback(unsigned short usIndex)
{
    int iVolumeIndex = usIndex;
    for (int i = 0; i < g_pxCurrentZoneController->m_iNumberOfZones; ++i) {
        const Asura_Zone *pxZone = g_pxCurrentZoneController->m_ppxZones[i];
        if (iVolumeIndex < pxZone->GetNumberOfVolumes()) {
            if (pxZone->Contains(g_xTestPosition, iVolumeIndex)) {
                if (g_pxCurrentZoneController->UsePriorityForOverlaps()) {
                    float fPriority = pxZone->GetPriority(iVolumeIndex);
                    if (g_iFoundZoneIndex == -1 || fPriority > g_fFoundZonePriority) {
                        g_iFoundZoneIndex = i;
                        g_fFoundZonePriority = fPriority;
                    }
                    return true;
                } else {
                    g_iFoundZoneIndex = i;
                    return false;
                }
            }
        } else {
            iVolumeIndex -= pxZone->GetNumberOfVolumes();
            if (iVolumeIndex < 0) {


















                ASURA_ASSERT(0, "Invalid index when testing volume tree for Asura_Zone_Controller");
                break;
            }
        }
    }
    return true;
}
