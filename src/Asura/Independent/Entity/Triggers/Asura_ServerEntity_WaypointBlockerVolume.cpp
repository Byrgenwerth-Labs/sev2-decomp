#include "Entity/Triggers/Asura_ServerEntity_WaypointBlockerVolume.h"
#include "AI/Asura_AI_Navigation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_OrientedVolume.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Message.h"
































// data: 0x01BA45EC
Asura_Hashed_List<Asura_ServerEntity_WaypointBlockerVolume> Asura_ServerEntity_WaypointBlockerVolume::s_xList(4, false);






// match: 0x00E92D40
Asura_ServerEntity_WaypointBlockerVolume::Asura_ServerEntity_WaypointBlockerVolume(unsigned short usClassification, bool bActive)
    : Asura_ServerEntity_ActivatableWithPosition(usClassification, bActive), m_fSphericalVolumeRadius(5.0f), m_iNumVolumes(0), m_pxVolumes(NULL), m_uNumLinksToBlock(0u), m_pxLinksToBlock(NULL), m_uWBVFlags(0u)
{
    s_xList.AddToList(this, true);
}






// match: 0x00E92E90
Asura_ServerEntity_WaypointBlockerVolume::Asura_ServerEntity_WaypointBlockerVolume(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_ActivatableWithPosition(usClassification, uGuid), m_fSphericalVolumeRadius(5.0f), m_iNumVolumes(0), m_pxVolumes(NULL), m_uNumLinksToBlock(0u), m_pxLinksToBlock(NULL), m_uWBVFlags(0u)
{
    s_xList.AddToList(this, true);
}
// match: 0x00E92F70
Asura_ServerEntity_WaypointBlockerVolume::~Asura_ServerEntity_WaypointBlockerVolume()
{
    if (m_iNumVolumes > 0) {

        delete[] m_pxVolumes;
    }

    if (m_uNumLinksToBlock != 0u) {

        delete[] m_pxLinksToBlock;
    }

    s_xList.RemoveFromList(this);
}
// match: 0x00E93040
Asura_Entity *Asura_ServerEntity_WaypointBlockerVolume::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_WaypointBlockerVolume(AsuraEntityClass_WaypointBlockerVolume, uGuid);
}
// match: 0x00E930F0
void Asura_ServerEntity_WaypointBlockerVolume::PostLoadInitialise()
{
    Asura_Entity_Server::PostLoadInitialise();



    UpdateWaypointLinkBlocks();


    SetNeverUpdates(true);
}
// match: 0x00E93160
void Asura_ServerEntity_WaypointBlockerVolume::PreDestructionShutdown()
{
    BlockLinks(false);

    Asura_Entity::PreDestructionShutdown();
}
// match: 0x00E931D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ServerEntity_WaypointBlockerVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {


    PARENT::ReadFromChunkStream(xStream);

    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == uCURRENT_CHUNK_VERSION) {

        xStream >> m_fSphericalVolumeRadius;

        xStream >> m_iNumVolumes;
        if (m_iNumVolumes > 0) {

            m_pxVolumes = new Asura_OrientedVolume[m_iNumVolumes];
            for (int i = 0; i < m_iNumVolumes; ++i) {

                xStream >> m_pxVolumes[i].m_xBox;
                xStream >> m_pxVolumes[i].m_xOrient;
            }
        }

        xStream >> m_uNumLinksToBlock;
        if (m_uNumLinksToBlock > 0u) {

            m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
            for (unsigned int u = 0u; u < m_uNumLinksToBlock; ++u) {

                xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
                xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
            }
        }



        xStream.Skip4BytePadding();

    } else if (uVersion == 1u) {

        xStream >> m_fSphericalVolumeRadius;

        xStream >> m_iNumVolumes;
        if (m_iNumVolumes > 0) {

            m_pxVolumes = new Asura_OrientedVolume[m_iNumVolumes];
            for (int i = 0; i < m_iNumVolumes; ++i) {

                xStream >> m_pxVolumes[i].m_xBox;
                xStream >> m_pxVolumes[i].m_xOrient;
            }
        }

        unsigned char ucNumLinksToBlock;
        xStream >> ucNumLinksToBlock;
        m_uNumLinksToBlock = ucNumLinksToBlock;
        if (m_uNumLinksToBlock > 0u) {

            m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
            for (unsigned int u = 0u; u < m_uNumLinksToBlock; ++u) {

                xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
                xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
            }
        }

        unsigned int uFlags;
        xStream >> uFlags;



        xStream.Skip4BytePadding();

    } else if (uVersion == 0u) {

        xStream >> m_fSphericalVolumeRadius;

        xStream >> m_iNumVolumes;
        if (m_iNumVolumes > 0) {

            m_pxVolumes = new Asura_OrientedVolume[m_iNumVolumes];
            for (int i = 0; i < m_iNumVolumes; ++i) {

                xStream >> m_pxVolumes[i].m_xBox;
                xStream >> m_pxVolumes[i].m_xOrient;
            }
        }

        unsigned char ucNumLinksToBlock;
        xStream >> ucNumLinksToBlock;
        m_uNumLinksToBlock = ucNumLinksToBlock;
        if (m_uNumLinksToBlock > 0u) {

            m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
            for (unsigned int u = 0u; u < m_uNumLinksToBlock; ++u) {

                xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
                xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
            }
        }

        unsigned int uFlags;
        xStream >> uFlags;

    } else {

        ASURA_ASSERTF(false, "Asura_ServerEntity_WaypointBlockerVolume::ReadFromChunkStream - unhandled chunk version number (%u)", uVersion);
    }











}
// match: 0x00E93A20
void Asura_ServerEntity_WaypointBlockerVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{


    PARENT::WriteToChunkStream(xStream);

    xStream << uCURRENT_CHUNK_VERSION;

    xStream << m_fSphericalVolumeRadius;

    xStream << m_iNumVolumes;
    for (int i = 0; i < m_iNumVolumes; ++i) {

        xStream << m_pxVolumes[i].m_xBox;
        xStream << m_pxVolumes[i].m_xOrient;
    }

    unsigned int uNumLinksToBlock = m_uNumLinksToBlock;















    xStream << uNumLinksToBlock;


















    for (unsigned int u = 0u; u < m_uNumLinksToBlock; ++u) {

        xStream << m_pxLinksToBlock[u].m_usWaypointIndex;
        xStream << m_pxLinksToBlock[u].m_usConnectionIndex;
    }


    xStream.Write4BytePadding();
}
// match: 0x00E93B90
void Asura_ServerEntity_WaypointBlockerVolume::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_WaypointBlockerVolume *pxWaypointBlockerVolume = new Asura_ServerEntity_WaypointBlockerVolume(AsuraEntityClass_WaypointBlockerVolume, uGuid);
    if (pxWaypointBlockerVolume != NULL) {

        pxWaypointBlockerVolume->ReadFromChunkStream(xStream);
    }
}
// match: 0x00E93C60
bool Asura_ServerEntity_WaypointBlockerVolume::HandleMessage(const Asura_Message *pxMessage)
{
    bool bDone = Asura_ServerEntity_Activatable::HandleMessage(pxMessage);

    if (pxMessage != NULL) {

        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_ACTIVATE:


            SetNeverUpdates(true);

            bDone = true;
            break;
        default:
            break;
        }
    }



    return bDone;
}

