#include "Cutscene/Asura_Cutscene_Actor.h"

















// match: 0x0150D630
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Asura_Cutscene_Actor::Project_AllocateActor
Asura_Cutscene_Actor *Asura_Cutscene_Actor::Project_AllocateActor(int iActorType, bool bServer, Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Actor *pxActor = NULL;

    switch (iActorType)
    {
        case ACAT_Hierarchy:
        {

            if (bServer)
            {



                ASURA_ASSERT(false, "Sniper 2 server cutscenes not supported. Asura_ServerCutscene_Actor_Hierarchy unfinished at time of implementation.");
            }
            break;
        }
    }













    return pxActor;
}
