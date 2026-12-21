#include "Entity/Triggers/Asura_ServerEntity_ProxyVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Classified_List.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicsObject.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Volume/Asura_Volume.h"
#include "Volume/Asura_VolumeGroup.h"

// data: 0x01A2DD48
static float dbg_fDisplayProxyVolumeDuration = 3.0f;

// data: 0x01BA4524
static bool dbg_bDisplayProxyVolumes;

// data: 0x01958EAC
const unsigned int Asura_ServerEntity_ProxyVolume::s_uChunkVersion = 2;

























// data: 0x01BA452C
Asura_Hashed_List<Asura_ServerEntity_ProxyVolume> Asura_ServerEntity_ProxyVolume::s_xList(6, false);













// match: 0x00E86DE0
Asura_ServerEntity_ProxyVolume::Asura_ServerEntity_ProxyVolume(const unsigned short usClassification, const unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid), m_xSpecifiedEntityTypes(static_cast<Asura_CollectionHelper_Allocation *>(NULL)), m_uSpecifiedEntityTypeOperation(0u)
{
    SetNeverUpdateClient();
    s_xList.AddToList(this, true);
}
// match: 0x00E86F90
Asura_ServerEntity_ProxyVolume::~Asura_ServerEntity_ProxyVolume()
{
    s_xList.RemoveFromList(this);
}



// match: 0x00E87020
void Asura_ServerEntity_ProxyVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);

    if (xReadHelper.ReadAndCheckVersion(s_uChunkVersion))
    {
        const unsigned int uVersion = xReadHelper.GetVersion();

        Asura_Entity_Server::ReadFromChunkStream(xStream);
        m_xVolumeGroup.ReadFromChunkStream(xStream);

        if (uVersion >= 2)
        {
            Asura_CollectionHelper_Serialisation::ReadFromChunkStream<Asura_Collection_SortedVector<unsigned short,unsigned short,Asura_GeneralPurposeFunctors::LessThan<unsigned short> > >(m_xSpecifiedEntityTypes, xStream);
            xStream >> m_uSpecifiedEntityTypeOperation;
        }
        else
        {
            m_xSpecifiedEntityTypes.Clear();
            m_uSpecifiedEntityTypeOperation = 0u;
        }
    }
}



// match: 0x00E87150
void Asura_ServerEntity_ProxyVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;

    Asura_Entity_Server::WriteToChunkStream(xStream);
    m_xVolumeGroup.WriteToChunkStream(xStream, false, NULL);
    Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_SortedVector<unsigned short,unsigned short,Asura_GeneralPurposeFunctors::LessThan<unsigned short> > >(m_xSpecifiedEntityTypes, xStream);
    xStream << m_uSpecifiedEntityTypeOperation;
}



// match: 0x00E87200
Asura_Entity *Asura_ServerEntity_ProxyVolume::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_ProxyVolume(AsuraEntityClass_ProxyVolume, uGuid);
}




// match: 0x00E872B0
void Asura_ServerEntity_ProxyVolume::Create(const unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_ProxyVolume *pxVolume = new Asura_ServerEntity_ProxyVolume(AsuraEntityClass_ProxyVolume, uGuid);

    if (pxVolume != NULL)
    {
        pxVolume->ReadFromChunkStream(xStream);
    }
}



// match: 0x00E87380
bool Asura_ServerEntity_ProxyVolume::CanSendMessageToEntity(const unsigned short usClassification) const
{
    switch (m_uSpecifiedEntityTypeOperation) {
    case EXCLUDE_SPECIFIED_ENTITY_TYPES: {


        return !m_xSpecifiedEntityTypes.Contains(usClassification);
    }
    case CHECK_SPECIFIED_ENTITY_TYPES_ONLY: {


        return m_xSpecifiedEntityTypes.Contains(usClassification);
    }
    default: {


        ASURA_ASSERT(false, "Unexpected value for \"m_uSpecifiedEntityTypeOperation\".");
        return true;
    }
    }
}



