#include "Entity/Triggers/Asura_ServerEntity_MultiDamageVolume.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Guid.h"
#include "Volume/Asura_Volume.h"
#include "Volume/Asura_Volume_Cuboid.h"





















// data: 0x01958ACC
const int Asura_ServerEntity_MultiDamageVolume::s_iMaxNumberOfLists = 32;
// data: 0x01BA4500
Asura_Hashed_List<Asura_ServerEntity_MultiDamageVolume> Asura_ServerEntity_MultiDamageVolume::s_xList(7);

// match: 0x00E83F20
// Asura_ServerEntity_MultiDamageVolume::Asura_ServerEntity_MultiDamageVolume
Asura_ServerEntity_MultiDamageVolume::Asura_ServerEntity_MultiDamageVolume(unsigned short usClassification, unsigned int uGuid)
    : PARENT(usClassification, uGuid)
{
    m_uFlags = 0;
    m_iListFlags = 0;

    m_pxVolumeGroup = new Asura_VolumeGroup;

    m_fDamageRate = 0.0f;

    m_uParentObjectGuid = ASURA_GUID_UNREGISTERED;
    m_xPreviousParentObjectPosition.Zero();
    m_xPreviousParentObjectOrient.Identity();

    s_xList.AddToList(this, true);
}
// match: 0x00E84130
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_ServerEntity_MultiDamageVolume::Asura_ServerEntity_MultiDamageVolume(unsigned short usClassification, Asura_Bounding_Box &xBox, bool bInitiallyActive)
    : PARENT(usClassification, bInitiallyActive) {
    m_iListFlags = 0;

    m_pxVolumeGroup = new Asura_VolumeGroup;
    Asura_Volume_Cuboid *pxVolume = new Asura_Volume_Cuboid(xBox, Asura_Maths::IdentityQuat);
    m_pxVolumeGroup->AddVolume(pxVolume);

    m_fDamageRate = 0.0f;
    m_uFlags = 0;

    m_uParentObjectGuid = ASURA_GUID_UNREGISTERED;
    m_xPreviousParentObjectPosition.Zero();
    m_xPreviousParentObjectOrient.Identity();

    s_xList.AddToList(this, true);
}
// match: 0x00E84310
Asura_ServerEntity_MultiDamageVolume::~Asura_ServerEntity_MultiDamageVolume()
{
    delete m_pxVolumeGroup;
    m_pxVolumeGroup = NULL;

    s_xList.RemoveFromList(this);
}
// match: 0x00E843F0
void Asura_ServerEntity_MultiDamageVolume::ApplyDamage()
{

}
// match: 0x00E84430
void Asura_ServerEntity_MultiDamageVolume::Update()
{
    if (IsActive()) {

        ApplyDamage();
    }


    if (m_uParentObjectGuid != ASURA_GUID_UNREGISTERED) {

        Asura_ServerEntity_PhysicalObject *pxParentObject = Asura_ServerEntity_PhysicalObject::FindEntity(m_uParentObjectGuid);
        ASURA_ASSERT(pxParentObject, "Could not find parent object from guid when updating volume trigger position");

        if (pxParentObject != NULL) {

            Asura_Vector_3 xParentPosition(pxParentObject->GetPosition());
            if (m_bRotateWithParent) {


                Asura_Quat xParentOrient;
                xParentOrient.FromMatrix(pxParentObject->GetOrientation());
                if (xParentOrient != m_xPreviousParentObjectOrient || xParentPosition != m_xPreviousParentObjectPosition) {


                    Asura_Quat xInvPrevOrient = m_xPreviousParentObjectOrient;
                    xInvPrevOrient.Invert();

                    Asura_Quat xRelQuat = xParentOrient * xInvPrevOrient;
                    Asura_Vector_3 xRelPos = xParentPosition - xRelQuat.RotateVector(m_xPreviousParentObjectPosition);


                    m_pxVolumeGroup->MoveVolumes(xRelQuat, xRelPos);

                    m_xPreviousParentObjectPosition = xParentPosition;
                    m_xPreviousParentObjectOrient = xParentOrient;
                }

            } else {


                if (xParentPosition != m_xPreviousParentObjectPosition) {

                    Asura_Vector_3 xOffset = xParentPosition - m_xPreviousParentObjectPosition;
                    m_pxVolumeGroup->DisplaceVolumes(xOffset);

                    m_xPreviousParentObjectPosition = xParentPosition;
                }
            }
        }
    }
}
// match: 0x00E848F0
bool Asura_ServerEntity_MultiDamageVolume::Overlaps(const Asura_Bounding_Box &xBox)
{
    return m_pxVolumeGroup->Overlaps(xBox);
}
// match: 0x00E84950
bool Asura_ServerEntity_MultiDamageVolume::Contains(const Asura_Vector_3 &xPos) const
{
    return m_pxVolumeGroup->Contains(xPos);
}





