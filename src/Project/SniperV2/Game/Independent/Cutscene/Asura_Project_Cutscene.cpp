#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Sniper2_Cutscene.h"
#include "Cutscene/Asura_Cutscene_Attachment.h"


















// match: 0x0150D4B0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_Cutscene *Asura_Cutscene::Project_AllocateCutscene(int iCutsceneType, const Asura_String &xName)
{
    return new Sniper2_Cutscene(xName);
}

// match: 0x0150D560
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
float Asura_Cutscene::Project_GetDefaultInitialFOV()
{
    return Asura_Maths::DegToRad(46.692f);
}

// match: 0x0150D600
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_Cutscene_Attachment *Asura_Cutscene_Attachment::Project_AllocateAttachment(Asura_Cutscene_Actor_Hierarchy *pxParentActor, int iType)
{
    return NULL;
}
