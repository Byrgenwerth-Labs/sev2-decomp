#include "SpecialFX/Asura_Lightshaft_System.h"
#include "Core/Asura_MemPool.h"
#include "Rendering/Asura_Render.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"

// data: 0x01BEC354
Asura_TrackingHandlePool<Asura_LightShaft> *Asura_LightShaft_System::s_pxLightShaftList = NULL;
// data: 0x01BEC358
bool Asura_LightShaft_System::s_bLightshaftListHasChanged = false;
// data: 0x01BEC360
Asura_DynamicBVH<Asura_LightShaft> Asura_LightShaft_System::s_xBVH;

class LightShaftBVH_BBRetrievalWrapper {
public:
    // match: 0x011E1C80
    // LightShaftBVH_BBRetrievalWrapper::GetAABB
    static void GetAABB(Asura_LightShaft &xLightShaft, Asura_Bounding_Box &xAABB)
    {
        xAABB = xLightShaft.GetBoundingBox();
    }
};

class LightShaftBVH_RenderWrapper {
public:
    // match: 0x011E0EF0
    // LightShaftBVH_RenderWrapper::operator()
    void operator()(Asura_LightShaft &xLightShaft)
    {
        xLightShaft.Render();
    }
};









































// match: 0x011DEB80
// Asura_LightShaft_System::Initialise
void Asura_LightShaft_System::Initialise()
{
    s_pxLightShaftList = new Asura_TrackingHandlePool<Asura_LightShaft>(16, false);
    Platform_Initialise();
}

// match: 0x011DEC30
// Asura_LightShaft_System::Shutdown
void Asura_LightShaft_System::Shutdown()
{
    delete s_pxLightShaftList;
    s_pxLightShaftList = NULL;
    Platform_Shutdown();
}

// match: 0x011DED40
// Asura_LightShaft_System::Reset
void Asura_LightShaft_System::Reset()
{
    ASURA_ASSERT(s_pxLightShaftList, "Reset called when not Initialised - crash imminent.");
    s_pxLightShaftList->Reset();
    s_xBVH.Reset();
    Platform_Reset();
}

// match: 0x011DEE00
// Asura_LightShaft_System::Update
void Asura_LightShaft_System::Update()
{
}

// match: 0x011DEE30
// Asura_LightShaft_System::Render
void Asura_LightShaft_System::Render()
{




    if (Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_LIGHTSHAFTS)) {


        if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

            Asura_CPUProfile_Renderer::SetName(9, "SpecialFX - Light Shafts");
            Asura_CPUProfile_Renderer::StartProfile(9);
        }

        {
            Asura_TrackingHandlePool_Iterator<Asura_LightShaft> xIterator = s_pxLightShaftList->GetIterator();


            if (s_bLightshaftListHasChanged) {

                s_xBVH.Reset();
                s_bLightshaftListHasChanged = false;
            }
            s_xBVH.CreateOrRefit<LightShaftBVH_BBRetrievalWrapper>(xIterator);


            Platform_RenderStart();


                {
                LightShaftBVH_RenderWrapper xRenderFunctor;
                s_xBVH.TestVisibility<LightShaftBVH_RenderWrapper>(xRenderFunctor);
                }
            Platform_RenderEnd();
        }


        if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

            Asura_CPUProfile_Renderer::StopProfile(9);
        }

    }
}



// match: 0x011DEFA0
// Asura_LightShaft_System::CreateLightShaft
Asura_LightShaft *Asura_LightShaft_System::CreateLightShaft()
{
    int iHandle = s_pxLightShaftList->Allocate();

    if (iHandle == ASURA_INVALID_HANDLE) {

        return NULL;
    }

    Asura_LightShaft *pxLightShaft = s_pxLightShaftList->GetPointer(iHandle);

    pxLightShaft->ResetToDefaults();
    pxLightShaft->m_iHandle = iHandle;
    s_bLightshaftListHasChanged = true;

    return pxLightShaft;
}
// match: 0x011DF340
// Asura_LightShaft_System::DestroyLightShaft
void Asura_LightShaft_System::DestroyLightShaft(const Asura_LightShaft *pxLightShaft)
{
    if (pxLightShaft == NULL) {
        return;
    }


    int iHandle = pxLightShaft->m_iHandle;
    ASURA_ASSERT(iHandle != ASURA_INVALID_HANDLE, "invalid handle");
    Asura_LightShaft *pxLightShaftTest = s_pxLightShaftList->GetPointer(iHandle);
    ASURA_ASSERT(pxLightShaftTest == pxLightShaft, "pointer mismatch");
    s_pxLightShaftList->Deallocate(pxLightShaft->m_iHandle);
    s_bLightshaftListHasChanged = true;
}


// match: 0x011DF490
// Asura_LightShaft_System::GetLightShaftPointer
Asura_LightShaft *Asura_LightShaft_System::GetLightShaftPointer(int iHandle)
{
    ASURA_ASSERT(iHandle!=ASURA_INVALID_HANDLE, "Invalid handle!");
    return s_pxLightShaftList->GetPointer(iHandle);
}

// match: 0x011DF540
// Asura_LightShaft_System::CreateConeVertices
void Asura_LightShaft_System::CreateConeVertices(int iRadialSegments, int iLateralSegments, Asura_LightShaftVertex *pxVerts, int iNumVerts)
{
    int iCount = 0;
    int iVertsCreated = 0;

    for (int j = 0; j < iLateralSegments; ++j) {
        float fTop = (float)j / (float)iLateralSegments;
        float fBottom = (float)(j + 1) / (float)iLateralSegments;

        for (int i = 0; i < iRadialSegments + 1; ++i) {
            int iSeg = i;
            if (iSeg >= iRadialSegments) {
                iSeg = 0;
            }
            float fU = (float)i / (float)iRadialSegments;
            float fAngle = (float)iSeg / (float)iRadialSegments * Pi * 2.0f;
            float fHalfStep = 0.5f / (float)iRadialSegments * Pi * 2.0f;

            float fOfs = (j & 1) ? -fHalfStep : 0.0f;
            float fX = Asura_Maths::Sine(fAngle + fOfs);
            float fY = Asura_Maths::Cosine(fAngle + fOfs);

            fOfs = (j & 1) ? 0.0f : fHalfStep;
            float fX1 = Asura_Maths::Sine(fAngle + fOfs);
            float fY1 = Asura_Maths::Cosine(fAngle + fOfs);

            float fU1 = fU + ((j & 1) ? 0.0f : (0.5f / (float)iRadialSegments));
            fU -= (j & 1) ? (0.5f / (float)iRadialSegments) : 0.0f;

            iCount = (i == 0) ? 2 : 1;
            for (int k = 0; k < iCount; ++k) {
                pxVerts->xPos.x = fX;
                pxVerts->xPos.y = fY;
                pxVerts->xPos.z = 0.0f;
                pxVerts->fU = fU;
                pxVerts->fV = fTop;
                pxVerts->fAlpha = 1.0f - fTop;
                pxVerts->fBottom = fTop;
                pxVerts++;
                iVertsCreated++;
            }

            iCount = (i == iRadialSegments) ? 2 : 1;
            for (int k = 0; k < iCount; ++k) {
                pxVerts->xPos.x = fX1;
                pxVerts->xPos.y = fY1;
                pxVerts->xPos.z = 0.0f;
                pxVerts->fU = fU1;
                pxVerts->fV = fBottom;
                pxVerts->fAlpha = 1.0f - fBottom;
                pxVerts->fBottom = fBottom;
                pxVerts++;
                iVertsCreated++;
            }
        }
    }
}
