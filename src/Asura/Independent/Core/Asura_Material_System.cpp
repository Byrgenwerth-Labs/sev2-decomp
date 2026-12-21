#include "Core/Asura_Material_System.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Stream.h"
#include "Animation/Asura_TextureAnimation.h"

#define ASURA_MATERIAL_MAXTEXTURES 2
#define ASURA_MATERIAL_FIRSTID 1000
#define ASURA_MAX_NO_OF_MATERIALS 1500
#define ASURA_TEXTURE_NOT_LOADED 0
#define ASURA_MATERIAL_CONVERSION_ARRAY_INITIAL_SIZE 1024

// data: 0x01A487B4
Asura_Material *Asura_Material_System::s_pxMaterials = NULL;
// data: 0x01A487B8
Asura_Handle_List *Asura_Material_System::s_pxHandleList = NULL;
// data: 0x01A487BC
int *Asura_Material_System::s_piLoadGroups = NULL;
// data: 0x01A487C0
int *Asura_Material_System::s_piConversionArray = NULL;
// data: 0x01A487C4
int Asura_Material_System::s_iConversionArraySize = 0;










// match: 0x00CB4D20
void Asura_Material::Initialise()
{
    for (int i = 0; i < ASURA_MATERIAL_MAXTEXTURES; i++)
    {
        m_iTextureID[i] = -1;
        m_iNormalMapID[i] = -1;
        m_iSpecularMapID[i] = -1;
    }
    m_uMaterialFlags = 0;
    m_uProjectFlags = 0;
    m_uAnimHash = 0;
    m_uSpecularColour = 0xFFFFFFFF;
}






























// match: 0x00CB4DE0
void Asura_Material_System::Initialise()
{
    ASURA_ASSERT(!s_pxMaterials, "Already initialised");

    s_pxMaterials = new Asura_Material[ASURA_MAX_NO_OF_MATERIALS];
    ASURA_ASSERT(s_pxMaterials, "Failed to allocated materials");

    s_pxHandleList = new Asura_Handle_List(ASURA_MAX_NO_OF_MATERIALS);
    ASURA_ASSERT(s_pxHandleList, "");

    s_piLoadGroups = new int[ASURA_MAX_NO_OF_MATERIALS];
    ASURA_ASSERT(s_piLoadGroups, "");

    for (int i = 0; i < ASURA_MAX_NO_OF_MATERIALS; i++)
    {
        s_piLoadGroups[i] = ASURA_TEXTURE_NOT_LOADED;
    }

    delete[] s_piConversionArray;

    s_piConversionArray = new int[ASURA_MATERIAL_CONVERSION_ARRAY_INITIAL_SIZE];
    s_iConversionArraySize = ASURA_MATERIAL_CONVERSION_ARRAY_INITIAL_SIZE;
}
// match: 0x00CB5130
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Material_System::Shutdown() {
    delete[] s_pxMaterials;
    s_pxMaterials = NULL;
    delete s_pxHandleList;
    s_pxHandleList = NULL;
    delete[] s_piLoadGroups;
    s_piLoadGroups = NULL;
    delete[] s_piConversionArray;
    s_piConversionArray = NULL;
    s_iConversionArraySize = 0;
}



// match: 0x00CB5280
void Asura_Material_System::Reset()
{



    ASURA_ASSERT(s_pxHandleList, "");
    s_pxHandleList->Reset();
    for (int i = 0; i < ASURA_MAX_NO_OF_MATERIALS; i++)
    {
        s_piLoadGroups[i] = ASURA_TEXTURE_NOT_LOADED;
    }
}








