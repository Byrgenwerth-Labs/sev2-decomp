#include "Decals/Asura_Decal_Manager.h"
#include "Decals/Asura_Decal_Template.h"
#include "Decals/Asura_Decal_System.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"















// data: 0x01E5CD24
Asura_Decal_Template *Asura_Decal_Manager::s_pxDecalTemplates;
// data: 0x01E5CD28
Asura_Decal_Material *Asura_Decal_Manager::s_pxDecalMaterials;
// data: 0x01E5CD2C
int Asura_Decal_Manager::s_iNumDecalTemplates;
// data: 0x01E5CD30
int Asura_Decal_Manager::s_iNumDecalMaterials;

// data: 0x01E5CD34
Asura_DecalManager_Material *Asura_Decal_Manager::s_pxMaterials;
// data: 0x01E5CD38
Asura_DecalManager_DecalSet *Asura_Decal_Manager::s_pxSets;
// data: 0x01E5CD3C
int Asura_Decal_Manager::s_iNumMaterials;
// data: 0x01E5CD40
int Asura_Decal_Manager::s_iNumSets;










// match: 0x013C6CD0
void Asura_Decal_Manager::Initialise()
{




}

// match: 0x013C6D00
void Asura_Decal_Manager::Shutdown()
{
    if (s_pxDecalMaterials) {

        delete[] s_pxDecalMaterials;
        s_pxDecalMaterials = NULL;
        s_iNumDecalMaterials = 0;
    }

    if (s_pxDecalTemplates) {

        delete[] s_pxDecalTemplates;
        s_pxDecalTemplates = NULL;
        s_iNumDecalTemplates = 0;
    }

    if (s_pxSets) {

        delete[] s_pxSets;
        s_pxSets = NULL;
        s_iNumSets = 0;
    }

    if (s_pxMaterials) {

        delete[] s_pxMaterials;
        s_pxMaterials = NULL;
        s_iNumMaterials = 0;
    }
}


// match: 0x013C6EB0
void Asura_Decal_Manager::Reset()
{




}




