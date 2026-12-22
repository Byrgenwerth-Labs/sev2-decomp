












































#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_TiledTextureManagement.h"
#include "Core/Asura_TextureFlags.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_RenderStates.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Rendering/Asura_Viewport.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x0196A038
const int Asura_GUIMenu_Element_Image::s_iDefaultTextureFlags = 24616;
// data: 0x0196A03C
const int Asura_GUIMenu_Element_Image::s_iDefaultTextureFlags_NoCompress = 25640;

// match: 0x00F84A20
// Asura_GUIMenu_Element_Image::Asura_GUIMenu_Element_Image
Asura_GUIMenu_Element_Image::Asura_GUIMenu_Element_Image()
    : m_fRotation(0.0f)
    , m_uGouraudColourTL(0xFFFFFFFF)
    , m_uGouraudColourTR(0xFFFFFFFF)
    , m_uGouraudColourBL(0xFFFFFFFF)
    , m_uGouraudColourBR(0xFFFFFFFF)
    , m_uTileHash(0u)
    , m_uHashTextureName(0u)
    , m_iTextureID(-1)
    , m_bDoNotTileTexture(false)
{
    m_usType = 1001;
    m_axUV[0].u = 0.0f;
    m_axUV[0].v = 0.0f;
    m_axUV[1].u = 1.0f;
    m_axUV[1].v = 1.0f;
    ChangeFlag(ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_SCALETOORIGIN, true);
} // pdbx: the closing brace's line entry is line 78
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_Image::~Asura_GUIMenu_Element_Image is line 85, but line 82 is the first free one
// match: 0x00F84C20
// Asura_GUIMenu_Element_Image::~Asura_GUIMenu_Element_Image
Asura_GUIMenu_Element_Image::~Asura_GUIMenu_Element_Image()
{


}


// match: 0x00F84C90
// Asura_GUIMenu_Element_Image::Copy
void Asura_GUIMenu_Element_Image::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Element_Base::Copy(pxSource);
    const Asura_GUIMenu_Element_Image *pxSourceImage = static_cast<const Asura_GUIMenu_Element_Image *>(pxSource);

    SetTexture(pxSourceImage->GetTextureName(), true);

    SetUV(0u, pxSourceImage->GetUV(0u));
    SetUV(1u, pxSourceImage->GetUV(1u));
    SetRotation(pxSourceImage->GetRotation());
    m_uTileHash = pxSourceImage->GetTileHash();

    SetGouraudColorBL(pxSourceImage->GetGouraudColorBL());
    SetGouraudColorTL(pxSourceImage->GetGouraudColorTL());
    SetGouraudColorBR(pxSourceImage->GetGouraudColorBR());
    SetGouraudColorTR(pxSourceImage->GetGouraudColorTR());
}

// match: 0x00F85120
// Asura_GUIMenu_Element_Image::CopySpecial
void Asura_GUIMenu_Element_Image::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Root::CopySpecial(pxSource, eCopyType);

    if (pxSource->GetType() == 1001) {
        const Asura_GUIMenu_Element_Image *pxSourceImage = static_cast<const Asura_GUIMenu_Element_Image *>(pxSource);
        if (eCopyType == Asura_GUIMenu_Root::COPY_MAIN) {
            SetTexture(pxSourceImage->GetTextureName(), true);

            SetUV(0u, pxSourceImage->GetUV(0u));
            SetUV(1u, pxSourceImage->GetUV(1u));
            SetRotation(pxSourceImage->GetRotation());
            m_uTileHash = pxSourceImage->GetTileHash();

            SetGouraudColorTL(pxSourceImage->GetGouraudColorTL());
            SetGouraudColorTR(pxSourceImage->GetGouraudColorTR());
            SetGouraudColorBL(pxSourceImage->GetGouraudColorBL());
            SetGouraudColorBR(pxSourceImage->GetGouraudColorBR());
        }
    }
} // pdbx: the closing brace's line entry is line 154
// match: 0x00F85290
// Asura_GUIMenu_Element_Image::SetTexture
void Asura_GUIMenu_Element_Image::SetTexture(int iTextureID)
{



    m_iTextureID = iTextureID;


}

// match: 0x00F852E0
// Asura_GUIMenu_Element_Image::SetTexture
void Asura_GUIMenu_Element_Image::SetTexture(const Asura_String &xTextureName, bool bFromASR)
{
    if (!xTextureName.IsNull()) {
        if (!xTextureName.IsBlank()) {
            Asura_String xTexName;

            if (!bFromASR) {
                xTexName = "\\GUI\\";
            }
            xTexName += xTextureName;





            m_iTextureID = Asura_Texture_Management::GetIndexFromHashID(xTexName.GetHash_IgnoreExtension());

            if (m_iTextureID == -1) {

                m_iTextureID = Asura_Texture_Management::AddTexture(xTexName, NULL);

                if (m_iTextureID != -1) {

                    if (m_bDoNotTileTexture) {

                        Asura_Texture_Management::SetTextureFlags(m_iTextureID, 24616);

                    } else {

                        Asura_Texture_Management::SetTextureFlags(m_iTextureID, 25640);
                    }
                }
            }






            m_xTextureName = xTexName;


            m_uHashTextureName = Asura_GetHashID_IgnoreExtension(xTexName.GetString());

            return;
        }
    }
    SetTexture(-1);
    m_xTextureName = xTextureName;

    m_uHashTextureName = 0u;

}























































































// match: 0x00F855B0
// Asura_GUIMenu_Element_Image::Render
void Asura_GUIMenu_Element_Image::Render(unsigned int uState)
{

    Asura_Render::CurrentStates.RequestAlphaTest(true, 1);

    Asura_GUIMenu_Element_Base::Render(uState);
}


