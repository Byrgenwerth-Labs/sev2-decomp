#include "GUIMenu\Asura_GUIMenu_Element_Animation.h"
#include "Animation\Asura_Animation.h"
#include "Animation\Asura_Animation_System.h"
#include "Animation\Asura_AnimationController_Animation.h"
#include "Animation\Asura_Hierarchy.h"
#include "Camera\Asura_Camera.h"
#include "ChunkSystem\Asura_Chunk_Stream.h"
#include "Core\Asura_TextureFlags.h"
#include "Core\Asura_Timers.h"
#include "Rendering\Asura_Colour.h"
#include "Rendering\Asura_Render.h"
#include "Rendering\Asura_RenderStates.h"
#include "Rendering\Asura_Viewport.h"

// data: 0x01A2E6A8
static float dbg_fDefaultFOV = 0.654f;
// data: 0x01BAAC84
static bool dbg_bRenderViewport = false;


































// match: 0x00F7F4D0
Asura_GUIMenu_Element_Animation::Asura_GUIMenu_Element_Animation()
    : m_pxAnimation(NULL)
    , m_uSkinID(0)
    , m_uAnimID(0)
    , m_uAnimFlags(1)
    , m_fFOVAngle(dbg_fDefaultFOV)
    , m_fZoomLevel(1.0f)
    , m_xCameraOffset(0.0f, 0.0f, -1.0f)
    , m_xRenderOrient(0.0f, Asura_Maths::Deg180, 0.0f)
    , m_xSkinOffset(0.0f, 0.0f, 0.0f)
    , m_xCameraOrient(0.0f, 0.0f, 0.0f)
    , m_xRotationSpeed(0.0f, 0.0f, 0.0f)
    , m_bUseVerticalFOV(false)
    , m_bStretch(false)
{
    m_usType = ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION;
}


// match: 0x00F7FC60
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_GUIMenu_Element_Animation::~Asura_GUIMenu_Element_Animation()
{
    delete m_pxAnimation;
}















// match: 0x00F7FD30
void Asura_GUIMenu_Element_Animation::Update(float fElapsedTime)
{
    PARENT::Update(fElapsedTime);
    if (m_pxAnimation == NULL) {
        SetupAnimation();
    }
    if (m_pxAnimation != NULL) {
        m_pxAnimation->Update(Asura_Timers::GetFrameTime(), true);
    }
    m_xRenderOrient += m_xRotationSpeed * fElapsedTime;
}




























// match: 0x00F7FEA0
void Asura_GUIMenu_Element_Animation::Copy(const Asura_GUIMenu_Root *pxSource)
{
    PARENT::Copy(pxSource);
    const Asura_GUIMenu_Element_Animation *pxSourceAnim = static_cast<const Asura_GUIMenu_Element_Animation *>(pxSource);
    m_uSkinID = pxSourceAnim->m_uSkinID;
    m_uAnimID = pxSourceAnim->m_uAnimID;
    m_uAnimFlags = pxSourceAnim->m_uAnimFlags;
    m_fFOVAngle = pxSourceAnim->m_fFOVAngle;
    m_fZoomLevel = pxSourceAnim->m_fZoomLevel;
    m_xCameraOffset = pxSourceAnim->m_xCameraOffset;
    m_xRenderOrient = pxSourceAnim->m_xRenderOrient;
    m_xSkinOffset = pxSourceAnim->m_xSkinOffset;
    m_xCameraOrient = pxSourceAnim->m_xCameraOrient;
    m_xRotationSpeed = pxSourceAnim->m_xRotationSpeed;
}













// match: 0x00F80030
void Asura_GUIMenu_Element_Animation::DeleteAnimation()
{
    if (m_pxAnimation != NULL) {
        delete m_pxAnimation;
        m_pxAnimation = NULL;
    }
}














// match: 0x00F80100
void Asura_GUIMenu_Element_Animation::SetupAnimation()
{
    DeleteAnimation();
    if (m_uSkinID != 0) {
        if (Asura_Animation_System::GetSkinByHash(m_uSkinID)) {





            m_pxAnimation = new Asura_Animation(m_uSkinID);
            if (m_uAnimID != 0) {
                PlayAnim(m_uAnimID, m_uAnimFlags);
            }
        } else {





            ASURA_ASSERTF(false, "Skin '0x%x' not found.", m_uSkinID);
        }
    }
}














