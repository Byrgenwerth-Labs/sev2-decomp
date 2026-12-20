#pragma once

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

    Asura_Decal_Material();
};