// match: 0x00F856B0
// Asura_GUIMenu_Element_Image::Render_Tile
void Asura_GUIMenu_Element_Image::Render_Tile(unsigned int uState, const Asura_Bounding_Rectangle &xBounds)
{
    const unsigned int uTileHash = GetTileHash();
    if (uTileHash == 0u) {
        return;
    }
    const Asura_TiledTextureInfo *pxTile = Asura_TiledTextureManagement::GetTileInfoByHash(uTileHash);
    if (pxTile == NULL) {
        return;
    }
    Asura_RGBA xImageColour(GetColour());
    ASURA_TRANSLUCENCY_MODE eTranslucencyMode = GetTranslucencyMode();
    Asura_GUIMenu_UV axUVs[4];
    axUVs[0] = axUVs[2] = GetUV(0u);
    axUVs[1] = axUVs[3] = GetUV(1u);
    float fWidth = xBounds.GetWidth();
    float fHeight = xBounds.GetHeight();
    float fX = xBounds.MinX;
    float fY = xBounds.MinY;
    float fRotation = m_fRotation;
    float fCrossFade = 0.0f;
    unsigned int uGouraudColourTL = m_uGouraudColourTL;
    unsigned int uGouraudColourTR = m_uGouraudColourTR;
    unsigned int uGouraudColourBL = m_uGouraudColourBL;
    unsigned int uGouraudColourBR = m_uGouraudColourBR;
    const float fPreScaledWidth = fWidth;
    const float fPreScaledHeight = fHeight;
    int iModImage = -2;
    ApplyModifierChanges(uState, fX, fY, fWidth, fHeight, xImageColour, uGouraudColourTL, uGouraudColourTR, uGouraudColourBL, uGouraudColourBR, eTranslucencyMode, iModImage, axUVs, fRotation, fCrossFade);
    if (iModImage != -2) {
        Render_Texture(uState, xBounds);
        return;
    }
    Asura_Vector_2 xTexelDimensions = pxTile->GetSizeInPixels();
    float fTexelToPixelScaleX = xTexelDimensions.x / fWidth;
    float fTexelToPixelScaleY = xTexelDimensions.y / fHeight;
    const float fDeltaX = Asura_Maths::Abs(1.0f - fTexelToPixelScaleX);
    const float fDeltaY = Asura_Maths::Abs(1.0f - fTexelToPixelScaleY);
    const float fTexelOffsetX = (fDeltaX > 1e-6f) ? 0.5f : 0.0f;
    const float fTexelOffsetY = (fDeltaY > 1e-6f) ? 0.5f : 0.0f;
    const float fOffsetX = fTexelOffsetX / pxTile->GetWidthInPixels();
    const float fOffsetY = fTexelOffsetY / pxTile->GetHeightInPixels();
    float fOffsetU = Asura_Maths::Sign(axUVs[1].u - axUVs[0].u) * fOffsetX;
    float fOffsetV = Asura_Maths::Sign(axUVs[1].v - axUVs[0].v) * fOffsetY;
    axUVs[0].u += fOffsetU;
    axUVs[0].v += fOffsetV;
    axUVs[1].u -= fOffsetU;
    axUVs[1].v -= fOffsetV;
    if (GetFlag(ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_SCALETOORIGIN)) {
        fX = (fPreScaledWidth - fWidth) * m_xPosOrigin.x + fX;
        fY = (fPreScaledHeight - fHeight) * m_xPosOrigin.y + fY;
    }
    Asura_Bounding_Rectangle xCropRect;
    if (GetParentObject() && GetParentObject()->GetCropRectForChildren(xCropRect) && m_bClipToParent) {
        Asura_Bounding_Rectangle xOrgRect(fX, fY, fX + fWidth, fY + fHeight);
        Asura_Bounding_Rectangle xAdjustRect = xOrgRect;
        fX = xAdjustRect.MinX = Asura_Maths::ClampToRange(xAdjustRect.MinX, xCropRect.MinX, xCropRect.MaxX);

        fY = xAdjustRect.MinY = Asura_Maths::ClampToRange(xAdjustRect.MinY, xCropRect.MinY, xCropRect.MaxY);

        xAdjustRect.MaxX = Asura_Maths::ClampToRange(xAdjustRect.MaxX, xCropRect.MinX, xCropRect.MaxX);
        xAdjustRect.MaxY = Asura_Maths::ClampToRange(xAdjustRect.MaxY, xCropRect.MinY, xCropRect.MaxY);
        fWidth = xAdjustRect.MaxX - xAdjustRect.MinX;
        fHeight = xAdjustRect.MaxY - xAdjustRect.MinY;
        float fSizeDiffMultiplierH = fWidth / (xOrgRect.MaxX - xOrgRect.MinX);
        float fSizeDiffMultiplierV = fHeight / (xOrgRect.MaxY - xOrgRect.MinY);
        if (xAdjustRect.MinY > xOrgRect.MinY && xAdjustRect.MaxY > xAdjustRect.MinY) {
            float fDeltaV = axUVs[1].v - axUVs[0].v;
            fDeltaV *= fSizeDiffMultiplierV;
            axUVs[0].v = axUVs[2].v = axUVs[1].v - fDeltaV;
        }
        if (xOrgRect.MaxY > xAdjustRect.MaxY && xAdjustRect.MaxY > xAdjustRect.MinY) {
            float fDeltaV = axUVs[1].v - axUVs[0].v;
            fDeltaV *= fSizeDiffMultiplierV;
            axUVs[1].v = axUVs[3].v = axUVs[0].v + fDeltaV;
        }
        if (xAdjustRect.MinX > xOrgRect.MinX && xAdjustRect.MaxX > xAdjustRect.MinX) {
            float fDeltaH = axUVs[1].u - axUVs[0].u;
            fDeltaH *= fSizeDiffMultiplierH;
            axUVs[0].u = axUVs[2].u = axUVs[1].u - fDeltaH;
        }
        if (xOrgRect.MaxX > xAdjustRect.MaxX && xAdjustRect.MaxX > xAdjustRect.MinX) {
            float fDeltaH = axUVs[1].u - axUVs[0].u;
            fDeltaH *= fSizeDiffMultiplierH;
            axUVs[1].u = axUVs[3].u = axUVs[0].u + fDeltaH;
        }
    }


    Asura_Overlay_Quad xQuad;
    if (GetFlag(ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_GOURAUD_COLOURS)) {
        unsigned int uFadedGouraudColourTL = uGouraudColourTL;
        unsigned int uFadedGouraudColourTR = uGouraudColourTR;
        unsigned int uFadedGouraudColourBL = uGouraudColourBL;
        unsigned int uFadedGouraudColourBR = uGouraudColourBR;
        MultiplyAlphaValueInUIntColour(uFadedGouraudColourTL, 1.0f - fCrossFade);
        MultiplyAlphaValueInUIntColour(uFadedGouraudColourTR, 1.0f - fCrossFade);
        MultiplyAlphaValueInUIntColour(uFadedGouraudColourBL, 1.0f - fCrossFade);
        MultiplyAlphaValueInUIntColour(uFadedGouraudColourBR, 1.0f - fCrossFade);
        if (fCrossFade <= 0.0f) {
            if ((uFadedGouraudColourTL & 0xFF000000) == 0 && (uFadedGouraudColourTR & 0xFF000000) == 0 && (uFadedGouraudColourBL & 0xFF000000) == 0 && (uFadedGouraudColourBR & 0xFF000000) == 0) {
                return;
            }
        }
        xQuad.SetGouraudColour(uFadedGouraudColourTL, uFadedGouraudColourTR, uFadedGouraudColourBL, uFadedGouraudColourBR);
    } else {
        Asura_RGBA xFadedColour(xImageColour);
        xFadedColour.m_fA = (1.0f - fCrossFade) * xFadedColour.m_fA;
        if (eTranslucencyMode == ASURA_TRANSLUCENCY_NORMAL || eTranslucencyMode == ASURA_TRANSLUCENCY_GLOWING) {
            if (xFadedColour.m_fA <= 0.0f) {
                if (fCrossFade <= 0.0f) {
                    return;
                }
            }
        }
        xQuad.Colour = xFadedColour.ToUIntARGB(false);
        xQuad.m_bGouraudShaded = false;
    }
    xQuad.TextureIndex = pxTile->m_iIndexOfTextureUsed;
    xQuad.TranslucencyMode = eTranslucencyMode;
    const float fFinalU1 = (pxTile->m_fu2 - pxTile->m_fu1) * axUVs[0].u + pxTile->m_fu1;
    const float fFinalU2 = (pxTile->m_fu2 - pxTile->m_fu1) * axUVs[1].u + pxTile->m_fu1;
    const float fFinalV1 = (pxTile->m_fv2 - pxTile->m_fv1) * axUVs[0].v + pxTile->m_fv1;
    const float fFinalV2 = (pxTile->m_fv2 - pxTile->m_fv1) * axUVs[1].v + pxTile->m_fv1;
    xQuad.SetRectUV(fFinalU1, fFinalV1, fFinalU2 - fFinalU1, fFinalV2 - fFinalV1);
    if (fRotation == 0.0f) {
        xQuad.SetRectXY(fX, fY, fWidth, fHeight);
    } else {
        fX = fWidth * 0.5f + fX;
        fY = fHeight * 0.5f + fY;
        xQuad.SetRotatedRectXY(fX, fY, fWidth, fHeight, fRotation);
        if (GetFlag(ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_POST_ROTATE_SCALE)) {
            xQuad.SetRotatedRectXY(0.0f, 0.0f, 1.0f, 1.0f, fRotation);
            for (unsigned int u = 0u; u < 4u; ++u) {
                xQuad.X[u] *= fWidth;
                xQuad.X[u] += fX;
                xQuad.Y[u] *= fHeight;
                xQuad.Y[u] += fY;
            }
        }
        else {
            xQuad.SetRotatedRectXY(fX, fY, fWidth, fHeight, fRotation);
        }
    }
    float fMaxX = (float)Asura_Viewport::GetWidth();
    float fMaxY = (float)Asura_Viewport::GetHeight();
    if (xQuad.X[0] < 0.0f && xQuad.X[1] < 0.0f && xQuad.X[2] < 0.0f && xQuad.X[3] < 0.0f) {
        return;
    }
    if (xQuad.X[0] > fMaxX && xQuad.X[1] > fMaxX && xQuad.X[2] > fMaxX && xQuad.X[3] > fMaxX) {
        return;
    }
    if (xQuad.Y[0] < 0.0f && xQuad.Y[1] < 0.0f && xQuad.Y[2] < 0.0f && xQuad.Y[3] < 0.0f) {
        return;
    }
    if (xQuad.Y[0] > fMaxY && xQuad.Y[1] > fMaxY && xQuad.Y[2] > fMaxY && xQuad.Y[3] > fMaxY) {
        return;
    }
    xQuad.Render(true);
    if (fCrossFade > 0.0f) {
        if (GetFlag(ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_GOURAUD_COLOURS)) {
            unsigned int uFadedGouraudColourTL = uGouraudColourTL;
            unsigned int uFadedGouraudColourTR = uGouraudColourTR;
            unsigned int uFadedGouraudColourBL = uGouraudColourBL;
            unsigned int uFadedGouraudColourBR = uGouraudColourBR;
            MultiplyAlphaValueInUIntColour(uFadedGouraudColourTL, fCrossFade);
            MultiplyAlphaValueInUIntColour(uFadedGouraudColourTR, fCrossFade);
            MultiplyAlphaValueInUIntColour(uFadedGouraudColourBL, fCrossFade);
            MultiplyAlphaValueInUIntColour(uFadedGouraudColourBR, fCrossFade);
            xQuad.SetGouraudColour(uFadedGouraudColourTL, uFadedGouraudColourTR, uFadedGouraudColourBL, uFadedGouraudColourBR);
        } else {
            Asura_RGBA xCrossFadeColour(xImageColour);
            xCrossFadeColour.m_fA *= fCrossFade;
            xQuad.Colour = xCrossFadeColour.ToUIntARGB(false);
            xQuad.m_bGouraudShaded = false;
        }
        xQuad.SetRectUV(axUVs[2].u, axUVs[2].v, axUVs[3].u - axUVs[2].u, axUVs[3].v - axUVs[2].v);
        xQuad.Render(true);
    }
} // pdbx: the closing brace's line entry is line 620
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_Image::Render is line 623, but line 626 is the first free one
// match: 0x00F87010
// Asura_GUIMenu_Element_Image::Render
void Asura_GUIMenu_Element_Image::Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds)
{
    if (GetTileHash()) {
        Render_Tile(uState, xBounds);
        return;
    }


    Render_Texture(uState, xBounds);


}

// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_Image::Render_Texture is line 644, but line 641 is the first free one
// match: 0x00F870C0
// Asura_GUIMenu_Element_Image::Render_Texture
void Asura_GUIMenu_Element_Image::Render_Texture(unsigned int uState, const Asura_Bounding_Rectangle &xBounds)
{
    Asura_RGBA xImageColour(GetColour());
    ASURA_TRANSLUCENCY_MODE eTranslucencyMode = GetTranslucencyMode();
    int iImageTextureIndex = GetTexture();
    Asura_GUIMenu_UV axUVs[4];
    axUVs[0] = axUVs[2] = GetUV(0u);
    axUVs[1] = axUVs[3] = GetUV(1u);
    float fWidth = xBounds.GetWidth();
    float fHeight = xBounds.GetHeight();
    float fX = xBounds.MinX;
    float fY = xBounds.MinY;
    float fRotation = m_fRotation;
    float fCrossFade = 0.0f;
    unsigned int uGouraudColourTL = m_uGouraudColourTL;
    unsigned int uGouraudColourTR = m_uGouraudColourTR;
    unsigned int uGouraudColourBL = m_uGouraudColourBL;
    unsigned int uGouraudColourBR = m_uGouraudColourBR;
    const float fPreScaledWidth = fWidth;
    const float fPreScaledHeight = fHeight;
    ApplyModifierChanges(uState, fX, fY, fWidth, fHeight, xImageColour, uGouraudColourTL, uGouraudColourTR, uGouraudColourBL, uGouraudColourBR, eTranslucencyMode, iImageTextureIndex, axUVs, fRotation, fCrossFade);
    if (GetFlag(ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_GOURAUD_COLOURS)) {
        unsigned int uFadedGouraudColourTL = uGouraudColourTL;
        unsigned int uFadedGouraudColourTR = uGouraudColourTR;
        unsigned int uFadedGouraudColourBL = uGouraudColourBL;
        unsigned int uFadedGouraudColourBR = uGouraudColourBR;
        MultiplyAlphaValueInUIntColour(uFadedGouraudColourTL, 1.0f - fCrossFade);
        MultiplyAlphaValueInUIntColour(uFadedGouraudColourTR, 1.0f - fCrossFade);
        MultiplyAlphaValueInUIntColour(uFadedGouraudColourBL, 1.0f - fCrossFade);
        MultiplyAlphaValueInUIntColour(uFadedGouraudColourBR, 1.0f - fCrossFade);
        if (fCrossFade <= 0.0f) {
            if ((uFadedGouraudColourTL & 0xFF000000) == 0 && (uFadedGouraudColourTR & 0xFF000000) == 0 && (uFadedGouraudColourBL & 0xFF000000) == 0 && (uFadedGouraudColourBR & 0xFF000000) == 0) {
                return;
            }
        }
        Asura_Render::Overlay.SetGouraudColour(uFadedGouraudColourTL, uFadedGouraudColourTR, uFadedGouraudColourBL, uFadedGouraudColourBR);
    } else {
        Asura_RGBA xFadedColour(xImageColour);
        xFadedColour.m_fA = (1.0f - fCrossFade) * xFadedColour.m_fA;
        if (eTranslucencyMode == ASURA_TRANSLUCENCY_NORMAL || eTranslucencyMode == ASURA_TRANSLUCENCY_GLOWING) {
            if (xFadedColour.m_fA <= 0.0f) {
                if (fCrossFade <= 0.0f) {
                    return;
                }
            }
        }
        Asura_Render::Overlay.Colour = xFadedColour.ToUIntARGB(false);
        Asura_Render::Overlay.m_bGouraudShaded = false;
    }
    Asura_Render::Overlay.TextureIndex = iImageTextureIndex;
    Asura_Render::Overlay.TranslucencyMode = eTranslucencyMode;
    Asura_Render::Overlay.m_bNonRotated = (fRotation == 0.0f);
    if (GetFlag(ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_SCALETOORIGIN)) {
        fX = (fPreScaledWidth - fWidth) * m_xPosOrigin.x + fX;
        fY = (fPreScaledHeight - fHeight) * m_xPosOrigin.y + fY;
    }
    Asura_Bounding_Rectangle xCropRect;
    if (GetParentObject() && GetParentObject()->GetCropRectForChildren(xCropRect) && m_bClipToParent) {
        Asura_Bounding_Rectangle xOrgRect(fX, fY, fX + fWidth, fY + fHeight);
        Asura_Bounding_Rectangle xAdjustRect = xOrgRect;
        fX = xAdjustRect.MinX = Asura_Maths::ClampToRange(xAdjustRect.MinX, xCropRect.MinX, xCropRect.MaxX);

        fY = xAdjustRect.MinY = Asura_Maths::ClampToRange(xAdjustRect.MinY, xCropRect.MinY, xCropRect.MaxY);

        xAdjustRect.MaxX = Asura_Maths::ClampToRange(xAdjustRect.MaxX, xCropRect.MinX, xCropRect.MaxX);
        xAdjustRect.MaxY = Asura_Maths::ClampToRange(xAdjustRect.MaxY, xCropRect.MinY, xCropRect.MaxY);
        fWidth = xAdjustRect.MaxX - xAdjustRect.MinX;
        fHeight = xAdjustRect.MaxY - xAdjustRect.MinY;
        float fSizeDiffMultiplierH = fWidth / (xOrgRect.MaxX - xOrgRect.MinX);
        float fSizeDiffMultiplierV = fHeight / (xOrgRect.MaxY - xOrgRect.MinY);
        if (xAdjustRect.MinY > xOrgRect.MinY && xAdjustRect.MaxY > xAdjustRect.MinY) {
            float fDeltaV = axUVs[1].v - axUVs[0].v;
            fDeltaV *= fSizeDiffMultiplierV;
            axUVs[0].v = axUVs[2].v = axUVs[1].v - fDeltaV;
        }
        if (xOrgRect.MaxY > xAdjustRect.MaxY && xAdjustRect.MaxY > xAdjustRect.MinY) {
            float fDeltaV = axUVs[1].v - axUVs[0].v;
            fDeltaV *= fSizeDiffMultiplierV;
            axUVs[1].v = axUVs[3].v = axUVs[0].v + fDeltaV;
        }
        if (xAdjustRect.MinX > xOrgRect.MinX && xAdjustRect.MaxX > xAdjustRect.MinX) {
            float fDeltaH = axUVs[1].u - axUVs[0].u;
            fDeltaH *= fSizeDiffMultiplierH;
            axUVs[0].u = axUVs[2].u = axUVs[1].u - fDeltaH;
        }
        if (xOrgRect.MaxX > xAdjustRect.MaxX && xAdjustRect.MaxX > xAdjustRect.MinX) {
            float fDeltaH = axUVs[1].u - axUVs[0].u;
            fDeltaH *= fSizeDiffMultiplierH;
            axUVs[1].u = axUVs[3].u = axUVs[0].u + fDeltaH;
        }
    }


    Asura_Render::Overlay.SetRectXY(fX, fY, fWidth, fHeight);
    if (Asura_Render::Overlay.m_bNonRotated) {
        if (GetFlag(ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_POST_ROTATE_SCALE)) {
            Asura_Render::Overlay.SetRotatedRectXY(0.0f, 0.0f, 1.0f, 1.0f, fRotation);
            for (unsigned int u = 0u; u < 4u; ++u) {
                Asura_Render::Overlay.X[u] *= fWidth;
                Asura_Render::Overlay.X[u] += fX + fWidth * 0.5f;
                Asura_Render::Overlay.Y[u] *= fHeight;
                Asura_Render::Overlay.Y[u] += fY + fHeight * 0.5f;
            }
        }
        else {
            Asura_Render::Overlay.SetRotatedRectXY(fWidth * 0.5f + fX, fHeight * 0.5f + fY, fWidth, fHeight, fRotation);
        }
    }
    float fMaxX = (float)Asura_Viewport::GetWidth();
    float fMaxY = (float)Asura_Viewport::GetHeight();
    if (Asura_Render::Overlay.X[0] < 0.0f && Asura_Render::Overlay.X[1] < 0.0f && Asura_Render::Overlay.X[2] < 0.0f && Asura_Render::Overlay.X[3] < 0.0f) {
        return;
    }
    if (Asura_Render::Overlay.X[0] > fMaxX && Asura_Render::Overlay.X[1] > fMaxX && Asura_Render::Overlay.X[2] > fMaxX && Asura_Render::Overlay.X[3] > fMaxX) {
        return;
    }
    if (Asura_Render::Overlay.Y[0] < 0.0f && Asura_Render::Overlay.Y[1] < 0.0f && Asura_Render::Overlay.Y[2] < 0.0f && Asura_Render::Overlay.Y[3] < 0.0f) {
        return;
    }
    if (Asura_Render::Overlay.Y[0] > fMaxY && Asura_Render::Overlay.Y[1] > fMaxY && Asura_Render::Overlay.Y[2] > fMaxY && Asura_Render::Overlay.Y[3] > fMaxY) {
        return;
    }
    Asura_Render::Overlay.SetRectUV(axUVs[0].u, axUVs[0].v, axUVs[1].u - axUVs[0].u, axUVs[1].v - axUVs[0].v);
    Asura_Render::Overlay.Render(true);
    if (fCrossFade > 0.0f) {
        if (GetFlag(ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_GOURAUD_COLOURS)) {
            unsigned int uFadedGouraudColourTL = uGouraudColourTL;
            unsigned int uFadedGouraudColourTR = uGouraudColourTR;
            unsigned int uFadedGouraudColourBL = uGouraudColourBL;
            unsigned int uFadedGouraudColourBR = uGouraudColourBR;
            MultiplyAlphaValueInUIntColour(uFadedGouraudColourTL, fCrossFade);
            MultiplyAlphaValueInUIntColour(uFadedGouraudColourTR, fCrossFade);
            MultiplyAlphaValueInUIntColour(uFadedGouraudColourBL, fCrossFade);
            MultiplyAlphaValueInUIntColour(uFadedGouraudColourBR, fCrossFade);
            Asura_Render::Overlay.SetGouraudColour(uFadedGouraudColourTL, uFadedGouraudColourTR, uFadedGouraudColourBL, uFadedGouraudColourBR);
        } else {
            Asura_RGBA xCrossFadeColour(xImageColour);
            xCrossFadeColour.m_fA *= fCrossFade;
            Asura_Render::Overlay.Colour = xCrossFadeColour.ToUIntARGB(false);
            Asura_Render::Overlay.m_bGouraudShaded = false;
        }
        Asura_Render::Overlay.SetRectUV(axUVs[2].u, axUVs[2].v, axUVs[3].u - axUVs[2].u, axUVs[3].v - axUVs[2].v);
        Asura_Render::Overlay.Render(true);
    }
} // pdbx: the closing brace's line entry is line 890
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_Image::GetUV is line 896, but line 896 is the first free one

















































































































































































































