// match: 0x013C6EE0
void Asura_Decal_Manager::RebuildTemplates(bool bResetDecalSystem)
{
    if (s_pxDecalMaterials) {

        delete[] s_pxDecalMaterials;
        s_pxDecalMaterials = NULL;
        s_iNumDecalMaterials = 0;
    }

    if (s_pxDecalTemplates) {

        delete[] s_pxDecalTemplates;
        s_pxDecalTemplates = NULL;
        s_iNumDecalTemplates = 0;
    }



    s_iNumDecalMaterials = GetNumDecalMaterials() + 1;

    s_pxDecalMaterials = new Asura_Decal_Material[s_iNumDecalMaterials];

    Asura_Mem::Set(s_pxDecalMaterials, 0, s_iNumDecalMaterials * sizeof(Asura_Decal_Material));
    s_pxDecalMaterials[0].m_iMaxDecals = 1;
    s_pxDecalMaterials[0].m_fFadeInTime = 0.001f;
    s_pxDecalMaterials[0].m_fFadeOutTime = 0.001f;

    for (int i = 0; i < GetNumDecalMaterials(); ++i) {

        Asura_DecalManager_Material *pxSrcMtl = GetDecalMaterialByIndex(i);
        Asura_Decal_Material *pxMtl = &s_pxDecalMaterials[i + 1];

        pxMtl->m_fDecalStayTime = pxSrcMtl->m_fLifeTime;
        pxMtl->m_fFadeInTime = pxSrcMtl->m_fFadeInLength;
        pxMtl->m_fFadeOutTime = pxSrcMtl->m_fFadeOutLength;
        pxMtl->m_iMaxDecals = pxSrcMtl->m_iMaxDecals;

        pxMtl->m_fUScrollRange = pxSrcMtl->m_fUScrollRange;
        pxMtl->m_fVScrollRange = pxSrcMtl->m_fVScrollRange;
        pxMtl->m_fUScrollSpeed = pxSrcMtl->m_fUScrollSpeed;
        pxMtl->m_fVScrollSpeed = pxSrcMtl->m_fVScrollSpeed;

        if (!pxSrcMtl->m_bEnableFades) {

            pxMtl->m_fDecalStayTime = -1.0f;
        }



        if (pxMtl->m_fFadeInTime <= 0.0f) { pxMtl->m_fFadeInTime = 0.001f; }
        if (pxMtl->m_fFadeOutTime <= 0.0f) { pxMtl->m_fFadeOutTime = 0.001f; }





        pxMtl->m_uMaterialResponseHash = pxSrcMtl->m_uMaterialResponseHash;

    }



    int iCount = 0;
    for (int i = 0; i < GetNumDecalSets(); ++i) {

        iCount += GetDecalSetByIndex(i)->m_iNumDecals;
    }

    s_iNumDecalTemplates = iCount + 1;
    s_pxDecalTemplates = new Asura_Decal_Template[s_iNumDecalTemplates];

    Asura_Mem::Set(s_pxDecalTemplates, 0, s_iNumDecalTemplates * sizeof(Asura_Decal_Template));

    s_pxDecalTemplates[0].m_iDecalMaterialIndex = -1;
    s_pxDecalTemplates[0].m_uFlags = ASURA_DECAL_LIGHTONCREATION;

    iCount = 0;
    for (int i = 0; i < GetNumDecalSets(); ++i) {

        Asura_DecalManager_DecalSet *pxSet = GetDecalSetByIndex(i);

        pxSet->m_iFirstAsuraDecalTemplate = iCount + 1;
        pxSet->m_iAsuraDecalMaterial = GetMaterialIndex(pxSet->m_uMtlNameHash) + 1;

        for (int j = 0; j < pxSet->m_iNumDecals; ++j) {

            Asura_Decal_Template *pxTmp = &s_pxDecalTemplates[iCount + 1];
            const Asura_DecalManager_Decal *pxSrcTmp = &pxSet->m_pxDecals[j];

            pxTmp->m_fWidth = pxSrcTmp->m_fWidth;
            pxTmp->m_fHeight = pxSrcTmp->m_fHeight;
            pxTmp->m_fDepth = (pxTmp->m_fWidth + pxTmp->m_fHeight) * 0.5f;


            pxTmp->m_fU = pxSrcTmp->m_fU;
            pxTmp->m_fV = pxSrcTmp->m_fV + pxSrcTmp->m_fDeltaV;
            pxTmp->m_fDeltaU = pxSrcTmp->m_fDeltaU;
            pxTmp->m_fDeltaV = -pxSrcTmp->m_fDeltaV;

            if (pxSrcTmp->m_iFlags & ASURA_DECALMANAGER_FLAG_UFLIP) {

                pxTmp->m_fU += pxSrcTmp->m_fDeltaU;
                pxTmp->m_fDeltaU = -pxTmp->m_fDeltaU;
            }

            if (pxSrcTmp->m_iFlags & ASURA_DECALMANAGER_FLAG_VFLIP) {

                pxTmp->m_fV += pxSrcTmp->m_fDeltaV;
                pxTmp->m_fDeltaV = -pxTmp->m_fDeltaV;
            }

            pxTmp->m_uFlags = ASURA_DECAL_NOFLAGS;
            const int iMaterialIndex = GetMaterialIndex(pxSet->m_uMtlNameHash);
            const Asura_DecalManager_Material *pxMaterial = (iMaterialIndex < GetNumDecalMaterials() && iMaterialIndex >= 0) ? GetDecalMaterialByIndex(iMaterialIndex) : NULL;

            pxTmp->m_iDecalMaterialIndex = pxSet->m_iAsuraDecalMaterial;
            pxTmp->m_uFlags |= ASURA_DECAL_LIGHTONCREATION;

            if (pxMaterial && pxMaterial->m_bApplyToSingleMaterial) {

                pxTmp->m_uFlags |= ASURA_DECAL_APPLYTOSINGLEMATERIAL;
            }

            ++iCount;
        }
    }

    if (bResetDecalSystem) {



        Asura_Decal_System::Reset();
    }
}



// match: 0x013C7730
void Asura_Decal_Manager::PostLoadInitialise()
{
    for (int i = 0; i < GetNumDecalMaterials(); ++i) {

        Asura_DecalManager_Material *pxSrcMtl = GetDecalMaterialByIndex(i);
        Asura_Decal_Material *pxMtl = &s_pxDecalMaterials[i + 1];

        pxMtl->m_uMaterialResponseHash = pxSrcMtl->m_uMaterialResponseHash;
    }
}

