#pragma once

#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_RenderStates.h"
#include "Rendering/Asura_Overlay_Quad.h"
class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
class Asura_GUIMenu_Animator;
class Asura_String;
class Asura_TiledTextureInfo;
class Asura_Vector_2;

#define ASURA_GUIMENU_MAX_UVLIST_SIZE 2











































// pdbx: 0xF2FC, 56 bytes
class Asura_GUIMenu_ImageDesc {
public:
    Asura_GUIMenu_ImageDesc(int, float, float, float, float, float, float, float, float);
    // match: 0x00FD2670
    Asura_GUIMenu_ImageDesc(int iTextureID, float fU1, float fV1, float fU2, float fV2)
    {


        m_bHasRenderCoords = false;
        m_bHasTextureCoords = true;
        m_bHasColour = false;
        m_iTextureID = iTextureID;
        m_xTopLeftUV.u = fU1;
        m_xTopLeftUV.v = fV1;
        m_xBottomRightUV.u = fU2;
        m_xBottomRightUV.v = fV2;
        m_fPosX = 0.0f;
        m_fPosY = 0.0f;
        m_xDims.x = 0.0f;
        m_xDims.y = 0.0f;
        m_xColour.Zero();
    }
    // match: 0x0165C660
    Asura_GUIMenu_ImageDesc(int iTextureID)
    {

        m_bHasRenderCoords = false;
        m_bHasTextureCoords = false;
        m_bHasColour = false;
        m_iTextureID = iTextureID;
        m_xTopLeftUV.u = 0.0f;
        m_xTopLeftUV.v = 0.0f;
        m_xBottomRightUV.u = 1.0f;
        m_xBottomRightUV.v = 1.0f;
        m_fPosX = 0.0f;
        m_fPosY = 0.0f;
        m_xDims.x = 0.0f;
        m_xDims.y = 0.0f;
        m_xColour.Zero();
    }
    Asura_GUIMenu_ImageDesc(const Asura_RGBA &);
    Asura_GUIMenu_ImageDesc(const Asura_TiledTextureInfo &xTiledTexture);
    // match: 0x00F89B80
    bool HasRenderCoords() const { return m_bHasRenderCoords; }
    // match: 0x00F89BC0
    bool HasTextureCoords() const { return m_bHasTextureCoords; }
    // match: 0x00F89C00
    bool HasColour() const { return m_bHasColour; }
    // match: 0x00F89C40
    int GetTextureID() const { return m_iTextureID; }
    // match: 0x00F89C80
    const Asura_GUIMenu_UV &GetTopLeftUV() const { return m_xTopLeftUV; }
    // match: 0x00F89CC0
    const Asura_GUIMenu_UV &GetBottomRightUV() const { return m_xBottomRightUV; }
    // match: 0x00F89D00
    float GetPosX() const { return m_fPosX; }
    // match: 0x00F89D40
    float GetPosY() const { return m_fPosY; }
    // match: 0x00F89D80
    const Asura_Vector_2 &GetDims() const { return m_xDims; }
    // match: 0x00F89DC0
    const Asura_RGBA &GetColour() const { return m_xColour; }
private:
    /* 0x0000 */ bool m_bHasRenderCoords;
    /* 0x0001 */ bool m_bHasTextureCoords;
    /* 0x0002 */ bool m_bHasColour;
    /* 0x0004 */ int m_iTextureID;
    /* 0x0008 */ Asura_GUIMenu_UV m_xTopLeftUV;
    /* 0x0010 */ Asura_GUIMenu_UV m_xBottomRightUV;
    /* 0x0018 */ float m_fPosX;
    /* 0x001C */ float m_fPosY;
    /* 0x0020 */ Asura_Vector_2 m_xDims;
    /* 0x0028 */ Asura_RGBA m_xColour;
};

