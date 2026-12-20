#pragma once

#include "Core/Asura_MemPool.h"

class Asura_Affector;
class Asura_Affector_Global;
class Asura_Affector_Global_Directional;

class Asura_Affector_System {
public:
    static void Initialise();
    static void Reset();
    static void Update();
    static void Shutdown();
    static int CreateGlobalAffector();
    static void DestroyGlobalAffector(const int);
    static Asura_Affector_Global *GetGlobalAffectorPointer(const int);
    static int CreateGlobalDirectionalAffector();
    static void DestroyGlobalDirectionalAffector(const int);
    static Asura_Affector_Global_Directional *GetGlobalDirectionalAffectorPointer(const int);
    // match: 0x00B36480
    static Asura_TrackingHandlePool<Asura_Affector_Global_Directional> *GetGlobalDirectionalAffectorList()
    {
        return s_pxDynamicGlobalDirectionalAffectorList;
    }
    static int CreateAffector();
    static void DestroyAffector(const int);
    static Asura_Affector *GetAffectorPointer(const int);
    static void MakeAffectorListForBoundingBox(const Asura_Bounding_Box &, const unsigned int, Asura_Affector **, unsigned int &);
    static Asura_AVector3 CalculateForceAtPosition(const Asura_AVector3 &, const float, const Asura_Affector *const *, const unsigned int);
    static Asura_AVector3 CalculateLocalAffectorForceAtPosition(const Asura_AVector3 &, const float, const Asura_Affector *const *, const unsigned int);
    static Asura_AVector3 CalculateGlobalAffectorForceAtPosition(const Asura_AVector3 &);
    static Asura_AVector3 CalculateGlobalDirectionalAffectorForce();
    static bool HasActiveAffectors();
    static bool HasActiveLocalAffectors();
    static bool HasActiveGlobalAffectors();

private:
    static Asura_TrackingHandlePool<Asura_Affector> *s_pxDynamicAffectorList;
    static Asura_TrackingHandlePool<Asura_Affector_Global> *s_pxDynamicGlobalAffectorList;
    static Asura_TrackingHandlePool<Asura_Affector_Global_Directional> *s_pxDynamicGlobalDirectionalAffectorList;
    static float s_fGlobalAffectorStrength;
    static float s_fGlobalAffectorTime;
    static unsigned int s_uNumActiveAffectors;
    static unsigned int s_uNumActiveGlobalAffectors;
    static unsigned int s_uNumActiveLocalAffectors;
    static unsigned int s_uNumActiveGlobalDirectionalAffectors;
};
