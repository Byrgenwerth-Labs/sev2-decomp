#include "Entity/GamePlayVolume/Sniper2_ServerEntity_GamePlayVolume.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Network/Asura_Network.h"
#include "Volume/Asura_Volume.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/Triggers/Sniper2_ServerEntity_VolumeTrigger.h"
#include "Entity/Triggers/Sniper2_ServerEntity_MultiDamageVolume.h"
#include "Entity/DynamicLight/Asura_ServerEntity_DynamicLight.h"
#include "Entity/Lightshaft/Asura_ServerEntity_Lightshaft.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_ServerEntity_PhysicsObject.h"
#include "Entity/ParticleGenerator/Asura_ServerEntity_PFX_Effect.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Sniper2_ServerNode_GS2Node.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Asura_ServerNode_Coverpoint.h"
#include "Entity/Locations/GuardZone/Sniper2_ServerNode_GuardZone.h"





















// data: 0x01A36214
const char *Sniper2_ServerEntity_GamePlayVolume::s_aszAreaTypeNames[MAX_AREA_TYPES] = {
    "NONE ASSIGNED",
    "TIGHT CORRIDOR",
    "LARGE CORRIDOR",
    "SMALL ROOM",
    "LARGE ROOM",
    "OPEN SPACE",
    "IGNORE",
};



// data: 0x01E65CC0
Asura_Hashed_List<Sniper2_ServerEntity_GamePlayVolume> Sniper2_ServerEntity_GamePlayVolume::s_xList(5);