// match: 0x00F88400
// Asura_GUIMenu_Element_Image::GetUV
const Asura_GUIMenu_UV Asura_GUIMenu_Element_Image::GetUV(unsigned int uIndex) const
{
    Asura_GUIMenu_UV xUV;
    xUV.u = xUV.v = 0.0f;


    ASURA_ASSERT(uIndex < ASURA_GUIMENU_MAX_UVLIST_SIZE, "Asura_GUIMenu_Element_Image::GetUV - uIndex >= MAX_UVLIST_SIZE");
    if (uIndex < ASURA_GUIMENU_MAX_UVLIST_SIZE) {
        xUV = m_axUV[uIndex];
    }
    return xUV;
}





// match: 0x00F88540
// Asura_GUIMenu_Element_Image::SetUV
void Asura_GUIMenu_Element_Image::SetUV(unsigned int uIndex, float fU, float fV)
{
    ASURA_ASSERT(uIndex < ASURA_GUIMENU_MAX_UVLIST_SIZE, "Asura_GUIMenu_Element_Image::SetUV - uIndex >= MAX_UVLIST_SIZE");
    m_axUV[uIndex].u = fU;
    m_axUV[uIndex].v = fV;
} // pdbx: the closing brace's line entry is line 920
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_Image::SetUV is line 925, but line 926 is the first free one
// match: 0x00F88620
// Asura_GUIMenu_Element_Image::SetUV
void Asura_GUIMenu_Element_Image::SetUV(unsigned int uIndex, const Asura_GUIMenu_UV &xUV)
{
    SetUV(uIndex, xUV.u, xUV.v);
} // pdbx: the closing brace's line entry is line 927
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_Image::SetUV is line 931, but line 933 is the first free one
// match: 0x00F88690
// Asura_GUIMenu_Element_Image::SetUV
void Asura_GUIMenu_Element_Image::SetUV(unsigned int uIndex, const Asura_GUIMenu_UV *pxUV)
{
    SetUV(uIndex, pxUV->u, pxUV->v);
} // pdbx: the closing brace's line entry is line 933
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_Image::ReadFromChunkStream is line 939, but line 940 is the first free one
// match: 0x00F88700
// Asura_GUIMenu_Element_Image::ReadFromChunkStream
void Asura_GUIMenu_Element_Image::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Element_Base::ReadFromChunkStream(xStream, pxParentObject, (unsigned int)-1);
    xStream >> m_axUV[0].u;
    xStream >> m_axUV[0].v;
    xStream >> m_axUV[1].u;
    xStream >> m_axUV[1].v;






    if (uChunkVersion >= 5u) {

        xStream >> m_bDoNotTileTexture;
    }







    xStream >> m_uHashTextureName;

    Asura_String xTextureName;
    xStream >> xTextureName;
    SetTexture(xTextureName, true);

    if (uChunkVersion >= 1u) {


        xStream >> m_uTileHash;

        if (uChunkVersion < 5u) {




            xStream.SkipString();
        }
    }





























































    if (uChunkVersion >= 2u) {

        xStream >> m_fRotation;
    }









    if (uChunkVersion >= 4u) {

        xStream >> m_uGouraudColourTL;
        xStream >> m_uGouraudColourTR;
        xStream >> m_uGouraudColourBL;
        xStream >> m_uGouraudColourBR;
    }


    ReadAllChildObjects(xStream, this);


}



































































































































































