// match: 0x00CB5370
void Asura_Material_System::Reset(int iGroup)
{
    if (iGroup == ASURA_TEXTURE_NOT_LOADED)
    {
        return;
    }


    ASURA_ASSERT(s_pxHandleList && s_pxMaterials, "");
    for (int i = 0; i < ASURA_MAX_NO_OF_MATERIALS; i++)
    {
        if (s_piLoadGroups[i] == iGroup)
        {
            DestroyMaterial(i + ASURA_MATERIAL_FIRSTID);
        }
    }
}
// match: 0x00CB5480
Asura_Material *Asura_Material_System::GetMaterial(int iMaterialID)
{
    if (iMaterialID == -1) return NULL;

    ASURA_ASSERTF(ASURA_MATERIAL_FIRSTID <= iMaterialID && iMaterialID < (ASURA_MAX_NO_OF_MATERIALS + ASURA_MATERIAL_FIRSTID), "Invalid material index: 0x%08X", iMaterialID);
    int iIndex = iMaterialID - ASURA_MATERIAL_FIRSTID;
    ASURA_ASSERTF(iIndex>=0 && iIndex<ASURA_MAX_NO_OF_MATERIALS, "Invalid material index: %i", iIndex);
    if (iIndex >= 0 && iIndex < ASURA_MAX_NO_OF_MATERIALS && s_piLoadGroups[iIndex] != ASURA_TEXTURE_NOT_LOADED)
    {
        return &s_pxMaterials[iIndex];
    }
    return NULL;
}




// match: 0x00CB5630
void Asura_Material_System::SetMaterial(int iMaterialID, const Asura_Material &xNewMat)
{
    Asura_Material *pxDestMat = GetMaterial(iMaterialID);
    if (pxDestMat == NULL) return;
    *pxDestMat = xNewMat;
}































// match: 0x00CB56A0
int Asura_Material_System::GetTextureID(int iMaterialID, int iTextureIndex)
{
    ASURA_ASSERT(iTextureIndex>=0 && iTextureIndex<ASURA_MATERIAL_MAXTEXTURES, "");
    if (iMaterialID == -1) return -1;
    Asura_Material *pxMaterial = GetMaterial(iMaterialID);
    return (pxMaterial != NULL) ? pxMaterial->m_iTextureID[iTextureIndex] : -1;
}


// match: 0x00CB57A0
int Asura_Material_System::GetNormalMapID(int iMaterialID, int iNormalMapIndex)
{
    ASURA_ASSERT(iNormalMapIndex>=0 && iNormalMapIndex<ASURA_MATERIAL_MAXTEXTURES, "");
    if (iMaterialID == -1) return -1;
    Asura_Material *pxMaterial = GetMaterial(iMaterialID);
    return (pxMaterial != NULL) ? pxMaterial->m_iNormalMapID[iNormalMapIndex] : -1;
}

// match: 0x00CB58A0
int Asura_Material_System::GetSpecularMapID(int iMaterialID, int iSpecularMapIndex)
{
    ASURA_ASSERT(iSpecularMapIndex>=0 && iSpecularMapIndex<ASURA_MATERIAL_MAXTEXTURES, "Invalid specular map index");
    if (iMaterialID == -1) return -1;
    Asura_Material *pxMaterial = GetMaterial(iMaterialID);
    return (pxMaterial != NULL) ? pxMaterial->m_iSpecularMapID[iSpecularMapIndex] : -1;
}




// match: 0x00CB59A0
int Asura_Material_System::CreateMaterial()
{
    ASURA_ASSERT(s_pxHandleList && s_pxMaterials, "");
    int iIndex;
    if (!s_pxHandleList->GetNewHandle(iIndex))
    {

        ASURA_ASSERTF(0, "Unable to create another material. %d materials used already", s_pxHandleList->GetNumberOfActiveHandles());
        return -1;
    }

    Asura_Material *pxMaterial = &s_pxMaterials[iIndex];

    ASURA_ASSERT(s_piLoadGroups[iIndex] == ASURA_TEXTURE_NOT_LOADED, "");
    s_piLoadGroups[iIndex] = Asura_Texture_Management::GetTextureResetGroup();
    pxMaterial->Initialise();
    return iIndex + ASURA_MATERIAL_FIRSTID;
}



