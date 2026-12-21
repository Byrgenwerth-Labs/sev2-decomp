#include "Light/Asura_Photon.h"

#include "Animation/Asura_Hierarchy.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_MemPool.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"

// data: 0x01BAEC28
static bool g_bPhotonBVHInUse = false;
// data: 0x01BAEC29
static bool g_bForceRecreateOnDynamicPhotonBVH = false;
// data: 0x01BAEC2C
static Asura_DynamicBVH<Asura_Photon> *g_pxDynamicPhotonBVH = NULL;

// data: 0x01BAEC30
Asura_TrackingHandlePool<Asura_Photon> *Asura_Photon_System::s_pxDynamicPhotonList = NULL;
// data: 0x01BAEC34
Asura_Photon *Asura_Photon_System::s_pxSunlight = NULL;

// data: 0x01A2EFF0
static bool dvs_bEnableCuboid = true;
// data: 0x01A2EFF1
static bool dvs_bEnableSphere = true;
// data: 0x01A2EFF2
static bool dvs_bEnableSphereSegment = true;
// data: 0x01A2EFF3
static bool dvs_bEnableSunLight = true;
// data: 0x01A2EFF4
static bool dvs_bEnableSpotlight = true;
// data: 0x01A2EFF5
static bool dvs_bEnableProjector = true;
// data: 0x01A2EFF6
static bool dvs_bEnableProjectorsLUT = true;

class Asura_Photon_Iterator {
public:

    // match: 0x01021630
    Asura_Photon_Iterator(Asura_TrackingHandlePool<Asura_Photon> *pxPhotonPool, bool bCacheSun)
    {

        m_pxIterator = new Asura_TrackingHandlePool_Iterator<Asura_Photon>(pxPhotonPool);
        m_bCacheSun = bCacheSun;
        m_bCacheSunRequested = bCacheSun;
        m_bBegan = false;
        m_bEnded = false;
    }

    // match: 0x01021710
    ~Asura_Photon_Iterator()
    {

        ASURA_ASSERT(!(m_bCacheSunRequested && m_bBegan != m_bEnded), "Did not iterate over all lights, Sun might vanish!");
        delete m_pxIterator;
    }

    // match: 0x01028A70
    // stop: relocation CRC only (bytes and referents exact; compiler-internal label/scope symbol numbering)
    void Next()
    {
        bool bSun;
        do {
            bSun = false;
            bool bSkip = false;
            do {
                m_pxIterator->Next();
                bSkip = !GetCurrentPointer()->IsActive() || (!GetCurrentPointer()->HasPreRenderFunctor() && GetCurrentPointer()->IsTooFaintToRender());
            } while (!End() && bSkip);

            if (!End()) {
                if (GetCurrentPointer()->GetIsSunlight()) {
                    bSun = true;
                    if (m_bCacheSun) {
                        Asura_Photon_System::SetSunlightPhoton(GetCurrentPointer());
                        m_bCacheSun = false;
                    }







                    ASURA_ASSERT(Asura_Photon_System::GetSunlightPhoton() == GetCurrentPointer(), "Multiple suns active simultaneously, only one will be drawn.");
                }
            }
        } while (bSun);

        if (End()) {
            m_bEnded = true;
        }
    }
    // match: 0x01028D40
    // stop: relocation CRC only (bytes and referents exact; compiler-internal label/scope symbol numbering)
    void Begin()
    {
        if (m_bCacheSun) {
            Asura_Photon_System::SetSunlightPhoton(NULL);
        }
        m_pxIterator->Begin();
        while (!End()) {
            bool bSkip = !GetCurrentPointer()->IsActive() || (!GetCurrentPointer()->HasPreRenderFunctor() && GetCurrentPointer()->IsTooFaintToRender());
            if (!bSkip) {
                if (GetCurrentPointer()->GetIsSunlight()) {
                    if (m_bCacheSun) {
                        Asura_Photon_System::SetSunlightPhoton(GetCurrentPointer());
                        m_bCacheSun = false;
                    }






                    ASURA_ASSERT(Asura_Photon_System::GetSunlightPhoton() == GetCurrentPointer(), "Multiple suns active simultaneously, only one will be drawn.");
                    bSkip = true;
                }
            }
            if (!bSkip) {
                break;
            }
            m_pxIterator->Next();
        }
        if (!End()) {
            m_bBegan = true;
        }
    }
    // match: 0x01028CF0
    void Restart() { Begin(); }

    // match: 0x01028F40
    bool End() const { return m_pxIterator->End(); }
    // match: 0x01028FA0
    Asura_Photon *GetCurrentPointer() const { return m_pxIterator->GetCurrentPointer(); }
    // match: 0x01029000
    bool Done() const { return m_pxIterator->Done(); }
    // match: 0x01029060
    Asura_Photon *GetCurrent() const { return m_pxIterator->GetCurrent(); }

private:
    Asura_TrackingHandlePool_Iterator<Asura_Photon> *m_pxIterator;
    bool m_bCacheSun;
    bool m_bCacheSunRequested;
    bool m_bBegan;
    bool m_bEnded;
};
class DynamicPhotonBVH_BBRetrievalWrapper {
public:
    // match: 0x010290C0
    static void GetAABB(const Asura_Photon &xPhoton, Asura_Bounding_Box &xAABB)
    {
        xAABB = xPhoton.GetAABB();
    }
};

class Asura_PhotonAABBFunctor {
public:




    // match: 0x01021AB0
    Asura_PhotonAABBFunctor(const Asura_Bounding_Box &xAABB, const Asura_Photon **ppxPhotonArray, unsigned int uArraySize)
        : m_ppxPhotons(ppxPhotonArray), m_uMaxPhotons(uArraySize), m_xAABB(xAABB), m_uNumPhotons(0u)
    {
    }
    // match: 0x01027B40
    bool ShouldStop() const { return false; }
    // match: 0x01021B20
    unsigned int GetNumPhotons() const { return m_uNumPhotons; }
    // match: 0x01027B80
    void operator()(Asura_Photon &xPhoton)
    {
        if (m_uNumPhotons >= m_uMaxPhotons) {
            return;
        }
        const float fRange = xPhoton.GetMaxRange();
        if (fRange <= 0.0f || !xPhoton.IsActive()) {
            return;
        }
        if (xPhoton.GetIsSunlight() || xPhoton.GetIsProjector()) {
            return;
        }
        const Asura_Vector_3 &xPos = xPhoton.GetPosition();
        if (!Asura_Camera::IsSphereInFrustum(xPos, fRange)) {
            return;
        }
        if (!m_xAABB.IntersectsSphere(xPos, fRange)) {
            return;
        }
        xPhoton.ExecutePreRenderFunctor();
        AddPhoton(xPhoton);
    }
    // match: 0x01021B60
    void AddPhoton(const Asura_Photon &xPhoton)
    {
        m_ppxPhotons[m_uNumPhotons++] = &xPhoton;
    }

private:
    Asura_PhotonAABBFunctor(const Asura_PhotonAABBFunctor &);
    Asura_PhotonAABBFunctor &operator=(const Asura_PhotonAABBFunctor &);

    const Asura_Photon **m_ppxPhotons;
    const unsigned int m_uMaxPhotons;
    const Asura_Bounding_Box &m_xAABB;
    unsigned int m_uNumPhotons;
};






// match: 0x01020890
// Asura_Photon_System::Initialise
void Asura_Photon_System::Initialise()
{
    s_pxDynamicPhotonList = new Asura_TrackingHandlePool<Asura_Photon>(16u, 0);

    g_pxDynamicPhotonBVH = new Asura_DynamicBVH<Asura_Photon>();
    g_bForceRecreateOnDynamicPhotonBVH = true;
    g_bPhotonBVHInUse = false;
    Platform_ProjectorShadersInitialise();
    Asura_CommandConsole_Restrictions xRestrict(2u);
    Asura_CommandConsole::AddVar(L"Render.Deferred.LightTypes.Cuboid", &dvs_bEnableCuboid);
    Asura_CommandConsole::AddVar(L"Render.Deferred.LightTypes.Sphere", &dvs_bEnableSphere);
    Asura_CommandConsole::AddVar(L"Render.Deferred.LightTypes.SphereSegment", &dvs_bEnableSphereSegment);
    Asura_CommandConsole::AddVar(L"Render.Deferred.LightTypes.Sunlight", &dvs_bEnableSunLight);
    Asura_CommandConsole::AddVar(L"Render.Deferred.LightTypes.Spotlight", &dvs_bEnableSpotlight);
    Asura_CommandConsole::AddVar(L"Render.Deferred.LightTypes.Projector", &dvs_bEnableProjector);
}










// match: 0x01020A90
// Asura_Photon_System::Reset
void Asura_Photon_System::Reset()
{
    ASURA_ASSERT(s_pxDynamicPhotonList, "Reset called when not Initialised - crash imminent.");
    s_pxDynamicPhotonList->Reset();
    g_pxDynamicPhotonBVH->Reset();
    g_bForceRecreateOnDynamicPhotonBVH = true;
    g_bPhotonBVHInUse = false;
    Platform_ProjectorShadersReset();
}
// match: 0x01020B70
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Photon_System::Shutdown
void Asura_Photon_System::Shutdown()
{
    delete s_pxDynamicPhotonList;
    s_pxDynamicPhotonList = NULL;
    delete g_pxDynamicPhotonBVH;
    g_pxDynamicPhotonBVH = NULL;
    Platform_ProjectorShadersShutdown();
}

// match: 0x01020D50
// Asura_Photon_System::CreatePhoton
Asura_Photon *Asura_Photon_System::CreatePhoton()
{
    if (g_bPhotonBVHInUse) {

        ASURA_ASSERT(false, "Code bug: call to CreatePhoton during rendering (after UpdatePhotonBVH)");
        return NULL;
    }
    int iHandle = s_pxDynamicPhotonList->Allocate();
    if (iHandle == ASURA_INVALID_HANDLE) {
        return NULL;
    }
    Asura_Photon *pxPhoton = s_pxDynamicPhotonList->GetPointer(iHandle);
    pxPhoton->m_iHandle = iHandle;
    pxPhoton->ResetParameters();
    g_bForceRecreateOnDynamicPhotonBVH = true;
    return pxPhoton;
}






