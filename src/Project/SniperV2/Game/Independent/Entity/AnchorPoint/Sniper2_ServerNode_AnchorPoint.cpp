#include "Entity/AnchorPoint/Sniper2_ServerNode_AnchorPoint.h"
#include "AI/Asura_AI_Navigation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Volume/Asura_VolumeGroup.h"



















// data: 0x01E66048
Asura_Hashed_List<Sniper2_ServerEntity_AnchorPoint> Sniper2_ServerEntity_AnchorPoint::s_xList(3);

// data: 0x01A36810
static float dbg_fOverLoadTimeout = 3.0f;

// data: 0x01A36814
const char *Sniper2_ServerEntity_AnchorPoint::s_aszOAATypeNames[4] = { "Remain Anchored", "Forget Anchor", "New Anchor", "Attach To GS2 Node" };
// data: 0x01A36824
const char *Sniper2_ServerEntity_AnchorPoint::s_aszSpeedTypeNames[4] = { "No Override", "Walk", "Run", "Sprint" };
// data: 0x01A36834
const char *Sniper2_ServerEntity_AnchorPoint::s_aszHERBTypeNames[3] = { "Stop And Engage Threats", "Keep Moving To Anchor And Ignore Threats", "Keep Moving To Anchor But Engage Threats When Possible" };
































// match: 0x0162DEB0
Sniper2_ServerEntity_AnchorPoint::Sniper2_ServerEntity_AnchorPoint(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Node(usClassification, uGuid),
      m_pxVolumeGroup(NULL),
      m_iNumVolumes(0),
      m_bUseAdvancedVolumes(false),
      m_bLimitActorPathingToAnchor(true),
      m_fRadius(10.0f)
{
    m_pxVolumeGroup = new Asura_VolumeGroup;

    SetNeverUpdateClient();
    SetNeverUpdates(false);

    m_xActorList.ClearList();

    s_xList.AddToList(this, true);
}







// match: 0x0162E100
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_ServerEntity_AnchorPoint::~Sniper2_ServerEntity_AnchorPoint()
{

    delete m_pxVolumeGroup;
    m_pxVolumeGroup = NULL;


    Asura_List_It<unsigned int> xActorListIter(&m_xActorList);

    while (!xActorListIter.Done()) {

        unsigned int *pxToDelete = xActorListIter.GetCurrent();

        if (pxToDelete) {

            xActorListIter.DeleteCurrent();
            delete pxToDelete;
        }
    }

    s_xList.RemoveFromList(this);
}









// match: 0x0162E2A0
Asura_Entity *Sniper2_ServerEntity_AnchorPoint::Create(unsigned int uGuid)
{
    return new Sniper2_ServerEntity_AnchorPoint(32782, uGuid);
}








// match: 0x0162E350
void Sniper2_ServerEntity_AnchorPoint::OnEntityDeactivate()
{

    for (int i = 0; i < m_xActorList.GetNumEntries(); ++i) {

        unsigned int *pxActorGuid = m_xActorList.GetEntryByIndex(i);

        if (pxActorGuid) {

            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(*pxActorGuid);

            if (pxActor) {

                pxActor->RemoveAnchorPoint(GetGuid());
            }
        }
    }

    PARENT::OnEntityDeactivate();
}








// match: 0x0162E420
void Sniper2_ServerEntity_AnchorPoint::OnEntityActivate()
{

    for (int i = 0; i < m_xActorList.GetNumEntries(); ++i) {

        unsigned int *pxActorGuid = m_xActorList.GetEntryByIndex(i);

        if (pxActorGuid) {

            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(*pxActorGuid);

            if (pxActor) {

                pxActor->AddAnchorPoint(GetGuid());
            }
        }
    }
}







// match: 0x0162E4F0
void Sniper2_ServerEntity_AnchorPoint::AddActor(unsigned int uActorGuid)
{
    bool bExists = false;

    for (Asura_List_It<unsigned int> xGuidIt(m_xActorList); !xGuidIt.Done(); xGuidIt.Next()) {

        unsigned int *pxListGuid = xGuidIt.GetCurrent();

        if (pxListGuid != NULL) {

            if (*pxListGuid == uActorGuid) {

                bExists = true;
                break;
            }
        }
    }

    if (!bExists) {

        unsigned int *pxGuidToAdd = new unsigned int;

        *pxGuidToAdd = uActorGuid;

        m_xActorList.AddToList(pxGuidToAdd, false);
    }
}







// match: 0x0162E630
void Sniper2_ServerEntity_AnchorPoint::ClearActor(unsigned int uActorGuid)
{
    for (Asura_List_It<unsigned int> xGuidIt(m_xActorList); !xGuidIt.Done(); xGuidIt.Next()) {

        unsigned int *pxListGuid = xGuidIt.GetCurrent();

        if (pxListGuid != NULL) {

            if (*pxListGuid == uActorGuid) {

                m_xActorList.RemoveFromList(pxListGuid);
                delete pxListGuid;
                return;
            }
        }
    }
}








// match: 0x0162E740
void Sniper2_ServerEntity_AnchorPoint::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();
}