// match: 0x00F88920
// Asura_GUIMenu_Element_Image::MultiplyAlphaValueInUIntColour
void Asura_GUIMenu_Element_Image::MultiplyAlphaValueInUIntColour(unsigned int &uARGB, const float fAlpha)
{
    unsigned int uAlpha = (uARGB >> 24) & 255;
    uAlpha = static_cast<unsigned int>(static_cast<float>(uAlpha) * fAlpha);
    uARGB = (uARGB & 0xFFFFFF) | (uAlpha << 24);
}





















// match: 0x00F889F0
// Asura_GUIMenu_Element_Image::ApplyModifierChanges
void Asura_GUIMenu_Element_Image::ApplyModifierChanges(unsigned int uStateToMatch, float &fPosX, float &fPosY, float &fWidth, float &fHeight, Asura_RGBA &xColour, unsigned int &uGouraudColourTL, unsigned int &uGouraudColourTR, unsigned int &uGouraudColourBL, unsigned int &uGouraudColourBR, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, int &iTextureID, Asura_GUIMenu_UV *pxUVList, float &fRotation, float &fCrossFade)
{
    ASURA_ASSERT(pxUVList, "Missing UV list");
    if (pxUVList == NULL) { return; }


    unsigned int u;
    unsigned int uModifierCount;
    unsigned int uModifierState;
    Asura_GUIMenu_Modifier *pxMod;
    uModifierCount = GetModifierCount();

    for (u = 0u; u < uModifierCount; ++u) {

        pxMod = GetModifier(u);
        ASURA_ASSERT(pxMod, "modifier count / modifiers out of sync?");
        if (pxMod != NULL) {

            uModifierState = pxMod->GetStateBeingModified();

            if ((uModifierState & uStateToMatch) != 0 && pxMod->IsActivationConditionMet()) {

                switch (pxMod->GetModifyType()) {

                    case ASURA_GUIMENU_MODIFY_POSITION:
                    {
                        Asura_Vector_2 xDeltaPos = pxMod->GetVector2Data();

                        fPosX += xDeltaPos.x;
                        fPosY += xDeltaPos.y;
                        break;
                    }

                    case ASURA_GUIMENU_MODIFY_POSITION_RELATIVE:
                    {
                        Asura_Vector_2 xDims(Asura_Maths::ZeroVector2);
                        Asura_GUIMenu_Menu_Page *pxPage = FindOwnerMenu();

                        Asura_Vector_2 xDeltaPos = pxMod->GetVector2Data();

                        if (pxPage != NULL) {

                            xDims = pxPage->GetScaledWorldBounds().GetDimension();
                        }

                        fPosX += xDeltaPos.x * xDims.x;
                        fPosY += xDeltaPos.y * xDims.y;
                        break;
                    }

                    case ASURA_GUIMENU_MODIFY_COLOUR:
                    {
                        xColour = pxMod->GetColourData();

                        unsigned int uModifyColour = xColour.ToUIntARGB(false) & 0xFFFFFF;
                        uGouraudColourTL = (uGouraudColourTL & 0xFF000000) | uModifyColour;
                        uGouraudColourTR = (uGouraudColourTR & 0xFF000000) | uModifyColour;
                        uGouraudColourBL = (uGouraudColourBL & 0xFF000000) | uModifyColour;
                        uGouraudColourBR = (uGouraudColourBR & 0xFF000000) | uModifyColour;
                        break;
                    }

                    case ASURA_GUIMENU_MODIFY_ALPHA_SCALED:
                    {
                        xColour.m_fA *= pxMod->GetFloatData();

                        MultiplyAlphaValueInUIntColour(uGouraudColourTL, pxMod->GetFloatData());
                        MultiplyAlphaValueInUIntColour(uGouraudColourTR, pxMod->GetFloatData());
                        MultiplyAlphaValueInUIntColour(uGouraudColourBL, pxMod->GetFloatData());
                        MultiplyAlphaValueInUIntColour(uGouraudColourBR, pxMod->GetFloatData());

                        break;
                    }

                    case ASURA_GUIMENU_MODIFY_TRANSLUCENCY_MODE:
                    {
                        eTranslucencyMode = static_cast<ASURA_TRANSLUCENCY_MODE>(pxMod->GetIntData());
                        break;
                    }

                    case ASURA_GUIMENU_MODIFY_WIDTH:
                    {
                        fWidth = pxMod->GetFloatData();
                        break;
                    }

                    case ASURA_GUIMENU_MODIFY_HEIGHT:
                    {
                        fHeight = pxMod->GetFloatData();
                        break;
                    }

                    case ASURA_GUIMENU_MODIFY_TEXTURE:
                    {
                        iTextureID = pxMod->GetTextureIndexData();
                        break;
                    }

                    case ASURA_GUIMENU_MODIFY_UVS:
                    {
                        Asura_GUIMenu_UV_Set *pxUVSet = pxMod->GetUVSetData();
                        if (pxUVSet != NULL) {

                            pxUVList[0] = pxUVSet->xUV0;
                            pxUVList[1] = pxUVSet->xUV1;
                        }

                        break;
                    }

                    case ASURA_GUIMENU_MODIFY_IMAGE_ROTATE:
                    {
                        fRotation = pxMod->GetFloatData();
                        break;
                    }


                    default:
                    {
                        ASURA_ASSERT(false, "unhandled modify type");
                        break;
                    }
                }
            }
        }
    }



    const Asura_GUIMenu_Root *pxElementItr = this;
    while (pxElementItr != NULL) {

        for (u = 0u; u < pxElementItr->GetAnimatorCount(); ++u) {

            Asura_GUIMenu_Animator *pxAnim = pxElementItr->GetAnimator(u);
            ASURA_ASSERT(pxAnim, "shouldn't fail");


            ApplyAnimatorChanges(pxAnim, uStateToMatch, fPosX, fPosY, fWidth, fHeight, xColour, uGouraudColourTL, uGouraudColourTR, uGouraudColourBL, uGouraudColourBR, eTranslucencyMode, iTextureID, pxUVList, fRotation, fCrossFade);
        }

        pxElementItr = pxElementItr->GetParentObject();
    }
}














