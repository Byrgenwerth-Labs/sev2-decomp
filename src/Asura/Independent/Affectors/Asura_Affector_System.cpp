#include "Affectors/Asura_Affector_System.h"
#include "Affectors/Asura_Affector.h"
#include "Affectors/Asura_Affector_Global.h"
#include "Affectors/Asura_Affector_Global_Directional.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Timers.h"

// data: 0x01A3C7F8
Asura_TrackingHandlePool<Asura_Affector> *Asura_Affector_System::s_pxDynamicAffectorList = NULL;
// data: 0x01A3C7F4
Asura_TrackingHandlePool<Asura_Affector_Global> *Asura_Affector_System::s_pxDynamicGlobalAffectorList = NULL;
// data: 0x01A3C7FC
Asura_TrackingHandlePool<Asura_Affector_Global_Directional> *Asura_Affector_System::s_pxDynamicGlobalDirectionalAffectorList = NULL;
// data: 0x01A3C800
float Asura_Affector_System::s_fGlobalAffectorStrength = 0.0f;
// data: 0x01A3C804
float Asura_Affector_System::s_fGlobalAffectorTime = 0.0f;
// data: 0x01A3C808
unsigned int Asura_Affector_System::s_uNumActiveAffectors = 0;
// data: 0x01A3C80C
unsigned int Asura_Affector_System::s_uNumActiveGlobalAffectors = 0;
// data: 0x01A3C810
unsigned int Asura_Affector_System::s_uNumActiveLocalAffectors = 0;
// data: 0x01A3C814
unsigned int Asura_Affector_System::s_uNumActiveGlobalDirectionalAffectors = 0;






























// match: 0x00B37020
void Asura_Affector_System::Initialise()
{
    s_pxDynamicAffectorList = new Asura_TrackingHandlePool<Asura_Affector>(16, 0);
    s_pxDynamicGlobalAffectorList = new Asura_TrackingHandlePool<Asura_Affector_Global>(16, 0);
    s_pxDynamicGlobalDirectionalAffectorList = new Asura_TrackingHandlePool<Asura_Affector_Global_Directional>(4, 0);

    s_fGlobalAffectorStrength = 0.0f;
    s_fGlobalAffectorTime = 0.0f;

    s_uNumActiveAffectors = 0;
    s_uNumActiveLocalAffectors = 0;
    s_uNumActiveGlobalAffectors = 0;
    s_uNumActiveGlobalDirectionalAffectors = 0;

    Asura_Affector_Global_Directional::ResetGlobalDirectionalAffectorBoundingBoxConstraints();
}
// match: 0x00B372F0
void Asura_Affector_System::Reset()
{
    ASURA_ASSERT(s_pxDynamicAffectorList, "Reset called when not Initialised - crash imminent.");
    s_pxDynamicAffectorList->Reset();
    s_pxDynamicGlobalAffectorList->Reset();
    s_pxDynamicGlobalDirectionalAffectorList->Reset();
    s_fGlobalAffectorStrength = 0.0f;
    s_fGlobalAffectorTime = 0.0f;
    s_uNumActiveAffectors = 0;
    s_uNumActiveGlobalAffectors = 0;
    s_uNumActiveLocalAffectors = 0;
    s_uNumActiveGlobalDirectionalAffectors = 0;
    Asura_Affector_Global_Directional::ResetGlobalDirectionalAffectorBoundingBoxConstraints();
}