// match: 0x01020E60
// Asura_Photon::ResetParameters
void Asura_Photon::ResetParameters()
{
    m_uFlags = 0u;
    m_bActive = 1;

    Asura_ShadowParameters xDefaultParams;
    m_xShadowParams = xDefaultParams;
    m_bIsDirectional = 0;
    m_bIsSunlight = 0;
    m_bIsProjector = 0;
    m_bIsSpotlight = 0;
    m_fFalloffScale = 1.0f;
    m_fFalloffPower = 1.0f;
    m_bUsingCustomLightVolume = 0;
    m_fDistanceFadeStart = 0.0f;
    m_fDistanceFadeDist = 0.0f;
    m_bDistanceFadeEnable = false;
    m_iProjCubeTextureIndex = -1;
    m_iProjCubeBlurredTextureIndex = -1;
    m_fProjCubeLerpDist = 0.0f;
    m_fIntensity = 1.0f;

    m_afRGB[0] = 1.0f;
    m_afRGB[1] = 1.0f;
    m_afRGB[2] = 1.0f;

    m_pxPreRenderFunctor = NULL;

    m_xPosition = Asura_Vector_3(0.0f, 0.0f, 0.0f);
    m_fMinRange = 1.0f;
    m_fMaxRange = 20.0f;

    m_xOrient.Identity();
    m_fAngularFalloffOffset = 0.0f;
    m_fAngularFalloffScale = 1.0f;
    m_fFoV = 0.7855f;

    m_fUVAspect = 1.0f;
    m_fScale = 1.0f;
    m_fDetailTextureScaleX = 4.0f;
    m_fDetailTextureScaleY = 4.0f;

    m_iTextureIndex = -1;
    m_iFalloffTextureIndex = -1;
    m_iDetailTextureIndex = -1;

    m_fUScrollSpeed = 0.0f;
    m_fVScrollSpeed = 0.0f;
    m_fUScrollRange = 0.0f;
    m_fVScrollRange = 0.0f;

    m_fUScrollOfs = 0.0f;
    m_fVScrollOfs = 0.0f;

    UpdateVertices();
    m_bBBValid = false;
}







// match: 0x01021270
// Asura_Photon_System::DestroyPhoton
void Asura_Photon_System::DestroyPhoton(const Asura_Photon *pxPhoton)
{
    if (g_bPhotonBVHInUse) {

        ASURA_ASSERT(false, "Code bug: call to DestroyPhoton during rendering (after UpdatePhotonBVH)");
        return;
    }
    if (pxPhoton == NULL) {
        return;
    }
    int iHandle = pxPhoton->m_iHandle;




    ASURA_ASSERT(iHandle != ASURA_INVALID_HANDLE, "invalid handle");

    Asura_Photon *pxPhotonTest = s_pxDynamicPhotonList->GetPointer(iHandle);

    ASURA_ASSERT(pxPhotonTest == pxPhoton, "pointer mismatch");

    s_pxDynamicPhotonList->Deallocate(pxPhoton->m_iHandle);

    g_bForceRecreateOnDynamicPhotonBVH = true;
}
// match: 0x01021430
// Asura_Photon_System::GetPhotonPointer
Asura_Photon *Asura_Photon_System::GetPhotonPointer(int iHandle)
{
    ASURA_ASSERT(iHandle!=ASURA_INVALID_HANDLE, "Invalid handle!");
    return s_pxDynamicPhotonList->GetPointer(iHandle);
}
// match: 0x010214E0
// Asura_Photon_System::UpdatePhotonBVH
void Asura_Photon_System::UpdatePhotonBVH()
{
    if (g_bPhotonBVHInUse) {


        ASURA_ASSERT(false, "Code bug: UpdatePhotonBVH() called multiple times a frame");
        return;
    }

    g_bPhotonBVHInUse = true;

    if (g_pxDynamicPhotonBVH != NULL) {
        if (g_bForceRecreateOnDynamicPhotonBVH) {
            g_pxDynamicPhotonBVH->Reset();
            g_bForceRecreateOnDynamicPhotonBVH = false;
        }

        Asura_Photon_Iterator xIt(s_pxDynamicPhotonList, true);
        g_pxDynamicPhotonBVH->CreateOrRefit<DynamicPhotonBVH_BBRetrievalWrapper, Asura_Photon_Iterator>(xIt);
    }
}





// match: 0x010217F0
void Asura_Photon_System::FinishedWithPhotonBVH()
{
    g_bPhotonBVHInUse = false;
}
// match: 0x01021830
const Asura_DynamicBVH<Asura_Photon> *Asura_Photon_System::GetPhotonBVH()
{
    if (g_bForceRecreateOnDynamicPhotonBVH) {

        ASURA_ASSERT(false, "Code bug: Photon BVH being used when invalid!");
        return NULL;
    }
    return g_pxDynamicPhotonBVH;
}





// match: 0x010218F0
// Asura_Photon_System::TraverseAll
void Asura_Photon_System::TraverseAll(void (__cdecl *pfnCallback)(Asura_Photon *), const bool /*bIncludeStaticPhotons*/, const bool bIncludeDynamicPhotons)
{
    if (bIncludeDynamicPhotons) {
        s_pxDynamicPhotonList->Traverse(pfnCallback);
    }
}




// match: 0x01021950
// Asura_Photon_System::TraverseAll
void Asura_Photon_System::TraverseAll(void (__cdecl *pfnCallback)(Asura_Photon *, void *), void *pData, const bool /*bIncludeStaticPhotons*/, const bool bIncludeDynamicPhotons)
{
    if (bIncludeDynamicPhotons) {
        s_pxDynamicPhotonList->Traverse(pfnCallback, pData);
    }
}

// match: 0x010219B0
// Asura_Photon_System::GetLightsForAABB
unsigned int Asura_Photon_System::GetLightsForAABB(const Asura_Bounding_Box &xAABB, const Asura_Photon **ppxPhotonArray, unsigned int uArraySize)
{
    Asura_PhotonAABBFunctor xFunctor(xAABB, ppxPhotonArray, uArraySize);
    if (Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_PHOTONS)) {
        const Asura_Photon *pxSunlight = GetSunlightPhoton();
        if (pxSunlight != NULL) {
            xFunctor.AddPhoton(*pxSunlight);
        }
        const Asura_DynamicBVH<Asura_Photon> *pxBVH = GetPhotonBVH();
        if (pxBVH != NULL) {
            pxBVH->TestAABB<Asura_PhotonAABBFunctor>(xAABB, xFunctor);
        }
    }
    return xFunctor.GetNumPhotons();
}











































































































