#pragma once

enum ASURA_DECAL_FLAGS {
    ASURA_DECAL_NOFLAGS = 0,
    ASURA_DECAL_CLIPTOENVIRONMENT = 1,
    ASURA_DECAL_RANDOMROTATION = 2,
    ASURA_DECAL_LIGHTONCREATION = 4,
    ASURA_DECAL_DETAILMAP = 8,
    ASURA_DECAL_APPLYTOSINGLEMATERIAL = 16
};



















class Asura_Decal_Template {
public:
    float m_fU;
    float m_fV;
    float m_fDeltaU;
    float m_fDeltaV;
    float m_fHeight;
    float m_fWidth;
    float m_fDepth;
    int m_iDecalMaterialIndex;
    unsigned int m_uFlags;
};















class Asura_Decal_Material {
public:
    unsigned int m_uMaterialResponseHash;
    int m_iMaxDecals;
    float m_fFadeInTime;
    float m_fFadeOutTime;
    float m_fDecalStayTime;
    float m_fUScrollSpeed;
    float m_fVScrollSpeed;
    float m_fUScrollRange;
    float m_fVScrollRange;

    // match: 0x013C75D0
    Asura_Decal_Material()
    {

        m_uMaterialResponseHash = 0;

        m_iMaxDecals = 128;
        m_fFadeInTime = 0.2f;
        m_fFadeOutTime = 3.0f;
        m_fDecalStayTime = 10.0f;
        m_fUScrollSpeed = 0.0f;
        m_fVScrollSpeed = 0.0f;
        m_fUScrollRange = 0.0f;
        m_fVScrollRange = 0.0f;
    }
};