// match: 0x00F892C0
// Asura_GUIMenu_Element_Image::ApplyAnimatorChanges
void Asura_GUIMenu_Element_Image::ApplyAnimatorChanges(Asura_GUIMenu_Animator *pxAnim, unsigned int uStateToMatch, float &fPosX, float &fPosY, float &fWidth, float &fHeight, Asura_RGBA &xColour, unsigned int &uGouraudColourTL, unsigned int &uGouraudColourTR, unsigned int &uGouraudColourBL, unsigned int &uGouraudColourBR, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, int &iTextureID, Asura_GUIMenu_UV *pxUVList, float &fRotation, float &fCrossFade)
{
    ASURA_ASSERT(pxUVList, "Missing UV list");
    if (pxUVList == NULL) { return; }


    if (pxAnim->ShouldUseAnimator(uStateToMatch)) {
        switch (pxAnim->GetModifyType()) {
        case ASURA_GUIMENU_MODIFY_POSITION: {
            Asura_Vector_2 xDelta = pxAnim->GetVector2Data();
            fPosX += xDelta.x;
            fPosY += xDelta.y;
            break;
        }
        case ASURA_GUIMENU_MODIFY_POSITION_RELATIVE: {
            Asura_Vector_2 xDims(Asura_Maths::ZeroVector2);
            Asura_GUIMenu_Menu_Page *pxPage = FindOwnerMenu();
            Asura_Vector_2 xDelta = pxAnim->GetVector2Data();
            if (pxPage != NULL) {
                xDims = pxPage->GetScaledWorldBounds().GetDimension();
            }
            fPosX += xDelta.x * xDims.x;
            fPosY += xDelta.y * xDims.y;
            break;
        }
        case ASURA_GUIMENU_MODIFY_COLOUR: {
            xColour.m_fB = pxAnim->GetRGBAData().m_fB;
            xColour.m_fG = pxAnim->GetRGBAData().m_fG;
            xColour.m_fR = pxAnim->GetRGBAData().m_fR;
            unsigned int uModifyColour = xColour.ToUIntARGB(false) & 0xFFFFFF;
            uGouraudColourTL = (uGouraudColourTL & 0xFF000000) | uModifyColour;
            uGouraudColourTR = (uGouraudColourTR & 0xFF000000) | uModifyColour;
            uGouraudColourBL = (uGouraudColourBL & 0xFF000000) | uModifyColour;
            uGouraudColourBR = (uGouraudColourBR & 0xFF000000) | uModifyColour;
            break;
        }
        case ASURA_GUIMENU_MODIFY_ALPHA_SCALED: {
            xColour.m_fA *= pxAnim->GetFloatData();
            MultiplyAlphaValueInUIntColour(uGouraudColourTL, pxAnim->GetFloatData());
            MultiplyAlphaValueInUIntColour(uGouraudColourTR, pxAnim->GetFloatData());
            MultiplyAlphaValueInUIntColour(uGouraudColourBL, pxAnim->GetFloatData());
            MultiplyAlphaValueInUIntColour(uGouraudColourBR, pxAnim->GetFloatData());
            break;
        }
        case ASURA_GUIMENU_MODIFY_WIDTH_SCALED:
            fWidth *= pxAnim->GetFloatData();
            break;
        case ASURA_GUIMENU_MODIFY_HEIGHT_SCALED:
            fHeight *= pxAnim->GetFloatData();
            break;
        case ASURA_GUIMENU_MODIFY_SIZE_SCALE: {
            Asura_Vector_2 xScale = pxAnim->GetVector2Data();
            fWidth *= xScale.x;
            fHeight *= xScale.y;
            break;
        }
        case ASURA_GUIMENU_MODIFY_UVS: {
            Asura_GUIMenu_UV_Set xUVSet0;
            Asura_GUIMenu_UV_Set xUVSet1;
            if (pxAnim->GetUVSetData(xUVSet0, xUVSet1, fCrossFade)) {
                pxUVList[2] = xUVSet1.xUV0;
                pxUVList[3] = xUVSet1.xUV1;
            }
            pxUVList[0] = xUVSet0.xUV0;
            pxUVList[1] = xUVSet0.xUV1;
            break;
        }
        case ASURA_GUIMENU_MODIFY_IMAGE_ROTATE:
            fRotation = pxAnim->GetFloatData();
            break;
        default:
            break;
        }
    } else {
        pxAnim->Start();
    }
}