// match: 0x00B37420
void Asura_Affector_System::Update()
{
    Asura_TrackingHandlePool_Iterator<Asura_Affector> xIterator = s_pxDynamicAffectorList->GetIterator();
    Asura_TrackingHandlePool_Iterator<Asura_Affector_Global> xGlobalIterator = s_pxDynamicGlobalAffectorList->GetIterator();
    const float fTimeStep = Asura_Timers::GetGameTimeSlice();
    float fTotalResponseScale = 0.0f;
    s_uNumActiveAffectors = 0;
    s_uNumActiveGlobalAffectors = 0;
    s_uNumActiveLocalAffectors = 0;
    s_uNumActiveGlobalDirectionalAffectors = 0;
    for (xIterator.Begin(); !xIterator.End(); xIterator.Next()) {
        Asura_Affector *pxAffector = xIterator.GetCurrentPointer();
        if (pxAffector->IsActive()) {
            s_uNumActiveAffectors++;
            s_uNumActiveLocalAffectors++;
        }
    }

    s_fGlobalAffectorStrength = 0.0f;

    for (xGlobalIterator.Begin(); !xGlobalIterator.End(); xGlobalIterator.Next()) {
        Asura_Affector_Global *pxAffector = xGlobalIterator.GetCurrentPointer();
        if (pxAffector->IsActive()) {
            s_fGlobalAffectorStrength += pxAffector->GetStrength();
            fTotalResponseScale += pxAffector->GetResponseScale();
            s_uNumActiveAffectors++;
            s_uNumActiveGlobalAffectors++;
        }
    }

    Asura_TrackingHandlePool_Iterator<Asura_Affector_Global_Directional> xGlobalDirIterator = s_pxDynamicGlobalDirectionalAffectorList->GetIterator();
    for (xGlobalDirIterator.Begin(); !xGlobalDirIterator.End(); xGlobalDirIterator.Next()) {
        Asura_Affector_Global_Directional *pxAffector = xGlobalDirIterator.GetCurrentPointer();
        if (pxAffector->IsActive()) {
            s_uNumActiveAffectors++;
            s_uNumActiveGlobalDirectionalAffectors++;
        }
    }

    s_fGlobalAffectorTime += (s_uNumActiveGlobalAffectors > 0) ? (fTotalResponseScale / static_cast<float>(s_uNumActiveGlobalAffectors)) * fTimeStep : fTimeStep;
}
















// match: 0x00B37900
void Asura_Affector_System::Shutdown()
{
    delete s_pxDynamicAffectorList;
    delete s_pxDynamicGlobalAffectorList;
    delete s_pxDynamicGlobalDirectionalAffectorList;
    s_pxDynamicAffectorList = NULL;
    s_pxDynamicGlobalAffectorList = NULL;
    s_pxDynamicGlobalDirectionalAffectorList = NULL;
    s_uNumActiveAffectors = 0;
    s_uNumActiveGlobalAffectors = 0;
    s_uNumActiveLocalAffectors = 0;
    s_uNumActiveGlobalDirectionalAffectors = 0;
}




// match: 0x00B37BE0
int Asura_Affector_System::CreateAffector()
{
    const int iHandle = s_pxDynamicAffectorList->Allocate();
    if (iHandle == ASURA_INVALID_HANDLE) {
        return ASURA_INVALID_HANDLE;
    } else {
        Asura_Affector *pxAffector = s_pxDynamicAffectorList->GetPointer(iHandle);
        pxAffector->Reset();
        return iHandle;
    }
}



// match: 0x00B37D10
void Asura_Affector_System::DestroyAffector(const int iHandle)
{
    if (iHandle != ASURA_INVALID_HANDLE) {
        s_pxDynamicAffectorList->Deallocate(iHandle);
    }
}





// match: 0x00B37D70
Asura_Affector *Asura_Affector_System::GetAffectorPointer(const int iHandle)
{
    ASURA_ASSERT(iHandle!=ASURA_INVALID_HANDLE, "Invalid handle!");
    return s_pxDynamicAffectorList->GetPointer(iHandle);
}


// match: 0x00B37E20
int Asura_Affector_System::CreateGlobalAffector()
{
    const int iHandle = s_pxDynamicGlobalAffectorList->Allocate();
    if (iHandle == ASURA_INVALID_HANDLE) {
        return 0;
    } else {
        Asura_Affector_Global *pxAffector = s_pxDynamicGlobalAffectorList->GetPointer(iHandle);
        pxAffector->Reset();
        return iHandle;
    }
}




// match: 0x00B37F30
void Asura_Affector_System::DestroyGlobalAffector(const int iHandle)
{
    if (iHandle != ASURA_INVALID_HANDLE) {
        s_pxDynamicGlobalAffectorList->Deallocate(iHandle);
    }
}




