#include "Decals/Asura_Decal_System.h"
#include "Decals/Asura_Decal_Template.h"
#include "Decals/Asura_Decal_Manager.h"
#include "Core/Asura_BitPacker.h"
#include "Core/Maths/Asura_CompressedFloat.h"
#include "Core/Asura_Timers.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_EnvironmentCache.h"
#include "Light/Asura_GI_Solution.h"
#include "Rendering/Asura_Render.h"
#include "Interface/Asura_CommandConsole.h"

struct DecalDebugInstance
{
    struct Face
    {
        Asura_AVector3 m_xV0;
        Asura_AVector3 m_xV1;
        Asura_AVector3 m_xV2;
        Asura_AVector3 m_xClippedVerts[13];
        Asura_Vector_2 m_xClippedVertUVs[13];
        unsigned int m_uNumClippedVerts;
    };

    Asura_Bounding_Box m_xBB;
    Asura_Decal_CreationParams m_xCreationParams;
    float m_fCreationTime;
    DecalDebugInstance *m_pxNext;
    Face *m_pxFaces;
    unsigned int m_uNumFaces;
    bool m_bUseWrappedProjection;

    DecalDebugInstance(const Asura_Decal_CreationParams &xParams, bool bUseWrappedProjection);
    ~DecalDebugInstance();
};

// data: 0x01A30EFC
static bool dvs_bRenderBB = true;
// data: 0x01A30EFD
static bool dvs_bRenderClipBox = true;
// data: 0x01A30EFE
static bool dvs_bRenderClippedPolys = true;
// data: 0x01A30EFF
static bool dvs_bRenderAxis = true;
// data: 0x01A30F00
static float dvs_fNormalDotThreshold = 0.25f;

// data: 0x01E5CD4C
static DecalDebugInstance *g_pxDebugDecals = NULL;
// data: 0x01E5CD50
Asura_Decal_Handler *Asura_Decal_System::s_pxHandler = NULL;
// data: 0x01E5CD54
static bool g_bRenderDebugInfoCalled = false;
// data: 0x01E5CD55
static bool dvs_bRenderDebugInfo = false;
// data: 0x01E5CD56
static bool dvs_bReAddLastDecal = false;
// data: 0x01E5CD57
static bool dvs_bRenderRejectedPolys = false;
// data: 0x01E5CD58
static bool dvs_bRenderNonClippedPolys = false;
// data: 0x01E5CD64
Asura_Vector_3 Asura_Decal_System::s_xCurrentDecalNormal;























// match: 0x013CC0A0
DecalDebugInstance::DecalDebugInstance(const Asura_Decal_CreationParams &xParams, bool bUseWrappedProjection)
    : m_xCreationParams(xParams)
{
    m_pxFaces = NULL;
    m_uNumFaces = 0;
    m_bUseWrappedProjection = bUseWrappedProjection;
}
// match: 0x013CA260
DecalDebugInstance::~DecalDebugInstance()
{
    delete[] m_pxFaces;
}



































// match: 0x013C7DF0
Asura_Decal_Properties_Base::Asura_Decal_Properties_Base(const float fScale, const float fRotation, const unsigned int uMatchingMaterialID)
{
    m_fScale = fScale;
    m_fRotation = fRotation;
    m_uMatchingMaterialID = uMatchingMaterialID;
}









// match: 0x013C7E60
Asura_Decal_Properties_Base::Asura_Decal_Properties_Base(const Asura_Decal_Properties_Base &xOther)
{
    m_fScale = xOther.m_fScale;
    m_fRotation = xOther.m_fRotation;
    m_uMatchingMaterialID = xOther.m_uMatchingMaterialID;
}






// match: 0x013C7ED0
Asura_Decal_Properties_Base &Asura_Decal_Properties_Base::operator=(const Asura_Decal_Properties_Base &xOther)
{
    m_fScale = xOther.m_fScale;
    m_fRotation = xOther.m_fRotation;
    m_uMatchingMaterialID = xOther.m_uMatchingMaterialID;
    return *this;
}

















// match: 0x013C7F40
void Asura_Decal_Properties_Base::Pack(Asura_BitPacker &xPacker) const
{

    if (m_fScale >= 0.99f && m_fScale <= 1.01f)

    {
        xPacker.PackBool(false);
    }
    else

    {
        xPacker.PackBool(true);
        Asura_CompressedFloat xFloat(0.0f, 10.0f, 8);
        xFloat.FromFloat(m_fScale, true);
        xFloat.Pack(xPacker);
    }


    const float fRotation = Asura_Maths::RadiansToZeroMinimumRange(m_fRotation);
    if (fRotation == 0.0f)

    {
        xPacker.PackBool(false);
    }
    else

    {
        xPacker.PackBool(true);
        Asura_CompressedFloat xFloat(0.0f, Asura_Maths::Deg360, 8);
        xFloat.FromFloat(fRotation, true);
        xFloat.Pack(xPacker);
    }
}









// match: 0x013C82B0
void Asura_Decal_Properties_Base::Unpack(Asura_BitUnpacker &xUnpacker)
{

    const bool bSentScale = xUnpacker.UnpackBool();
    if (!bSentScale)
    {
        m_fScale = 1.0f;
    }
    else
    {
        Asura_CompressedFloat xFloat(0.0f, 10.0f, 8);
        xFloat.Unpack(xUnpacker);
        xFloat.ToFloat(m_fScale);
    }


    const bool bSentRotation = xUnpacker.UnpackBool();
    if (!bSentRotation)
    {
        m_fRotation = 0.0f;
    }
    else
    {
        Asura_CompressedFloat xFloat(0.0f, Asura_Maths::Deg360, 8);
        xFloat.Unpack(xUnpacker);
        xFloat.ToFloat(m_fRotation);
    }
}

























// match: 0x013C8430
Asura_DecalSet_Properties::Asura_DecalSet_Properties(const unsigned int uDecalSetHash, const int iDecalIndex, const float fScale, const float fRotation, const unsigned int uMatchingMaterialID)
    : PARENT(fScale, fRotation, uMatchingMaterialID), m_uDecalSetHash(uDecalSetHash), m_iDecalIndex(iDecalIndex)
{
    const Asura_DecalManager_DecalSet *pxDecalSet = Asura_Decal_Manager::GetDecalSet(uDecalSetHash);

    if (pxDecalSet)

    {
        m_fRotation = pxDecalSet->CalculateRotation(fRotation);
    }
}











// match: 0x013C84F0
Asura_DecalSet_Properties::Asura_DecalSet_Properties(const Asura_DecalSet_Properties &xOther)
    : PARENT(xOther), m_uDecalSetHash(xOther.m_uDecalSetHash), m_iDecalIndex(xOther.m_iDecalIndex)
{
}









// match: 0x013C8570
Asura_DecalSet_Properties &Asura_DecalSet_Properties::operator=(const Asura_DecalSet_Properties &xOther)
{
    PARENT::operator=(xOther);
    m_uDecalSetHash = xOther.m_uDecalSetHash;
    m_iDecalIndex = xOther.m_iDecalIndex;
    return *this;
}