// match: 0x00CB5BE0
int Asura_Material_System::CreateMaterial(int iOriginalIndex)
{
    ASURA_ASSERT(s_piConversionArray, "");
    ASURA_ASSERT(iOriginalIndex>=0 && iOriginalIndex<s_iConversionArraySize, "");
    int iMaterialID = CreateMaterial();
    s_piConversionArray[iOriginalIndex] = iMaterialID;
    return iMaterialID;
}


// match: 0x00CB5D10
void Asura_Material_System::DestroyMaterial(int iMaterialID)
{
    ASURA_ASSERT(s_pxHandleList && s_pxMaterials, "");
    int iIndex = iMaterialID - ASURA_MATERIAL_FIRSTID;
    ASURA_ASSERT(iIndex>=0 && iIndex<ASURA_MAX_NO_OF_MATERIALS, "Invalid material index");
    if (iIndex >= 0 && iIndex < ASURA_MAX_NO_OF_MATERIALS)
    {
        ASURA_ASSERT(s_piLoadGroups[iIndex] != ASURA_TEXTURE_NOT_LOADED, "Material destroyed twice?");
        s_pxHandleList->ReleaseHandle(iIndex);
        s_piLoadGroups[iIndex] = ASURA_TEXTURE_NOT_LOADED;
    }
}








// match: 0x00CB5EF0
void Asura_Material_System::NewConversionList(int iLength)
{
    ASURA_ASSERT(iLength >= 0, "Asura_Material_System: new Conversion List size should not be negative.");

    if (iLength > s_iConversionArraySize)
    {


        ASURA_ASSERTF(false, "Asura_Material_System: Conversion List size exceeds initial values. This will cause a memory allocation which will appear in the memory checkpoint report. Consider increasing the size of ASURA_MATERIAL_CONVERSION_ARRAY_INITIAL_SIZE to at least %d.", iLength);

        delete[] s_piConversionArray;
        s_iConversionArraySize = iLength;
        s_piConversionArray = new int[s_iConversionArraySize];
    }

    for (int i = 0; i < iLength; i++)
    {
        s_piConversionArray[i] = -1;
    }
}




// match: 0x00CB60D0
int Asura_Material_System::ConvertIndex(int iOriginalIndex)
{
    if (iOriginalIndex == -1) return -1;



    ASURA_ASSERT(s_piConversionArray, "");
    if (iOriginalIndex >= 0 && iOriginalIndex < s_iConversionArraySize)
    {
        return s_piConversionArray[iOriginalIndex];
    }
    ASURA_ASSERT(iOriginalIndex>=0 && iOriginalIndex<s_iConversionArraySize, "Invalid original index");
    return -1;
}



