// match: 0x01021BC0
// Asura_Photon::RenderLightVolume
void Asura_Photon::RenderLightVolume(unsigned int uColour, bool bShowText) const
{
    if (GetIsSunlight()) {
        return;
    }
    if (GetIsProjector() && !GetCustomLightVolumeEnable()) {
        RenderFrustum(uColour, bShowText);
        return;
    }
    Asura_Vector_3 xOutputPos(GetPosition());
    if (bShowText) {
        if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) && xOutputPos.z > 0.0f) {
            Asura_Font_System::Print(
                xOutputPos.x,
                xOutputPos.y,
                2.5f / xOutputPos.z,
                0x80FFFFFF,
                0x1044,
                "R:%4.2f, I:%4.2f, S:%3.3f\n%s%s",
                GetMaxRange(),
                Asura_Maths::ClampToRange<float>((GetRedComponent() + GetGreenComponent() + GetBlueComponent()) * 0.333f, 0.0f, 2.0f),
                GetShadowParameters().m_fShadowStrength,
                (GetShadowParameters().m_uFlags & 2) ? "Casts Own Shadows\n" : "",
                (GetShadowParameters().m_uFlags & 0x10) ? "Environment Shadow\n" : "");
        }
    }

    bool bPrev = Asura_Render::GetEnableBatchedLineRendering();
    Asura_Render::SetEnableBatchedLineRendering(false);
    Asura_Render::CurrentStates.RequestZBufferWriteEnabled(false);
    Asura_Render::CurrentStates.RequestZBufferCompareMode(ASURA_ZBUFFERCMP_ALWAYS);

    unsigned int uCol1;
    unsigned int uCol2;
    float fDistSquared = GetDistanceFadeStart() + GetDistanceFadeDist();
    fDistSquared *= fDistSquared;
    Asura_Vector_3 xVec = *Asura_Camera::GetPosition() - GetPosition();
    if (xVec.MagnitudeSquared() > fDistSquared && GetDistanceFadeEnable()) {
        uCol1 = 0x18888888;
        uCol2 = 0x80888888;
    } else {
        uCol1 = (uColour & 0xFFFFFF) | 0x20000000;
        uCol2 = uColour | 0xFF000000;
    }

    if (GetCustomLightVolumeEnable()) {
        Asura_Bounding_Box xBB;
        Asura_Matrix_3x3 xOri;
        xBB = GetCustomLightVolume();
        Asura_Vector_3 xCtr = xBB.CalculateCentre();
        Asura_Vector_3 xPos(xCtr);
        xBB.Displace(-xCtr);
        GetCustomLightVolumeOrient().ToMatrix(xOri);
        Asura_Render::RenderBB(xBB, xPos, xOri, uCol1);
        Asura_DebugLineRender::AddBoundingBox(xBB, xPos, xOri, uCol2);
    } else {
        Asura_Vector_3 xPos(GetPosition());
        float fRadius = GetMaxRange();
        Asura_Vector_3 xUp(0.0f, 1.0f, 0.0f);
        Asura_Vector_3 xRight(1.0f, 0.0f, 0.0f);
        Asura_Vector_3 xForwards(0.0f, 0.0f, 1.0f);

        Asura_DebugLineRender::AddSphere(xPos, fRadius, uCol2, 8u, 8u);

        for (int i = 0; i < 16; i++) {
            float fAngle = (Pi / 8.0f) * static_cast<float>(i);
            float fAngle2 = (Pi / 8.0f) * static_cast<float>(i + 1);

            Asura_Vector_3 xA = xPos + xUp * (Asura_Maths::Sine(fAngle) * fRadius) + xRight * (Asura_Maths::Cosine(fAngle) * fRadius);
            Asura_Vector_3 xB = xPos + xUp * (Asura_Maths::Sine(fAngle2) * fRadius) + xRight * (Asura_Maths::Cosine(fAngle2) * fRadius);
            Asura_Render::RenderLine(xA, xB, uCol1);

            xA = xPos + xUp * (Asura_Maths::Sine(fAngle) * fRadius) + xForwards * (Asura_Maths::Cosine(fAngle) * fRadius);
            xB = xPos + xUp * (Asura_Maths::Sine(fAngle2) * fRadius) + xForwards * (Asura_Maths::Cosine(fAngle2) * fRadius);
            Asura_Render::RenderLine(xA, xB, uCol1);

            xA = xPos + xForwards * (Asura_Maths::Sine(fAngle) * fRadius) + xRight * (Asura_Maths::Cosine(fAngle) * fRadius);
            xB = xPos + xForwards * (Asura_Maths::Sine(fAngle2) * fRadius) + xRight * (Asura_Maths::Cosine(fAngle2) * fRadius);
            Asura_Render::RenderLine(xA, xB, uCol1);
        }
    }

    Asura_Render::CurrentStates.RequestZBufferWriteEnabled(true);
    Asura_Render::CurrentStates.RequestZBufferCompareMode(ASURA_ZBUFFERCMP_LESSEQUAL);
    Asura_Render::SetEnableBatchedLineRendering(bPrev);
}




