// match: 0x013C85F0
void Asura_DecalSet_Properties::Pack(Asura_BitPacker &xPacker) const
{

    xPacker.Pack(m_uDecalSetHash, 32);


    xPacker.Pack(m_iDecalIndex, 7);


    PARENT::Pack(xPacker);
}









// match: 0x013C8670
void Asura_DecalSet_Properties::Unpack(Asura_BitUnpacker &xUnpacker)
{

    m_uDecalSetHash = xUnpacker.Unpack(32);


    m_iDecalIndex = xUnpacker.Unpack(7);


    PARENT::Unpack(xUnpacker);
}























// match: 0x013C86F0
Asura_DecalTemplateID_Properties::Asura_DecalTemplateID_Properties(const unsigned int uDecalTemplateID, const float fScale, const float fRotation, const unsigned int uMatchingMaterialID)
    : PARENT(fScale, fRotation, uMatchingMaterialID), m_uDecalTemplateID(uDecalTemplateID)
{
}










// match: 0x013C8770
Asura_DecalTemplateID_Properties::Asura_DecalTemplateID_Properties(const Asura_DecalTemplateID_Properties &xOther)
    : PARENT(xOther), m_uDecalTemplateID(xOther.m_uDecalTemplateID)
{
}









// match: 0x013C87E0
Asura_DecalTemplateID_Properties &Asura_DecalTemplateID_Properties::operator=(const Asura_DecalTemplateID_Properties &xOther)
{
    PARENT::operator=(xOther);
    m_uDecalTemplateID = xOther.m_uDecalTemplateID;
    return *this;
}











// match: 0x013C8850
void Asura_DecalTemplateID_Properties::Pack(Asura_BitPacker &xPacker) const
{

    xPacker.Pack(m_uDecalTemplateID, 32);


    PARENT::Pack(xPacker);
}









// match: 0x013C88C0
void Asura_DecalTemplateID_Properties::Unpack(Asura_BitUnpacker &xUnpacker)
{

    m_uDecalTemplateID = xUnpacker.Unpack(32);


    PARENT::Unpack(xUnpacker);
}





















// match: 0x013C8930
Asura_DecalTemplate_Properties::Asura_DecalTemplate_Properties(const Asura_Decal_Template &xDecalTemplate, const float fScale, const float fRotation, const unsigned int uMatchingMaterialID)
    : PARENT(fScale, fRotation, uMatchingMaterialID), m_xDecalTemplate(xDecalTemplate)
{
}










// match: 0x013C89B0
Asura_DecalTemplate_Properties::Asura_DecalTemplate_Properties(const Asura_DecalTemplate_Properties &xOther)
    : PARENT(xOther), m_xDecalTemplate(xOther.m_xDecalTemplate)
{
}
















// match: 0x013C8A20
const Asura_Decal_Template *Asura_Decal_CreationParams::InitialiseDecalTemplate(const Asura_DecalTemplateID_Properties &xProperties)
{
    const unsigned int uDecalTemplateID = xProperties.GetDecalTemplateID();

    m_pxDecalTemplate = Asura_Decal_System::GetDecalTemplate(uDecalTemplateID);

    ASURA_ASSERT((m_pxDecalTemplate != NULL), "null decal template");
    return m_pxDecalTemplate;
}









// match: 0x013C8B80
const Asura_Decal_Template *Asura_Decal_CreationParams::InitialiseDecalTemplate(const Asura_DecalTemplate_Properties &xProperties)
{
    const Asura_Decal_Template &xTemplate = xProperties.GetDecalTemplate();

    m_pxDecalTemplate = &xTemplate;
    return m_pxDecalTemplate;
}











// match: 0x013C8C30
const Asura_Decal_Template *Asura_Decal_CreationParams::InitialiseDecalTemplate(const Asura_DecalSet_Properties &xProperties)
{
    const unsigned int uDecalSetHash = xProperties.GetDecalSetHash();
    const Asura_DecalManager_DecalSet *pxDecalSet = Asura_Decal_Manager::GetDecalSet(uDecalSetHash);

    if (!pxDecalSet)
    {
        ASURA_ASSERT(false, "Failed to find decal-set");
        return NULL;
    }
    else
    {
        const int iDecalIndex = xProperties.GetDecalIndex();
        const unsigned int uDecalTemplateID = pxDecalSet->GetDecalTemplateID(iDecalIndex);

        m_pxDecalTemplate = Asura_Decal_System::GetDecalTemplate(uDecalTemplateID);

        ASURA_ASSERT((m_pxDecalTemplate != NULL), "null decal template");

        return m_pxDecalTemplate;
    }
}













// match: 0x013C8DF0
void Asura_Decal_CreationParams::UpdateOrientation(const Asura_Decal_Template &xDecalTemplate, const Asura_Decal_Properties_Base &xProperties, const Asura_Vector_3 &xZDirection)
{
    const float fRotation = xProperties.GetRotation();


    const float fNewRotation = !(xDecalTemplate.m_uFlags & 2) ? (fRotation / 2.0f) : (Asura_Random::GetFloat() * Pi);



    if (fNewRotation != 0.0f)
    {
        const float fSine = Asura_Maths::Sine(fNewRotation);
        const float fCosine = Asura_Maths::Cosine(fNewRotation);
        Asura_Quat xQuat(xZDirection.x * fSine, xZDirection.y * fSine, xZDirection.z * fSine, fCosine);
        Asura_Matrix_3x3 xRotation;

        xQuat.ToMatrix(xRotation);
        m_xOrientation = xRotation * m_xOrientation;
    }
}











// match: 0x013C90D0
bool Asura_Decal_CreationParams::InitialiseOrientation(const Asura_Decal_Template &xDecalTemplate, const Asura_Vector_3 &xSurfaceNormal, const Asura_Decal_Properties_Base &xProperties)
{
    Asura_Maths::OrientationFromDirection(m_xOrientation, xSurfaceNormal);
    UpdateOrientation(xDecalTemplate, xProperties, xSurfaceNormal);
    return true;
}












// match: 0x013C9150
bool Asura_Decal_CreationParams::InitialiseOrientation(const Asura_Decal_Template &xDecalTemplate, const Asura_Vector_3 &xSurfaceNormal, const Asura_Vector_3 &xDecalTopDirection, const Asura_Decal_Properties_Base &xProperties)
{

    Asura_Vector_3 xZDir(xSurfaceNormal);
    if (xZDir.Normalise() == 0.0f)
    {
        ASURA_ASSERT(0, "Null surface normal vector");
        return false;
    }
    else
    {
        Asura_Vector_3 xXDir = xDecalTopDirection ^ xZDir;
        if (xXDir.Normalise() == 0.0f)



        {
            ASURA_ASSERT(0, "Surface normal parallel to top direction");
            return false;
        }
        else
        {
            Asura_Vector_3 xYDir = xZDir ^ xXDir;



            m_xOrientation = Asura_Matrix_3x3(xXDir.x, xYDir.x, xZDir.x, xXDir.y, xYDir.y, xZDir.y, xXDir.z, xYDir.z, xZDir.z);
            UpdateOrientation(xDecalTemplate, xProperties, xZDir);
            return true;
        }
    }
}