// match: 0x00CB6220
int Asura_Material_System::GetMaterialIDForTexture(int iTextureID, bool bCreate)
{
    if (iTextureID == -1) return -1;

    ASURA_ASSERT(s_pxMaterials, "");
    for (int i = 0; i < ASURA_MAX_NO_OF_MATERIALS; i++)
    {
        if (s_piLoadGroups[i] != ASURA_TEXTURE_NOT_LOADED)
        {
            if (s_pxMaterials[i].m_iTextureID[0] == iTextureID)
            {
                return i + ASURA_MATERIAL_FIRSTID;
            }
        }
    }
    if (!bCreate) return -1;
    int iMaterialID = CreateMaterial();
    if (iMaterialID != -1)
    {
        Asura_Material *pxMaterial = GetMaterial(iMaterialID);
        pxMaterial->m_iTextureID[0] = iTextureID;
    }
    return iMaterialID;
}
// match: 0x00CB6370
bool Asura_Material_System::IsMaterialNormalMapped(int iMaterialID)
{
    return GetNormalMapID(iMaterialID, 0) != -1;
}
// match: 0x00CB63D0
bool Asura_Material_System::IsMaterialDualNormalMap(int iMaterialID)
{
    return GetNormalMapID(iMaterialID, 1) != -1;
}
// match: 0x00CB6430
bool Asura_Material_System::IsMaterialDualTexture(int iMaterialID)
{
    return GetTextureID(iMaterialID, 1) != -1;
}
// match: 0x00CB6490
bool Asura_Material_System::IsMaterialSpecularMapped(int iMaterialID)
{
    return (IsMaterialSpecularSoft(iMaterialID) || IsMaterialSpecularSharp(iMaterialID)) && (GetSpecularMapID(iMaterialID, 0) != -1);
}
// match: 0x00CB6690
bool Asura_Material_System::IsMaterialDualSpecularMap(int iMaterialID)
{
    return IsMaterialSpecularMapped(iMaterialID) && (GetSpecularMapID(iMaterialID, 1) != -1);
}
// match: 0x00CB6730
bool Asura_Material_System::GetTextureAnimationState(int iMaterialID, const Asura_TextureAnimationController *pxController, Asura_TextureAnimationOutput *pxOutput)
{
    Asura_Material *pxMaterial = GetMaterial(iMaterialID);
    if (pxMaterial == NULL) return false;
    if (pxMaterial->m_uAnimHash == 0) return false;
    return Asura_TextureAnimation_System::GetAnimationState(pxMaterial->m_uAnimHash, pxController, pxOutput);
}
// match: 0x00CB6820
unsigned int Asura_Material_System::GetAnimatedMaterialFlags(const Asura_Material *pxMaterial)
{
    return Asura_TextureAnimation_System::GetMaterialFlags(pxMaterial->m_uAnimHash, NULL, pxMaterial->m_uMaterialFlags);
}
// match: 0x00CB68E0
int Asura_Material_System::CompareMaterials(const int iMat1, const int iMat2)
{
    if (iMat1 == iMat2) return 0;

    if (IsMaterialAlphaDecal(iMat1) && !IsMaterialAlphaDecal(iMat2)) return 1;
    if (!IsMaterialAlphaDecal(iMat1) && IsMaterialAlphaDecal(iMat2)) return -1;

    if (IsMaterialPS2AdditiveAlpha(iMat1) && !IsMaterialPS2AdditiveAlpha(iMat2)) return 1;
    if (!IsMaterialPS2AdditiveAlpha(iMat1) && IsMaterialPS2AdditiveAlpha(iMat2)) return -1;

    if (IsMaterialTransparent(iMat1) && !IsMaterialTransparent(iMat2)) return 1;
    if (!IsMaterialTransparent(iMat1) && IsMaterialTransparent(iMat2)) return -1;

    {
        const int iTexture1 = GetTextureID(iMat1, 0);
        const int iTexture2 = GetTextureID(iMat2, 0);
        if (iTexture1 < iTexture2) return 1;
        if (iTexture1 > iTexture2) return -1;
    }

    {
        const int iTexture1 = GetTextureID(iMat1, 1);
        const int iTexture2 = GetTextureID(iMat2, 1);
        if (iTexture1 < iTexture2) return 1;
        if (iTexture1 > iTexture2) return -1;
    }

    if (iMat1 < iMat2) return 1;
    if (iMat1 > iMat2) return -1;
    return 0;
}
// match: 0x00CB6D00
void Asura_Material_System::WriteResetGroupReport(unsigned int uGroup, Asura_Stream &xLog)
{
    const unsigned int uLOGBUFFERSIZE = 96;
    char szLogBuffer[uLOGBUFFERSIZE];
    unsigned int uCount = 0;
    for (unsigned int u = 0; u < ASURA_MAX_NO_OF_MATERIALS; u++)
    {
        if (s_piLoadGroups[u] == (int)uGroup)
        {
            uCount++;
        }
    }
    if (uCount == 0)
    {
        xLog << "Material:\t\t\tNone\n";
    }
    else
    {
        Asura_PrintfToBfr(szLogBuffer, "Material:\t\t\t%d Materials\n", uLOGBUFFERSIZE, true, uCount);
        xLog << szLogBuffer;
    }
}
