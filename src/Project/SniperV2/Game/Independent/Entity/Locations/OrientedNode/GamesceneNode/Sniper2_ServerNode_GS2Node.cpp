#include "Entity/Locations/OrientedNode/GamesceneNode/Sniper2_ServerNode_GS2Node.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"


















// data: 0x01E65DD4
Asura_Hashed_List<Sniper2_ServerNode_GS2Node> Sniper2_ServerNode_GS2Node::s_xList(7);

// match: 0x01619930
Sniper2_ServerNode_GS2Node::Sniper2_ServerNode_GS2Node(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerNode_GS2Node(usClassification, uGuid)
{
    s_xList.AddToList(this, true);
}


// match: 0x01619A10
Sniper2_ServerNode_GS2Node::~Sniper2_ServerNode_GS2Node()
{
    s_xList.RemoveFromList(this);
}

// match: 0x01619AB0
void Sniper2_ServerNode_GS2Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion = xStream.PeekInt();

    if (uVersion < uCURRENT_CHUNK_VERSION)
    {
        Asura_ServerNode_GS2Node::ReadFromChunkStream(xStream);
    }
    else
    {
        xStream >> uVersion;


        if (GetClassification() == 80)
        {

            Asura_ServerNode_GS2Node::ReadFromChunkStream(xStream);
        }


        if (uVersion == uCURRENT_CHUNK_VERSION)
        { // RULE-EXCEPTION: R17, compiled-out body: the target jumps from this empty block past its else (the $LN labels and scope numbers count it, lines 62..65)
        }
        else
        {
            ASURA_ASSERTF(uVersion <= uCURRENT_CHUNK_VERSION, "Sniper2_ServerNode_GS2Node::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        }
    }
}


// match: 0x01619C60
void Sniper2_ServerNode_GS2Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << static_cast<int>(uCURRENT_CHUNK_VERSION);


    if (GetClassification() == 80) {


        Asura_ServerNode_GS2Node::WriteToChunkStream(xStream);
    }
}


// match: 0x01619D00
bool Sniper2_ServerNode_GS2Node::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == 80) {

        return true;
    }
    return Asura_ServerNode_GS2Node::IsBaseOrDerivativeOf(usClassification);
}











// match: 0x01619D80
Asura_Entity *Sniper2_ServerNode_GS2Node::Create(const unsigned int uGuid)
{
    return new Sniper2_ServerNode_GS2Node(80, uGuid);
}