// match: 0x01022BF0
// stop: relocation CRC only (bytes and referents exact; compiler-internal label/scope symbol numbering)
// Asura_Photon::RenderFrustum
void Asura_Photon::RenderFrustum(unsigned int uColour, bool bShowText) const
{
    bool bPrev = Asura_Render::GetEnableBatchedLineRendering();
    Asura_Render::SetEnableBatchedLineRendering(false);
    Asura_Vector_3 xOutputPos(GetPosition());
    if (bShowText) {
        if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) && xOutputPos.z > 0.0f) {
            Asura_Font_System::Print(
                xOutputPos.x,
                xOutputPos.y,
                2.5f / xOutputPos.z,
                0x80FFFFFF,
                0x1044,
                "R:%4.2f, I:%4.2f, S:%3.3f\n%s%s",
                GetMaxRange(),
                GetIntensity(),
                GetShadowParameters().m_fShadowStrength,
                (GetShadowParameters().m_uFlags & 2) ? "Casts Own Shadows\n" : "",
                (GetShadowParameters().m_uFlags & 0x10) ? "Environment Shadow\n" : "");
        }
    }

    Asura_Render::CurrentStates.RequestZBufferWriteEnabled(false);
    Asura_Render::CurrentStates.RequestZBufferCompareMode(ASURA_ZBUFFERCMP_ALWAYS);
    uColour &= 0xFFFFFF;

    for (int i = 0; i < 4; i++) {
        Asura_Vector_3 xVec = *Asura_Camera::GetPosition() - m_xPosition;
        if (xVec.MagnitudeSquared() > (m_fDistanceFadeStart + m_fDistanceFadeDist) * (m_fDistanceFadeStart + m_fDistanceFadeDist)) {
            Asura_Render::RenderLine(m_xPosition, m_axVertices[i], 0x18666666);
            Asura_Render::RenderLine(m_axVertices[i], m_axVertices[i + 4], 0x18888888);
            Asura_Render::RenderLine(m_axVertices[i], m_axVertices[(i + 1) & 3], 0x18888888);
            Asura_Render::RenderLine(m_axVertices[i + 4], m_axVertices[((i + 1) & 3) + 4], 0x18888888);

            Asura_DebugLineRender::AddLine(m_xPosition, m_axVertices[i], 0x80666666);
            Asura_DebugLineRender::AddLine(m_axVertices[i], m_axVertices[i + 4], 0x80888888);
            Asura_DebugLineRender::AddLine(m_axVertices[i], m_axVertices[(i + 1) & 3], 0x80888888);
            Asura_DebugLineRender::AddLine(m_axVertices[i + 4], m_axVertices[((i + 1) & 3) + 4], 0x80888888);
        } else {
            Asura_Render::RenderLine(m_xPosition, m_axVertices[i], 0x20666666);
            Asura_Render::RenderLine(m_axVertices[i], m_axVertices[i + 4], uColour | 0x20000000);
            Asura_Render::RenderLine(m_axVertices[i], m_axVertices[(i + 1) & 3], uColour | 0x20000000);
            Asura_Render::RenderLine(m_axVertices[i + 4], m_axVertices[((i + 1) & 3) + 4], uColour | 0x20000000);

            Asura_DebugLineRender::AddLine(m_xPosition, m_axVertices[i], 0xFF666666);
            Asura_DebugLineRender::AddLine(m_axVertices[i], m_axVertices[i + 4], uColour | 0xFF000000);
            Asura_DebugLineRender::AddLine(m_axVertices[i], m_axVertices[(i + 1) & 3], uColour | 0xFF000000);
            Asura_DebugLineRender::AddLine(m_axVertices[i + 4], m_axVertices[((i + 1) & 3) + 4], uColour | 0xFF000000);
        }
    }

    Asura_Render::CurrentStates.RequestZBufferWriteEnabled(true);
    Asura_Render::CurrentStates.RequestZBufferCompareMode(ASURA_ZBUFFERCMP_LESSEQUAL);
    Asura_Render::SetEnableBatchedLineRendering(bPrev);
}





