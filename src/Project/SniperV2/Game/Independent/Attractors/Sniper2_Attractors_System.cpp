#include "Attractors/Sniper2_Attractors_System.h"
#include "Attractors/Asura_Attractor_System.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
































// data: 0x01E6A96C
const float Sniper2_Attractors_System::s_fMaxAngleToEnvHook = Asura_Maths::Deg180 / 3.0f;
// data: 0x01E6A970
Asura_TemplateHashTree<Sniper2_Attractor_ProjectData *> Sniper2_Attractors_System::s_xProjectDataTree;

// match: 0x017B52F0
void Sniper2_Attractor_ProjectData::Initialise(const Asura_Attractor_Compiled &xAttractor)
{
    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC06926BD, xAttractor.GetID());
    if (pxBlueprint != NULL) {
        InitialiseFromBlueprint(*pxBlueprint);
    }
}

// match: 0x017B5380
void Sniper2_Attractor_ProjectData::InitialiseFromBlueprint(Asura_Blueprint &xBlueprint)
{
}
// match: 0x017B53C0
void Sniper2_Attractors_System::Initialise()
{

    for (int i = 0; i < Asura_Attractor_System::GetInstance()->GetNumAttractors(); ++i) {

        const Asura_Attractor_Compiled &xAttractor = *Asura_Attractor_System::GetInstance()->GetAttractor(i);

        Sniper2_Attractor_ProjectData *pxProjectData = new Sniper2_Attractor_ProjectData();
        pxProjectData->Initialise(xAttractor);
        s_xProjectDataTree.AddNode(xAttractor.GetID(), pxProjectData);
    }
}

// match: 0x017B5770
void Sniper2_Attractors_System::Shutdown()
{
    s_xProjectDataTree.Reset();
}

// match: 0x017B57C0
bool Sniper2_Attractors_System::GetHorizontalAttractorBestPosition(const Asura_Vector_3 &xPosition, const Asura_Attractor_Compiled &xEnvHook, Asura_Vector_3 &xBestPosition)
{
    Asura_Vector_3 xNodeZeroPos(xEnvHook.GetNode(0)->GetPosition());
    Asura_Vector_3 xNodeOnePos(xEnvHook.GetNode(1)->GetPosition());
    Asura_Vector_3 xNodeOneToNodeZeroDiff = xNodeOnePos - xNodeZeroPos;
    float U = ((xPosition.x - xNodeZeroPos.x) * (xNodeOnePos.x - xNodeZeroPos.x) +
               (xPosition.y - xNodeZeroPos.y) * (xNodeOnePos.y - xNodeZeroPos.y) +
               (xPosition.z - xNodeZeroPos.z) * (xNodeOnePos.z - xNodeZeroPos.z)) /
              xNodeOneToNodeZeroDiff.MagnitudeSquared();
    if (U < 0.0f || U > 1.0f) {
        return false;
    }
    xBestPosition.x = xNodeZeroPos.x + U * (xNodeOnePos.x - xNodeZeroPos.x);
    xBestPosition.y = xNodeZeroPos.y + U * (xNodeOnePos.y - xNodeZeroPos.y);
    xBestPosition.z = xNodeZeroPos.z + U * (xNodeOnePos.z - xNodeZeroPos.z);
    return true;
}

// match: 0x017B5AA0
Sniper2_Attractor_ProjectData *Sniper2_Attractors_System::GetAttractorProjectData(const Asura_Attractor_Compiled &xEnvHook)
{
    return *s_xProjectDataTree.GetDataByHash(xEnvHook.GetID(), true);
}