// match: 0x00F89860
// Asura_GUIMenu_Element_Image::ImagePopulationOldCallback
void Asura_GUIMenu_Element_Image::ImagePopulationOldCallback(const wchar_t *wszOutput)
{



















}

// match: 0x00F89890
// Asura_GUIMenu_Element_Image::ImagePopulationCallback
void Asura_GUIMenu_Element_Image::ImagePopulationCallback(const Asura_GUIMenu_ImageDesc &xImageDesc)
{
    Asura_GUIMenu_Root *pxPopulationObject;
    Asura_GUIMenu_Element_Image *pxImageElement;
    int iTextureID;
    pxPopulationObject = Asura_GUIMenu_Root::GetPopulationObject();
    if (pxPopulationObject->GetType() == 1001) {
        pxImageElement = static_cast<Asura_GUIMenu_Element_Image *>(pxPopulationObject);
        iTextureID = xImageDesc.GetTextureID();
        if (iTextureID != -2) {

            pxImageElement->SetTexture(iTextureID);
        }

        if (xImageDesc.HasTextureCoords()) {

            pxImageElement->SetUV(0u, xImageDesc.GetTopLeftUV());
            pxImageElement->SetUV(1u, xImageDesc.GetBottomRightUV());
        }

        if (xImageDesc.HasRenderCoords()) {

            Asura_Vector_2 xRenderPos;
            xRenderPos.x = xImageDesc.GetPosX();
            xRenderPos.y = xImageDesc.GetPosY();

            Asura_Bounding_Rectangle xBounds;
            xBounds.SetTopLeft(xRenderPos);
            xBounds.SetBottomRight(xRenderPos + xImageDesc.GetDims());
            pxImageElement->SetUnscaledLocalBounds(xBounds);
        }

        if (xImageDesc.HasColour()) {

            pxImageElement->SetColour(xImageDesc.GetColour());

        }
    }
} // pdbx: the closing brace's line entry is line 1646
// pdbx: overlap: the first line entry of Asura_GUIMenu_ImageDesc::Asura_GUIMenu_ImageDesc is line 1650, but line 1647 is the first free one
// match: 0x00F89E00
// Asura_GUIMenu_ImageDesc::Asura_GUIMenu_ImageDesc
Asura_GUIMenu_ImageDesc::Asura_GUIMenu_ImageDesc(const Asura_TiledTextureInfo &xTiledTexture)
{
    m_bHasRenderCoords = false;
    m_bHasTextureCoords = true;
    m_bHasColour = false;
    m_iTextureID = xTiledTexture.m_iIndexOfTextureUsed;
    m_xTopLeftUV.u = xTiledTexture.m_fu1;
    m_xTopLeftUV.v = xTiledTexture.m_fv1;
    m_xBottomRightUV.u = xTiledTexture.m_fu2;
    m_xBottomRightUV.v = xTiledTexture.m_fv2;
    m_fPosX = 0.0f;
    m_fPosY = 0.0f;
    m_xDims.x = 0.0f;
    m_xDims.y = 0.0f;
    m_xColour.Zero();
} // pdbx: the closing brace's line entry is line 1664

