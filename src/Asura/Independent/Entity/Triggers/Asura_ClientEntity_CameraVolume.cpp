#include "Entity/Triggers/Asura_ClientEntity_CameraVolume.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_OrientedVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Volume/Asura_Volume_Cuboid.h"

// data: 0x01956514
const int Asura_CameraMultiVolume::s_iCurrentChunkVersion = 2;
// data: 0x01956518
const int Asura_ClientEntity_CameraVolume::s_iCurrentChunkVersion = 1;
























// data: 0x01BA3530
Asura_Hashed_List<Asura_ClientEntity_CameraVolume> Asura_ClientEntity_CameraVolume::s_xList(4);

// match: 0x00E6D410
Asura_CameraMultiVolume::Asura_CameraMultiVolume()
    : m_iNumOBB(0)
    , m_pxVolumes(NULL)
    , m_iPriority(50)
{
}

// match: 0x00E6D4F0
Asura_CameraMultiVolume::~Asura_CameraMultiVolume()
{
    delete[] m_pxVolumes;
}







// match: 0x00E6D570
void Asura_CameraMultiVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion = 0;
    xStream >> iChunkVersion;
    if (iChunkVersion < 0 || iChunkVersion > s_iCurrentChunkVersion) {



        ASURA_ASSERT(false, "Asura_CameraMultiVolume: Unrecognised chunk version");
        return;
    }
    delete[] m_pxVolumes;
    m_pxVolumes = NULL;
    m_iNumOBB = 0;
    if (iChunkVersion > 0) {
        int iNumOBB = 0;
        xStream >> iNumOBB;
        if (iNumOBB > 0) {
            m_iNumOBB = iNumOBB;










            m_pxVolumes = new Asura_OrientedVolume[m_iNumOBB];
            for (int i = 0; i < m_iNumOBB; i++) {
                xStream >> m_pxVolumes[i].m_xBox;
                xStream >> m_pxVolumes[i].m_xOrient;
            }
        }
    }
    if (iChunkVersion > 1) {
        xStream >> m_iPriority;
    }
}

// match: 0x00E6D840
void Asura_CameraMultiVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_iCurrentChunkVersion;
    xStream << m_iNumOBB;
    for (int i = 0; i < m_iNumOBB; i++) {
        xStream << m_pxVolumes[i].m_xBox;
        xStream << m_pxVolumes[i].m_xOrient;
    }
    xStream << m_iPriority;
}














// match: 0x00E6D920
Asura_CameraMultiVolume &Asura_CameraMultiVolume::operator=(const Asura_CameraMultiVolume &xOther)
{
    delete[] m_pxVolumes;
    m_pxVolumes = NULL;
    m_iNumOBB = xOther.m_iNumOBB;
    if (m_iNumOBB != 0) {



        m_pxVolumes = new Asura_OrientedVolume[m_iNumOBB];
        for (int i = 0; i < m_iNumOBB; i++) {
            m_pxVolumes[i] = xOther.m_pxVolumes[i];
        }
    }
    m_iPriority = xOther.m_iPriority;
    return *this;
}




// match: 0x00E6DAD0
void Asura_CameraMultiVolume::ConvertToVolumeGroup(Asura_VolumeGroup &xVolumeGroup)
{
    xVolumeGroup.Clear();
    for (int i = 0; i < m_iNumOBB; i++) {


        Asura_Volume_Cuboid *pxVolume = new Asura_Volume_Cuboid(m_pxVolumes[i].m_xBox, m_pxVolumes[i].m_xOrient);
        pxVolume->SetPosition(m_pxVolumes[i].CalculateCentre());
        xVolumeGroup.AddVolume(pxVolume);
    }
}

// match: 0x00E6DC90
void Asura_CameraMultiVolume::Displace(const Asura_Vector_3 &xMove)
{
    if (m_pxVolumes != NULL) {
        for (int i = 0; i < m_iNumOBB; i++) {
            m_pxVolumes[i].m_xBox.Displace(xMove);
        }
    }
}

