#pragma once

#include "Core/Asura_String.h"

class Asura_Decal_Template;
class Asura_Decal_Material;
class Asura_Decal_CreationParams;

enum ASURA_DECALMANAGER_DECAL_FLAGS {
    ASURA_DECALMANAGER_FLAG_UFLIP = 1,
    ASURA_DECALMANAGER_FLAG_VFLIP = 2
};













class Asura_DecalManager_Decal {
public:
    // match: 0x00C20AC0
    Asura_DecalManager_Decal()
    {

        m_iDecalTemplate = 0;
        m_fU = 0.0f;
        m_fV = 0.0f;
        m_fDeltaU = 1.0f;
        m_fDeltaV = 1.0f;
        m_fWidth = 0.25f;
        m_fHeight = 0.25f;
        m_iFlags = 0;
    }

    int m_iDecalTemplate;
    float m_fU;
    float m_fV;
    float m_fDeltaU;
    float m_fDeltaV;
    float m_fWidth;
    float m_fHeight;
    int m_iFlags;
};















struct Asura_DecalManager_DecalSet {
    friend class Asura_Decal_Manager;
    friend class Asura_Chunk_Decals;

    // match: 0x00C20B90
    Asura_DecalManager_DecalSet()
    {

        m_uMtlNameHash = 0;
        m_uSetNameHash = 0;
        m_iNumDecals = 0;
        m_pxDecals = NULL;
        m_bRandomOrientation = true;
    }
    // match: 0x00C20F50
    ~Asura_DecalManager_DecalSet()
    {
        DestroyDecals();
    }

    void operator=(Asura_DecalManager_DecalSet &);
    void ChangeNumDecalTypes(int);
    unsigned int GetDecalTemplateID(int) const;
    float CalculateRotation(const float) const;

















    // match: 0x01562680
    unsigned int GetNumDecals() const { return m_iNumDecals; }
    // match: 0x015626C0
    const char *GetName() const { return m_xSetName.GetString(); }
private:
    Asura_String m_xSetName;
    unsigned int m_uSetNameHash;
    unsigned int m_uMtlNameHash;
    int m_iNumDecals;
    bool m_bRandomOrientation;
    Asura_DecalManager_Decal *m_pxDecals;
    int m_iFirstAsuraDecalTemplate;
    int m_iAsuraDecalMaterial;




    // match: 0x00C20FB0
    void DestroyDecals()
    {
        if (m_pxDecals) {

            delete[] m_pxDecals;
        }

        m_pxDecals = NULL;
    }
};

struct Asura_DecalManager_Material {
    // match: 0x00C20C20
    Asura_DecalManager_Material()
    {

        m_uMtlNameHash = 0;

        m_uMaterialResponseHash = 0;

        m_iMaxDecals = 64;
        m_bApplyToSingleMaterial = false;
        m_bEnableFades = true;
        m_fFadeInLength = 0.2f;
        m_fFadeOutLength = 5.0f;
        m_fLifeTime = 30.0f;

        m_bStaticDecalBackFaceCull = true;
        m_bStaticDecalBackFaceProject = true;
        m_bExportAsStaticDecal = true;

        m_fUScrollSpeed = 0.0f;
        m_fVScrollSpeed = 0.0f;
        m_fUScrollRange = 0.0f;
        m_fVScrollRange = 0.0f;
    }

    void operator=(Asura_DecalManager_Material &);

    Asura_String m_xMtlName;
    unsigned int m_uMtlNameHash;
    unsigned int m_uMaterialResponseHash;
    int m_iMaxDecals;
    bool m_bApplyToSingleMaterial;
    bool m_bEnableFades;
    float m_fFadeInLength;
    float m_fFadeOutLength;
    float m_fLifeTime;
    bool m_bStaticDecalBackFaceCull;
    bool m_bStaticDecalBackFaceProject;
    bool m_bExportAsStaticDecal;
    float m_fUScrollSpeed;
    float m_fVScrollSpeed;
    float m_fUScrollRange;
    float m_fVScrollRange;
};




































class Asura_Decal_Manager {
    friend class Asura_Chunk_Decals;

public:
    Asura_Decal_Manager();
    ~Asura_Decal_Manager();

    static void Initialise();
    static void Shutdown();
    static void Reset();
    static const Asura_Decal_Template *GetDecalTemplate(unsigned int);
    static const Asura_Decal_Material *GetDecalMaterial(unsigned int);
    static Asura_DecalManager_DecalSet *GetDecalSet(unsigned int);
    static Asura_DecalManager_Material *GetMaterial(unsigned int);
    static int GetMaterialIndex(unsigned int);
    static int GetDecalSetIndex(unsigned int);
    static int GetRandomDecalFromSet(unsigned int);



    // match: 0x013C76B0
    static int GetNumDecalMaterials() { return s_iNumMaterials; }
    // match: 0x013C76F0
    static int GetNumDecalSets() { return s_iNumSets; }
    // match: 0x00C20D50
    static Asura_DecalManager_DecalSet *GetDecalSetByIndex(int iIndex) { return &s_pxSets[iIndex]; }
    // match: 0x00C20D90
    static Asura_DecalManager_Material *GetDecalMaterialByIndex(int iIndex) { return &s_pxMaterials[iIndex]; }

    static void AddDecal(const Asura_Decal_CreationParams &);
    static int GetTextureUsage(unsigned int);
    static void RebuildTemplates(bool);
    static void PostLoadInitialise();

private:
    static Asura_Decal_Template *s_pxDecalTemplates;
    static Asura_Decal_Material *s_pxDecalMaterials;
    static int s_iNumDecalTemplates;
    static int s_iNumDecalMaterials;
    static Asura_DecalManager_Material *s_pxMaterials;
    static Asura_DecalManager_DecalSet *s_pxSets;
    static int s_iNumMaterials;
    static int s_iNumSets;
};