// pdbx: globals the PDB places in Asura_GUIMenu_Element_Image.obj (their lines are not recorded):
//   0x0196A038  const int Asura_GUIMenu_Element_Image::s_iDefaultTextureFlags;
//   0x0196A03C  const int Asura_GUIMenu_Element_Image::s_iDefaultTextureFlags_NoCompress;

// pdbx: functions the PDB places in Asura_GUIMenu_Element_Image.obj whose lines are in other files (or that have none):
//   0x00F89A80  Asura_Bounding_Rectangle::SetTopLeft  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1145
//   0x00F89AE0  Asura_Bounding_Rectangle::SetBottomRight  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1162
//   0x00F89130  Asura_Bounding_Rectangle::GetDimension  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1187
//   0x00F89FC0  Asura_String::GetHash_IgnoreExtension  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:350
//   0x00F85550  Asura_Texture_Management::AddTextureWithResetGroup  c:\sourcecode\asura_root\asura\independent\core\asura_texturemanagement.h:181
//   0x00F854F0  Asura_Texture_Management::AddTexture  c:\sourcecode\asura_root\asura\independent\core\asura_texturemanagement.h:185
//   0x00F86F90  Asura_TiledTextureInfo::GetSizeInPixels  c:\sourcecode\asura_root\asura\independent\core\asura_tiledtexturemanagement.h:53
//   0x00F89B80  Asura_GUIMenu_ImageDesc::HasRenderCoords  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:122
//   0x00F89BC0  Asura_GUIMenu_ImageDesc::HasTextureCoords  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:123
//   0x00F89C00  Asura_GUIMenu_ImageDesc::HasColour  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:124
//   0x00F89C40  Asura_GUIMenu_ImageDesc::GetTextureID  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:125
//   0x00F89C80  Asura_GUIMenu_ImageDesc::GetTopLeftUV  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:126
//   0x00F89CC0  Asura_GUIMenu_ImageDesc::GetBottomRightUV  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:127
//   0x00F89D00  Asura_GUIMenu_ImageDesc::GetPosX  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:128
//   0x00F89D40  Asura_GUIMenu_ImageDesc::GetPosY  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:129
//   0x00F89D80  Asura_GUIMenu_ImageDesc::GetDims  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:130
//   0x00F89DC0  Asura_GUIMenu_ImageDesc::GetColour  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:131
//   0x00F84DD0  Asura_GUIMenu_Element_Image::GetTextureName  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:191
//   0x00F84E10  Asura_GUIMenu_Element_Image::GetRotation  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:195
//   0x00F84E50  Asura_GUIMenu_Element_Image::SetRotation  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:196
//   0x00F84EA0  Asura_GUIMenu_Element_Image::GetGouraudColorTL  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:198
//   0x00F84EE0  Asura_GUIMenu_Element_Image::GetGouraudColorTR  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:199
//   0x00F84F20  Asura_GUIMenu_Element_Image::GetGouraudColorBL  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:200
//   0x00F84F60  Asura_GUIMenu_Element_Image::GetGouraudColorBR  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:201
//   0x00F84FA0  Asura_GUIMenu_Element_Image::SetGouraudColorTL  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:203
//   0x00F84FF0  Asura_GUIMenu_Element_Image::SetGouraudColorTR  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:204
//   0x00F85040  Asura_GUIMenu_Element_Image::SetGouraudColorBL  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:205
//   0x00F85090  Asura_GUIMenu_Element_Image::SetGouraudColorBR  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:206
//   0x00F850E0  Asura_GUIMenu_Element_Image::GetTileHash  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_image.h:209
//   0x00F891B0  Asura_GUIMenu_Modifier::GetStateBeingModified  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_modifier.h:133
//   0x00F891F0  Asura_GUIMenu_Modifier::IsActivationConditionMet  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_modifier.h:135
//   0x00F89240  Asura_GUIMenu_Modifier::GetModifyType  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_modifier.h:137
//   0x00F86F50  Asura_GUIMenu_Root::GetParentObject  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:575
//   0x00F89280  Asura_GUIMenu_Root::GetAnimatorCount  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:775
//   0x00F89B40  Asura_GUIMenu_Root::GetPopulationObject  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:854
//   0x00F89F30  Asura_RGBA::Zero  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:82
//   0x00F85620  Asura_Render_States::RequestAlphaTest  c:\sourcecode\asura_root\asura\independent\rendering\asura_renderstates.h:185
//   0x00F8A020  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F8A090  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00F86E00  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x00F86E60  Asura_Maths::Sign  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:85
//   0x00F86ED0  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x00F84BB0  Asura_GUIMenu_Element_Image::`scalar deleting destructor'  (no line entries)