// match: 0x00E6DD30
void Asura_CameraMultiVolume::SkipChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_CameraMultiVolume xVolume;
    xVolume.ReadFromChunkStream(xStream);
}




















































// match: 0x00E6DDD0
// stop: byte-exact (215/215 bytes); relocation CRC differs (ours 0x611C9598 vs 0x1FC03D59)
bool Asura_CameraMultiVolume::Contains(const Asura_Vector_3 &xPosition) const
{
    if (m_iNumOBB == 0) {
        return true;
    }

    ASURA_ASSERT(m_pxVolumes, "Null volume pointer");
    for (int i = 0; i < m_iNumOBB; i++) {
        if (m_pxVolumes[i].Contains(xPosition)) {
            return true;
        }
    }
    return false;
}

// match: 0x00E6DEE0
Asura_ClientEntity_CameraVolume::Asura_ClientEntity_CameraVolume(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , Asura_ClientEntity_Activatable(usClassification, uGuid)
    , m_uOwnerGuid(999u)
    , m_iPriority(50)
{
    s_xList.AddToList(this, true);
}

// match: 0x00E6E0A0
Asura_ClientEntity_CameraVolume::~Asura_ClientEntity_CameraVolume()
{
    s_xList.RemoveFromList(this);
}

























// match: 0x00E6E160
void Asura_ClientEntity_CameraVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion = 0;
    xStream >> iChunkVersion;


    ASURA_ASSERTF(iChunkVersion <= s_iCurrentChunkVersion, "Chunk version '%u' not yet supported", iChunkVersion);
    Asura_ClientEntity_Activatable::ReadFromChunkStream(xStream);
    if (iChunkVersion > 0) {
        m_xVolume.ReadFromChunkStream(xStream);
        xStream >> m_iPriority;
    } else {
        Asura_CameraMultiVolume xOldVolumeType;
        xOldVolumeType.ReadFromChunkStream(xStream);
        m_iPriority = xOldVolumeType.GetPriority();
        xOldVolumeType.ConvertToVolumeGroup(m_xVolume);
    }
}














// match: 0x00E6E370
void Asura_ClientEntity_CameraVolume::Update()
{


    ASURA_ASSERT(0, "CameraVolume shouldn't be in update list");
}

// match: 0x00E6E420
bool Asura_ClientEntity_CameraVolume::CheckVolume(const Asura_Vector_3 &xPosition, int &iPriority, unsigned int uGuidRequesting) const
{
    if (!IsEntityActive()) {
        return false;
    }
    if (GetPriority() <= iPriority) {
        return false;
    }
    if (m_uOwnerGuid != 999u && uGuidRequesting != m_uOwnerGuid) {
        return false;
    }
    if (m_xVolume.Contains(xPosition)) {
        iPriority = GetPriority();
        return true;
    }
    return false;
}


// match: 0x00E6E540
const Asura_ClientEntity_CameraVolume *Asura_ClientEntity_CameraVolume::FindVolume(const Asura_Vector_3 &xPosition, const unsigned int uPreviousVolume, const unsigned int uGuidRequesting)
{
    int iBestPriority = -1;
    const Asura_ClientEntity_CameraVolume *pxBestVolume = NULL;
    if (uPreviousVolume != 999u) {
        const Asura_ClientEntity_CameraVolume *pxVolume = FindEntity(uPreviousVolume);
        if (pxVolume != NULL && pxVolume->CheckVolume(xPosition, iBestPriority, uGuidRequesting)) {
            pxBestVolume = pxVolume;
        }
    }
    for (Asura_Hashed_List_ConstIt<Asura_ClientEntity_CameraVolume> xIt(GetList(), true); !xIt.Done(); xIt.Next()) {
        const Asura_ClientEntity_CameraVolume *pxVolume = xIt.GetCurrent();
        if (pxVolume->GetGuid() == uPreviousVolume) {
            continue;
        }
        if (pxVolume->CheckVolume(xPosition, iBestPriority, uGuidRequesting)) {
            pxBestVolume = pxVolume;
        }
    }
    return pxBestVolume;
}