// match: 0x01023300
// Asura_Photon::IsVisible
bool Asura_Photon::IsVisible() const
{
    if (!dvs_bEnableCuboid && GetCustomLightVolumeEnable()) {
        return false;
    }
    if (!dvs_bEnableSphereSegment && GetLimitAnglesEnabled()) {
        return false;
    }
    if (!dvs_bEnableSphere && !GetLimitAnglesEnabled() && !GetCustomLightVolumeEnable()) {
        return false;
    }
    if (GetIsSunlight() && !dvs_bEnableSunLight) {
        return false;
    }
    if (!dvs_bEnableSpotlight && GetIsSpotlight()) {
        return false;
    }
    if (!dvs_bEnableProjector && GetIsProjector() && !GetIsSpotlight()) {
        return false;
    }
    if (GetIsSunlight()) {
        return true;
    }
    if (GetIsProjector()) {
        return m_xVisibilityQuery.IsAABBVisibleFromCurrentCamera(m_xBB);
    }
    const Asura_Vector_3 &xPosition = GetPosition();
    const float fRadius = GetMaxRange();
    if (!Asura_Camera::IsSphereInFrustum(xPosition, fRadius)) {
        return false;
    }
    Asura_Bounding_Box xBB = GetAABB();
    if (!m_xVisibilityQuery.IsAABBVisibleFromCurrentCamera(xBB)) {
        return false;
    }
    return true;
}
// match: 0x010236A0
// Asura_Photon::RecalculateBoundingBox
void Asura_Photon::RecalculateBoundingBox() const
{
    if (m_bIsSunlight) {
        m_xBB.SetToPoint(*Asura_Camera::GetPosition());
        m_xBB.Grow(0.5f);
        m_bBBValid = false;
        return;
    }

    m_bBBValid = true;
    if (m_bIsProjector) {
        m_xBB.Reset();
        for (int i = 0; i < 8; i++) {
            m_xBB.Set(m_axVertices[i]);
        }
    } else {
        const float fRange = GetMaxRange();
        Asura_Vector_3 xPosition(GetPosition());
        m_xBB.SetToPoint(xPosition);
        m_xBB.Grow(fRange);

        if (GetLimitAnglesEnabled()) {
            Asura_Bounding_Box xLimitedAABB;
            float fCosTheta = -GetAngularFalloffOffset();
            float fPerpRange = fRange;
            if (fCosTheta >= 0.0f) {
                float fSineThetaSquared = Asura_Maths::Max<float>(0.0f, 1.0f - fCosTheta * fCosTheta);
                fPerpRange *= Asura_Maths::Sqrt(fSineThetaSquared);
                xLimitedAABB.MinZ = 0.0f;
            } else {
                xLimitedAABB.MinZ = fCosTheta * fRange;
            }
            xLimitedAABB.MinX = -fPerpRange;
            xLimitedAABB.MaxX = fPerpRange;
            xLimitedAABB.MinY = -fPerpRange;
            xLimitedAABB.MaxY = fPerpRange;
            xLimitedAABB.MaxZ = fRange;
            xLimitedAABB.FromOBB(xLimitedAABB, GetOrientation(), false);
            xLimitedAABB.Displace(xPosition);
            m_xBB = m_xBB.Intersection(xLimitedAABB);
        }
    }

    if (GetCustomLightVolumeEnable()) {
        Asura_Bounding_Box xCustomAABB;
        Asura_Matrix_3x3 xOri;
        GetCustomLightVolumeOrient().ToMatrix(xOri);
        xCustomAABB.FromOBB(GetCustomLightVolume(), xOri, true);
        m_xBB = m_xBB.Intersection(xCustomAABB);
    }
}


































































































































// match: 0x01023E10
// Asura_Photon::GetLightIntensityAtPoint
bool Asura_Photon::GetLightIntensityAtPoint(const Asura_Vector_3 &xTestPoint, float &fR, float &fG, float &fB) const
{
    if (GetIsSunlight() || !IsActive() || !IsVisible()) {
        return false;
    }

    float fAttenuation;
    if (GetIsProjector()) {
        if (!PointInFrustum(xTestPoint, 0.001f)) {
            return false;
        }
        Asura_Vector_3 xProjectorDir = GetOrientation().GetColumn2();
        Asura_Vector_3 xNearPlanePoint = m_xPosition + xProjectorDir * m_fMinRange;
        float fDistanceFromNearPlane = (xTestPoint - xNearPlanePoint) * xProjectorDir;
        fAttenuation = 1.0f - fDistanceFromNearPlane / (m_fMaxRange - m_fMinRange);
        fAttenuation = Asura_Maths::Power(fAttenuation * m_fFalloffScale, m_fFalloffPower);
        fAttenuation = Asura_Maths::ClampToRange<float>(fAttenuation, 0.0f, 1.0f);
        if (GetIsSpotlight()) {
            Asura_Vector_3 xLightToPoint = xTestPoint - m_xPosition;
            xLightToPoint.Normalise();
            float fAngularAttenuation = xLightToPoint * xProjectorDir + m_fAngularFalloffOffset;
            fAngularAttenuation *= m_fAngularFalloffScale;
            fAngularAttenuation = Asura_Maths::ClampToRange<float>(fAngularAttenuation, 0.0f, 1.0f);
            fAttenuation *= fAngularAttenuation;
        }
        fAttenuation *= GetIntensity();
        fR = GetRedComponent() * fAttenuation;
        fG = GetGreenComponent() * fAttenuation;
        fB = GetBlueComponent() * fAttenuation;
    } else {
        const float fRange = GetMaxRange();
        if (fRange <= 0.0f) {
            return false;
        }
        Asura_Vector_3 xDir = GetPosition() - xTestPoint;
        float fMag = xDir.Normalise();
        if (fMag > fRange) {
            return false;
        }
        fAttenuation = Asura_Maths::Min<float>(1.0f, Asura_Maths::Power((1.0f - fMag / fRange) * GetFalloffScale(), GetFalloffPower()));
        if (GetLimitAnglesEnabled() && fMag >= 1.0e-5f) {
            float fAngularAttenuation = xDir * GetLightDirection() + m_fAngularFalloffOffset;
            fAngularAttenuation *= m_fAngularFalloffScale;
            fAngularAttenuation = Asura_Maths::ClampToRange<float>(fAngularAttenuation, 0.0f, 1.0f);
            fAttenuation *= fAngularAttenuation;
        }
        fR = GetRedComponent() * fAttenuation;
        fG = GetGreenComponent() * fAttenuation;
        fB = GetBlueComponent() * fAttenuation;
    }

    return true;
}



























