// match: 0x0160D680
Sniper2_ServerEntity_GamePlayVolume::Sniper2_ServerEntity_GamePlayVolume(const unsigned int uGuid)
    : Asura_Entity_Server(SNIPER2_ENTITYCLASS_GAMEPLAYVOLUME, uGuid),
      m_pxVolumeGroup(NULL),
      m_iNumVolumes(0),
      m_pxCoverPointGuids(NULL), m_uNumCoverPointGuids(0),
      m_pxGuardPointGuids(NULL), m_uNumGuardPointGuids(0),
      m_pxGS2Guids(NULL), m_uNumGS2Guids(0),
      m_xPosition(Asura_Maths::ZeroVector3),
      m_eGamePlayAreaType(LARGE_ROOM),
      m_iBitFlags(0), m_uNumLinkedGamePlayVolumes(0)
{

    SetNeverUpdateClient();
    SetNeverUpdates(true);

    m_iNumVolumes = 0;

    m_pxVolumeGroup = new Asura_VolumeGroup;

    for (int i = 0; i < MAX_LINKED_GAMEPLAYVOLUMES; ++i) {

        m_puLinkedGamePlayVolumes[i] = ASURA_GUID_UNREGISTERED;
    }

    s_xList.AddToList(this, true);
}
// match: 0x0160D9B0
Sniper2_ServerEntity_GamePlayVolume::~Sniper2_ServerEntity_GamePlayVolume()
{
    delete m_pxVolumeGroup;
    m_pxVolumeGroup = NULL;

    delete[] m_pxCoverPointGuids;
    m_pxCoverPointGuids = NULL;
    delete[] m_pxGuardPointGuids;
    m_pxGuardPointGuids = NULL;
    delete[] m_pxGS2Guids;
    m_pxGS2Guids = NULL;

    s_xList.RemoveFromList(this);
}
// match: 0x0160DB20
Asura_Entity *Sniper2_ServerEntity_GamePlayVolume::Create(const unsigned int uGuid)
{
    return new Sniper2_ServerEntity_GamePlayVolume(uGuid);
}
// match: 0x0160DBD0
void Sniper2_ServerEntity_GamePlayVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << CURRENT_CHUNK_VERSION;


    PARENT::WriteToChunkStream(xStream);


    xStream << m_xPosition;
    xStream << m_iNumVolumes;

    m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);

    xStream << m_uNumLinkedGamePlayVolumes;

    for (unsigned int i = 0; i < m_uNumLinkedGamePlayVolumes; ++i) {

        xStream << m_puLinkedGamePlayVolumes[i];
    }

    xStream << m_eGamePlayAreaType;

    xStream << m_iBitFlags;
}
// match: 0x0160DCF0
void Sniper2_ServerEntity_GamePlayVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned int uVersion;
    xStream >> uVersion;


    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == CURRENT_CHUNK_VERSION) {


        xStream >> m_xPosition;
        xStream >> m_iNumVolumes;

        m_pxVolumeGroup->ReadFromChunkStream(xStream);

        xStream >> m_uNumLinkedGamePlayVolumes;

        for (unsigned int i = 0; i < m_uNumLinkedGamePlayVolumes; ++i) {

            xStream >> m_puLinkedGamePlayVolumes[i];
        }

        xStream >> m_eGamePlayAreaType;

        xStream >> m_iBitFlags;

    } else if (uVersion > CURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "AVP_ServerEntity_GamePlayVolume::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}

// match: 0x0160DEE0
bool Sniper2_ServerEntity_GamePlayVolume::HandleMessage(const Asura_Message *pxMessage)
{



















    return PARENT::HandleMessage(pxMessage);
}

// match: 0x0160DF40
void Sniper2_ServerEntity_GamePlayVolume::ActivateSelectedEntities(bool bActivate)
{
    Asura_Message *pxMessage = NULL;

    if (bActivate) {

        pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ACTIVATE, 0, 0, NULL);

    } else {

        pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DEACTIVATE, 0, 0, NULL);
    }

    if (IncludeContainers() || IncludeAllTypes()) {

        for (Asura_Hashed_List_It<Asura_ServerEntity_Container> it(Asura_ServerEntity_Container::GetList(), true); !it.Done(); it.Next()) {

            Asura_ServerEntity_Container *pxEntity = it.GetCurrent();

            if (pxEntity != NULL) {

                if (Contains(pxEntity->GetPosition())) {

                    pxEntity->HandleMessage(pxMessage);
                }
            }
        }
    }

    if (IncludeTriggers() || IncludeAllTypes()) {

        for (Asura_Hashed_List_It<Sniper2_ServerEntity_VolumeTrigger> it(Sniper2_ServerEntity_VolumeTrigger::GetList(), true); !it.Done(); it.Next()) {

            Sniper2_ServerEntity_VolumeTrigger *pxEntity = it.GetCurrent();

            if (pxEntity != NULL) {

                bool bIsInVolume = true;

                for (unsigned int u = 0; u < pxEntity->GetNumberOfVolumes(); ++u) {

                    Asura_Bounding_Box xBB;

                    pxEntity->GetVolume(u)->GetAABB(xBB);

                    Asura_Vector_3 xCentre = xBB.CalculateCentre();

                    if (!Contains(xCentre)) {

                        bIsInVolume = false;
                        break;
                    }
                }

                if (bIsInVolume) {

                    pxEntity->HandleMessage(pxMessage);
                }
            }
        }

        for (Asura_Hashed_List_It<Sniper2_ServerEntity_MultiDamageVolume> it(Sniper2_ServerEntity_MultiDamageVolume::GetList(), true); !it.Done(); it.Next()) {

            Sniper2_ServerEntity_MultiDamageVolume *pxEntity = it.GetCurrent();

            if (pxEntity != NULL) {

                bool bIsInVolume = true;

                const Asura_VolumeGroup *pxVolGroup = pxEntity->GetVolumeGroup();

                for (unsigned int u = 0; u < pxVolGroup->GetNumberOfVolumes(); ++u) {

                    Asura_Bounding_Box xBB;

                    pxVolGroup->GetVolume(u)->GetAABB(xBB);

                    Asura_Vector_3 xCentre = xBB.CalculateCentre();

                    if (!Contains(xCentre)) {

                        bIsInVolume = false;
                        break;
                    }
                }

                if (bIsInVolume) {

                    pxEntity->HandleMessage(pxMessage);
                }
            }
        }
    }

    if (IncludeLights() || IncludeAllTypes()) {


        for (Asura_Hashed_List_It<Asura_ServerEntity_DynamicLight> it(Asura_ServerEntity_DynamicLight::GetList(), true); !it.Done(); it.Next()) {

            Asura_ServerEntity_DynamicLight *pxEntity = it.GetCurrent();

            if (pxEntity != NULL) {

                if (Contains(pxEntity->GetParams().m_xPosition)) {

                    pxEntity->HandleMessage(pxMessage);
                }
            }
        }


        for (Asura_Hashed_List_It<Asura_ServerEntity_LightShaft> it(Asura_ServerEntity_LightShaft::GetList(), true); !it.Done(); it.Next()) {

            Asura_ServerEntity_LightShaft *pxEntity = it.GetCurrent();

            if (pxEntity != NULL) {

                if (Contains(pxEntity->GetParams().m_xPosition)) {

                    pxEntity->HandleMessage(pxMessage);
                }
            }
        }
    }


    if (IncludePhysicsObjects() || IncludeAllTypes()) {

        for (Asura_Hashed_List_It<Sniper2_ServerEntity_PhysicsObject> it(Sniper2_ServerEntity_PhysicsObject::GetList(), true); !it.Done(); it.Next()) {

            Sniper2_ServerEntity_PhysicsObject *pxEntity = it.GetCurrent();

            if (pxEntity != NULL) {

                if (Contains(pxEntity->GetPosition())) {

                    pxEntity->HandleMessage(pxMessage);
                }
            }
        }
    }



    if (IncludePFX() || IncludeAllTypes()) {


        for (Asura_Hashed_List_It<Asura_ServerEntity_PFX_Effect> it(Asura_ServerEntity_PFX_Effect::GetList(), true); !it.Done(); it.Next()) {

            Asura_ServerEntity_PFX_Effect *pxEntity = it.GetCurrent();

            if (pxEntity != NULL) {

                if (Contains(pxEntity->GetPosition())) {

                    pxEntity->HandleMessage(pxMessage);
                }
            }
        }
    }




    Asura_Network::DestroyMessage(pxMessage);
}
// match: 0x0160ECE0
void Sniper2_ServerEntity_GamePlayVolume::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();


    BuildCoverPointGuidArray();
    BuildGuardPointGuidArray();
    BuildGS2GuidArray();

    if (!GetNumberOfVolumes()) {

        ASURA_ASSERTF(false, "Game Play Volume with Guid %u has NO VOLUME!", GetGuid());
    }
}
// match: 0x0160EE40
void Sniper2_ServerEntity_GamePlayVolume::BuildGS2GuidArray()
{
    m_uNumGS2Guids = 0;

    for (Asura_Hashed_List_It<Sniper2_ServerNode_GS2Node> it(Sniper2_ServerNode_GS2Node::GetList(), true); !it.Done(); it.Next()) {

        Sniper2_ServerNode_GS2Node *pxNode = it.GetCurrent();

        if (pxNode != NULL) {

            if (Contains(pxNode->GetPosition())) {

                ++m_uNumGS2Guids;
            }
        }
    }


    m_pxGS2Guids = new unsigned int[m_uNumGS2Guids];

    unsigned int iGS2Index = 0;


    for (Asura_Hashed_List_It<Sniper2_ServerNode_GS2Node> it(Sniper2_ServerNode_GS2Node::GetList(), true); !it.Done(); it.Next()) {

        Sniper2_ServerNode_GS2Node *pxNode = it.GetCurrent();

        if (pxNode != NULL) {


            if (Contains(pxNode->GetPosition())) {


                m_pxGS2Guids[iGS2Index] = pxNode->GetGuid();

                ++iGS2Index;
            }
        }
    }
}
// match: 0x0160F0E0
void Sniper2_ServerEntity_GamePlayVolume::BuildCoverPointGuidArray()
{
    m_uNumCoverPointGuids = 0;

    for (Asura_Hashed_List_It<Asura_ServerNode_Coverpoint> xIt(Asura_ServerNode_Coverpoint::GetList(), true); !xIt.Done(); xIt.Next()) {

        Asura_ServerNode_Coverpoint *pxCoverPoint = xIt.GetCurrent();

        if (pxCoverPoint != NULL) {

            if (Contains(pxCoverPoint->GetPosition())) {

                ++m_uNumCoverPointGuids;
            }
        }
    }


    m_pxCoverPointGuids = new unsigned int[m_uNumCoverPointGuids];

    unsigned int iIndex = 0;


    for (Asura_Hashed_List_It<Asura_ServerNode_Coverpoint> xIt(Asura_ServerNode_Coverpoint::GetList(), true); !xIt.Done(); xIt.Next()) {

        Asura_ServerNode_Coverpoint *pxCoverPoint = xIt.GetCurrent();

        if (pxCoverPoint != NULL) {


            if (Contains(pxCoverPoint->GetPosition())) {


                m_pxCoverPointGuids[iIndex] = pxCoverPoint->GetGuid();

                ++iIndex;
            }
        }
    }
}
// match: 0x0160F360
void Sniper2_ServerEntity_GamePlayVolume::BuildGuardPointGuidArray()
{
    m_uNumGuardPointGuids = 0;

    for (Asura_Hashed_List_It<Sniper2_ServerNode_GuardZone> xIt(Sniper2_ServerNode_GuardZone::GetList(), true); !xIt.Done(); xIt.Next()) {

        Sniper2_ServerNode_GuardZone *pxGuardPoint = xIt.GetCurrent();

        if (pxGuardPoint != NULL) {

            if (Contains(pxGuardPoint->GetPosition())) {

                ++m_uNumGuardPointGuids;
            }
        }
    }


    m_pxGuardPointGuids = new unsigned int[m_uNumGuardPointGuids];

    unsigned int iIndex = 0;


    for (Asura_Hashed_List_It<Sniper2_ServerNode_GuardZone> xIt(Sniper2_ServerNode_GuardZone::GetList(), true); !xIt.Done(); xIt.Next()) {

        Sniper2_ServerNode_GuardZone *pxGuardPoint = xIt.GetCurrent();

        if (pxGuardPoint != NULL) {


            if (Contains(pxGuardPoint->GetPosition())) {


                m_pxGuardPointGuids[iIndex] = pxGuardPoint->GetGuid();

                ++iIndex;
            }
        }
    }
}






























































































































