// match: 0x00E87490
bool Asura_ServerEntity_ProxyVolume::HandleMessage(const Asura_Message *pxMessage)
{
    const Asura_Classified_List<Asura_Entity_Server> *pxList = Asura_Entity_Server::GetList();


    if (dbg_bDisplayProxyVolumes)
    {
        const unsigned int uColour = 0xFFFFFFFF;

        Asura_Bounding_Box xAABB;

        m_xVolumeGroup.GetEncompassingAABB(xAABB);
        Asura_Primitive_Render::SetRenderParams(dbg_fDisplayProxyVolumeDuration, 0u, true);
        Asura_Primitive_Render::DrawBoundingBoxWorld(xAABB, Asura_Maths::ZeroVector3, Asura_Maths::IdentityQuat, uColour);
        Asura_Primitive_Render::UseDefaultRenderParams();
    }


    for (Asura_Classified_List_It<Asura_Entity_Server> xIt(pxList, true); !xIt.Done(); xIt.Next())
    {
        const Asura_Entity_Server *pxServer = xIt.GetCurrent();

        if (pxServer != NULL)
        {
            const unsigned short usClassification = pxServer->GetClassification();

            if (CanSendMessageToEntity(usClassification))
            {
                const unsigned int uGuid = pxServer->GetGuid();


                if (usClassification == AsuraEntityClass_Container)
                {
                    const Asura_ServerEntity_Container *pxContainer = static_cast<const Asura_ServerEntity_Container *>(pxServer);
                    const Asura_ServerContainerInstance *pxRootInstance = pxContainer->GetServerInstanceRoot();

                    if (pxRootInstance != NULL)
                    {
                        ServerInstancesOverlapFunctor xFunctor(*pxContainer, m_xVolumeGroup);


                        pxRootInstance->Traverse(xFunctor);
                        if (xFunctor.AllInstancesOverlap())
                        {
                            Asura_Network::Forward(pxMessage, uGuid, ASURA_GUID_UNREGISTERED, false, true);
                        }
                    }
                }
                else
                {



                    if (pxServer->GetClassification() == AsuraEntityClass_PhysicsObject)
                    {
                        Asura_ServerEntity_PhysicsObject *pxPhysics = Asura_ServerEntity_PhysicsObject::FindEntity(uGuid);
                        if (pxPhysics->IsMergedWithSkybox())
                        {
                            continue;
                        }
                    }


                    Asura_Any_Type xValue;


                    if (pxServer->GetProperty(0x2A6AF24, xValue, Asura_Any_Type::s_xEmpty))
                    {
                        Asura_Vector_3 xPosition;

                        if (xValue.CopyTo<Asura_Vector_3>(xPosition))
                        {
                            const bool bOverlaps = SendMessageIfContained(pxMessage, uGuid, xPosition);

                            if (dbg_bDisplayProxyVolumes)
                            {
                                const unsigned int uColour = bOverlaps ? 0xFFFFFFFF : 0x40FFFFFF;
                                const float fSize = 1.0f;


                                Asura_Primitive_Render::SetRenderParams(dbg_fDisplayProxyVolumeDuration, 0u, true);
                                Asura_Primitive_Render::DrawCrossWorld(xPosition, uColour, fSize);
                                Asura_Primitive_Render::UseDefaultRenderParams();
                            }
                        }
                    }
                }
            }
        }
    }


    return true;
}
















// match: 0x00E87B50
bool Asura_ServerEntity_ProxyVolume::SendMessageIfContained(const Asura_Message *pxMessage, const unsigned int uEntityGuid, const Asura_Vector_3 &xPosition) const
{

    if (m_xVolumeGroup.Contains(xPosition))
    {

        Asura_Network::Forward(pxMessage, uEntityGuid, ASURA_GUID_UNREGISTERED, false, true);
        return true;
    }
    else
    {
        return false;
    }
}






// match: 0x00E87BE0
bool Asura_ServerEntity_ProxyVolume::SendMessageIfOverlapping(const Asura_Message *pxMessage, const unsigned int uEntityGuid, const Asura_Bounding_Box &xEntityAABB) const
{

    if (m_xVolumeGroup.Overlaps(xEntityAABB))
    {

        Asura_Network::Forward(pxMessage, uEntityGuid, ASURA_GUID_UNREGISTERED, false, true);
        return true;
    }
    else
    {
        return false;
    }
}















// match: 0x00E87C70
Asura_ServerEntity_ProxyVolume::ServerInstancesOverlapFunctor::ServerInstancesOverlapFunctor(const Asura_ServerEntity_Container &xServer, const Asura_VolumeGroup &xVolumeGroup)
    : m_xServer(xServer), m_xVolumeGroup(xVolumeGroup), m_uNumInstances(0u), m_uNumOverlappingInstances(0u)
{
}



// match: 0x00E87E40
bool Asura_ServerEntity_ProxyVolume::ServerInstancesOverlapFunctor::AllInstancesOverlap() const
{
    if (m_uNumInstances == 0u)
    {
        const Asura_Vector_3 &xPosition = m_xServer.GetPosition();


        return m_xVolumeGroup.Contains(xPosition);
    }
    else
    {
        return m_uNumInstances == m_uNumOverlappingInstances;
    }
}




// match: 0x00E87F10
void Asura_ServerEntity_ProxyVolume::ServerInstancesOverlapFunctor::Process(const Asura_ServerContainerInstance *pxEntry)
{

    if (m_uNumOverlappingInstances == m_uNumInstances)
    {
        const unsigned int xUniqueID = pxEntry->GetUniqueID();
        Asura_Vector_3 xPosition;

        if (m_xServer.GetPosition(xUniqueID, xPosition))
        {
            const bool bOverlaps = m_xVolumeGroup.Contains(xPosition);


            if (dbg_bDisplayProxyVolumes)
            {
                const unsigned int uColour = bOverlaps ? 0xFF00FFFF : 0x4000FFFF;
                const float fSize = 1.0f;


                Asura_Primitive_Render::SetRenderParams(dbg_fDisplayProxyVolumeDuration, 0u, true);
                Asura_Primitive_Render::DrawCrossWorld(xPosition, uColour, fSize);
                Asura_Primitive_Render::UseDefaultRenderParams();
            }


            if (bOverlaps)
            {
                m_uNumOverlappingInstances++;
            }

            m_uNumInstances++;
        }
    }
}
