#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_Maths.h"
#include "Attractors/Asura_Attractor_System.h"
class Asura_Attractor_Compiled;
class Asura_Blueprint;


























// vtable: 0x01A0F618
class Sniper2_Attractor_ProjectData {
public:
    // match: 0x017B5670
    Sniper2_Attractor_ProjectData() {}
    // match: 0x017B5730
    virtual ~Sniper2_Attractor_ProjectData() {}
    void Initialise(const Asura_Attractor_Compiled &xAttractor);
protected:
    virtual void InitialiseFromBlueprint(Asura_Blueprint &xBlueprint);
};

class Sniper2_Attractors_System {
public:
    static void Initialise();
    static void Shutdown();
    static bool GetHorizontalAttractorBestPosition(const Asura_Vector_3 &xPosition, const Asura_Attractor_Compiled &xEnvHook, Asura_Vector_3 &xBestPosition);
    static Sniper2_Attractor_ProjectData *GetAttractorProjectData(const Asura_Attractor_Compiled &xEnvHook);
private:
    static const float s_fMaxAngleToEnvHook;
    static Asura_TemplateHashTree<Sniper2_Attractor_ProjectData *> s_xProjectDataTree;
};