// match: 0x013C9470
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xSurfaceNormal, const Asura_DecalTemplateID_Properties &xProperties)
    : m_xPosition(xPosition)
{
    m_fScale = xProperties.GetScale();
    m_uMatchingMaterialID = xProperties.GetMatchingMaterialID();
    const Asura_Decal_Template *pxDecalTemplate = InitialiseDecalTemplate(xProperties);
    if (!pxDecalTemplate || !InitialiseOrientation(*pxDecalTemplate, xSurfaceNormal, xProperties))
    {
        SetDataAsInvalid();
    }
}














// match: 0x013C9610
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xSurfaceNormal, const Asura_Vector_3 &xDecalTopDirection, const Asura_DecalTemplateID_Properties &xProperties)
    : m_xPosition(xPosition)
{
    m_fScale = xProperties.GetScale();
    m_uMatchingMaterialID = xProperties.GetMatchingMaterialID();
    const Asura_Decal_Template *pxDecalTemplate = InitialiseDecalTemplate(xProperties);
    if (!pxDecalTemplate || !InitialiseOrientation(*pxDecalTemplate, xSurfaceNormal, xDecalTopDirection, xProperties))
    {
        SetDataAsInvalid();
    }
}

















// match: 0x013C96F0
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_DecalTemplateID_Properties &xProperties)
    : m_xPosition(xPosition), m_xOrientation(xOrientation)
{
    m_fScale = xProperties.GetScale();
    m_uMatchingMaterialID = xProperties.GetMatchingMaterialID();
    const Asura_Decal_Template *pxDecalTemplate = InitialiseDecalTemplate(xProperties);
    if (!pxDecalTemplate)
    {
        SetDataAsInvalid();
    }
}












// match: 0x013C97B0
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xSurfaceNormal, const Asura_DecalTemplate_Properties &xProperties)
    : m_xPosition(xPosition)
{
    m_fScale = xProperties.GetScale();
    m_uMatchingMaterialID = xProperties.GetMatchingMaterialID();
    const Asura_Decal_Template *pxDecalTemplate = InitialiseDecalTemplate(xProperties);
    if (!pxDecalTemplate || !InitialiseOrientation(*pxDecalTemplate, xSurfaceNormal, xProperties))
    {
        SetDataAsInvalid();
    }
}














// match: 0x013C9890
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xSurfaceNormal, const Asura_Vector_3 &xDecalTopDirection, const Asura_DecalTemplate_Properties &xProperties)
    : m_xPosition(xPosition)
{
    m_fScale = xProperties.GetScale();
    m_uMatchingMaterialID = xProperties.GetMatchingMaterialID();
    const Asura_Decal_Template *pxDecalTemplate = InitialiseDecalTemplate(xProperties);
    if (!pxDecalTemplate || !InitialiseOrientation(*pxDecalTemplate, xSurfaceNormal, xDecalTopDirection, xProperties))
    {
        SetDataAsInvalid();
    }
}

















// match: 0x013C9970
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_DecalTemplate_Properties &xProperties)
    : m_xPosition(xPosition), m_xOrientation(xOrientation)
{
    m_fScale = xProperties.GetScale();
    m_uMatchingMaterialID = xProperties.GetMatchingMaterialID();
    const Asura_Decal_Template *pxDecalTemplate = InitialiseDecalTemplate(xProperties);
    if (!pxDecalTemplate)
    {
        SetDataAsInvalid();
    }
}














// match: 0x013C9A30
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xSurfaceNormal, const Asura_DecalSet_Properties &xProperties)
    : m_xPosition(xPosition)
{
    m_fScale = xProperties.GetScale();
    m_uMatchingMaterialID = xProperties.GetMatchingMaterialID();
    const Asura_Decal_Template *pxDecalTemplate = InitialiseDecalTemplate(xProperties);
    if (!pxDecalTemplate || !InitialiseOrientation(*pxDecalTemplate, xSurfaceNormal, xProperties))
    {
        SetDataAsInvalid();
    }
}














// match: 0x013C9B10
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xSurfaceNormal, const Asura_Vector_3 &xDecalTopDirection, const Asura_DecalSet_Properties &xProperties)
    : m_xPosition(xPosition)
{
    m_fScale = xProperties.GetScale();
    m_uMatchingMaterialID = xProperties.GetMatchingMaterialID();
    const Asura_Decal_Template *pxDecalTemplate = InitialiseDecalTemplate(xProperties);
    if (!pxDecalTemplate || !InitialiseOrientation(*pxDecalTemplate, xSurfaceNormal, xDecalTopDirection, xProperties))
    {
        SetDataAsInvalid();
    }
}

















// match: 0x013C9BF0
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_DecalSet_Properties &xProperties)
    : m_xPosition(xPosition), m_xOrientation(xOrientation)
{
    m_fScale = xProperties.GetScale();
    m_uMatchingMaterialID = xProperties.GetMatchingMaterialID();
    const Asura_Decal_Template *pxDecalTemplate = InitialiseDecalTemplate(xProperties);
    if (!pxDecalTemplate)
    {
        SetDataAsInvalid();
    }
}














// match: 0x013C9CB0
Asura_Decal_CreationParams::Asura_Decal_CreationParams(const Asura_Decal_CreationParams &xOther)
    : m_pxDecalTemplate(xOther.m_pxDecalTemplate), m_xPosition(xOther.m_xPosition), m_xOrientation(xOther.m_xOrientation)
{
    m_fScale = xOther.m_fScale;
    m_uMatchingMaterialID = xOther.m_uMatchingMaterialID;
}