// match: 0x0162E790
void Sniper2_ServerEntity_AnchorPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xActorList.GetNumEntries();

    for (int i = 0; i < m_xActorList.GetNumEntries(); ++i) {

        const unsigned int *pxToWrite = m_xActorList.GetEntryByIndex(i);

        if (pxToWrite) {

            xStream << *pxToWrite;
        }
    }

    m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);

    xStream << m_iNumVolumes;

    xStream << m_bUseAdvancedVolumes;

    xStream << m_fRadius;

    xStream << m_bLimitActorPathingToAnchor;
}









// match: 0x0162E8E0
void Sniper2_ServerEntity_AnchorPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;





    if (uVersion < MIN_SNIPERV2_CHUNK_VERSION) {

        ASURA_ASSERT(false, "This old anchor point data is not supported. You need to delete and re-add them.");
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == CURRENT_CHUNK_VERSION) {

        unsigned int uNumObjectsInList;
        xStream >> uNumObjectsInList;

        for (unsigned int u = 0; u < uNumObjectsInList; ++u) {

            unsigned int *pxGuidToAdd = new unsigned int;
            xStream >> *pxGuidToAdd;
            m_xActorList.AddToList(pxGuidToAdd, false);
        }

        m_pxVolumeGroup->ReadFromChunkStream(xStream);

        xStream >> m_iNumVolumes;

        xStream >> m_bUseAdvancedVolumes;

        xStream >> m_fRadius;

        xStream >> m_bLimitActorPathingToAnchor;
    }

}







// match: 0x0162EB10
bool Sniper2_ServerEntity_AnchorPoint::ShouldPatrol()
{













    return false;

}










// match: 0x0162EB50
void Sniper2_ServerEntity_AnchorPoint::ActorFinishedWithAnchor(unsigned int uActorGuid)
{
    Sniper2_ServerEntity_Actor *pxOurActor = Sniper2_ServerEntity_Actor::FindEntity(uActorGuid);

    if (pxOurActor) {

        pxOurActor->RemoveAnchorPoint(GetGuid());


        Asura_List_It<unsigned int> xActorListIter(GetAnchoredActorList());

        while (!xActorListIter.Done()) {

            unsigned int *pxToDelete = xActorListIter.GetCurrent();

            if (pxToDelete != NULL && *pxToDelete == uActorGuid) {

                xActorListIter.DeleteCurrent();
                delete pxToDelete;
            }
        }
    }
}








// match: 0x0162ECC0
void Sniper2_ServerEntity_AnchorPoint::Update()
{
    PARENT::Update();
}








// match: 0x0162ED10
bool Sniper2_ServerEntity_AnchorPoint::ShouldAutoPatrol()
{
    return false;
}








// match: 0x0162ED50
bool Sniper2_ServerEntity_AnchorPoint::ShouldDefinedPatrol()
{
    return false;
}








// match: 0x0162ED90
bool Sniper2_ServerEntity_AnchorPoint::Contains(const Asura_Vector_3 &xPosition) const
{
    if (GetUsesVolumes()) {

        return m_pxVolumeGroup->Contains(xPosition);

    } else {

        float fDistanceSq = (GetPosition() - xPosition).MagnitudeSquared();

        if (m_fRadius * m_fRadius > fDistanceSq) {

            return true;
        }
    }

    return false;
}







// match: 0x0162EEA0
unsigned int Sniper2_ServerEntity_AnchorPoint::GetCurrentWaypointID(unsigned int uPathFinderFlags)
{
    unsigned int usCurrentWaypointID = 0xFFFF;

    Asura_AI_Navigation_System::UpdateNearestWaypointID(GetPosition(), usCurrentWaypointID, Asura_Navigation::s_xDefaultTestParams);

    return usCurrentWaypointID;
}
















// match: 0x0162EF60
bool Sniper2_ServerEntity_AnchorPoint::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {

    case 0x8BAFF477: {

        xValue = GetLimitActorPathingToAnchor();
        return true;
    }

    }

    return PARENT::GetProperty(uProperty, xValue, xAdditionalData);


}

// match: 0x0162F050
void Sniper2_ServerEntity_AnchorPoint::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    PARENT::EnumerateProperties(xEnumerator);


    xEnumerator.Enumerate(0x8BAFF477, false, 3, 1, "Restricts Pathing", "Whether this anchor volume restricts pathfinding.");

}
