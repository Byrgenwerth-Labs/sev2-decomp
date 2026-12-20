#include "Cutscene/Sniper2_Cutscene_Event.h"
#include "Cutscene/Sniper2_Cutscene_Event_StopReplacing.h"




















// match: 0x0150D700
Asura_Cutscene_Event *Asura_Cutscene_Event::Project_AllocateEvent(int iEventType, Asura_Cutscene *pxCutscene)
{
    switch (iEventType) {




    case SNIPER2_CET_STOP_REPLACING:
        return new Sniper2_Cutscene_Event_StopReplacing(pxCutscene);



    default:
        return NULL;
    }

}