// match: 0x00F802C0
void Asura_GUIMenu_Element_Animation::Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds)
{
    if (m_pxAnimation == NULL || IsRenderingDisabled()) {
        return;
    }
        Asura_Render::AllowFullScreenRendering();
        Asura_Render::ClearZBuffer();
        Asura_Render::CurrentStates.RequestZBufferEnabled(true);
        Asura_Render::CurrentStates.RequestZBufferWriteEnabled(true);
        Asura_Render::CurrentStates.RequestZBufferCompareMode(ASURA_ZBUFFERCMP_LESSEQUAL);

        float fX = xBounds.MinX;
        float fY = xBounds.MinY;
        float fHeight = xBounds.GetHeight();
        float fWidth = xBounds.GetWidth();

        Asura_Vector_2 xExtent(fWidth / static_cast<float>(Asura_Viewport::GetWidth()), fHeight / static_cast<float>(Asura_Viewport::GetHeight()));
        Asura_Vector_2 xCentrePos(fX / static_cast<float>(Asura_Viewport::GetWidth()), fY / static_cast<float>(Asura_Viewport::GetHeight()));
        xCentrePos.x += xExtent.x * 0.5f;
        xCentrePos.y += xExtent.y * 0.5f;

        Asura_ViewingArea xView(xCentrePos.x - xExtent.x / 2.0f, xCentrePos.y - xExtent.y / 2.0f, xExtent.x, xExtent.y);
        Asura_ViewingArea xViewBackup(*Asura_Camera::GetViewingArea());

        Asura_Vector_3 xPositionBackup(*Asura_Camera::GetPosition());
        Asura_Matrix_3x3 xOrientationBackup(*Asura_Camera::GetOrientation());
        Asura_Matrix_3x3 xOriMat;

        Asura_Camera::SetPosition(m_xCameraOffset, false);
        m_xCameraOrient.ToMatrix(xOriMat);
        Asura_Camera::SetOrientation(xOriMat, false);
        Asura_Camera::SetViewingArea(xView);

        if (dbg_bRenderViewport) {
            Asura_Render::Overlay.SetRectXY(
                (xCentrePos.x - xExtent.x * 0.5f) * static_cast<float>(Asura_Viewport::GetWidth()),
                (xCentrePos.y - xExtent.y * 0.5f) * static_cast<float>(Asura_Viewport::GetHeight()),
                static_cast<float>(Asura_Viewport::GetWidth()) * xExtent.x,
                static_cast<float>(Asura_Viewport::GetHeight()) * xExtent.y);
            Asura_Render::Overlay.TextureIndex = ASURA_TEXTURE_NONE;
            Asura_Render::Overlay.Colour = 0x3FFF0000;
            Asura_Render::Overlay.Render(true);
        }

        Asura_Render::FlushDisplay();
        Asura_Camera::SetViewingArea(xView);

        const float fOldFOV = Asura_Camera::GetHorizontalFieldOfView();
        const float fAspectRatio = m_bStretch ? 1.0f : (xExtent.x / xExtent.y);
        if (m_bUseVerticalFOV) {
            Asura_Camera::SetVerticalFieldOfView(m_fFOVAngle / m_fZoomLevel, fAspectRatio);
        } else {
            Asura_Camera::SetHorizontalFieldOfView(m_fFOVAngle / m_fZoomLevel, fAspectRatio);
        }

        Asura_Render::ApplyCameraSettings();
        m_xRenderOrient.ToMatrix(xOriMat);

        bool bCulling = !Asura_Hierarchy_System::ShouldCull();
        Asura_Hierarchy_System::SetNoCullingFlag(true);
        Asura_Render::CurrentStates.RequestZBufferWriteEnabled(true);

        const unsigned int uRenderFlags = 0x70000000;
        m_pxAnimation->SetPositionAndOrientation(m_xSkinOffset, xOriMat);
        m_pxAnimation->Render(uRenderFlags, ~0u);

        Asura_Render::CurrentStates.RequestZBufferWriteEnabled(false);
        Asura_Hierarchy_System::SetNoCullingFlag(bCulling);
        Asura_Camera::SetViewingArea(xViewBackup);
        Asura_Camera::SetFieldOfView(fOldFOV, 1.0f);
        Asura_Camera::SetPosition(xPositionBackup, false);
        Asura_Camera::SetOrientation(xOrientationBackup, false);

        Asura_Render::ApplyCameraSettings();
        Asura_Render::AllowFullScreenRendering();
}



















































































































































































































































