// match: 0x01024680
// Asura_Photon::UpdateUVs
void Asura_Photon::UpdateUVs()
{
    if (m_iDetailTextureIndex != -1) {
        float fTimer = Asura_Timers::GetLocalScaledTime();
        float fStep = Asura_Timers::GetFrameTime() * Asura_Timers::GetGameTimeScale();

        if (m_fUScrollSpeed > 0.0f) {
            if (m_fUScrollRange > 0.0f) {
                m_fUScrollOfs = Asura_Maths::Sine(fTimer * m_fUScrollSpeed) * m_fUScrollRange;
            } else {
                m_fUScrollOfs += fStep * m_fUScrollSpeed;
                if (m_fUScrollOfs > 1.0f) {
                    m_fUScrollOfs -= 1.0f;
                }
            }
        } else {
            m_fUScrollOfs = 0.0f;
        }

        if (m_fVScrollSpeed > 0.0f) {
            if (m_fVScrollRange > 0.0f) {
                m_fVScrollOfs = Asura_Maths::Sine(fTimer * m_fVScrollSpeed) * m_fVScrollRange;
            } else {
                m_fVScrollOfs += fStep * m_fVScrollSpeed;
                if (m_fVScrollOfs > 1.0f) {
                    m_fVScrollOfs -= 1.0f;
                }
            }
        } else {
            m_fVScrollOfs = 0.0f;
        }
    }
}






















// match: 0x01024900
// Asura_Photon::UpdateVertices
void Asura_Photon::UpdateVertices()
{
    if (!GetIsProjector()) {
        return;
    }

    m_fMinRange = Asura_Maths::Max<float>(m_fMinRange, 0.1f);
    float fOfsMin;
    float fOfsMax;
    if (!GetIsDirectional()) {
        fOfsMin = Asura_Maths::Tangent(m_fFoV * 0.5f) * m_fMinRange;
        fOfsMax = Asura_Maths::Tangent(m_fFoV * 0.5f) * m_fMaxRange;
    } else {
        fOfsMin = m_fScale;
        fOfsMax = m_fScale;
    }

    for (int i = 0; i < 4; i++) {
        const float afScaleX[4] = { -1.0f, 1.0f, 1.0f, -1.0f };
        const float afScaleY[4] = { -1.0f, -1.0f, 1.0f, 1.0f };

        m_axVertices[i].x = afScaleX[i] * fOfsMin * m_fUVAspect;
        m_axVertices[i].y = afScaleY[i] * fOfsMin;
        m_axVertices[i].z = m_fMinRange;

        m_axVertices[i + 4].x = afScaleX[i] * fOfsMax * m_fUVAspect;
        m_axVertices[i + 4].y = afScaleY[i] * fOfsMax;
        m_axVertices[i + 4].z = m_fMaxRange;
    }

    for (int i = 0; i < 8; i++) {
        m_axVertices[i] = m_xPosition + m_axVertices[i] * m_xOrient;
    }

    m_bBBValid = false;

    const unsigned int auIndices[18] = {
        0, 1, 3,
        0, 4, 5,
        1, 5, 6,
        3, 6, 7,
        0, 7, 4,
        4, 7, 5
    };

    for (int i = 0; i < 6; i++) {
        Asura_Vector_3 xVert = m_axVertices[auIndices[i * 3]];
        Asura_Vector_3 xA = m_axVertices[auIndices[i * 3]] - m_axVertices[auIndices[i * 3 + 1]];
        Asura_Vector_3 xB = m_axVertices[auIndices[i * 3 + 2]] - m_axVertices[auIndices[i * 3 + 1]];
        Asura_Vector_3 xNormal = xA ^ xB;
        xNormal.Normalise();
        m_axPlaneNormals[i] = xNormal;
        m_afPlaneConstants[i] = -xNormal * xVert;
    }
}














// match: 0x01025010
// Asura_Photon::GetCustomVolumeVertices
void Asura_Photon::GetCustomVolumeVertices(Asura_Vector_3 *pxVertices) const
{
    ASURA_ASSERT(GetCustomLightVolumeEnable(), "This light doesn't have a custom volume, shouldn't be accessing it");
    ASURA_ASSERT(pxVertices, "NULL vertex pointer");

    Asura_Vector_3 xPos = GetCustomLightVolume().CalculateCentre();
    Asura_Vector_3 xHalfExtents = GetCustomLightVolume().CalculateExtents() / 2.0f;

    for (int i = 0; i < 8; i++) {
        Asura_Vector_3 xSign(static_cast<float>(((i + 1) / 2) & 1), static_cast<float>((i / 2) & 1), static_cast<float>(i / 4));
        xSign = xSign * 2.0f - Asura_Vector_3(1.0f, 1.0f, 1.0f);
        pxVertices[i] = GetCustomLightVolumeOrient().RotateVector(xSign.Vector_Multiply(xHalfExtents)) + xPos;
    }
}


// match: 0x010253D0
// Asura_Photon::PointInFrustum
bool Asura_Photon::PointInFrustum(Asura_Vector_3 xPoint, float fThresholdDist) const
{
    for (unsigned int u = 0u; u < 6u; u++) {
        float fDist = m_axPlaneNormals[u] * xPoint + m_afPlaneConstants[u];
        if (fDist > fThresholdDist) {
            return false;
        }
    }
    return true;
}






// match: 0x01025480
// Asura_Photon::FrustumFade
float Asura_Photon::FrustumFade(Asura_Vector_3 xPoint) const
{
    Asura_Vector_3 xRelPos = xPoint - m_xPosition;
    xRelPos = m_xOrient.ApplyTranspose(xRelPos);
    float fDist = xRelPos.Magnitude();
    float fTanU = Asura_Maths::Abs(xRelPos.x) / xRelPos.z;
    float fTanV = Asura_Maths::Abs(xRelPos.y) / xRelPos.z;
    float fTanFov = Asura_Maths::Tangent(m_fFoV * 0.5f);
    float fFarness = Asura_Maths::Max<float>(fTanU / m_fUVAspect, fTanV) / fTanFov;
    fFarness = Asura_Maths::Max<float>(fFarness, (fDist / m_fMaxRange) * 2.0f - 1.0f);
    return 1.0f - fFarness;
}








