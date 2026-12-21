#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_PosAndOriInterpolator.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_DynamicBVH.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Camera/Asura_Camera.h"

// data: 0x01BA106C
Asura_Classified_List<Asura_Entity_Renderable> Asura_Entity_Renderable::s_xList(8);

// data: 0x01BA10A0
Asura_Classified_List<Asura_Entity_Renderable> Asura_Entity_Renderable::s_xRenderableList(8);

// data: 0x01BA10D4
Asura_DynamicBVH<Asura_Entity_Renderable> Asura_Entity_Renderable::s_xRenderableBVH;

// data: 0x01A2D56C
bool Asura_Entity_Renderable::s_bRenderableListChanged = true;

extern "C" {
// data: 0x01BA1060
bool g_bRenderableBVHInUse;
}













// match: 0x00D79E50
void Asura_Entity_Renderable::Reset()
{
    Asura_Entity_Renderable::s_xRenderableBVH.Reset();
    g_bRenderableBVHInUse = false;
}
// match: 0x00D79EB0
Asura_Entity_Renderable::Asura_Entity_Renderable(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_Entity_Client(usClassification, ASURA_GUID_UNREGISTERED)

{

    m_pxPosAndOriInterpolator = new Asura_PosAndOriInterpolator;

    m_pxPosAndOriInterpolator->SetOwnerGuid(GetGuid());

    m_uCurrentPositionFrameStamp = 0xFFFFFFFF;
    m_uCurrentOrientationFrameStamp = 0xFFFFFFFF;











    m_xCurrentVelocity.Zero();
    m_xCurrentPosition.Zero();
    m_xCurrentOrientation.Identity();

    m_ucInvisibleFlags = 0;
    m_bIgnoreVisibilityChecks = false;
    m_bIsEntityCurrentlyMoving = true;
    m_bEntityAlwaysMoves = false;
    m_bRemoveFromRenderableListIfInvisible = true;
    m_bIsInRenderableList = false;
    m_bIsInLOSList = false;

    AddToList();
    AddToRenderableList();
}

// match: 0x00D7A3F0
Asura_Entity_Renderable::~Asura_Entity_Renderable()
{
    if (m_pxPosAndOriInterpolator != NULL) {
        delete m_pxPosAndOriInterpolator;
    }
    RemoveFromList();
    if (!m_bRemoveFromRenderableListIfInvisible || !IsInvisible()) {
        RemoveFromRenderableList();
    }
    RemoveFromLineOfSightList();
}









// match: 0x00D7A5B0
const Asura_Vector_3 &Asura_Entity_Renderable::GetCurrentPosition() const
{
    if (m_pxPosAndOriInterpolator == NULL) {
        return m_xCurrentPosition;
    }
    if (m_uCurrentPositionFrameStamp == Asura_Timers::GetFrameNumber()) {
        return m_xCurrentPosition;
    }
    m_uCurrentPositionFrameStamp = Asura_Timers::GetFrameNumber();
    m_pxPosAndOriInterpolator->GetCurrentPosition(m_xCurrentPosition, m_xCurrentVelocity);
    return m_xCurrentPosition;
}












// match: 0x00D7A660
const Asura_Matrix_3x3 &Asura_Entity_Renderable::GetCurrentOrientation() const
{
    if (m_pxPosAndOriInterpolator == NULL) {
        return m_xCurrentOrientation;
    }
    if (m_uCurrentOrientationFrameStamp == Asura_Timers::GetFrameNumber()) {
        return m_xCurrentOrientation;
    }
    m_uCurrentOrientationFrameStamp = Asura_Timers::GetFrameNumber();
    m_pxPosAndOriInterpolator->GetCurrentOrientation(m_xCurrentOrientation);
    return m_xCurrentOrientation;
}










// match: 0x00D7A700
void Asura_Entity_Renderable::GetCurrentVelocity(Asura_Vector_3 &xVelocity) const
{
    if (m_pxPosAndOriInterpolator == NULL) {
        xVelocity = Asura_Maths::ZeroVector3;
        return;
    }
    if (m_uCurrentPositionFrameStamp != Asura_Timers::GetFrameNumber()) {
        m_uCurrentPositionFrameStamp = Asura_Timers::GetFrameNumber();
        m_pxPosAndOriInterpolator->GetCurrentPosition(m_xCurrentPosition, m_xCurrentVelocity);
    }
    xVelocity = m_xCurrentVelocity;
}










// match: 0x00D7A7C0
void Asura_Entity_Renderable::GetCurrentAngularVelocity(Asura_Euler_3 &xEuler) const
{
    if (m_pxPosAndOriInterpolator == NULL) {
        xEuler.Zero();
        return;
    }
    m_pxPosAndOriInterpolator->GetCurrentAngularVelocity(xEuler);
}






// match: 0x00D7A840
void Asura_Entity_Renderable::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_pxPosAndOriInterpolator != NULL) {
        m_pxPosAndOriInterpolator->TeleportTo(xPosition, xOrientation);
    }
    m_uCurrentPositionFrameStamp = Asura_Timers::GetFrameNumber();
    m_uCurrentOrientationFrameStamp = Asura_Timers::GetFrameNumber();
    m_xCurrentPosition = xPosition;
    m_xCurrentOrientation = xOrientation;
    m_xCurrentVelocity.Zero();
}









