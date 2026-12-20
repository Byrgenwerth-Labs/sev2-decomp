#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ChooseNode.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"











































// match: 0x014AD0C0
Sniper2_BehaviourParams_BTA_ChooseNode::Sniper2_BehaviourParams_BTA_ChooseNode(const unsigned int uBehaviourType) : PARENT(uBehaviourType)
{
}
// match: 0x014AD280
void Sniper2_BehaviourParams_BTA_ChooseNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_ChooseNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}



// match: 0x014AD3B0
void Sniper2_BehaviourParams_BTA_ChooseNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
