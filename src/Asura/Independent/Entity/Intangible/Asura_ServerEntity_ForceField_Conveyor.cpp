#include "Entity/Intangible/Asura_ServerEntity_ForceField_Conveyor.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_OrientedVolume.h"
#include "Core/Asura_PlatformMaths.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Guid.h"
#include "Physics/ForceFields/Asura_Physics_ForceField_Conveyor.h"
















// data: 0x01BA2BA8
Asura_Hashed_List<Asura_ServerEntity_ForceField_Conveyor> Asura_ServerEntity_ForceField_Conveyor::s_xList(4); // dynamic initializer 0x018C0770






// match: 0x00DC9B40
Asura_ServerEntity_ForceField_Conveyor::Asura_ServerEntity_ForceField_Conveyor(unsigned short usClassification, bool bInitiallyActive)
    : PARENT(usClassification, ASURA_GUID_UNREGISTERED)
{
    m_xForce.Zero();
    m_xForceEuler.Zero();

    s_xList.AddToList(this, true);

    m_uNumVolumes = 0u;
    m_pxVolumes = NULL;
    m_ppxConveyor = NULL;
}
// match: 0x00DC9D90
Asura_ServerEntity_ForceField_Conveyor::Asura_ServerEntity_ForceField_Conveyor(unsigned short usClassification, const unsigned int uGuid)
    : PARENT(usClassification, uGuid)
{
    m_xForce.Zero();
    m_xForceEuler.Zero();
    s_xList.AddToList(this, true);
    m_uNumVolumes = 0u;
    m_pxVolumes = NULL;
    m_ppxConveyor = NULL;
}


// match: 0x00DC9E70
Asura_Entity *Asura_ServerEntity_ForceField_Conveyor::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_ForceField_Conveyor(72, uGuid);
}
// match: 0x00DC9F20
void Asura_ServerEntity_ForceField_Conveyor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion == CURRENT_CHUNK_VERSION || uVersion == 0u) {
        PARENT::ReadFromChunkStream(xStream);
        xStream >> m_xForce;
        xStream >> m_xForceEuler;
        if (uVersion == 0u) {
            Asura_Matrix_3x3 xOri;
            Asura_Maths::OrientationFromDirection(xOri, m_xForce);
            m_xForceEuler.FromMatrix(xOri);
        }
        unsigned int uOldNumVolumes = m_uNumVolumes;
        xStream >> m_uNumVolumes;
        if (m_uNumVolumes != uOldNumVolumes) {
            delete [] m_pxVolumes;










            m_pxVolumes = new Asura_OrientedVolume[m_uNumVolumes];
        }
        for (unsigned int u = 0u; u < m_uNumVolumes; ++u) {
            xStream >> m_pxVolumes[u].m_xBox;
            xStream >> m_pxVolumes[u].m_xOrient;
        }
    } else {




        ASURA_ASSERTF(false, "Asura_ServerEntity_ForceField_Conveyor::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
    CreatePhysicsFields();
}


// match: 0x00DCA300
void Asura_ServerEntity_ForceField_Conveyor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(CURRENT_CHUNK_VERSION);
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xForce;
    xStream << m_xForceEuler;
    xStream << m_uNumVolumes;
    for (unsigned int u = 0u; u < m_uNumVolumes; ++u) {
        xStream << m_pxVolumes[u].m_xBox;
        xStream << m_pxVolumes[u].m_xOrient;
    }
}




// match: 0x00DCA400
void Asura_ServerEntity_ForceField_Conveyor::CreatePhysicsFields()
{
    Asura_AVector3 xAPosition(GetPosition());
    Asura_AVector3 xAForce(GetForce());

    m_ppxConveyor = new Asura_Physics_ForceField_Conveyor *[m_uNumVolumes];

    for (unsigned int uVol = 0u; uVol < m_uNumVolumes; ++uVol) {
        Asura_AMatrix3x3 xAOri;
        m_pxVolumes[uVol].m_xOrient.ToMatrix(xAOri);
        Asura_OBB xOBB(m_pxVolumes[uVol].m_xBox, xAPosition);
        xOBB.SetOrientation(xAOri);






        m_ppxConveyor[uVol] = new Asura_Physics_ForceField_Conveyor(xAForce, xOBB);
        m_ppxConveyor[uVol]->SetActive(IsActive());
    }
}


// match: 0x00DCA8F0
void Asura_ServerEntity_ForceField_Conveyor::DestroyPhysicsFields()
{
    if (m_ppxConveyor != NULL) {
        for (unsigned int uConveyor = 0u; uConveyor < m_uNumVolumes; ++uConveyor) {
            delete m_ppxConveyor[uConveyor];
        }
        delete [] m_ppxConveyor;
        m_ppxConveyor = NULL;
    }
}





// match: 0x00DCAA10
Asura_ServerEntity_ForceField_Conveyor::~Asura_ServerEntity_ForceField_Conveyor()
{
    s_xList.RemoveFromList(this);
    DestroyPhysicsFields();
    if (m_pxVolumes != NULL) {
        delete [] m_pxVolumes;
    }
}






// match: 0x00DCAAC0
void Asura_ServerEntity_ForceField_Conveyor::OnActivation()
{
    PARENT::OnActivation();
    SetFieldsActive(true);
}
// match: 0x00DCAB60
void Asura_ServerEntity_ForceField_Conveyor::OnDeactivation()
{
    PARENT::OnDeactivation();
    SetFieldsActive(false);
}

// match: 0x00DCAC00
void Asura_ServerEntity_ForceField_Conveyor::SetFieldsActive(bool bActive)
{
    if (m_ppxConveyor != NULL) {
        for (unsigned int uVol = 0u; uVol < m_uNumVolumes; ++uVol) {
            m_ppxConveyor[uVol]->SetActive(bActive);
        }
    }
}