// match: 0x00D7A900
void Asura_Entity_Renderable::InitialiseMovingObject(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientQuat, const Asura_Vector_3 &xVelocity, float fServerTime)
{
    ASURA_ASSERT(m_pxPosAndOriInterpolator, "no interpolator - object can't move");
    if (m_pxPosAndOriInterpolator != NULL) {

        m_pxPosAndOriInterpolator->InitialiseMovingObject(xPosition, xOrientQuat, xVelocity, fServerTime);
    }
}

// match: 0x00D7A9E0
const Asura_Vector_3 &Asura_Entity_Renderable::GetLastReportedPosition() const
{
    if (m_pxPosAndOriInterpolator != NULL) {
        return m_pxPosAndOriInterpolator->GetLastReportedPosition();
    } else {
        return m_xCurrentPosition;
    }
}








// match: 0x00D7AA50
const Asura_Quat &Asura_Entity_Renderable::GetLastReportedOrientation() const
{

    if (m_pxPosAndOriInterpolator != NULL) {

        return m_pxPosAndOriInterpolator->GetLastReportedOrientation();

    } else {

        ASURA_ASSERT(false, "can't return last reported orient quat for non-moving objects. Use GetLastReportedOrientationMatrix()");
        return Asura_Maths::IdentityQuat;




    }
}

// match: 0x00D7AB20
void Asura_Entity_Renderable::GetLastReportedOrientationMatrix(Asura_Matrix_3x3 &xMat) const
{
    if (m_pxPosAndOriInterpolator != NULL) {
        m_pxPosAndOriInterpolator->GetLastReportedOrientation().ToMatrix(xMat);
        return;
    }
    xMat = m_xCurrentOrientation;
}










// match: 0x00D7ABB0
void Asura_Entity_Renderable::ProcessNewPositionAndOrientationData(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, float fServerTimestamp)
{
    bool bMoving;
    bMoving = false;
    if (m_pxPosAndOriInterpolator == NULL) {
        m_xCurrentPosition = xPosition;
        xOrientation.ToMatrix(m_xCurrentOrientation);
        m_bIsEntityCurrentlyMoving = m_bEntityAlwaysMoves;
        return;
    } else {
        m_pxPosAndOriInterpolator->ProcessNewData(xPosition, xOrientation, fServerTimestamp, NULL);
    }
    if (m_bEntityAlwaysMoves || m_pxPosAndOriInterpolator->IsMoving()) {
        bMoving = true;
    }
    if (m_bIsEntityCurrentlyMoving != bMoving) {
        SetEntityCurrentlyMoving(bMoving);
    }
}





























































// match: 0x00D7ACF0
void Asura_Entity_Renderable::SetTimeLagType(Asura_Entity_Renderable::TimeLagType eType)
{

    ASURA_ASSERT(m_pxPosAndOriInterpolator, "");
    if (m_pxPosAndOriInterpolator != NULL) {

        m_pxPosAndOriInterpolator->SetTimeLagType(eType);
    }

}
// match: 0x00D7AE10
bool Asura_Entity_Renderable::GetPositionForDialogue(Asura_Vector_3 &xPosition) const
{
    xPosition = GetCurrentPosition();
    return true;
}

