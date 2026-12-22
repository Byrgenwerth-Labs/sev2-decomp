#include "Entity/MarkupVolume/Sniper2_ServerEntity_MarkupVolume.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Volume/Asura_VolumeGroup.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Graph_Store.h"
#include "Core/Asura_OrientedVolume.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Colour.h"
#include "Volume/Asura_Volume.h"
#include "Volume/Asura_Volume_Cuboid.h"
#include "Volume/Asura_Volume_Cylinder.h"
#include "Volume/Asura_Volume_Sphere.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Sniper2_Enums.h"
#include "Entity/Sniper2_Messages.h"











// data: 0x01E661DC
Asura_Hashed_List<Sniper2_ServerEntity_MarkupVolume> Sniper2_ServerEntity_MarkupVolume::s_xList(5);

// match: 0x016496B0
// Sniper2_ServerEntity_MarkupVolume::Sniper2_ServerEntity_MarkupVolume
Sniper2_ServerEntity_MarkupVolume::Sniper2_ServerEntity_MarkupVolume(const unsigned int uGuid)
    : PARENT(SNIPER2_ENTITYCLASS_MARKUPVOLUME, uGuid)
    , m_pxVolumeGroup(NULL)
    , m_iNumVolumes(0)
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_bIsIndoors(false)
{

    SetNeverUpdateClient();
    SetNeverUpdates(true);

    m_iNumVolumes = 0;

    m_pxVolumeGroup = new Asura_VolumeGroup;

    s_xList.AddToList(this, true);
}
// match: 0x01649940
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_ServerEntity_MarkupVolume::~Sniper2_ServerEntity_MarkupVolume
Sniper2_ServerEntity_MarkupVolume::~Sniper2_ServerEntity_MarkupVolume()
{
    delete m_pxVolumeGroup;
    m_pxVolumeGroup = NULL;

    s_xList.RemoveFromList(this);
}

// match: 0x01649A20
// Sniper2_ServerEntity_MarkupVolume::Create
Asura_Entity *Sniper2_ServerEntity_MarkupVolume::Create(const unsigned int uGuid)
{
    return new Sniper2_ServerEntity_MarkupVolume(uGuid);
}

// match: 0x01649AD0
// Sniper2_ServerEntity_MarkupVolume::WriteToChunkStream
void Sniper2_ServerEntity_MarkupVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << CURRENT_CHUNK_VERSION;


    PARENT::WriteToChunkStream(xStream);


    xStream << m_xPosition;
    xStream << m_iNumVolumes;

    m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);
}

// match: 0x01649B70
// Sniper2_ServerEntity_MarkupVolume::ReadFromChunkStream
void Sniper2_ServerEntity_MarkupVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned int uVersion;
    xStream >> uVersion;


    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == CURRENT_CHUNK_VERSION) {


        xStream >> m_xPosition;
        xStream >> m_iNumVolumes;

        m_pxVolumeGroup->ReadFromChunkStream(xStream);

    } else if (uVersion > CURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "AVP_ServerEntity_GamePlayVolume::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    ReadFromBlueprint();
}

// match: 0x01649CF0
// Sniper2_ServerEntity_MarkupVolume::HandleMessage
bool Sniper2_ServerEntity_MarkupVolume::HandleMessage(const Asura_Message *pxMessage)
{
    return PARENT::HandleMessage(pxMessage);
}

// match: 0x01649D50
// Sniper2_ServerEntity_MarkupVolume::PostLoadInitialise
void Sniper2_ServerEntity_MarkupVolume::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();


    if (!GetNumberOfVolumes()) {

        ASURA_ASSERTF(false, "Game Play Volume with Guid %u has NO VOLUME!", GetGuid());
    }

    ReadFromBlueprint();
}












// match: 0x01649EA0
// Sniper2_ServerEntity_MarkupVolume::GetVolumeThatContainsPosition
Sniper2_ServerEntity_MarkupVolume *Sniper2_ServerEntity_MarkupVolume::GetVolumeThatContainsPosition(const Asura_Vector_3 &xPosition, const unsigned int uCurrentGPVGuid)
{
    Sniper2_ServerEntity_MarkupVolume *pxCurrentGPV = FindEntity(uCurrentGPVGuid);
    if (pxCurrentGPV != NULL) {


        if (pxCurrentGPV->Contains(xPosition)) {

            return pxCurrentGPV;
        }
    }


        for (Asura_Hashed_List_It<Sniper2_ServerEntity_MarkupVolume> xIt(GetList(), true); !xIt.Done(); xIt.Next()) {

            Sniper2_ServerEntity_MarkupVolume *pxGamePlayVolume = xIt.GetCurrent();

            if (pxGamePlayVolume != NULL) {

                if (pxGamePlayVolume != NULL && pxGamePlayVolume->Contains(xPosition)) {

                    return pxGamePlayVolume;
                }
            }
        }

    return NULL;
}

// match: 0x0164A0B0
// Sniper2_ServerEntity_MarkupVolume::ReadFromBlueprint
void Sniper2_ServerEntity_MarkupVolume::ReadFromBlueprint()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint != NULL) {

        m_bIsIndoors = pxBlueprint->GetParameterAsBool(0x18321BFD, false);
    }
}
