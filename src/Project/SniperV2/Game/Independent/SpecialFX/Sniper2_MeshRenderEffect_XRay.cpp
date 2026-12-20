#include "SpecialFX/Sniper2_MeshRenderEffect_XRay.h"
#include "SpecialFX/Sniper2_Platform_MeshRenderEffect_XRay.h"
#include "Interface/Asura_CommandConsole.h"
#include <float.h>

// data: 0x01A38694
float Sniper2_MeshRenderEffect_XRay::dvs_fBlackSphereScaleFactor = 1.45f;
// data: 0x01A38698
float Sniper2_MeshRenderEffect_XRay::dvs_fDefaultSphereScaleFactor = 1.0f;
// data: 0x01A3869C
float Sniper2_MeshRenderEffect_XRay::dvs_fSphereFadeWidth = 0.4f;
// data: 0x01E6706C
float Sniper2_MeshRenderEffect_XRay::dvs_fSphereFadeOffset = 0.0f;
// data: 0x01A386A0
float Sniper2_MeshRenderEffect_XRay::dvs_fSphereFadePower = 3.0f;
// data: 0x01E67070
float Sniper2_MeshRenderEffect_XRay::dvs_fSHMultiplier = 0.0f;
// data: 0x01A386A4
float Sniper2_MeshRenderEffect_XRay::dvs_fSHCameraMultiplier = 0.45f;
// data: 0x01A386A8
float Sniper2_MeshRenderEffect_XRay::dvs_fSHOffset = -0.5f;
// data: 0x01A386AC
float Sniper2_MeshRenderEffect_XRay::dvs_fInnerCapsuleFactor = 1.0f;
// data: 0x01A386B0
float Sniper2_MeshRenderEffect_XRay::dvs_fInnerSphereFadeWidth = 0.7f;
// data: 0x01E67074
float Sniper2_MeshRenderEffect_XRay::dvs_fInnerSphereFadeOffset = 0.0f;
// data: 0x01A386B4
float Sniper2_MeshRenderEffect_XRay::dvs_fInnerSphereFadePower = 3.1f;
// data: 0x01A386B8
float Sniper2_MeshRenderEffect_XRay::dvs_fInnerSphereFadeGradient = 9.0f;
// data: 0x01E67078
float Sniper2_MeshRenderEffect_XRay::dvs_fInnerSphereColourR = 0.0f;
// data: 0x01E6707C
float Sniper2_MeshRenderEffect_XRay::dvs_fInnerSphereColourG = 0.0f;
// data: 0x01E67080
float Sniper2_MeshRenderEffect_XRay::dvs_fInnerSphereColourB = 0.0f;
// data: 0x01A386BC
bool Sniper2_MeshRenderEffect_XRay::dvs_bStencilToSkin = true;
// data: 0x01E67085
bool Sniper2_MeshRenderEffect_XRay::dvs_bResetDepthToOuterskin = false;
// data: 0x01A386BE
bool Sniper2_MeshRenderEffect_XRay::dvs_bRenderSkeleton = true;
// data: 0x01A386BF
bool Sniper2_MeshRenderEffect_XRay::dvs_bBulletRespectsDepth = true;
// data: 0x01A386C0
bool Sniper2_MeshRenderEffect_XRay::dvs_bSoftEdge = true;
// data: 0x01E67084
bool Sniper2_MeshRenderEffect_XRay::dvs_bIntersectCapsuleToSkin = false;
// data: 0x01A386BD
bool Sniper2_MeshRenderEffect_XRay::dvs_bIntersectInnerCapsule = true;

// match: 0x01695960
// Sniper2_MeshRenderEffect_XRay::Sniper2_MeshRenderEffect_XRay
Sniper2_MeshRenderEffect_XRay::Sniper2_MeshRenderEffect_XRay()
    : m_xBulletPosition(0.0f, 0.0f, 0.0f),
      m_bBulletHasHit(false),
      m_bBulletEnableInner(true),
      m_pxBulletSkin(NULL),
      m_fSphereScaleFactor(0.25f),
      m_fInnerSphereScaleFactor(0.075f)
{
}

// match: 0x01695B80
// Sniper2_MeshRenderEffect_XRay::Initialise
void Sniper2_MeshRenderEffect_XRay::Initialise()
{
    Asura_CommandConsole_RemoveType xScopedRemove(Asura_CommandConsole::REMOVE_AT_RESET);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.SphereBlackScaleFactor", &dvs_fBlackSphereScaleFactor, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.SphereScaleFactorDefault", &dvs_fDefaultSphereScaleFactor, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.InnerCapsuleFactor", &dvs_fInnerCapsuleFactor, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.SphereFadeWidth", &dvs_fSphereFadeWidth, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.SphereFadeOffset", &dvs_fSphereFadeOffset, -FLT_MAX, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.SphereFadePower", &dvs_fSphereFadePower, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.SHMultiplier", &dvs_fSHMultiplier, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.SHOffset", &dvs_fSHOffset, -200.0f, 200.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.SHCameraMultiplier", &dvs_fSHCameraMultiplier, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.InnerSphereFadeWidth", &dvs_fInnerSphereFadeWidth, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.InnerSphereFadeOffset", &dvs_fInnerSphereFadeOffset, -FLT_MAX, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.InnerSphereFadePower", &dvs_fInnerSphereFadePower, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.InnerSphereGradient", &dvs_fInnerSphereFadeGradient, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.InnerSphereColourR", &dvs_fInnerSphereColourR, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.InnerSphereColourG", &dvs_fInnerSphereColourG, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.InnerSphereColourB", &dvs_fInnerSphereColourB, 0.0f, FLT_MAX);

    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.Toggle.StencilToSkin", &dvs_bStencilToSkin);

    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.Toggle.IntersectInnerCapsule", &dvs_bIntersectInnerCapsule);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.Toggle.IntersectCapsuleToSkin", &dvs_bIntersectCapsuleToSkin);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.Toggle.ResetDepthToOuterskin", &dvs_bResetDepthToOuterskin);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.Toggle.RenderSkeleton", &dvs_bRenderSkeleton);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.Toggle.BulletRespectsDepth", &dvs_bBulletRespectsDepth);
    Asura_CommandConsole::AddVar(L"Sniper2.BulletCam.X-Ray.Toggle.SoftEdge", &dvs_bSoftEdge);

    Sniper2_Platform_MeshRenderEffect_XRay::Initialise();
}

// match: 0x01695F70
// Sniper2_MeshRenderEffect_XRay::Shutdown
void Sniper2_MeshRenderEffect_XRay::Shutdown()
{
    Sniper2_Platform_MeshRenderEffect_XRay::Shutdown();
}

// match: 0x01695FC0
// Sniper2_MeshRenderEffect_XRay::GetSphereScaleFactor
float Sniper2_MeshRenderEffect_XRay::GetSphereScaleFactor() const
{
    return m_fSphereScaleFactor * dvs_fDefaultSphereScaleFactor;
}

// match: 0x01696010
// Sniper2_MeshRenderEffect_XRay::GetInnerSphereScaleFactor
float Sniper2_MeshRenderEffect_XRay::GetInnerSphereScaleFactor() const
{
    return m_fInnerSphereScaleFactor * dvs_fDefaultSphereScaleFactor;
}