// match: 0x00D7AE90
void Asura_Entity_Renderable::SetInvisibleFlag(bool bInvisible)
{
    bool bWasInvisible;
    bWasInvisible = IsInvisible();
    m_bInvisibleGeneral = bInvisible;
    SetInvisibleInternal(bInvisible, bWasInvisible);
}
// match: 0x00D7AF20
void Asura_Entity_Renderable::SetInvisibleByPhysicalFlag(bool bInvisible)
{
    bool bWasInvisible;
    bWasInvisible = IsInvisible();
    m_bInvisibleByPhysicalFlag = bInvisible;
    SetInvisibleInternal(bInvisible, bWasInvisible);
}
// match: 0x00D7AFB0
void Asura_Entity_Renderable::SetInvisibleByCutscene(bool bInvisible)
{
    bool bWasInvisible;
    bWasInvisible = IsInvisible();
    m_bInvisibleByCutscene = bInvisible;
    SetInvisibleInternal(bInvisible, bWasInvisible);
}
// match: 0x00D7B040
void Asura_Entity_Renderable::SetInvisibleByDeactivation(bool bInvisible)
{
    bool bWasInvisible;
    bWasInvisible = IsInvisible();
    m_bInvisibleByDeactivation = bInvisible;
    SetInvisibleInternal(bInvisible, bWasInvisible);
}

// match: 0x00D7B0D0
void Asura_Entity_Renderable::SetInvisibleInternal(bool bInvisible, bool bWasInvisible)
{
    if (m_bRemoveFromRenderableListIfInvisible) {
        if (bWasInvisible != IsInvisible()) {
            if (bInvisible) {
                RemoveFromRenderableList();
            } else {
                AddToRenderableList();
            }
            OnVisibilityChanged();
        }
    }
}




// match: 0x00D7B190
void Asura_Entity_Renderable::AddToList()
{
    Asura_Entity_Renderable::s_xList.AddToList(this, false);
}
// match: 0x00D7B1F0
void Asura_Entity_Renderable::RemoveFromList()
{
    Asura_Entity_Renderable::s_xList.RemoveFromList(this);
}
// match: 0x00D7B250
void Asura_Entity_Renderable::AddToRenderableList()
{
    if (!m_bIsInRenderableList) {

        ASURA_ASSERT(!g_bRenderableBVHInUse, "Code bug: changing entity render list during rendering - this can cause crashes");

        Asura_Entity_Renderable::s_xRenderableList.AddToList(this, false);
        m_bIsInRenderableList = true;
        Asura_Entity_Renderable::s_bRenderableListChanged = true;
    }
}
// match: 0x00D7B340
void Asura_Entity_Renderable::RemoveFromRenderableList()
{
    if (m_bIsInRenderableList) {

        ASURA_ASSERT(!g_bRenderableBVHInUse, "Code bug: changing entity render list during rendering - this can cause crashes");

        Asura_Entity_Renderable::s_xRenderableList.RemoveFromList(this);
        Asura_Entity_Renderable::s_xRenderableBVH.RemoveObject(this);

        m_bIsInRenderableList = false;
        Asura_Entity_Renderable::s_bRenderableListChanged = true;
    }

}
// match: 0x00D7B450
void Asura_Entity_Renderable::GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const
{
    ASURA_ASSERT(false, "Code bug: the derived class does not implement GetLineOfSightAABB()");
}
// match: 0x00D7B500
void Asura_Entity_Renderable::AddToLineOfSightList()
{
    m_bIsInLOSList = true;
}
// match: 0x00D7B550
void Asura_Entity_Renderable::RemoveFromLineOfSightList() const
{
    m_bIsInLOSList = false;
}



// match: 0x00D7B5A0
void Asura_Entity_Renderable::OnEntityActivate()
{
    Asura_Entity_Client::OnEntityActivate();
    SetInvisibleByDeactivation(false);
}

// match: 0x00D7B610
void Asura_Entity_Renderable::OnEntityDeactivate()
{
    Asura_Entity_Client::OnEntityDeactivate();
    SetInvisibleByDeactivation(true);
    RemoveFromLineOfSightList();
}




class RenderableEntityBVH_Iterator : public Asura_Classified_List_It<Asura_Entity_Renderable> {
public:
    // match: 0x00D7B9C0
    RenderableEntityBVH_Iterator(const Asura_Classified_List<Asura_Entity_Renderable> *pxList)
        : Asura_Classified_List_It<Asura_Entity_Renderable>(pxList, true)
    {
    }
};


class RenderableEntityBVH_BBRetrievalWrapper {
public:
    // match: 0x00D7E9C0
    static void GetAABB(Asura_Entity_Renderable &xEntity, Asura_Bounding_Box &xAABB)
    {
        xEntity.GetRenderAABB(xAABB);
        ASURA_ASSERTF(xAABB.IsValidAndSensiblySized(), "Entity reported invalid or oversized BB (GUID %u, classification %u)", xEntity.GetGuid(), xEntity.GetClassification());
    }
};