// match: 0x013C77D0
Asura_DecalManager_DecalSet *Asura_Decal_Manager::GetDecalSet(unsigned int uNameHash)
{
    for (int i = 0; i < s_iNumSets; ++i) {

        if (s_pxSets[i].m_uSetNameHash == uNameHash) {

            return &s_pxSets[i];
        }
    }
    return NULL;
}

// match: 0x013C7860
Asura_DecalManager_Material *Asura_Decal_Manager::GetMaterial(unsigned int uNameHash)
{
    for (int i = 0; i < s_iNumMaterials; ++i) {

        if (s_pxMaterials[i].m_uMtlNameHash == uNameHash) {

            return &s_pxMaterials[i];
        }
    }
    return NULL;
}
// match: 0x013C78F0
int Asura_Decal_Manager::GetMaterialIndex(unsigned int uNameHash)
{
    for (int i = 0; i < s_iNumMaterials; ++i) {

        if (s_pxMaterials[i].m_uMtlNameHash == uNameHash) {

            return i;
        }
    }
    return -1;
}
// match: 0x013C7970
int Asura_Decal_Manager::GetDecalSetIndex(unsigned int uNameHash)
{
    for (int i = 0; i < s_iNumSets; ++i) {

        if (s_pxSets[i].m_uSetNameHash == uNameHash) {

            return i;
        }
    }
    return -1;
}

// match: 0x013C79F0
int Asura_Decal_Manager::GetRandomDecalFromSet(unsigned int uNameHash)
{
    Asura_DecalManager_DecalSet *pxSet = GetDecalSet(uNameHash);

    if (pxSet) {

        return Asura_Random::GetInt(0, pxSet->m_iNumDecals - 1) + pxSet->m_iFirstAsuraDecalTemplate;

    } else {

        return 0;
    }
}











































































































































































































// match: 0x013C7A70
float Asura_DecalManager_DecalSet::CalculateRotation(const float fRotation) const
{
    if (m_bRandomOrientation) {

        return Asura_Random::GetFloat(0.0f, 6.284f);

    } else {

        return fRotation;
    }
}
// match: 0x013C7AF0
unsigned int Asura_DecalManager_DecalSet::GetDecalTemplateID(int iDecalIndex) const
{
    int iTemplateIndex = m_iFirstAsuraDecalTemplate;

    if (iDecalIndex < 0 || iDecalIndex >= m_iNumDecals) {

        iDecalIndex = Asura_Random::GetInt(0, m_iNumDecals - 1);
    }

    return iTemplateIndex + iDecalIndex;
}



// match: 0x013C7B80
const Asura_Decal_Template *Asura_Decal_Manager::GetDecalTemplate(unsigned int uDecalTemplateID)
{
    ASURA_ASSERT(uDecalTemplateID < (uint32)s_iNumDecalTemplates, "Invalid decal ID");

    if (uDecalTemplateID < (uint32)s_iNumDecalTemplates) {

        return &s_pxDecalTemplates[uDecalTemplateID];

    } else {

        return &s_pxDecalTemplates[0];
    }
}
// match: 0x013C7C50
const Asura_Decal_Material *Asura_Decal_Manager::GetDecalMaterial(unsigned int uDecalMaterialID)
{
    ASURA_ASSERT(uDecalMaterialID < (uint32)s_iNumDecalMaterials, "Invalid decal material ID");

    if (uDecalMaterialID < (uint32)s_iNumDecalMaterials) {

        return &s_pxDecalMaterials[uDecalMaterialID];

    } else {

        return &s_pxDecalMaterials[0];
    }
}
// match: 0x013C7D20
void Asura_Decal_Manager::AddDecal(const Asura_Decal_CreationParams &xParams)
{

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

        ASURA_CPU_PROFILE_START(16, "SpecialFX - Decals");

    } else {


        ASURA_CPU_PROFILE_START(2, "SpecialFX");
    }


    Asura_Decal_System::AddDecal(xParams, true);


    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

        Asura_CPUProfile_Renderer::StopProfile(16);

    } else {


        Asura_CPUProfile_Renderer::StopProfile(2);
    }
}