// match: 0x00E849B0
// Asura_ServerEntity_MultiDamageVolume::WriteToChunkStream
void Asura_ServerEntity_MultiDamageVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    PARENT::WriteToChunkStream(xStream);

    int iVersion = ChunkData::CURRENT_VERSION;
    xStream << iVersion;

    xStream << m_iListFlags;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xFlagsBitfield.Add(m_bUsesDynamicsWhenActive, 1);
    xFlagsBitfield.Add(m_bVolumesBlockWaypointCreation, 1);
    xFlagsBitfield.Add(m_bInstantDeath, 1);
    xFlagsBitfield.Add(m_bDoneTestWhenUsingDynamics, 1);
    xFlagsBitfield.Add(m_bRotateWithParent, 1);
    xStream << xFlagsBitfield;

    xStream << m_fDamageRate;

    xStream << m_uParentObjectGuid;
    xStream << m_xPreviousParentObjectPosition;
    xStream << m_xPreviousParentObjectOrient;

    m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);
}





// match: 0x00E84B90
// Asura_ServerEntity_MultiDamageVolume::ReadFromChunkStream
void Asura_ServerEntity_MultiDamageVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    PARENT::ReadFromChunkStream(xStream);
    int iVersion;
    xStream >> iVersion;

    ASURA_ASSERT(iVersion <= ChunkData::CURRENT_VERSION, "Unknown chunk version in Asura_ServerEntity_MultiDamageVolume.");

    xStream >> m_iListFlags;
    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
    xStream >> xBitfield;

    int iNumberOfVolumes = 0;
    if (iVersion == 0) {

        xStream >> iNumberOfVolumes;
    }
    xStream >> m_fDamageRate;

    if (iVersion >= 2) {

        xStream >> m_uParentObjectGuid;
        xStream >> m_xPreviousParentObjectPosition;
        xStream >> m_xPreviousParentObjectOrient;
    }

    if (iVersion == 0) {


        m_pxVolumeGroup->ReadOrientedVolumeArrayFromChunkStream(xStream, iNumberOfVolumes);

    } else {

        m_pxVolumeGroup->ReadFromChunkStream(xStream);
    }

    if (iVersion == 0) {



        m_bUsesDynamicsWhenActive = 0;
        m_bVolumesBlockWaypointCreation = 0;
    }
}
















// match: 0x00E84DE0
// Asura_ServerEntity_MultiDamageVolume::UpdatePreviousParentObjectPosition
void Asura_ServerEntity_MultiDamageVolume::UpdatePreviousParentObjectPosition()
{
    if (m_uParentObjectGuid == ASURA_GUID_UNREGISTERED) return;

    Asura_ServerEntity_PhysicalObject *pxParentObject = Asura_ServerEntity_PhysicalObject::FindEntity(m_uParentObjectGuid);
    if (pxParentObject != NULL) {

        m_xPreviousParentObjectPosition = pxParentObject->GetPosition();
        m_xPreviousParentObjectOrient.FromMatrix(pxParentObject->GetOrientation());
    }
}
// match: 0x00E84EB0
// Asura_ServerEntity_MultiDamageVolume::RenderDebugInfo
void Asura_ServerEntity_MultiDamageVolume::RenderDebugInfo()
{
    PARENT::RenderDebugInfo();

    if (m_pxVolumeGroup != NULL) {

        for (unsigned int u = 0; u < m_pxVolumeGroup->GetNumberOfVolumes(); u++) {

            Asura_Volume *pxVolume = m_pxVolumeGroup->GetVolume(u);
            if (pxVolume != NULL) {

                pxVolume->DebugRender(0xFFFF0000);
            }
        }
    }
}
// match: 0x00E84F80
void Asura_ServerEntity_MultiDamageVolume::DoRenderDebugInfo()
{
    Asura_Hashed_List_It<Asura_ServerEntity_MultiDamageVolume> xDVIt(GetList(), true);

    while (!xDVIt.Done()) {

        Asura_Entity *pxEntity = xDVIt.GetCurrent();
        xDVIt.Next();

        if (pxEntity != NULL && !pxEntity->IsDestroyed()) {

            pxEntity->RenderDebugInfo();
        }
    }
}