// match: 0x00B37F90
Asura_Affector_Global *Asura_Affector_System::GetGlobalAffectorPointer(const int iHandle)
{
    ASURA_ASSERT(iHandle!=ASURA_INVALID_HANDLE, "Invalid handle!");
    return s_pxDynamicGlobalAffectorList->GetPointer(iHandle);
}
// match: 0x00B38040
int Asura_Affector_System::CreateGlobalDirectionalAffector()
{
    const int iHandle = s_pxDynamicGlobalDirectionalAffectorList->Allocate();
    if (iHandle == ASURA_INVALID_HANDLE) {
        return 0;
    } else {
        Asura_Affector_Global_Directional *pxAffector = s_pxDynamicGlobalDirectionalAffectorList->GetPointer(iHandle);
        pxAffector->Reset();
        return iHandle;
    }
}

// match: 0x00B38160
void Asura_Affector_System::DestroyGlobalDirectionalAffector(const int iHandle)
{
    if (iHandle != ASURA_INVALID_HANDLE) {
        s_pxDynamicGlobalDirectionalAffectorList->Deallocate(iHandle);
    }
}





// match: 0x00B381C0
Asura_Affector_Global_Directional *Asura_Affector_System::GetGlobalDirectionalAffectorPointer(const int iHandle)
{
    ASURA_ASSERT(iHandle!=ASURA_INVALID_HANDLE, "Invalid handle!");
    return s_pxDynamicGlobalDirectionalAffectorList->GetPointer(iHandle);
}

// match: 0x00B38270
void Asura_Affector_System::MakeAffectorListForBoundingBox(const Asura_Bounding_Box &xBoundingBox, const unsigned int uAffectorArraySizeMax, Asura_Affector **papxAffectorsFound, unsigned int &uAffectorArraySize)
{
    unsigned int uAffectorArraySizeWanted = 0;
    uAffectorArraySize = 0;
    Asura_TrackingHandlePool_Iterator<Asura_Affector> xIteratorAffector = s_pxDynamicAffectorList->GetIterator();
    for (xIteratorAffector.Begin(); !xIteratorAffector.End(); xIteratorAffector.Next()) {
        Asura_Affector *const pxAffector = xIteratorAffector.GetCurrentPointer();
        if (!pxAffector->IsActive()) {
            continue;
        }
        const bool bIntersects = xBoundingBox.IntersectsSphere(pxAffector->GetPosition(), pxAffector->GetRange());
        if (!bIntersects) {
            continue;
        }









        ASURA_ASSERTF(uAffectorArraySize < uAffectorArraySizeMax, "Supplied Array (%d) not large enough to store all of the found Affectors", uAffectorArraySizeMax);
        if (uAffectorArraySizeMax <= uAffectorArraySize) {
            uAffectorArraySizeWanted++;
            continue;
        }
        papxAffectorsFound[uAffectorArraySize] = pxAffector;
        uAffectorArraySize++;
        uAffectorArraySizeWanted++;
    }










    ASURA_ASSERTF(uAffectorArraySize <= uAffectorArraySizeMax, "Supplied Array (%d) not large enough to store all of the found Affectors. %d found Total.", uAffectorArraySizeMax, uAffectorArraySizeWanted);
}

// match: 0x00B385A0
Asura_AVector3 Asura_Affector_System::CalculateGlobalDirectionalAffectorForce()
{
    Asura_AVector3 xForce(0.0f, 0.0f, 0.0f);
    Asura_TrackingHandlePool_Iterator<Asura_Affector_Global_Directional> xIteratorAffector = s_pxDynamicGlobalDirectionalAffectorList->GetIterator();
    for (xIteratorAffector.Begin(); !xIteratorAffector.End(); xIteratorAffector.Next()) {
        Asura_Affector_Global_Directional *const pxAffector = xIteratorAffector.GetCurrentPointer();
        if (pxAffector != NULL) {
            const Asura_Vector_3 &xVel = pxAffector->GetVelocity();
            Asura_AVector3 xTemp(xVel);
            xForce += xTemp;
        }
    }
    return xForce;
}