// match: 0x013C9D60
void Asura_Decal_System::Initialise()
{

    Project_SetupTemplates();
    Platform_Initialise();




    if (!s_pxHandler)
    {
        s_pxHandler = new Asura_Decal_Handler;
    }


    Asura_CommandConsole::AddVar(L"Render.Decals.RenderDebugInfo", &dvs_bRenderDebugInfo);
    Asura_CommandConsole::AddVar(L"Render.Decals.ReAddLastDecal", &dvs_bReAddLastDecal);
    Asura_CommandConsole::AddVar(L"Render.Decals.NormalDotThreshold", &dvs_fNormalDotThreshold, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Render.Decals.DebugInfo.RenderBB", &dvs_bRenderBB);
    Asura_CommandConsole::AddVar(L"Render.Decals.DebugInfo.RenderClipBox", &dvs_bRenderClipBox);
    Asura_CommandConsole::AddVar(L"Render.Decals.DebugInfo.RenderRejectedEnvPolys", &dvs_bRenderRejectedPolys);
    Asura_CommandConsole::AddVar(L"Render.Decals.DebugInfo.RenderAcceptedEnvPolys", &dvs_bRenderNonClippedPolys);
    Asura_CommandConsole::AddVar(L"Render.Decals.DebugInfo.RenderClippedPolys", &dvs_bRenderClippedPolys);
    Asura_CommandConsole::AddVar(L"Render.Decals.DebugInfo.RenderAxis", &dvs_bRenderAxis);

}

// match: 0x013CA0E0
void Asura_Decal_System::Reset()
{

    while (g_pxDebugDecals)
    {
        DecalDebugInstance *pxDebugDecal = g_pxDebugDecals;
        g_pxDebugDecals = g_pxDebugDecals->m_pxNext;
        delete pxDebugDecal;
    }







    GetCurrentHandler().Reset();

    Platform_Reset();
}

// match: 0x013CA2D0
void Asura_Decal_System::ResetBeforeLoad()
{





    GetCurrentHandler().Reset();

}
// match: 0x013CA320
void Asura_Decal_System::Shutdown()
{







    if (s_pxHandler)
    {
        s_pxHandler->Reset();
        delete s_pxHandler;
    }

    s_pxHandler = NULL;


    Platform_Shutdown();
}
// match: 0x013CA3F0
void Asura_Decal_System::ResetHandlerCallback(unsigned int uHash, Asura_Decal_Handler *pxHandler)
{
    pxHandler->Reset();
}

// match: 0x013CC130
static unsigned int ClipPolyToU(Asura_Decal_Vertex *pxVerticesA, Asura_Decal_Vertex *pxVerticesB, unsigned int uNumberOfVertices) {




    bool bBehindPlane[13];
    {
        bool bAllBehindPlane = true;
        for (unsigned int u = 0; u < uNumberOfVertices; ++u)
        {
            bool bBehind = (pxVerticesA[u].m_fU < 0.0f);

            bAllBehindPlane &= bBehind;
            bBehindPlane[u] = bBehind;
        }


        if (bAllBehindPlane) return 0;
    }


    {
        unsigned int v = uNumberOfVertices - 1;

        unsigned int uNewVertexCount = 0;
        for (unsigned int u = 0; u < uNumberOfVertices; v = u, ++u)


        {
            if (bBehindPlane[u] != bBehindPlane[v])
            {
                float fLambda = -pxVerticesA[v].m_fU / (pxVerticesA[u].m_fU - pxVerticesA[v].m_fU);

                Asura_Vector_3 xEdge = pxVerticesA[u].m_xPosition - pxVerticesA[v].m_xPosition;
                pxVerticesB[uNewVertexCount].m_xPosition = pxVerticesA[v].m_xPosition + xEdge * fLambda;

                pxVerticesB[uNewVertexCount].m_fU = 0.0f;
                pxVerticesB[uNewVertexCount].m_fV = pxVerticesA[v].m_fV + (pxVerticesA[u].m_fV - pxVerticesA[v].m_fV) * fLambda;
                ++uNewVertexCount;
            }


            if (!bBehindPlane[u])
            {
                pxVerticesB[uNewVertexCount++] = pxVerticesA[u];
            }
        }

        uNumberOfVertices = uNewVertexCount;
    }



    {
        bool bAllBehindPlane = true;
        for (unsigned int u = 0; u < uNumberOfVertices; ++u)
        {
            bool bBehind = (pxVerticesB[u].m_fU > 1.0f);

            bAllBehindPlane &= bBehind;
            bBehindPlane[u] = bBehind;
        }


        if (bAllBehindPlane) return 0;
    }


    {
        unsigned int v = uNumberOfVertices - 1;

        unsigned int uNewVertexCount = 0;
        for (unsigned int u = 0; u < uNumberOfVertices; v = u, ++u)


        {
            if (bBehindPlane[u] != bBehindPlane[v])
            {
                float fLambda = (1.0f - pxVerticesB[v].m_fU) / (pxVerticesB[u].m_fU - pxVerticesB[v].m_fU);

                Asura_Vector_3 xEdge = pxVerticesB[u].m_xPosition - pxVerticesB[v].m_xPosition;
                pxVerticesA[uNewVertexCount].m_xPosition = pxVerticesB[v].m_xPosition + xEdge * fLambda;

                pxVerticesA[uNewVertexCount].m_fU = 1.0f;
                pxVerticesA[uNewVertexCount].m_fV = pxVerticesB[v].m_fV + (pxVerticesB[u].m_fV - pxVerticesB[v].m_fV) * fLambda;
                ++uNewVertexCount;
            }


            if (!bBehindPlane[u])
            {
                pxVerticesA[uNewVertexCount++] = pxVerticesB[u];
            }
        }
        return uNewVertexCount;
    }
}


// match: 0x013CC830
static unsigned int ClipPolyToV(Asura_Decal_Vertex *pxVerticesA, Asura_Decal_Vertex *pxVerticesB, unsigned int uNumberOfVertices)
{




    bool bBehindPlane[13];
    {
        bool bAllBehindPlane = true;
        for (unsigned int u = 0; u < uNumberOfVertices; ++u)
        {
            bool bBehind = (pxVerticesA[u].m_fV < 0.0f);

            bAllBehindPlane &= bBehind;
            bBehindPlane[u] = bBehind;
        }


        if (bAllBehindPlane) return 0;
    }


    {
        unsigned int v = uNumberOfVertices - 1;

        unsigned int uNewVertexCount = 0;
        for (unsigned int u = 0; u < uNumberOfVertices; v = u, ++u)


        {
            if (bBehindPlane[u] != bBehindPlane[v])
            {
                float fLambda = -pxVerticesA[v].m_fV / (pxVerticesA[u].m_fV - pxVerticesA[v].m_fV);

                Asura_Vector_3 xEdge = pxVerticesA[u].m_xPosition - pxVerticesA[v].m_xPosition;
                pxVerticesB[uNewVertexCount].m_xPosition = pxVerticesA[v].m_xPosition + xEdge * fLambda;

                pxVerticesB[uNewVertexCount].m_fV = 0.0f;
                pxVerticesB[uNewVertexCount].m_fU = pxVerticesA[v].m_fU + (pxVerticesA[u].m_fU - pxVerticesA[v].m_fU) * fLambda;
                ++uNewVertexCount;
            }


            if (!bBehindPlane[u])
            {
                pxVerticesB[uNewVertexCount++] = pxVerticesA[u];
            }
        }

        uNumberOfVertices = uNewVertexCount;
    }



    {
        bool bAllBehindPlane = true;
        for (unsigned int u = 0; u < uNumberOfVertices; ++u)
        {
            bool bBehind = (pxVerticesB[u].m_fV > 1.0f);

            bAllBehindPlane &= bBehind;
            bBehindPlane[u] = bBehind;
        }


        if (bAllBehindPlane) return 0;
    }


    {
        unsigned int v = uNumberOfVertices - 1;

        unsigned int uNewVertexCount = 0;
        for (unsigned int u = 0; u < uNumberOfVertices; v = u, ++u)


        {
            if (bBehindPlane[u] != bBehindPlane[v])
            {
                float fLambda = (1.0f - pxVerticesB[v].m_fV) / (pxVerticesB[u].m_fV - pxVerticesB[v].m_fV);

                Asura_Vector_3 xEdge = pxVerticesB[u].m_xPosition - pxVerticesB[v].m_xPosition;
                pxVerticesA[uNewVertexCount].m_xPosition = pxVerticesB[v].m_xPosition + xEdge * fLambda;

                pxVerticesA[uNewVertexCount].m_fV = 1.0f;
                pxVerticesA[uNewVertexCount].m_fU = pxVerticesB[v].m_fU + (pxVerticesB[u].m_fU - pxVerticesB[v].m_fU) * fLambda;
                ++uNewVertexCount;
            }


            if (!bBehindPlane[u])
            {
                pxVerticesA[uNewVertexCount++] = pxVerticesB[u];
            }
        }
        return uNewVertexCount;
    }
}


// match: 0x013CA440
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Decal_System::AddDecal(const Asura_Decal_CreationParams &xParams, bool bUseWrappedProjection)
{
    if (!xParams.IsDataValid())
    {
        return;
    }

    const Asura_Decal_Template &xDecalTemplate = xParams.GetDecalTemplate();
    if (xDecalTemplate.m_iDecalMaterialIndex == 0)
    {
        return;
    }
    const float fScale = xParams.GetScale();
    Asura_Vector_3 xSurfaceNormal;
    Asura_Vector_3 xPosition;
    Asura_Matrix_3x3 xOrient;

    xParams.GetPosition(xPosition);
    xParams.GetSurfaceNormal(xSurfaceNormal);
    xParams.GetOrientation(xOrient);

    Asura_Vector_3 xUOffset(xOrient.e11, xOrient.e21, xOrient.e31);
    Asura_Vector_3 xVOffset(xOrient.e12, xOrient.e22, xOrient.e32);
    Asura_Vector_3 xNOffset(xSurfaceNormal);

    float fHeight = xDecalTemplate.m_fHeight * fScale;
    float fWidth = xDecalTemplate.m_fWidth * fScale;
    float fDepth = xDecalTemplate.m_fDepth * fScale;

    s_xCurrentDecalNormal = xSurfaceNormal;


    if (dvs_bRenderDebugInfo)
    {
        DecalDebugInstance *pxDebugDecal = new DecalDebugInstance(xParams, bUseWrappedProjection);
        if (pxDebugDecal)
        {
            pxDebugDecal->m_fCreationTime = Asura_Timers::GetMSecsSinceStart() / 1000.0f;
            pxDebugDecal->m_pxNext = g_pxDebugDecals;
            g_pxDebugDecals = pxDebugDecal;
        }
    }



    xUOffset *= fWidth;
    xVOffset *= fHeight;
    xNOffset *= fDepth;

    Asura_Bounding_Box xBox;
    {
        xBox.Reset();

        Asura_Vector_3 xVertex1 = -xUOffset - xVOffset + xNOffset;
        Asura_Vector_3 xVertex2 =  xUOffset - xVOffset + xNOffset;
        Asura_Vector_3 xVertex3 = -xUOffset - xVOffset - xNOffset;
        Asura_Vector_3 xVertex4 =  xUOffset - xVOffset - xNOffset;
        Asura_Vector_3 xVertex5 = -xUOffset + xVOffset + xNOffset;
        Asura_Vector_3 xVertex6 =  xUOffset + xVOffset + xNOffset;
        Asura_Vector_3 xVertex7 = -xUOffset + xVOffset - xNOffset;
        Asura_Vector_3 xVertex8 =  xUOffset + xVOffset - xNOffset;

        xBox.Set(xVertex1);
        xBox.Set(xVertex2);
        xBox.Set(xVertex3);
        xBox.Set(xVertex4);
        xBox.Set(xVertex5);
        xBox.Set(xVertex6);
        xBox.Set(xVertex7);
        xBox.Set(xVertex8);

        xBox.Displace(xPosition);
    }

    if (dvs_bRenderDebugInfo)
    {
        if (g_pxDebugDecals)
        {
            g_pxDebugDecals->m_xBB = xBox;
        }
    }


    xUOffset.Normalise();
    xVOffset.Normalise();
    xNOffset.Normalise();




    Asura_Physics_EnvironmentCache xCache;


    xCache.SetFlagsOfPolysToIgnore(2);
    if ((xDecalTemplate.m_uFlags & 0x10) && xParams.HasMatchingMaterialID())
    {
        const unsigned int uMatchingMaterialResponseID = xParams.GetMatchingMaterialID();

        xCache.SetMatchingMaterialResponseID(uMatchingMaterialResponseID);
    }

    xCache.SetFacesOnly(true);
    xCache.Update(xBox, 0.0f);

    const Asura_Physics_EnvironmentCache_Face *pxFace = xCache.GetFaceList();

    if (dvs_bRenderDebugInfo)
    {
        if (g_pxDebugDecals)
        {
            unsigned int uNumFaces = 0;
            for (const Asura_Physics_EnvironmentCache_Face *pxFace2 = pxFace; pxFace2; pxFace2 = pxFace2->m_pxNext)
            {
                ++uNumFaces;
            }
            g_pxDebugDecals->m_pxFaces = new DecalDebugInstance::Face[uNumFaces];
        }
    }





    for (; pxFace; pxFace = pxFace->m_pxNext)
    {
        const Asura_AVector3 &xV0 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0);
        const Asura_AVector3 &xV1 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1);
        const Asura_AVector3 &xV2 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2);


        if (dvs_bRenderDebugInfo)
        {
            if (g_pxDebugDecals)
            {
                g_pxDebugDecals->m_uNumFaces++;
                g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_xV0 = xV0;
                g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_xV1 = xV1;
                g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_xV2 = xV2;
                g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_uNumClippedVerts = 0;
                Asura_Mem::Set(g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_xClippedVerts, 0, sizeof(g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_xClippedVerts));
                Asura_Mem::Set(g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_xClippedVertUVs, 0, sizeof(g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_xClippedVertUVs));
            }
        }



        Asura_Vector_3 xNormal;

        xNormal = (xV1 - xV0) ^ (xV2 - xV0);

        xNormal.Normalise();


        const float fSurfaceAngle = xSurfaceNormal * xNormal;





        if (bUseWrappedProjection)

        {
            if (fSurfaceAngle <= -0.7f) { continue; }
        }
        else
        {
            if (fSurfaceAngle <= dvs_fNormalDotThreshold) continue;
        }



        Asura_Decal_Vertex xVertexBufferA[13];
        Asura_Decal_Vertex xVertexBufferB[13];

        unsigned int uNumberOfVertices = 3;

        xVertexBufferA[0].m_xPosition = xV0;
        xVertexBufferA[1].m_xPosition = xV1;
        xVertexBufferA[2].m_xPosition = xV2;


        float fD = xPosition * xUOffset;

        uNumberOfVertices = ClipPolyToPlane(xVertexBufferA, uNumberOfVertices, xVertexBufferB, xUOffset, fWidth - fD);
        if (uNumberOfVertices == 0) continue;


        Asura_Vector_3 xPlaneNormal = -xUOffset;

        uNumberOfVertices = ClipPolyToPlane(xVertexBufferB, uNumberOfVertices, xVertexBufferA, xPlaneNormal, fWidth + fD);
        if (uNumberOfVertices == 0) continue;


        fD = xPosition * xVOffset;

        uNumberOfVertices = ClipPolyToPlane(xVertexBufferA, uNumberOfVertices, xVertexBufferB, xVOffset, fHeight - fD);
        if (uNumberOfVertices == 0) continue;


        xPlaneNormal = -xVOffset;

        uNumberOfVertices = ClipPolyToPlane(xVertexBufferB, uNumberOfVertices, xVertexBufferA, xPlaneNormal, fHeight + fD);
        if (uNumberOfVertices == 0) continue;


        fD = xPosition * xNOffset;

        uNumberOfVertices = ClipPolyToPlane(xVertexBufferA, uNumberOfVertices, xVertexBufferB, xNOffset, fDepth - fD);
        if (uNumberOfVertices == 0) continue;


        xPlaneNormal = -xNOffset;

        uNumberOfVertices = ClipPolyToPlane(xVertexBufferB, uNumberOfVertices, xVertexBufferA, xPlaneNormal, fDepth + fD);
        if (uNumberOfVertices == 0) continue;

        if (bUseWrappedProjection)
        {
            for (unsigned int v = 0; v < uNumberOfVertices; ++v)
            {
                Asura_Vector_3 xDisp = xVertexBufferA[v].m_xPosition - xPosition;

                float fDecalDispZ = xDisp * xSurfaceNormal;
                xDisp -= xNormal * fDecalDispZ;


                xVertexBufferA[v].m_fU = (xDisp * xUOffset) * 0.5f / fWidth + 0.5f;
                xVertexBufferA[v].m_fV = (xDisp * xVOffset) * 0.5f / fHeight + 0.5f;
            }

            uNumberOfVertices = ClipPolyToU(xVertexBufferA, xVertexBufferB, uNumberOfVertices);
            if (uNumberOfVertices == 0) continue;

            uNumberOfVertices = ClipPolyToV(xVertexBufferA, xVertexBufferB, uNumberOfVertices);
            if (uNumberOfVertices == 0) continue;



            for (unsigned int v = 0; v < uNumberOfVertices; ++v)
            {
                xVertexBufferA[v].m_fU = xVertexBufferA[v].m_fU * xDecalTemplate.m_fDeltaU + xDecalTemplate.m_fU;
                xVertexBufferA[v].m_fV = xVertexBufferA[v].m_fV * xDecalTemplate.m_fDeltaV + xDecalTemplate.m_fV;
            }
        }
        else
        {
            for (unsigned int v = 0; v < uNumberOfVertices; ++v)
            {
                Asura_Vector_3 xDisp = xVertexBufferA[v].m_xPosition - xPosition;

                float fU = (xDisp * xUOffset) * 0.5f / fWidth + 0.5f;
                float fV = (xDisp * xVOffset) * 0.5f / fHeight + 0.5f;

                xVertexBufferA[v].m_fU = fU * xDecalTemplate.m_fDeltaU + xDecalTemplate.m_fU;
                xVertexBufferA[v].m_fV = fV * xDecalTemplate.m_fDeltaV + xDecalTemplate.m_fV;
            }
        }


        Asura_SphericalHarmonics_Order2_RGB xStaticIrradiance;
        if (xDecalTemplate.m_uFlags & 4)
        {
            Asura_GI_Solution::GetStaticIrradiance(xStaticIrradiance, xPosition);
        }
        else

        {
            ASURA_ASSERT(0, "Decal isn't being lit by static irradiance. Is this wrong?");
        }




        {
            unsigned int u = 0;
            unsigned int v = 0;
            unsigned int w = uNumberOfVertices - 1;

            xVertexBufferB[u++] = xVertexBufferA[v++];

            while (true)
            {
                xVertexBufferB[u++] = xVertexBufferA[v++];
                if (u == uNumberOfVertices) break;

                xVertexBufferB[u++] = xVertexBufferA[w--];
                if (u == uNumberOfVertices) break;
            }
        }

        if (dvs_bRenderDebugInfo)
        {
            if (g_pxDebugDecals)
            {
                g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_uNumClippedVerts = uNumberOfVertices;
                for (unsigned int uClippedIndex = 0; uClippedIndex < uNumberOfVertices; ++uClippedIndex)
                {
                    g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_xClippedVerts[uClippedIndex] = xVertexBufferB[uClippedIndex].m_xPosition;

                    g_pxDebugDecals->m_pxFaces[g_pxDebugDecals->m_uNumFaces - 1].m_xClippedVertUVs[uClippedIndex] = Asura_Vector_2(xVertexBufferB[uClippedIndex].m_fU, xVertexBufferB[uClippedIndex].m_fV);
                }
            }
        }











        GetCurrentHandler().Platform_AddStrip(xVertexBufferB, uNumberOfVertices, xStaticIrradiance, &xDecalTemplate);

    }



}