// match: 0x0160F5E0
Sniper2_ServerEntity_GamePlayVolume *Sniper2_ServerEntity_GamePlayVolume::GetVolumeThatContainsPosition(const Asura_Vector_3 &xPosition, const unsigned int uCurrentGPVGuid)
{
    Sniper2_ServerEntity_GamePlayVolume *pxCurrentGPV = FindEntity(uCurrentGPVGuid);
    if (pxCurrentGPV != NULL) {


        if (pxCurrentGPV->Contains(xPosition)) {

            return pxCurrentGPV;

        } else {


            const unsigned int uNumLinked = pxCurrentGPV->GetNumLinkedGamePlayVolumes();
            for (unsigned int uLinkedGPV = 0; uLinkedGPV < uNumLinked; ++uLinkedGPV) {

                Sniper2_ServerEntity_GamePlayVolume *pxLinkedGPV = FindEntity(pxCurrentGPV->GetLinkedGamePlayVolumeGuid(uLinkedGPV));
                if (pxLinkedGPV != NULL && pxLinkedGPV->GetGamePlayAreaType() != IGNORE_GPV && pxLinkedGPV->Contains(xPosition)) {

                    return pxLinkedGPV;
                }
            }
        }
    }


    for (Asura_Hashed_List_It<Sniper2_ServerEntity_GamePlayVolume> xIt(GetList(), true); !xIt.Done(); xIt.Next()) {

        Sniper2_ServerEntity_GamePlayVolume *pxGamePlayVolume = xIt.GetCurrent();

        if (pxGamePlayVolume != NULL) {

            if (pxGamePlayVolume->GetGamePlayAreaType() == IGNORE_GPV) {

                continue;
            }

            if (pxGamePlayVolume != NULL && pxGamePlayVolume->Contains(xPosition)) {

                return pxGamePlayVolume;
            }
        }
    }

    return NULL;
}