// match: 0x00F80E70
void Asura_GUIMenu_Element_Animation::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    PARENT::ReadFromChunkStream(xStream, pxParentObject, ~0u);

    delete m_pxAnimation;
    m_pxAnimation = NULL;

    if (uChunkVersion == 0) {
        xStream >> m_uSkinID;
        if (m_uSkinID != 0) {
            xStream >> m_uAnimID;
            xStream >> m_uAnimFlags;
        }
    } else {
        xStream >> m_uSkinID;
        xStream >> m_uAnimID;
        xStream >> m_uAnimFlags;
    }

    xStream >> m_fFOVAngle;
    xStream >> m_fZoomLevel;
    xStream >> m_xCameraOffset;
    xStream >> m_xRenderOrient;

    if (uChunkVersion >= 5) {
        xStream >> m_xSkinOffset;
        xStream >> m_xCameraOrient;
    } else {
        m_xRenderOrient.y = Asura_Maths::RadiansToZeroCentredRange(m_xRenderOrient.y + Asura_Maths::Deg180);
    }

    if (uChunkVersion >= 2) {
        xStream >> m_xRotationSpeed;
    }

    if (uChunkVersion >= 3) {
        bool bExportData = false;
        xStream >> bExportData;
    }

    if (uChunkVersion >= 4) {
        xStream >> m_bUseVerticalFOV;
        xStream >> m_bStretch;
    }

    ReadAllChildObjects(xStream, this);
}
































// match: 0x00F81290
void Asura_GUIMenu_Element_Animation::PlayAnim(unsigned int uAnimID, unsigned int uAnimFlags)
{
    if (m_pxAnimation != NULL) {
        Asura_AnimationController_Animation *pxAnimCtrl = m_pxAnimation->GetControllerAnimationFromHash(GetID());
        if (pxAnimCtrl != NULL) {
            if (pxAnimCtrl->GetAnimationHash() != uAnimID) {
                m_pxAnimation->DestroyController(GetID());
                pxAnimCtrl = NULL;
            }
        }
        if (pxAnimCtrl != NULL) {
            if (pxAnimCtrl->GetControllerFlags() != uAnimFlags) {
                pxAnimCtrl->Stop();
                pxAnimCtrl->SetControllerFlags(uAnimFlags);
                pxAnimCtrl->Play();
            }
            return;
        }
        pxAnimCtrl = m_pxAnimation->CreateControllerAnimation(GetID(), uAnimFlags, 0, uAnimID, NULL, NULL);
        if (pxAnimCtrl != NULL) {
            pxAnimCtrl->Play();
        }
    }
}










// match: 0x00F81410
void Asura_GUIMenu_Element_Animation::SetAmbient(const Asura_RGBA &xColour)
{
    if (m_pxAnimation != NULL) {
        m_pxAnimation->SetRGB(xColour.m_fR, xColour.m_fG, xColour.m_fB, true);
    }
}



// match: 0x00F814A0
unsigned int Asura_GUIMenu_Element_Animation::GetSkinID(unsigned int uSkinIndex) const
{
    if (uSkinIndex == 0) {
        return m_uSkinID;
    } else {
        if (m_pxAnimation != NULL) {
            return m_pxAnimation->GetSkinHashID(uSkinIndex);
        }
    }
    return 0;
}






// match: 0x00F81530
void Asura_GUIMenu_Element_Animation::SetSkin(unsigned int uSkinID, unsigned int uSkinIndex)
{
    if (uSkinIndex == 0) {
        m_uSkinID = uSkinID;
    }
    if (m_pxAnimation != NULL) {
        if (m_pxAnimation->GetSkinHashID(uSkinIndex) != uSkinID) {
            m_pxAnimation->SetSkin(uSkinID, uSkinIndex);
        }
    }
}



// match: 0x00F815E0
void Asura_GUIMenu_Element_Animation::SetAnim(unsigned int uAnimID, unsigned int uAnimFlags)
{
    m_uAnimID = uAnimID;
    m_uAnimFlags = uAnimFlags;
    if (m_pxAnimation != NULL) {
        PlayAnim(uAnimID, uAnimFlags);
    }
}