// match: 0x013CCFC0
unsigned int Asura_Decal_System::ClipPolyToPlane(Asura_Decal_Vertex *pxInVertices, unsigned int uNumberOfVertices, Asura_Decal_Vertex *pxOutVertices, Asura_Vector_3 &xPlaneNormal, float fPlaneConstant)
{
    unsigned int uNewVertexCount = 0;



    float fDot[9];
    bool bAllNegative = true;
    for (unsigned int u = 0; u < uNumberOfVertices; ++u)
    {
        fDot[u] = (pxInVertices[u].m_xPosition * xPlaneNormal) + fPlaneConstant;
        if (fDot[u] >= 0.0f) { bAllNegative = false; }



    }


    if (bAllNegative) { return 0; }


    for (unsigned int u = 0; u < uNumberOfVertices; ++u)
    {
        unsigned int v = (u != 0) ? (u - 1) : (uNumberOfVertices - 1);

        if (fDot[u] < 0.0f)
        {
            if (fDot[v] >= 0.0f)


            {
                Asura_Vector_3 xEdge = pxInVertices[v].m_xPosition - pxInVertices[u].m_xPosition;
                float f = xEdge * xPlaneNormal;

                ASURA_ASSERT(f!=0.0f, "edge parallel to plane");

                float fLambda = fDot[v] / f;


                if (fLambda < 0.0f) fLambda = 0.0f;
                if (fLambda > 1.0f) fLambda = 1.0f;

                pxOutVertices[uNewVertexCount].m_xPosition = pxInVertices[v].m_xPosition - xEdge * fLambda;
                ++uNewVertexCount;
            }
        }
        else
        {
            if (fDot[v] < 0.0f)


            {
                Asura_Vector_3 xEdge = pxInVertices[u].m_xPosition - pxInVertices[v].m_xPosition;
                float f = xEdge * xPlaneNormal;

                ASURA_ASSERT(f!=0.0f, "edge parallel to plane");

                float fLambda = fDot[u] / f;


                if (fLambda < 0.0f) fLambda = 0.0f;
                if (fLambda > 1.0f) fLambda = 1.0f;

                pxOutVertices[uNewVertexCount].m_xPosition = pxInVertices[u].m_xPosition - xEdge * fLambda;
                ++uNewVertexCount;
            }


            pxOutVertices[uNewVertexCount].m_xPosition = pxInVertices[u].m_xPosition;
            ++uNewVertexCount;
        }
    }


    return uNewVertexCount;
}













