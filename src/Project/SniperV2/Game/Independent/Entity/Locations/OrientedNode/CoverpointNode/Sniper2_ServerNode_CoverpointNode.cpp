#include "Entity/Locations/OrientedNode/CoverpointNode/Sniper2_ServerNode_CoverpointNode.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_String.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "AI/Asura_AI_Navigation.h"






































// match: 0x01619080
// Sniper2_ServerNode_Coverpoint::Sniper2_ServerNode_Coverpoint
Sniper2_ServerNode_Coverpoint::Sniper2_ServerNode_Coverpoint(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerNode_Coverpoint(usClassification, uGuid)
{




}
// match: 0x016191B0
void Sniper2_ServerNode_Coverpoint::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Sniper2_ServerNode_Coverpoint *pxCoverpointNode = new Sniper2_ServerNode_Coverpoint(SNIPER2_ENTITYCLASS_COVERPOINT, uGuid);
    if (pxCoverpointNode != NULL)
    {
        pxCoverpointNode->ReadFromChunkStream(xStream);
    }
}
// match: 0x01619290
void Sniper2_ServerNode_Coverpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    Asura_ServerNode_Coverpoint::ReadFromChunkStream(xStream);
}
// match: 0x01619340
void Sniper2_ServerNode_Coverpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << uCURRENT_CHUNK_VERSION;


    Asura_ServerNode_Coverpoint::WriteToChunkStream(xStream);
}
// match: 0x016193B0
bool Sniper2_ServerNode_Coverpoint::ProvidesCoverFrom(const Asura_Vector_3 &xPosition) const
{

    return Asura_ServerNode_Coverpoint::ProvidesCoverFrom(xPosition);
}
// match: 0x01619410
// Sniper2_ServerNode_Coverpoint::IsBaseOrDerivativeOf
bool Sniper2_ServerNode_Coverpoint::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == SNIPER2_ENTITYCLASS_COVERPOINT)
    {
        return true;
    }

    return Asura_ServerNode_Coverpoint::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x01619480
Asura_Entity *Sniper2_ServerNode_Coverpoint::Create(const unsigned int uGuid)
{
    return new Sniper2_ServerNode_Coverpoint(SNIPER2_ENTITYCLASS_COVERPOINT, uGuid);
}





















// match: 0x01619530
// Sniper2_ServerNode_Coverpoint::GetProperty
bool Sniper2_ServerNode_Coverpoint::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uProperty == 0x359CD9F5)
    {
        Asura_Quat xOrientQ;
        GetOrientation(xOrientQ);


        Asura_Quat xRotation;
        xRotation.FromRotation(Asura_Maths::Deg180, Asura_Vector_3(0.0f, -1.0f, 0.0f));

        xValue = xOrientQ * xRotation;

        return true;
    }
    else if (uProperty == 0x5588B123)
    {
        xValue = GetIsLowCover();
        return true;
    }
    else
    {
        return Asura_ServerNode_OrientedNode::GetProperty(uProperty, xValue, xAdditionalData);
    }
}
// match: 0x01619820
// Sniper2_ServerNode_Coverpoint::EnumerateProperties
void Sniper2_ServerNode_Coverpoint::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_ServerNode_OrientedNode::EnumerateProperties(xEnumerator);


    xEnumerator.Enumerate(0x5588B123, GetIsLowCover(), 3u, 1u, "is Low Cover", "Is the Cover Point Low Cover");
}