// match: 0x00E93D00
bool Asura_ServerEntity_WaypointBlockerVolume::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return (usClassification == AsuraEntityClass_WaypointBlockerVolume) ? true : Asura_Entity::IsBaseOrDerivativeOf(usClassification);
}

// match: 0x00E93D80
void Asura_ServerEntity_WaypointBlockerVolume::OnActivation()
{
    Asura_ServerEntity_Activatable::OnActivation();
    UpdateWaypointLinkBlocks();
}
// match: 0x00E93DE0
void Asura_ServerEntity_WaypointBlockerVolume::OnDeactivation()
{

    Asura_ServerEntity_Activatable::OnDeactivation();
    UpdateWaypointLinkBlocks();
}
// match: 0x00E93E40
void Asura_ServerEntity_WaypointBlockerVolume::OnDestruction()
{

    Asura_ServerEntity_Activatable::OnDestruction();
    UpdateWaypointLinkBlocks();
}
// match: 0x00E93EA0
void Asura_ServerEntity_WaypointBlockerVolume::UpdateWaypointLinkBlocks()
{

    BlockLinks(IsActive());
}
// match: 0x00E93F20
void Asura_ServerEntity_WaypointBlockerVolume::BlockLinks(bool bBlockLinks)
{
    if ((m_bBlockedLinks != 0) == bBlockLinks) {

        return;
    }

    for (unsigned int u = 0u; u < m_uNumLinksToBlock; ++u) {

        Asura_AI_Navigation_System::MarkConnectionAsBlocked(m_pxLinksToBlock[u], bBlockLinks);
    }

    m_bBlockedLinks = bBlockLinks;
}