// match: 0x013CD4C0
// stop: VC9 -ZI temp layout ($T counter wrap, frame 0x968 vs 0x978, all instructions/calls/locals identical)
void Asura_Decal_System::RenderDebugInfo()
{
    g_bRenderDebugInfoCalled = true;
    if (dvs_bRenderDebugInfo)
    {
        Asura_Render::CurrentStates.RequestZBufferEnabled(false);
        Asura_Render::CurrentStates.RequestZBufferEnabled(true);
        DecalDebugInstance *pxDebugDecal = g_pxDebugDecals;
        DecalDebugInstance *pxPrevDebugDecal = NULL;
        float fTime = Asura_Timers::GetMSecsSinceStart() / 1000.0f;
        while (pxDebugDecal)
        {
            if (!pxPrevDebugDecal)
            {
                pxDebugDecal->m_fCreationTime = fTime;
            }
            if (fTime - pxDebugDecal->m_fCreationTime > 20.0f)
            {
                while (pxDebugDecal)
                {
                    DecalDebugInstance *pxNextDebugDecal = pxDebugDecal->m_pxNext;
                    delete pxDebugDecal;
                    pxDebugDecal = pxNextDebugDecal;
                }
                if (pxPrevDebugDecal)
                {
                    pxPrevDebugDecal->m_pxNext = NULL;
                }
                else
                {
                    g_pxDebugDecals = NULL;
                }
            }
            else
            {
                float fFade = 1.0f - Asura_Maths::ClampToRange<float>((fTime - pxDebugDecal->m_fCreationTime) / 20.0f, 0.0f, 1.0f);
                unsigned int uAlpha = Asura_Maths::FloatToInt_Near(fFade * 200.0f) << 24;
                const Asura_Decal_Template &xDecalTemplate = pxDebugDecal->m_xCreationParams.GetDecalTemplate();
                const float fScale = pxDebugDecal->m_xCreationParams.GetScale();
                Asura_Matrix_3x3 xOrient;
                Asura_Vector_3 xPosition;
                Asura_Vector_3 xNormal;
                pxDebugDecal->m_xCreationParams.GetOrientation(xOrient);
                pxDebugDecal->m_xCreationParams.GetPosition(xPosition);
                pxDebugDecal->m_xCreationParams.GetSurfaceNormal(xNormal);

                float fHeight = xDecalTemplate.m_fHeight * fScale;
                float fWidth = xDecalTemplate.m_fWidth * fScale;
                float fDepth = xDecalTemplate.m_fDepth * fScale;

                Asura_Vector_3 xUOffset(xOrient.e11, xOrient.e21, xOrient.e31);
                Asura_Vector_3 xVOffset(xOrient.e12, xOrient.e22, xOrient.e32);
                Asura_Vector_3 xNOffset(xNormal);

                if (dvs_bRenderAxis)
                {
                    Asura_Render::RenderLine(xPosition, xPosition + xUOffset, uAlpha | 0xFF0000);
                    Asura_Render::RenderLine(xPosition, xPosition + xVOffset, uAlpha | 0x00FF00);
                    Asura_Render::RenderLine(xPosition, xPosition + xNOffset, uAlpha | 0x0000FF);
                }

                xUOffset *= fWidth;
                xVOffset *= fHeight;
                xNOffset *= fDepth;

                if (dvs_bRenderClipBox)
                {
                    Asura_Vector_3 xVertex1 = -xUOffset - xVOffset + xNOffset;
                    Asura_Vector_3 xVertex2 =  xUOffset - xVOffset + xNOffset;
                    Asura_Vector_3 xVertex3 =  xUOffset - xVOffset - xNOffset;
                    Asura_Vector_3 xVertex4 = -xUOffset - xVOffset - xNOffset;
                    Asura_Vector_3 xVertex5 = -xUOffset + xVOffset + xNOffset;
                    Asura_Vector_3 xVertex6 =  xUOffset + xVOffset + xNOffset;
                    Asura_Vector_3 xVertex7 =  xUOffset + xVOffset - xNOffset;
                    Asura_Vector_3 xVertex8 = -xUOffset + xVOffset - xNOffset;

                    Asura_Render::RenderLine(xPosition + xVertex1, xPosition + xVertex2, ((uAlpha >> 1) & 0xFF000000) | 0xFF0000);
                    Asura_Render::RenderLine(xPosition + xVertex3, xPosition + xVertex4, ((uAlpha >> 1) & 0xFF000000) | 0xFF0000);
                    Asura_Render::RenderLine(xPosition + xVertex5, xPosition + xVertex6, ((uAlpha >> 1) & 0xFF000000) | 0xFF0000);
                    Asura_Render::RenderLine(xPosition + xVertex7, xPosition + xVertex8, ((uAlpha >> 1) & 0xFF000000) | 0xFF0000);

                    Asura_Render::RenderLine(xPosition + xVertex1, xPosition + xVertex5, ((uAlpha >> 1) & 0xFF000000) | 0x00FF00);
                    Asura_Render::RenderLine(xPosition + xVertex2, xPosition + xVertex6, ((uAlpha >> 1) & 0xFF000000) | 0x00FF00);
                    Asura_Render::RenderLine(xPosition + xVertex3, xPosition + xVertex7, ((uAlpha >> 1) & 0xFF000000) | 0x00FF00);
                    Asura_Render::RenderLine(xPosition + xVertex4, xPosition + xVertex8, ((uAlpha >> 1) & 0xFF000000) | 0x00FF00);

                    Asura_Render::RenderLine(xPosition + xVertex2, xPosition + xVertex3, ((uAlpha >> 1) & 0xFF000000) | 0x0000FF);
                    Asura_Render::RenderLine(xPosition + xVertex4, xPosition + xVertex1, ((uAlpha >> 1) & 0xFF000000) | 0x0000FF);
                    Asura_Render::RenderLine(xPosition + xVertex6, xPosition + xVertex7, ((uAlpha >> 1) & 0xFF000000) | 0x0000FF);
                    Asura_Render::RenderLine(xPosition + xVertex8, xPosition + xVertex5, ((uAlpha >> 1) & 0xFF000000) | 0x0000FF);
                }

                if (dvs_bRenderBB)
                {
                    Asura_Vector_3 xZero(0.0f, 0.0f, 0.0f);
                    Asura_Matrix_3x3 xIdentity;
                    xIdentity.Identity();
                    Asura_Render::RenderBB(pxDebugDecal->m_xBB, xZero, xIdentity, uAlpha | 0xFFFF23);
                }

                Asura_Render::CurrentStates.RequestZBufferEnabled(false);
                for (unsigned int uFace = 0; uFace < pxDebugDecal->m_uNumFaces; ++uFace)
                {
                    const DecalDebugInstance::Face *pxFace = &pxDebugDecal->m_pxFaces[uFace];
                    const Asura_AVector3 &xV0 = pxFace->m_xV0;
                    const Asura_AVector3 &xV1 = pxFace->m_xV1;
                    const Asura_AVector3 &xV2 = pxFace->m_xV2;

                    Asura_Vector_3 xFaceNormal;
                    xFaceNormal = (xV1 - xV0) ^ (xV2 - xV0);
                    xFaceNormal.Normalise();

                    const float fSurfaceAngle = xNormal * xFaceNormal;
                    float fThreshold = pxDebugDecal->m_bUseWrappedProjection ? -0.7f : dvs_fNormalDotThreshold;
                    if (fSurfaceAngle <= fThreshold)
                    {
                        if (dvs_bRenderRejectedPolys)
                        {
                            Asura_Render::RenderLine(xV0, xV1, ((uAlpha >> 1) & 0xFF000000) | 0xFF0000);
                            Asura_Render::RenderLine(xV1, xV2, ((uAlpha >> 1) & 0xFF000000) | 0xFF0000);
                            Asura_Render::RenderLine(xV2, xV0, ((uAlpha >> 1) & 0xFF000000) | 0xFF0000);
                        }
                        continue;
                    }
                    else
                    {
                        if (dvs_bRenderNonClippedPolys)
                        {
                            Asura_Render::RenderLine(xV0, xV1, ((uAlpha >> 1) & 0xFF000000) | 0x00FF00);
                            Asura_Render::RenderLine(xV1, xV2, ((uAlpha >> 1) & 0xFF000000) | 0x00FF00);
                            Asura_Render::RenderLine(xV2, xV0, ((uAlpha >> 1) & 0xFF000000) | 0x00FF00);

                            Asura_Vector_3 xPos;
                            xPos = xV0 + xV1 + xV2;
                            xPos *= (1.0f / 3.0f);
                            Asura_Render::RenderLine(xPos, xPos + xFaceNormal, ((uAlpha >> 1) & 0xFF000000) | 0x00FF00);
                        }
                    }

                    if (pxFace->m_uNumClippedVerts != 0 && dvs_bRenderClippedPolys)
                    {
                        Asura_Vector_3 xSubDivNormal, xBinormal, xTangent;
                        Asura_Vector_3 axPositions[3];
                        Asura_Vector_2 axUVs[3];
                        for (int i = 0; i < 3; ++i)
                        {
                            axPositions[i] = pxFace->m_xClippedVerts[i];
                            axUVs[i].x = pxFace->m_xClippedVertUVs[i].x;
                            axUVs[i].y = pxFace->m_xClippedVertUVs[i].y;
                        }
                        CalculateNormalTangentAndBinormal(axPositions, axUVs, xSubDivNormal, xTangent, xBinormal);
                        for (unsigned int u = 0; u < pxFace->m_uNumClippedVerts - 1; ++u)
                        {
                            Asura_Render::RenderLine(pxFace->m_xClippedVerts[u], pxFace->m_xClippedVerts[u + 1], uAlpha | 0xFFFFFF);
                            if (u < pxFace->m_uNumClippedVerts - 2)
                            {
                                Asura_Render::RenderLine(pxFace->m_xClippedVerts[u], pxFace->m_xClippedVerts[u + 2], uAlpha | 0xFFFFFF);
                                Asura_Vector_3 xPos;
                                xPos = pxFace->m_xClippedVerts[u] + pxFace->m_xClippedVerts[u + 1] + pxFace->m_xClippedVerts[u + 2];
                                xPos *= (1.0f / 3.0f);
                                if (u == 0)
                                {
                                    Asura_Render::RenderLine(xPos, xPos + xTangent * 0.3f, uAlpha | 0xFF0000);
                                    Asura_Render::RenderLine(xPos, xPos + xBinormal * 0.3f, uAlpha | 0x00FF00);
                                    Asura_Render::RenderLine(xPos, xPos + xSubDivNormal * 0.3f, uAlpha | 0x0000FF);
                                    Asura_Render::RenderLine(xPos, xPos + xFaceNormal * 0.5f, uAlpha | 0x0000AF);
                                }
                                else
                                {
                                    Asura_Render::RenderLine(xPos, xPos + xTangent * 0.3f, uAlpha | 0xAF0000);
                                    Asura_Render::RenderLine(xPos, xPos + xBinormal * 0.3f, uAlpha | 0x00AF00);
                                    Asura_Render::RenderLine(xPos, xPos + xSubDivNormal * 0.3f, uAlpha | 0x0000AF);
                                    Asura_Render::RenderLine(xPos, xPos + xFaceNormal * 0.5f, uAlpha | 0x00009F);
                                }
                            }
                        }
                    }
                }
                Asura_Render::CurrentStates.RequestZBufferEnabled(true);
                pxPrevDebugDecal = pxDebugDecal;
                pxDebugDecal = pxDebugDecal->m_pxNext;
            }
        }
    }
}





