// match: 0x01025670
// Asura_Photon::SetAngularFalloff
void Asura_Photon::SetAngularFalloff(float fInnerAngle, float fOuterAngle)
{
    if (fInnerAngle <= 0.0f) {
        fInnerAngle = 0.01f;
    }
    if (fOuterAngle <= 0.0f) {
        fOuterAngle = 0.01f;
    }
    float fInner = Asura_Maths::Cosine(fInnerAngle * 0.5f);
    float fOuter = Asura_Maths::Cosine(fOuterAngle * 0.5f);
    float fRange = fInner - fOuter;
    if (fRange <= 0.0f) {
        fRange = 0.01f;
    }
    m_fAngularFalloffScale = 1.0f / fRange;
    m_fAngularFalloffOffset = -fOuter;
    m_bBBValid = false;
}







// match: 0x010257C0
// stop: relocation CRC only (bytes and referents exact; compiler-internal label/scope symbol numbering)
// Asura_Photon::IsPointInCustomVolume
bool Asura_Photon::IsPointInCustomVolume(const Asura_Vector_3 &xWorldSpacePoint, float fAdjust) const
{
    if (!m_bUsingCustomLightVolume) {
        return false;
    }
    const Asura_Bounding_Box &xBB = GetCustomLightVolume();
    const Asura_Quat &xOrient = GetCustomLightVolumeOrient();
    Asura_Vector_3 xCentre = xBB.CalculateCentre();
    Asura_Vector_3 xRelative = xWorldSpacePoint - xCentre;
    Asura_Quat xOrientInverse = xOrient;
    xOrientInverse.Invert();
    xRelative = xOrientInverse.RotateVector(xRelative);
    Asura_Vector_3 xTestPos = xRelative + xCentre;
    bool bInside =
        (xTestPos.x >= xBB.MinX - fAdjust && xTestPos.x <= xBB.MaxX + fAdjust &&
         xTestPos.y >= xBB.MinY - fAdjust && xTestPos.y <= xBB.MaxY + fAdjust &&
         xTestPos.z >= xBB.MinZ - fAdjust && xTestPos.z <= xBB.MaxZ + fAdjust);
    return bInside;
}






// match: 0x01025A20
// Asura_Photon::IsPointInLightVolume
bool Asura_Photon::IsPointInLightVolume(const Asura_Vector_3 &xWorldSpacePoint, float fScale, float fAdjust) const
{
    float fMeshScale = m_fMaxRange * fScale;
    float fRadiusAdjusted = fMeshScale + fAdjust;
    Asura_Vector_3 xOfs = xWorldSpacePoint - m_xPosition;
    float fDistance = xOfs.Normalise();
    bool bInside = fDistance <= fRadiusAdjusted;
    if (bInside && m_bHasAngularLimits) {
        Asura_Vector_3 xLightDirection = GetLightDirection();
        const float fLimitAngleOuter = -m_fAngularFalloffOffset;
        if (fLimitAngleOuter >= 0.0f) {
            const float fCosDifference = -(xLightDirection * xOfs);
            bInside = fCosDifference > fLimitAngleOuter - 0.1f;
        } else {
            float fDist = -fLimitAngleOuter * fRadiusAdjusted;
            float fDistBack = xLightDirection * (xWorldSpacePoint - m_xPosition);
            bInside = fDistBack < fDist + 0.15f;
        }
    }
    return bInside;
}








// match: 0x01025C90
// Asura_Photon::SetAsActive
void Asura_Photon::SetAsActive(const bool bFlag)
{
    if (g_bPhotonBVHInUse) {


        ASURA_ASSERT(false, "Code bug: call to SetAsActive during rendering (after UpdatePhotonBVH)");
        return;
    }
    g_bForceRecreateOnDynamicPhotonBVH = true;
    m_bActive = bFlag;
}

// match: 0x01025D70
// Asura_Photon::IsTooFaintToRender
bool Asura_Photon::IsTooFaintToRender() const
{
    float fStrength = GetRedComponent() + GetGreenComponent() + GetBlueComponent();
    if (GetIsProjector()) {
        fStrength *= GetIntensity();
    }
    return fStrength < 0.01f;
}





// match: 0x01025E50
// Asura_Photon::GetArcCosLimitAngle
float Asura_Photon::GetArcCosLimitAngle(unsigned int uNumSides) const
{
    float fConeAngle = Asura_Maths::ArcCosine(-GetAngularFalloffOffset());
    if (fConeAngle < Pi / 2.0f - 0.01f) {
        return Asura_Maths::ArcTangent(Asura_Maths::Tangent(fConeAngle), Asura_Maths::Cosine(Pi / static_cast<float>(uNumSides)));
    } else {
        return fConeAngle;
    }
}








// match: 0x01026000
// Asura_Photon::GetSphereLOD
unsigned int Asura_Photon::GetSphereLOD(unsigned int uSphereLodCount) const
{
    float fWidestRadius = GetMaxRange();
    float fOffset = GetAngularFalloffOffset();
    if (GetLimitAnglesEnabled() && fOffset > 0.0f) {
        fWidestRadius *= Asura_Maths::Sqrt(1.0f - fOffset * fOffset);
    }
    float fLODMetric = Asura_Camera::GetLODMetricForSphere(GetPosition(), fWidestRadius);
    fLODMetric = Asura_Maths::ClampToRange<float>(fLODMetric, 0.0f, 1.0f);
    return static_cast<unsigned int>(Asura_Maths::Lerp(static_cast<float>(uSphereLodCount) - 0.001f, 0.0f, fLODMetric));
}