// vtable: 0x0196A048
class Asura_GUIMenu_Element_Image : public Asura_GUIMenu_Element_Base {
public:
    enum Asura_GUIMenu_Element_Image_Flags {
        ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_SCALETOORIGIN = 524288,
        ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_POST_ROTATE_SCALE = 4194304,
        ASURA_GUIMENU_ELEMENT_IMAGE_FLAG_GOURAUD_COLOURS = 33554432,
    };
    typedef Asura_GUIMenu_Element_Base PARENT;
    Asura_GUIMenu_Element_Image();
    virtual ~Asura_GUIMenu_Element_Image();
    virtual void Render(unsigned int uState);
    virtual void Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds);
    virtual void Render_Texture(unsigned int uState, const Asura_Bounding_Rectangle &xBounds); // vtable +0xC0
    virtual void Render_Tile(unsigned int uState, const Asura_Bounding_Rectangle &xBounds); // vtable +0xC4
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType);
    const Asura_GUIMenu_UV GetUV(unsigned int uIndex) const;
    void SetUV(unsigned int uIndex, float fU, float fV);
    void SetUV(unsigned int uIndex, const Asura_GUIMenu_UV &xUV);
    void SetUV(unsigned int uIndex, const Asura_GUIMenu_UV *pxUV);
    // match: 0x00F84DD0
    const Asura_String &GetTextureName() const { return m_xTextureName; }
    unsigned int GetTextureNameHash() const;
    // match: 0x00F84E10
    float GetRotation() const { return m_fRotation; }
    // match: 0x00F84E50
    void SetRotation(const float fRotation) { m_fRotation = fRotation; }
    // match: 0x00F84EA0
    unsigned int GetGouraudColorTL() const { return m_uGouraudColourTL; }
    // match: 0x00F84EE0
    unsigned int GetGouraudColorTR() const { return m_uGouraudColourTR; }
    // match: 0x00F84F20
    unsigned int GetGouraudColorBL() const { return m_uGouraudColourBL; }
    // match: 0x00F84F60
    unsigned int GetGouraudColorBR() const { return m_uGouraudColourBR; }
    // match: 0x00F84FA0
    void SetGouraudColorTL(const unsigned int uColor) { m_uGouraudColourTL = uColor; }
    // match: 0x00F84FF0
    void SetGouraudColorTR(const unsigned int uColor) { m_uGouraudColourTR = uColor; }
    // match: 0x00F85040
    void SetGouraudColorBL(const unsigned int uColor) { m_uGouraudColourBL = uColor; }
    // match: 0x00F85090
    void SetGouraudColorBR(const unsigned int uColor) { m_uGouraudColourBR = uColor; }
    void SetTileHash(const unsigned int);
    // match: 0x00F850E0
    unsigned int GetTileHash() const { return m_uTileHash; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    void SetTexture(const Asura_String &xTextureName, bool bFromASR);
    void SetTexture(int iTextureID);
    // match: 0x00F83A90
    int GetTexture() const { return m_iTextureID; }
    static int GetDefaultTextureFlags();
    static void ImagePopulationCallback(const Asura_GUIMenu_ImageDesc &xImageDesc);
private:
    typedef void (__cdecl *POPULATION_CALLBACK_FN)(const wchar_t *);
    // match: 0x00F83770
    virtual POPULATION_CALLBACK_FN GetStaticPopulationCallback() { return ImagePopulationOldCallback; }
    static void ImagePopulationOldCallback(const wchar_t *wszOutput);
protected:
    void ApplyModifierChanges(unsigned int uStateToMatch, float &fPosX, float &fPosY, float &fWidth, float &fHeight, Asura_RGBA &xColour, unsigned int &uGouraudColourTL, unsigned int &uGouraudColourTR, unsigned int &uGouraudColourBL, unsigned int &uGouraudColourBR, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, int &iTextureID, Asura_GUIMenu_UV *pxUVList, float &fRotation, float &fCrossFade);
    void ApplyAnimatorChanges(Asura_GUIMenu_Animator *pxAnim, unsigned int uStateToMatch, float &fPosX, float &fPosY, float &fWidth, float &fHeight, Asura_RGBA &xColour, unsigned int &uGouraudColourTL, unsigned int &uGouraudColourTR, unsigned int &uGouraudColourBL, unsigned int &uGouraudColourBR, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, int &iTextureID, Asura_GUIMenu_UV *pxUVList, float &fRotation, float &fCrossFade);
    void MultiplyAlphaValueInUIntColour(unsigned int &uARGB, const float fAlpha);
    void SetTextureNameHash(unsigned int);
    /* 0x00B0 */ Asura_String m_xTextureName;
    /* 0x00BC */ Asura_GUIMenu_UV m_axUV[2];
    /* 0x00CC */ float m_fRotation;
    /* 0x00D0 */ unsigned int m_uGouraudColourTL;
    /* 0x00D4 */ unsigned int m_uGouraudColourTR;
    /* 0x00D8 */ unsigned int m_uGouraudColourBL;
    /* 0x00DC */ unsigned int m_uGouraudColourBR;
    /* 0x00E0 */ unsigned int m_uTileHash;
    /* 0x00E4 */ unsigned int m_uHashTextureName;
    /* 0x00E8 */ int m_iTextureID;
    /* 0x00EC */ bool m_bDoNotTileTexture;
    static const int s_iDefaultTextureFlags;
    static const int s_iDefaultTextureFlags_NoCompress;
};






// match: 0x00FC14F0
inline unsigned int Asura_GUIMenu_Element_Image::GetTextureNameHash() const { return m_uHashTextureName; }