// match: 0x013CED60
void Asura_Decal_System::Render()
{
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_DECALS)) { return; }




    if (dvs_bReAddLastDecal)
    {
        dvs_bReAddLastDecal = false;
        if (g_pxDebugDecals)
        {
            DecalDebugInstance *pxDebugDecals = g_pxDebugDecals;
            g_pxDebugDecals = g_pxDebugDecals->m_pxNext;

            AddDecal(pxDebugDecals->m_xCreationParams, true);
            delete pxDebugDecals;
        }
    }
    if (!g_bRenderDebugInfoCalled && dvs_bRenderDebugInfo)

    {
        ASURA_ASSERT(0, "To use the decal debug render, you should call to Asura_Decal_System::RenderDebugInfo in your project render core after tonemapping, calling it by default in the Render makes it more difficult to see");

        RenderDebugInfo();
        g_bRenderDebugInfoCalled = false;
    }







    GetCurrentHandler().Platform_Render();

}



































































// match: 0x013CEF20
void Asura_Decal_System::CalculateNormalTangentAndBinormal(const Asura_Vector_3 *pxPositions, const Asura_Vector_2 *pxTextureCoords, Asura_Vector_3 &rxNormal, Asura_Vector_3 &rxTangent, Asura_Vector_3 &rxBinormal)
{


























    float afDU[2];
    float afDV[2];
    Asura_Vector_3 axDP[2];

    for (int i = 0; i < 2; ++i)
    {
        axDP[i] = pxPositions[i + 1] - pxPositions[0];
        afDU[i] = pxTextureCoords[i + 1].x - pxTextureCoords[0].x;
        afDV[i] = pxTextureCoords[i + 1].y - pxTextureCoords[0].y;
    }


    float fDiv = afDU[0] * afDV[1] - afDU[1] * afDV[0];
    if (Asura_Maths::Abs(fDiv) > 0.0001f)
    {
        rxTangent = (axDP[0] * afDV[1] - axDP[1] * afDV[0]) / fDiv;
    }
    else
    {
        rxTangent = axDP[0];
    }

    if (Asura_Maths::Abs(afDV[0]) > 0.0001f)
    {
        rxBinormal = (axDP[0] - rxTangent * afDU[0]) / afDV[0];
    }
    else if (Asura_Maths::Abs(afDV[1]) > 0.0001f)
    {
        rxBinormal = (axDP[1] - rxTangent * afDU[1]) / afDV[1];
    }
    else
    {
        rxBinormal = rxTangent;
    }

    rxBinormal = -rxBinormal;



    rxTangent.Normalise();
    rxBinormal.Normalise();
    rxNormal = GetCurrentDecalNormal();
}