// match: 0x00D7B680
const Asura_DynamicBVH<Asura_Entity_Renderable> &Asura_Entity_Renderable::GetRenderableBVH()
{


    ASURA_ASSERT(g_bRenderableBVHInUse, "Code bug: GetRenderableBVH() called before BVH has been updated");




    if (Asura_Entity_Renderable::s_bRenderableListChanged) {

        ASURA_ASSERT(false, "Code bug: Renderable list has changed since BVH updated");
        Asura_Entity_Renderable::UpdateRenderableBVH();
    }

    return Asura_Entity_Renderable::s_xRenderableBVH;
}
// match: 0x00D7B7A0
void Asura_Entity_Renderable::FinishedWithRenderableBVH()
{
    g_bRenderableBVHInUse = false;
}
// match: 0x00D7B7E0
bool Asura_Entity_Renderable::IsRenderableBVHInUse()
{
    return g_bRenderableBVHInUse;
}
// match: 0x00D7B820
void Asura_Entity_Renderable::UpdateRenderableBVH()
{
    ASURA_ASSERT(!g_bRenderableBVHInUse, "Code bug: UpdateRenderableBVH() called multiple times a frame");

    g_bRenderableBVHInUse = true;

    ASURA_CPU_PROFILE_START(36, "Update RenderableBVH");



    if (Asura_Entity_Renderable::s_bRenderableListChanged) {

        Asura_Entity_Renderable::s_xRenderableBVH.Reset();
        Asura_Entity_Renderable::s_bRenderableListChanged = false;
    }


    RenderableEntityBVH_Iterator xIt(Asura_Entity_Renderable::GetRenderableList());
    Asura_Entity_Renderable::s_xRenderableBVH.CreateOrRefit<RenderableEntityBVH_BBRetrievalWrapper,RenderableEntityBVH_Iterator>(xIt);

    Asura_CPUProfile_Renderer::StopProfile(36);
}


// match: 0x00D7BA70
const Asura_DynamicBVH<Asura_Entity_Renderable> &Asura_Entity_Renderable::GetLineOfSightBVH()
{
    return Asura_Entity_Renderable::s_xRenderableBVH;
}






















// match: 0x00D7BAB0
void Asura_Entity_Renderable::RenderDebugInfo()
{
    Asura_Entity::RenderDebugInfo();
    const float fMaxDistance = 25.0f;
    Asura_Vector_3 xDifference(*Asura_Camera::GetPosition());
    Asura_Bounding_Box xBB;
    Asura_Vector_3 xCentre;
    float fTransparencyScale;
    float fRadius;
    GetLineOfSightAABB(xBB);
    xCentre = xBB.CalculateCentre();
    fRadius = xBB.CalculateRadius();
    xDifference -= xCentre;
    fTransparencyScale = (xDifference.Magnitude() - fRadius) / fMaxDistance;
    fTransparencyScale = 1.0f - Asura_Maths::ClampToRange<float>(fTransparencyScale, 0.0f, 1.0f);
    if (fTransparencyScale > 0.0f) {
        const unsigned int uAlphaMask = static_cast<unsigned int>(fTransparencyScale * 255.0f) << 24;
        if (uAlphaMask > 0u) {
            const unsigned int uCategoryHash = Asura_Entity_System::GetPrimitiveRenderCategoryHash();
            const unsigned int uOrigColour = WasRenderedThisFrame() ? 0x00FFFFFFu : 0x00FF0000u;
            const unsigned int uColour = uAlphaMask | ((fRadius <= 0.001f) ? 0x00FF0000u : uOrigColour);
            Asura_Primitive_Render::SetRenderParams(0.0f, uCategoryHash, true);
            Asura_Primitive_Render::DrawBoundingBoxWorld(xBB, Asura_Maths::ZeroVector3, Asura_Maths::IdentityQuat, uColour);
            Asura_Primitive_Render::DrawCrossWorld(xCentre, uColour, 1.0f);
            Asura_Primitive_Render::DrawTextWorld(xCentre, uColour, "%d", GetGuid());
        }
    }
}











// match: 0x00D7BFD0
void Asura_Entity_Renderable::DoRenderDebugInfo()
{
    Asura_Classified_List_It<Asura_Entity_Renderable> xRenderIt(Asura_Entity_Renderable::GetRenderableList(), true);
    while (!xRenderIt.Done()) {
        Asura_Entity *pxEntity = xRenderIt.GetCurrent();
        xRenderIt.Next();
        if (pxEntity != NULL && !pxEntity->IsDestroyed()) {
            pxEntity->RenderDebugInfo();
        }
    }
}























































































































































































































































































































































































































































