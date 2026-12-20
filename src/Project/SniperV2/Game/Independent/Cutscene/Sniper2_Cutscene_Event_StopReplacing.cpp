#include "Cutscene/Sniper2_Cutscene_Event_StopReplacing.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_Actor.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Animation/Asura_Hierarchy.h"

















// match: 0x0150DA30
Sniper2_Cutscene_Event_StopReplacing::Sniper2_Cutscene_Event_StopReplacing(Asura_Cutscene *pxCutscene) : Asura_Cutscene_Event(1000, pxCutscene), m_bStop(true)
{
}
// match: 0x0150DB70
void Sniper2_Cutscene_Event_StopReplacing::Trigger(Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Event::Trigger(pxCutscene);

    if (m_pxTargetActor != NULL) {
        m_pxTargetActor->HideEntityToReplace(!m_bStop);
    } else {



        ASURA_ASSERT(false, "No actor!");
    }
}












// match: 0x0150DC70
void Sniper2_Cutscene_Event_StopReplacing::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    int iCurrentChunkVersion;
    xStream >> iCurrentChunkVersion;

    switch (iCurrentChunkVersion) {
    case 0:
    {
        Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);
        xStream >> m_bStop;
        break;
    }



    default:
    {
        ASURA_ASSERTF(false, "Unknown chunk version (%d) in Sniper2_Cutscene_Event_StopReplacing", iCurrentChunkVersion);
        break;
    }
    }
}
