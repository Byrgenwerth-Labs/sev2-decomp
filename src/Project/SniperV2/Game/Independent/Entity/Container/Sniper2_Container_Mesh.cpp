#include "Entity/Container/Sniper2_Container_Mesh.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"




























// match: 0x016019B0
// Sniper2_Container_Mesh::Sniper2_Container_Mesh
Sniper2_Container_Mesh::Sniper2_Container_Mesh() : m_bIgnoreForAIVisionLOS(false)
{
}
// match: 0x01601AE0
void Sniper2_Container_Mesh::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = xStream.PeekUInt();
    if (uVersion < iCURRENT_VERSION)
    {

        PARENT::ReadFromChunkStream(xStream);
    }
    else
    {
        Asura_Chunk_Stream_ReadHelper<iCURRENT_VERSION> xReadHelper(xStream);
        xReadHelper.ReadAndCheckVersion(iCURRENT_VERSION);

        PARENT::ReadFromChunkStream(xStream);

        xReadHelper.Read(iCURRENT_VERSION, m_bIgnoreForAIVisionLOS, false);
    }
}
// match: 0x01601BE0
void Sniper2_Container_Mesh::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << iCURRENT_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_bIgnoreForAIVisionLOS;
}






// match: 0x01601C60
// Sniper2_ClientContainerInstance_Mesh::Sniper2_ClientContainerInstance_Mesh
Sniper2_ClientContainerInstance_Mesh::Sniper2_ClientContainerInstance_Mesh(const Sniper2_Container_Mesh &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent) : PARENT(xContainer, xInterface, pxParent)
{
}
// match: 0x01601D90
bool Sniper2_ClientContainerInstance_Mesh::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{
    const Sniper2_Container_Mesh &xSniper2ContainerMesh = GetContainer();

    if (xSniper2ContainerMesh.IsIgnoreForAIVisionLOS() && Sniper2_ClientEntity_PhysicalObject::UseIgnoreForAIVisionFlagInLOSTest())
    {
        return false;
    }

    return PARENT::LOSTest(pxInput, pxOutput);
}
