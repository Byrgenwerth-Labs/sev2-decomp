#include "SpecialFX/Asura_Corona_System.h"
#include "Core/Asura_DynamicBVH.h"
#include "Camera/Asura_Camera.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Rendering/Asura_Render.h"

// data: 0x01A304E4
static bool dbg_bCoronaRenderingEnabled = true;



























































// match: 0x011DD740
void CoronaBVH_BBRetrievalWrapper::GetAABB(Asura_Corona &xCorona, Asura_Bounding_Box &xAABB)
{ xAABB.SetToPoint(xCorona.m_xPosition); xAABB.Grow(xCorona.m_fRadius); }



// match: 0x011DC9B0
void CoronaBVH_RenderWrapper::operator()(Asura_Corona &xCorona)
{ xCorona.Render(); }













// match: 0x011DB200
void Asura_Corona::Render()
{
    if (m_bIsHidden) {

        return;
    }





    if (m_pxPreRenderFunctor) {

        m_pxPreRenderFunctor->Execute(*this);
    }
    Asura_Corona_System::Platform_RenderCorona(this, 1 << Asura_Camera::GetCameraIndex());
}





// data: 0x01BEC2F0
Asura_TrackingHandlePool<Asura_Corona> *Asura_Corona_System::s_pxCoronaPool;
// data: 0x01BEC2F4
bool Asura_Corona_System::s_bCoronaListHasChanged;
// data: 0x01BEC2F8
Asura_DynamicBVH<Asura_Corona> Asura_Corona_System::s_xBVH;

// match: 0x011DB2B0
float Asura_Corona_System::GetDefaultVolumetricDepthScale()
{
    return 0.0f;
}
// match: 0x011DB2E0
void Asura_Corona_System::Initialise()
{

    s_pxCoronaPool = new Asura_TrackingHandlePool<Asura_Corona>(16, 0);

    Platform_Initialise();
}
// match: 0x011DB390
void Asura_Corona_System::Reset()
{
    s_pxCoronaPool->Reset();
    s_xBVH.Reset();
}
// match: 0x011DB3F0
void Asura_Corona_System::Shutdown()
{
    Platform_Shutdown();

    delete s_pxCoronaPool;
    s_pxCoronaPool = NULL;
}
// match: 0x011DB500
int Asura_Corona_System::CreateCorona()
{


    int iHandle = s_pxCoronaPool->Allocate();

    if (iHandle != -1) {

        Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);

        if (pxCorona) {

            Asura_Mem::Set(pxCorona, 0, sizeof(Asura_Corona));

            pxCorona->m_fVolumetricDepthScale = GetDefaultVolumetricDepthScale();
            s_bCoronaListHasChanged = true;
        }
    }

    return iHandle;
}
// match: 0x011DB5B0
int Asura_Corona_System::CopyCorona(int iSrcHandle)
{
    int iDestHandle = s_pxCoronaPool->Allocate();
    if (iDestHandle != -1) {

        Asura_Corona *pxDestCorona = s_pxCoronaPool->GetPointer(iDestHandle);
        Asura_Corona *pxSrcCorona = s_pxCoronaPool->GetPointer(iSrcHandle);

        if (pxDestCorona && pxSrcCorona) {

            pxDestCorona->m_xPosition = pxSrcCorona->m_xPosition;
            pxDestCorona->m_xDirection = pxSrcCorona->m_xDirection;

            pxDestCorona->m_fRadius = pxSrcCorona->m_fRadius;
            pxDestCorona->m_iTextureIndex = pxSrcCorona->m_iTextureIndex;

            pxDestCorona->m_fVolumetricDepthScale = pxSrcCorona->m_fVolumetricDepthScale;

            pxDestCorona->m_fRed = pxSrcCorona->m_fRed;
            pxDestCorona->m_fGreen = pxSrcCorona->m_fGreen;
            pxDestCorona->m_fBlue = pxSrcCorona->m_fBlue;

            pxDestCorona->m_uFlags = pxSrcCorona->m_uFlags;

            s_bCoronaListHasChanged = true;
        }
    }

    return iDestHandle;
}
// match: 0x011DB6F0
void Asura_Corona_System::DestroyCorona(int &iHandle)
{


    if (iHandle != -1) {

        s_pxCoronaPool->Deallocate(iHandle);
        iHandle = -1;
        s_bCoronaListHasChanged = true;
    }
}
// match: 0x011DB770
void Asura_Corona_System::UpdateBVH(Asura_Corona &xCorona)
{

}
// match: 0x011DB7A0
void Asura_Corona_System::Render()
{



    const bool bIsEnabled = Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_CORONAS);


    if (bIsEnabled) {


        if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

            ASURA_CPU_PROFILE_START(23, "SpecialFX - Coronas");
        }



        if (dbg_bCoronaRenderingEnabled) {

            Asura_TrackingHandlePool<Asura_Corona>::Iterator xIterator = s_pxCoronaPool->GetIterator();


            if (s_bCoronaListHasChanged) {

                s_xBVH.Reset();
                s_bCoronaListHasChanged = false;
            }
            s_xBVH.CreateOrRefit<CoronaBVH_BBRetrievalWrapper>(xIterator);


            Platform_RenderStart();


            {
                CoronaBVH_RenderWrapper xRenderFunctor;
                s_xBVH.TestVisibility(xRenderFunctor);
            }
            Platform_RenderEnd();
        }


        if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

            Asura_CPUProfile_Renderer::StopProfile(23);
        }
    }

}
