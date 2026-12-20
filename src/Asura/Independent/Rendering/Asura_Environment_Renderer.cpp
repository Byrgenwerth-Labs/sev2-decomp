#include "Rendering/Asura_Environment_Renderer.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_RenderStates.h"
#include "Rendering/Asura_DeferredShading.h"
#include "Core/Asura_StaticBVH.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Core/Threads/Asura_Task_Function.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_Assert.h"
#include "Light/Asura_Photon.h"
#include "Visibility/Asura_Visibility_System.h"
#include "Animation/Asura_Hierarchy.h"

// data: 0x01BD1C90
Asura_EnvironmentRenderer_Strip *Asura_Environment_Renderer::s_pxEnvironmentStrips = NULL;
// data: 0x01BD1C94
unsigned int Asura_Environment_Renderer::s_uNumberOfStrips = 0u;
// data: 0x01BD1C88
unsigned int Asura_Environment_Renderer::s_uStripVisibilityQueryFrameCount = 0u;
// data: 0x01BD1C8C
unsigned int Asura_Environment_Renderer::s_uNumStripsForVisibility = 0u;
// data: 0x01BD1C98
unsigned char *Asura_Environment_Renderer::s_pucStripVisibility = NULL;
// data: 0x01BD1C9C
unsigned char *Asura_Environment_Renderer::s_pucStripCSMVis = NULL;
// data: 0x01BD1CA0
Asura_StaticBVH *Asura_Environment_Renderer::s_pxPrimitivesBVH = NULL;
// data: 0x01BD1CA4
unsigned int Asura_Environment_Renderer::s_uNumberOfStripsRendered = 0u;
// data: 0x01BD1CA8
bool Asura_Environment_Renderer::s_bEnvironmentZPrePassed = false;
// data: 0x01BD1CA9
bool Asura_Environment_Renderer::s_bStripInformationGathered = false;
// data: 0x01BD1CAA
bool Asura_Environment_Renderer::s_bRefractiveStripsVisible = false;
// data: 0x01BD1CAC
unsigned int Asura_Environment_Renderer::s_uNumTransparentStrips = 0u;
// data: 0x01BD1CB0
unsigned int Asura_Environment_Renderer::s_uNumWaterStrips = 0u;
// data: 0x01BD1CB4
unsigned int Asura_Environment_Renderer::s_uNumDecalStrips = 0u;
// data: 0x01BD1CB8
unsigned int Asura_Environment_Renderer::s_uNumSolidAlphaStrips = 0u;
// data: 0x01BD1CBC
unsigned int Asura_Environment_Renderer::s_uNumOpaqueStrips = 0u;
// data: 0x01A2FE28
unsigned int Asura_Environment_Renderer::s_uFirstTransparentStrip = 0xFFFFFFFFu;
// data: 0x01A2FE2C
unsigned int Asura_Environment_Renderer::s_uFirstWaterStrip = 0xFFFFFFFFu;
// data: 0x01A2FE30
unsigned int Asura_Environment_Renderer::s_uFirstDecalStrip = 0xFFFFFFFFu;
// data: 0x01A2FE34
unsigned int Asura_Environment_Renderer::s_uFirstSolidAlphaStrip = 0xFFFFFFFFu;
// data: 0x01A2FE38
unsigned int Asura_Environment_Renderer::s_uFirstTransDecalStrip = 0xFFFFFFFFu;
// data: 0x01A2FE3C
unsigned int Asura_Environment_Renderer::s_uEndTransparentStrips = 0xFFFFFFFFu;
// data: 0x01A2FE40
unsigned int Asura_Environment_Renderer::s_uEndWaterStrips = 0xFFFFFFFFu;
// data: 0x01A2FE44
unsigned int Asura_Environment_Renderer::s_uEndDecalStrips = 0xFFFFFFFFu;
// data: 0x01A2FE48
unsigned int Asura_Environment_Renderer::s_uEndSolidAlphaStrips = 0xFFFFFFFFu;
// data: 0x01BD1CC0
static Asura_Task_Function *g_pxUpdateVisibilityTask = NULL;




// match: 0x0114B540
void Asura_Environment_Renderer::Initialise()
{
    g_pxUpdateVisibilityTask = new Asura_Task_Function(Asura_Environment_Renderer::DoVisibilityTask);
}
// match: 0x0114B5F0
void Asura_Environment_Renderer::Reset()
{
    Asura_Environment_Renderer::s_uStripVisibilityQueryFrameCount = 0u;
    Asura_Environment_Renderer::s_uNumStripsForVisibility = 0u;
    Asura_Environment_Renderer::s_uNumberOfStrips = 0u;
    if (Asura_Environment_Renderer::s_pxEnvironmentStrips != NULL) {
        delete[] Asura_Environment_Renderer::s_pxEnvironmentStrips;
        Asura_Environment_Renderer::s_pxEnvironmentStrips = NULL;
    }

    delete[] Asura_Environment_Renderer::s_pucStripVisibility;
    delete[] Asura_Environment_Renderer::s_pucStripCSMVis;

    delete Asura_Environment_Renderer::s_pxPrimitivesBVH;
    Asura_Environment_Renderer::s_pucStripVisibility = NULL;
    Asura_Environment_Renderer::s_pucStripCSMVis = NULL;
    Asura_Environment_Renderer::s_pxPrimitivesBVH = NULL;


    Asura_Environment_Renderer::s_uFirstTransparentStrip = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uFirstWaterStrip = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uFirstDecalStrip = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uFirstSolidAlphaStrip = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uFirstTransDecalStrip = 0xFFFFFFFF;

    Asura_Environment_Renderer::s_uEndTransparentStrips = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uEndWaterStrips = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uEndDecalStrips = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uEndSolidAlphaStrips = 0xFFFFFFFF;

    Asura_Environment_Renderer::s_uNumTransparentStrips = 0u;
    Asura_Environment_Renderer::s_uNumWaterStrips = 0u;
    Asura_Environment_Renderer::s_uNumDecalStrips = 0u;
    Asura_Environment_Renderer::s_uNumSolidAlphaStrips = 0u;
    Asura_Environment_Renderer::s_uNumOpaqueStrips = 0u;

    Asura_Environment_Renderer::s_bStripInformationGathered = false;


    Asura_Environment_Renderer::s_bEnvironmentZPrePassed = false;
}


// pdbx: overlap: the first line entry of Asura_Environment_Renderer::ReadStripInformation is line 127, but line 124 is the first free one
// match: 0x0114B880
// Asura_Environment_Renderer::ReadStripInformation
void Asura_Environment_Renderer::ReadStripInformation(Asura_Chunk_Stream &xStream)
{
    unsigned int uNumberOfStrips;
    xStream >> uNumberOfStrips;
    Asura_Environment_Renderer::s_uNumberOfStrips = uNumberOfStrips;




    Asura_Environment_Renderer::s_pxEnvironmentStrips = new Asura_EnvironmentRenderer_Strip[uNumberOfStrips];


    xStream.Read(uNumberOfStrips << 6, Asura_Environment_Renderer::s_pxEnvironmentStrips);

    Asura_Environment_Renderer::CreateBVH();
}
// pdbx: overlap: the first line entry of Asura_Environment_Renderer::Shutdown is line 144, but line 141 is the first free one
// match: 0x0114B9A0
// Asura_Environment_Renderer::Shutdown
void Asura_Environment_Renderer::Shutdown()
{
    Asura_Environment_Renderer::Reset();
    delete g_pxUpdateVisibilityTask;
    g_pxUpdateVisibilityTask = NULL;
} // pdbx: the closing brace's line entry is line 149
// pdbx: overlap: the first line entry of Asura_Environment_Renderer::SetTexturePriorities is line 154, but line 152 is the first free one
// match: 0x0114BA60
// Asura_Environment_Renderer::SetTexturePriorities
void Asura_Environment_Renderer::SetTexturePriorities()
{
    const Asura_Vector_3 &xCameraPosition = *Asura_Camera::GetPosition();
    Asura_Vector_3 xCameraDirection;
    Asura_Camera::GetForwardVector(xCameraDirection, false);
    float fLoadingDistance = Asura_Texture_Streaming_System::GetLoadingDistance();
    float fZoomFactor = 1.0f / Asura_Camera::GetLODMetric();
    if (fZoomFactor > 1.0f) {
        fLoadingDistance = fLoadingDistance * fZoomFactor;
    }
    const float fLoadingDistanceSqd = fLoadingDistance * fLoadingDistance;
    const float fLoadingDistanceSqdRcp = 1.0f / fLoadingDistanceSqd;
    const unsigned int uNumberOfStrips = Asura_Environment_Renderer::GetNumberOfStrips();
    for (unsigned int u = 0u; u < uNumberOfStrips; ++u) {
        if (!s_pucStripVisibility[u]) {
            continue;
        }
        unsigned int uBasePriority = 10000u;

        const Asura_Bounding_Box &xAABB = Asura_Environment_Renderer::GetBoundingBox(u);
        Asura_Vector_3 xClosestPoint(
            Asura_Maths::ClampToRange<float>(xCameraPosition.GetX(), xAABB.MinX, xAABB.MaxX),
            Asura_Maths::ClampToRange<float>(xCameraPosition.GetY(), xAABB.MinY, xAABB.MaxY),
            Asura_Maths::ClampToRange<float>(xCameraPosition.GetZ(), xAABB.MinZ, xAABB.MaxZ));
        Asura_Vector_3 xToStrip = xClosestPoint - xCameraPosition;
        float fDistanceSqd = xToStrip.MagnitudeSquared();
        if (fDistanceSqd > fLoadingDistanceSqd) {
            continue;
        } else {
            if (fDistanceSqd > 9.99999975e-05f) {
                float fRecip = Asura_Maths::InvSqrt(fDistanceSqd);
                float fDot = Asura_Maths::Max<float>(0.0f, 1.0f + xToStrip * xCameraDirection * fRecip);
                float fPriority = Asura_Maths::Max<float>(0.0f, (1.0f - fDistanceSqd * fLoadingDistanceSqdRcp) * fDot) * 10000.0f;
                uBasePriority = Asura_Maths::FloatToInt(fPriority);
            } else {
                uBasePriority = uBasePriority << 1;
            }
        }




        if (uBasePriority == 0u) {
            continue;
        }
        for (unsigned int uTexturePass = 0u; uTexturePass < 2u; uTexturePass = uTexturePass + 1) {
            const Asura_MaterialResponse *pxMaterial = Asura_Environment_Renderer::GetMaterial(u, uTexturePass);







            if (pxMaterial != NULL) {

                Asura_Texture_Streaming_System::SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::TRANSPARENCY_MAP), uBasePriority << 2);
                Asura_Texture_Streaming_System::SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::ALBEDO_TEXTURE), uBasePriority * 3);
                Asura_Texture_Streaming_System::SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::DETAIL_MAP), uBasePriority << 1);
                Asura_Texture_Streaming_System::SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::NORMAL_MAP), uBasePriority << 1);
                Asura_Texture_Streaming_System::SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::DETAIL_NORMAL_MAP), uBasePriority << 1);
                Asura_Texture_Streaming_System::SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::PARALLAX_MAP), uBasePriority);
                Asura_Texture_Streaming_System::SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::ENVIRONMENT_MAP), uBasePriority);
                Asura_Texture_Streaming_System::SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::SELFILLUMINATION_MAP), uBasePriority);
                Asura_Texture_Streaming_System::SetTexturePriority(pxMaterial->GetTexture(Asura_MaterialResponse::SPECULAR_MAP), uBasePriority);
            }
        }

    }
}












































// match: 0x0114C2B0
// Asura_Environment_Renderer::GetStripOrderInformation
void Asura_Environment_Renderer::GetStripOrderInformation()
{
    const char *pzAssertString;
    unsigned int u;
    Asura_EnvironmentRenderer_Strip *pxStrip;
    const Asura_MaterialResponse *pxMaterial1;
    bool bIsTransparent;
    bool bIsWater;
    bool bIsDecal;
    bool bIsSolidAlpha;
    bool bIsOpaque;
    Asura_Environment_Renderer::s_uFirstTransparentStrip = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uFirstWaterStrip = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uFirstDecalStrip = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uFirstSolidAlphaStrip = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uFirstTransDecalStrip = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uEndTransparentStrips = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uEndWaterStrips = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uEndDecalStrips = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uEndSolidAlphaStrips = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uNumTransparentStrips = 0u;
    Asura_Environment_Renderer::s_uNumWaterStrips = 0u;
    Asura_Environment_Renderer::s_uNumDecalStrips = 0u;
    Asura_Environment_Renderer::s_uNumSolidAlphaStrips = 0u;
    Asura_Environment_Renderer::s_uNumOpaqueStrips = 0u;
    pzAssertString = "Environment Strips are out of order - does the level need re-exporting?";
    u = 0u;
    for (; u < Asura_Environment_Renderer::s_uNumberOfStrips; u = u + 1) {
        pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[u];

        pxMaterial1 = Asura_MaterialResponse_System::GetMaterialByHashID(pxStrip->m_auMaterialResponseHashIDs[0], true);

        bIsTransparent = false;
        bIsWater = false;
        bIsDecal = false;
        bIsSolidAlpha = false;
        bIsOpaque = false;

        if (pxMaterial1 == NULL) {
            if (Asura_Environment_Renderer::s_uFirstTransparentStrip != -1) {
                bIsTransparent = true;
            } else if (Asura_Environment_Renderer::s_uFirstWaterStrip != -1) {
                bIsWater = true;
            } else if (Asura_Environment_Renderer::s_uFirstDecalStrip != -1) {
                bIsDecal = true;
            } else if (Asura_Environment_Renderer::s_uFirstSolidAlphaStrip != -1) {
                bIsSolidAlpha = true;
            } else {
                bIsOpaque = true;
            }
        } else if (pxMaterial1->IsTransparent()) {
            if (pxMaterial1->GetSpecialFXMode() == Asura_MaterialResponse::SPECIALFX_MODE_WATER) {
                bIsWater = true;
            } else {
                bIsTransparent = true;
            }
        } else if (pxMaterial1->GetSpecialFXMode() == Asura_MaterialResponse::SPECIALFX_MODE_WATER) {
            bIsWater = true;
        } else if (pxMaterial1->GetIsDecal()) {
            bIsDecal = true;
        } else if (pxMaterial1->GetTexture(Asura_MaterialResponse::TRANSPARENCY_MAP) != -1) {
            bIsSolidAlpha = true;
        } else {
            bIsOpaque = true;
        }





























        if (bIsOpaque) {
            Asura_Environment_Renderer::s_uNumOpaqueStrips++;
            if (Asura_Environment_Renderer::s_uFirstTransparentStrip != 0xFFFFFFFFu || Asura_Environment_Renderer::s_uFirstWaterStrip != 0xFFFFFFFFu || Asura_Environment_Renderer::s_uFirstDecalStrip != 0xFFFFFFFFu || Asura_Environment_Renderer::s_uFirstSolidAlphaStrip != 0xFFFFFFFFu) {
                ASURA_ASSERT(false, pzAssertString);
            }
        }
        if (bIsSolidAlpha) {
            if (Asura_Environment_Renderer::s_uFirstSolidAlphaStrip == 0xFFFFFFFFu) {
                Asura_Environment_Renderer::s_uFirstSolidAlphaStrip = u;
            }
            Asura_Environment_Renderer::s_uNumSolidAlphaStrips++;


            if (Asura_Environment_Renderer::s_uFirstTransparentStrip != 0xFFFFFFFFu ||
                Asura_Environment_Renderer::s_uFirstWaterStrip != 0xFFFFFFFFu ||
                Asura_Environment_Renderer::s_uFirstDecalStrip != 0xFFFFFFFFu) {
                ASURA_ASSERT(false, pzAssertString);
            }
        }
        if (bIsDecal) {
            if (Asura_Environment_Renderer::s_uFirstDecalStrip == 0xFFFFFFFFu) {
                Asura_Environment_Renderer::s_uFirstDecalStrip = u;
            }
            if (Asura_Environment_Renderer::s_uFirstTransDecalStrip == 0xFFFFFFFFu) {
                if (pxMaterial1->GetBlendMode()) {
                    Asura_Environment_Renderer::s_uFirstTransDecalStrip = u;
                }
            }
            Asura_Environment_Renderer::s_uNumDecalStrips++;




            if (Asura_Environment_Renderer::s_uFirstTransparentStrip != 0xFFFFFFFFu ||
                Asura_Environment_Renderer::s_uFirstWaterStrip != 0xFFFFFFFFu) {
                ASURA_ASSERT(false, pzAssertString);
            }
        }
        if (bIsWater) {
            if (Asura_Environment_Renderer::s_uFirstWaterStrip == 0xFFFFFFFFu) {
                Asura_Environment_Renderer::s_uFirstWaterStrip = u;
            }
            Asura_Environment_Renderer::s_uNumWaterStrips++;



            if (Asura_Environment_Renderer::s_uFirstTransparentStrip != 0xFFFFFFFFu) {
                ASURA_ASSERT(false, pzAssertString);
            }
        }
        if (bIsTransparent) {
            if (Asura_Environment_Renderer::s_uFirstTransparentStrip == 0xFFFFFFFFu) {
                Asura_Environment_Renderer::s_uFirstTransparentStrip = u;
            }
            Asura_Environment_Renderer::s_uNumTransparentStrips++;
        }
    }

    Asura_Environment_Renderer::s_uEndTransparentStrips = Asura_Environment_Renderer::s_uFirstTransparentStrip + Asura_Environment_Renderer::s_uNumTransparentStrips;
    Asura_Environment_Renderer::s_uEndWaterStrips = Asura_Environment_Renderer::s_uFirstWaterStrip + Asura_Environment_Renderer::s_uNumWaterStrips;
    Asura_Environment_Renderer::s_uEndDecalStrips = Asura_Environment_Renderer::s_uFirstDecalStrip + Asura_Environment_Renderer::s_uNumDecalStrips;
    Asura_Environment_Renderer::s_uEndSolidAlphaStrips = Asura_Environment_Renderer::s_uFirstSolidAlphaStrip + Asura_Environment_Renderer::s_uNumSolidAlphaStrips;

    Asura_Environment_Renderer::s_bStripInformationGathered = true;
} // pdbx: the closing brace's line entry is line 430
// pdbx: overlap: the first line entry of Asura_Environment_Renderer::RenderZPrePass is line 434, but line 437 is the first free one
// match: 0x0114C890
// Asura_Environment_Renderer::RenderZPrePass
void Asura_Environment_Renderer::RenderZPrePass()
{
    unsigned int uCurrentIndexBuffer;
    unsigned int uCurrentVertexBuffer;
    const Asura_MaterialResponse *pxDefaultMaterial;
    unsigned int uCurrentMaterialHash;
    const Asura_MaterialResponse *pxMaterial1;
    unsigned int u;
    Asura_EnvironmentRenderer_Strip *pxStrip;
    if (!Asura_Environment_Renderer::s_bStripInformationGathered) {
        Asura_Environment_Renderer::GetStripOrderInformation();
    }
    if (!Asura_Environment_Renderer::GetNumberOfStrips()) {
        return;
    }
    Asura_Render::ApplyCameraSettings();
    if (!Asura_Environment_Renderer::Platform_ZPrePassSetup()) {
        return;
    }
    uCurrentIndexBuffer = 0xFFFFFFFF;
    uCurrentVertexBuffer = 0xFFFFFFFF;
    pxDefaultMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(0x5C13D641, true);
    uCurrentMaterialHash = 0u;
    pxMaterial1 = pxDefaultMaterial;
    u = 0u;
    for (; u < Asura_Environment_Renderer::s_uNumOpaqueStrips; u = u + 1) {
        if (!Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera(u)) {
            continue;
        }
        pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[u];
        if (uCurrentMaterialHash != pxStrip->m_auMaterialResponseHashIDs[0]) {
            uCurrentMaterialHash = pxStrip->m_auMaterialResponseHashIDs[0];
            pxMaterial1 = Asura_MaterialResponse_System::GetMaterialByHashID(uCurrentMaterialHash, true);
        }
        if (pxMaterial1 != NULL) {
            if (pxMaterial1->GetDontRender()) {
                continue;
            }
        } else {
            continue;
        }
        if (pxStrip->m_uIndexBufferId != uCurrentIndexBuffer) {
            uCurrentIndexBuffer = pxStrip->m_uIndexBufferId;
            Asura_Environment_Renderer::Platform_BindIndexBuffer(uCurrentIndexBuffer);
        }
        if (pxStrip->m_uVertexBufferId != uCurrentVertexBuffer) {

            uCurrentVertexBuffer = pxStrip->m_uVertexBufferId;
            Asura_Environment_Renderer::Platform_BindVertexBuffer(uCurrentVertexBuffer, ASURA_ENV_VERTEX_TYPE_ZPREPASS);
        }

        Asura_Environment_Renderer::Platform_ZPrePassRender(pxStrip, u);
    }

    Asura_Environment_Renderer::Platform_ZPrePassCleanup();

    Asura_Environment_Renderer::s_bEnvironmentZPrePassed = true;
}


// pdbx: overlap: the first line entry of Asura_Environment_Renderer::Render_ZPrePassSolidAlphaTestStrips is line 501, but line 498 is the first free one
// match: 0x0114CA70
// Asura_Environment_Renderer::Render_ZPrePassSolidAlphaTestStrips
void Asura_Environment_Renderer::Render_ZPrePassSolidAlphaTestStrips()
{
    unsigned int uCurrentIndexBuffer;
    unsigned int uCurrentVertexBuffer;
    const Asura_MaterialResponse *pxLastRenderedMaterial1;
    const Asura_MaterialResponse *pxLastRenderedMaterial2;
    const Asura_MaterialResponse *pxDefaultMaterial;
    const Asura_MaterialResponse *pxLastFoundMaterial1;
    const Asura_MaterialResponse *pxLastFoundMaterial2;
    unsigned int uLastFoundMaterial1HashID;
    unsigned int uLastFoundMaterial2HashID;
    unsigned int u;
    const Asura_EnvironmentRenderer_Strip *pxStrip;
    const Asura_MaterialResponse *pxMaterial1;
    const Asura_MaterialResponse *pxMaterial2;
    if (Asura_Environment_Renderer::s_uNumSolidAlphaStrips == 0u) {
        return;
    }
    Asura_Environment_Renderer::Platform_PassSpecificRenderSetup(ASURA_ENV_RENDER_TYPE_OPAQUE_ALPHATEST);
    uCurrentIndexBuffer = 0xFFFFFFFF;
    uCurrentVertexBuffer = 0xFFFFFFFF;
    pxLastRenderedMaterial1 = NULL;
    pxLastRenderedMaterial2 = NULL;
    pxDefaultMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(0x5C13D641, true);
    pxLastFoundMaterial1 = pxDefaultMaterial;
    pxLastFoundMaterial2 = pxDefaultMaterial;
    uLastFoundMaterial1HashID = 0u;
    uLastFoundMaterial2HashID = 0u;
    u = Asura_Environment_Renderer::s_uFirstSolidAlphaStrip;
    for (; u < Asura_Environment_Renderer::s_uEndSolidAlphaStrips; u = u + 1) {
        if (!Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera(u)) {
            continue;
        }
        pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[u];
        if (uLastFoundMaterial1HashID == pxStrip->m_auMaterialResponseHashIDs[0]) {
            pxMaterial1 = pxLastFoundMaterial1;
        } else {
            if (pxStrip->m_auMaterialResponseHashIDs[0] == 0u) {
                pxLastFoundMaterial1 = pxMaterial1 = pxDefaultMaterial;
            } else {
                pxLastFoundMaterial1 = pxMaterial1 = Asura_MaterialResponse_System::GetMaterialByHashID(pxStrip->m_auMaterialResponseHashIDs[0], true);
            }
            uLastFoundMaterial1HashID = pxStrip->m_auMaterialResponseHashIDs[0];
        }
        if (pxMaterial1 == NULL) {
            continue;
        }
        if (!Asura_Environment_Renderer::Platform_PerStripSetup(ASURA_ENV_RENDER_TYPE_OPAQUE_ALPHATEST, pxMaterial1, pxStrip, u)) {
            continue;
        }
        if (pxMaterial1->GetDontRender()) {
            continue;
        }
        Asura_Environment_Renderer::s_uNumberOfStripsRendered = Asura_Environment_Renderer::s_uNumberOfStripsRendered + 1;
        if (pxStrip->m_uIndexBufferId != uCurrentIndexBuffer) {

            uCurrentIndexBuffer = pxStrip->m_uIndexBufferId;
            Asura_Environment_Renderer::Platform_BindIndexBuffer(uCurrentIndexBuffer);
        }


        if (pxStrip->m_uVertexBufferId != uCurrentVertexBuffer) {

            uCurrentVertexBuffer = pxStrip->m_uVertexBufferId;
            Asura_Environment_Renderer::Platform_BindVertexBuffer(uCurrentVertexBuffer, ASURA_ENV_VERTEX_TYPE_ENV);
        }




        if (uLastFoundMaterial2HashID == pxStrip->m_auMaterialResponseHashIDs[1]) {

            pxMaterial2 = pxLastFoundMaterial2;

        } else {

            if (pxStrip->m_auMaterialResponseHashIDs[1] == 0u) {

                pxLastFoundMaterial2 = pxMaterial2 = pxDefaultMaterial;
            } else {

                pxLastFoundMaterial2 = pxMaterial2 = Asura_MaterialResponse_System::GetMaterialByHashID(pxStrip->m_auMaterialResponseHashIDs[1], true);
            }
            uLastFoundMaterial2HashID = pxStrip->m_auMaterialResponseHashIDs[1];
        }
        Asura_Environment_Renderer::Platform_PerStripRender(ASURA_ENV_RENDER_TYPE_OPAQUE_ALPHATEST, pxStrip, pxMaterial1, pxMaterial2, pxLastRenderedMaterial1, pxLastRenderedMaterial2, u);


    }
}






// match: 0x0114CDE0
// Asura_Environment_Renderer::RenderOpaque
void Asura_Environment_Renderer::RenderOpaque()
{
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_ENV)) {

        return;
    }

    Asura_CPUProfile_Renderer::SetName(27, "World Render");
    Asura_CPUProfile_Renderer::StartProfile(27);
    Asura_Environment_Renderer::RenderEnvironment(ASURA_ENV_RENDER_TYPE_OPAQUE);
    Asura_CPUProfile_Renderer::StopProfile(27);
} // pdbx: the closing brace's line entry is line 608
// pdbx: overlap: the first line entry of Asura_Environment_Renderer::RenderTransparent is line 611, but line 609 is the first free one
// match: 0x0114CE70
// Asura_Environment_Renderer::RenderTransparent
void Asura_Environment_Renderer::RenderTransparent()
{
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_ENV) || !Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_ENV_FORWARD)) {
        return;
    }
    Asura_CPUProfile_Renderer::SetName(27, "World Render");
    Asura_CPUProfile_Renderer::StartProfile(27);
    Asura_Environment_Renderer::RenderWater();
    Asura_Environment_Renderer::RenderEnvironment(ASURA_ENV_RENDER_TYPE_TRANSPARENT);
    Asura_CPUProfile_Renderer::StopProfile(27);
} // pdbx: the closing brace's line entry is line 621
// pdbx: overlap: the first line entry of Asura_Environment_Renderer::RenderEnvironment is line 624, but line 625 is the first free one
// match: 0x0114CF20
// Asura_Environment_Renderer::RenderEnvironment
void Asura_Environment_Renderer::RenderEnvironment(Asura_Environment_Renderer::ASURA_ENV_RENDER_TYPE eRenderType)
{
    if (!Asura_Environment_Renderer::s_bStripInformationGathered) {
        Asura_Environment_Renderer::GetStripOrderInformation();
    }
    unsigned int uNumberOfStrips = Asura_Environment_Renderer::GetNumberOfStrips();
    if (uNumberOfStrips == 0u) {
        return;
    }
    Asura_Environment_Renderer::UpdateVisibilityOfStrips();
    Asura_Environment_Renderer::s_bRefractiveStripsVisible = false;
    bool bTransparentStrips = (eRenderType == ASURA_ENV_RENDER_TYPE_TRANSPARENT);
    bool bSetDecalStateSetAfterZPrepass = true;
    unsigned int uStartStrip = 0u;
    unsigned int uEndStrip = 0u;
    if (bTransparentStrips) {
        if (Asura_Environment_Renderer::s_uNumTransparentStrips == 0u) {
            return;
        }
        uStartStrip = Asura_Environment_Renderer::s_uFirstTransparentStrip;
        uEndStrip = Asura_Environment_Renderer::s_uEndTransparentStrips;
        bool bTransparentStripsVisible = false;
        for (unsigned int uStripNo = uStartStrip; uStripNo < uEndStrip; ++uStripNo) {
            if (Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera(uStripNo)) {
                bTransparentStripsVisible = true;
                if (!Asura_Environment_Renderer::s_bRefractiveStripsVisible) {
                    const Asura_MaterialResponse *pxMaterial = Asura_Environment_Renderer::GetMaterial(uStripNo, 0u);
                    if (pxMaterial != NULL && pxMaterial->GetIsRefractive()) {
                        Asura_Environment_Renderer::s_bRefractiveStripsVisible = true;
                        break;
                    }
                }
            }
        }
        if (!bTransparentStripsVisible) {
            return;
        }
        bSetDecalStateSetAfterZPrepass = false;
    } else {
        uEndStrip = Asura_Environment_Renderer::s_uNumOpaqueStrips + Asura_Environment_Renderer::s_uNumSolidAlphaStrips + Asura_Environment_Renderer::s_uNumDecalStrips;
    }
    if (!Asura_Environment_Renderer::Platform_PreRenderSetup(eRenderType)) {
        return;
    }
    if (Asura_Environment_Renderer::s_bEnvironmentZPrePassed) {
        Asura_Environment_Renderer::Render_ZPrePassSolidAlphaTestStrips();
    }
    Asura_Environment_Renderer::Platform_PassSpecificRenderSetup(eRenderType);
    const Asura_MaterialResponse *pxLastRenderedMaterial1 = NULL;
    const Asura_MaterialResponse *pxLastRenderedMaterial2 = NULL;
    const Asura_MaterialResponse *pxDefaultMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(0x5C13D641, true);
    const Asura_MaterialResponse *pxLastFoundMaterial1 = pxDefaultMaterial;
    const Asura_MaterialResponse *pxLastFoundMaterial2 = pxDefaultMaterial;
    unsigned int uLastFoundMaterial1HashID = 0u;
    unsigned int uLastFoundMaterial2HashID = 0u;
    unsigned int uCurrentVertexBuffer = 0xFFFFFFFF;
    unsigned int uCurrentIndexBuffer = 0xFFFFFFFF;
    Asura_Environment_Renderer::s_uNumberOfStripsRendered = 0u;

    if (eRenderType == ASURA_ENV_RENDER_TYPE_OPAQUE) {
        for (; uStartStrip < Asura_Environment_Renderer::s_uNumOpaqueStrips; ++uStartStrip) {
            if (!Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera(uStartStrip)) {
                continue;
            }
            const Asura_EnvironmentRenderer_Strip *pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[uStartStrip];
            const Asura_MaterialResponse *pxMaterial1;
            if (uLastFoundMaterial1HashID == pxStrip->m_auMaterialResponseHashIDs[0]) {
                pxMaterial1 = pxLastFoundMaterial1;
            } else {
                if (pxStrip->m_auMaterialResponseHashIDs[0] == 0u) {
                    pxLastFoundMaterial1 = pxMaterial1 = pxDefaultMaterial;
                } else {
                    pxLastFoundMaterial1 = pxMaterial1 = Asura_MaterialResponse_System::GetMaterialByHashID(pxStrip->m_auMaterialResponseHashIDs[0], true);
                }
                uLastFoundMaterial1HashID = pxStrip->m_auMaterialResponseHashIDs[0];
            }
            if (pxMaterial1 == NULL) {
                continue;
            }
            if (!Asura_Environment_Renderer::Platform_PerStripSetup(ASURA_ENV_RENDER_TYPE_OPAQUE, pxMaterial1, pxStrip, uStartStrip)) {
                continue;
            }
            if (pxMaterial1->GetDontRender()) {
                continue;
            }
            Asura_Environment_Renderer::s_uNumberOfStripsRendered++;
            if (pxStrip->m_uIndexBufferId != uCurrentIndexBuffer) {
                uCurrentIndexBuffer = pxStrip->m_uIndexBufferId;
                Asura_Environment_Renderer::Platform_BindIndexBuffer(uCurrentIndexBuffer);
            }
            if (pxStrip->m_uVertexBufferId != uCurrentVertexBuffer) {
                uCurrentVertexBuffer = pxStrip->m_uVertexBufferId;
                Asura_Environment_Renderer::Platform_BindVertexBuffer(uCurrentVertexBuffer, ASURA_ENV_VERTEX_TYPE_ENV);
            }
            const Asura_MaterialResponse *pxMaterial2;
            if (uLastFoundMaterial2HashID == pxStrip->m_auMaterialResponseHashIDs[1]) {
                pxMaterial2 = pxLastFoundMaterial2;
            } else {
                if (pxStrip->m_auMaterialResponseHashIDs[1] == 0u) {
                    pxLastFoundMaterial2 = pxMaterial2 = pxDefaultMaterial;
                } else {
                    pxLastFoundMaterial2 = pxMaterial2 = Asura_MaterialResponse_System::GetMaterialByHashID(pxStrip->m_auMaterialResponseHashIDs[1], true);
                }
                uLastFoundMaterial2HashID = pxStrip->m_auMaterialResponseHashIDs[1];
            }
            Asura_Environment_Renderer::Platform_RenderOpaqueStrip(pxStrip, pxMaterial1, pxMaterial2, pxLastRenderedMaterial1, pxLastRenderedMaterial2, uStartStrip);
        }
    }

    for (unsigned int u = uStartStrip; u < uEndStrip; ++u) {
        if (!Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera(u)) {
            continue;
        }
        if (Asura_Environment_Renderer::s_bEnvironmentZPrePassed) {
            if (Asura_Environment_Renderer::IsSolidAlphaTestStrip(u)) {
                continue;
            }
            if (bSetDecalStateSetAfterZPrepass) {
                if (Asura_Environment_Renderer::IsDecalStrip(u)) {
                    Asura_Environment_Renderer::Platform_PassSpecificRenderSetup(ASURA_ENV_RENDER_TYPE_DECAL);
                    bSetDecalStateSetAfterZPrepass = false;
                }
            }
        }
        const Asura_EnvironmentRenderer_Strip *pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[u];
        const Asura_MaterialResponse *pxMaterial1;
        if (uLastFoundMaterial1HashID == pxStrip->m_auMaterialResponseHashIDs[0]) {
            pxMaterial1 = pxLastFoundMaterial1;
        } else {
            if (pxStrip->m_auMaterialResponseHashIDs[0] == 0u) {
                pxLastFoundMaterial1 = pxMaterial1 = pxDefaultMaterial;
            } else {
                pxLastFoundMaterial1 = pxMaterial1 = Asura_MaterialResponse_System::GetMaterialByHashID(pxStrip->m_auMaterialResponseHashIDs[0], true);
            }
            uLastFoundMaterial1HashID = pxStrip->m_auMaterialResponseHashIDs[0];
        }
        if (pxMaterial1 == NULL) {
            continue;
        }
        if (!Asura_Environment_Renderer::Platform_PerStripSetup(eRenderType, pxMaterial1, pxStrip, u)) {
            continue;
        }
        if (bTransparentStrips != pxMaterial1->IsTransparent()) {
            continue;
        }
        if (pxMaterial1->GetDontRender()) {
            continue;
        }
        Asura_Environment_Renderer::s_uNumberOfStripsRendered++;
        if (pxStrip->m_uIndexBufferId != uCurrentIndexBuffer) {
            uCurrentIndexBuffer = pxStrip->m_uIndexBufferId;
            Asura_Environment_Renderer::Platform_BindIndexBuffer(uCurrentIndexBuffer);
        }
        if (pxStrip->m_uVertexBufferId != uCurrentVertexBuffer) {
            uCurrentVertexBuffer = pxStrip->m_uVertexBufferId;
            Asura_Environment_Renderer::Platform_BindVertexBuffer(uCurrentVertexBuffer, ASURA_ENV_VERTEX_TYPE_ENV);
        }
        const Asura_MaterialResponse *pxMaterial2;
        if (uLastFoundMaterial2HashID == pxStrip->m_auMaterialResponseHashIDs[1]) {
            pxMaterial2 = pxLastFoundMaterial2;
        } else {
            if (pxStrip->m_auMaterialResponseHashIDs[1] == 0u) {
                pxLastFoundMaterial2 = pxMaterial2 = pxDefaultMaterial;
            } else {
                pxLastFoundMaterial2 = pxMaterial2 = Asura_MaterialResponse_System::GetMaterialByHashID(pxStrip->m_auMaterialResponseHashIDs[1], true);
            }
            uLastFoundMaterial2HashID = pxStrip->m_auMaterialResponseHashIDs[1];
        }
        Asura_Environment_Renderer::Platform_PerStripRender(eRenderType, pxStrip, pxMaterial1, pxMaterial2, pxLastRenderedMaterial1, pxLastRenderedMaterial2, u);
    }

    Asura_Environment_Renderer::Platform_PostRenderCleanup(eRenderType);
    Asura_Environment_Renderer::s_bEnvironmentZPrePassed = false;
}

































































































































































// pdbx: overlap: the first line entry of Asura_Environment_Renderer::RenderWater is line 961, but line 958 is the first free one
// match: 0x0114D960
// Asura_Environment_Renderer::RenderWater
void Asura_Environment_Renderer::RenderWater()
{
    if (Asura_Environment_Renderer::s_uNumWaterStrips == 0u) {
        return;
    }
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_WATER)) {
        return;
    }
    bool bWaterFound = false;
    for (unsigned int u = Asura_Environment_Renderer::s_uFirstWaterStrip; u < Asura_Environment_Renderer::s_uEndWaterStrips; ++u) {
        if (Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera(u)) {
            bWaterFound = true;
            break;
        }
    }
    if (!bWaterFound) {
        return;
    }
    if (!Asura_Environment_Renderer::Platform_RenderWaterSetup()) {
        return;
    }
    unsigned int uCurrentVertexBuffer = 0xFFFFFFFF;
    unsigned int uCurrentIndexBuffer = 0xFFFFFFFF;
    const Asura_MaterialResponse *pxDefaultMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(0x5C13D641, true);
    const Asura_MaterialResponse *pxLastFoundMaterial1 = pxDefaultMaterial;
    const Asura_MaterialResponse *pxLastFoundMaterial2 = pxDefaultMaterial;
    unsigned int uLastFoundMaterial1HashID = 0u;
    unsigned int uLastFoundMaterial2HashID = 0u;
    for (unsigned int u = Asura_Environment_Renderer::s_uFirstWaterStrip; u < Asura_Environment_Renderer::s_uEndWaterStrips; ++u) {
        if (!Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera(u)) {
            continue;
        }
        Asura_EnvironmentRenderer_Strip *pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[u];
        const Asura_MaterialResponse *pxMaterial1;
        if (uLastFoundMaterial1HashID == pxStrip->m_auMaterialResponseHashIDs[0]) {
            pxMaterial1 = pxLastFoundMaterial1;
        } else {
            if (pxStrip->m_auMaterialResponseHashIDs[0] == 0u) {
                pxLastFoundMaterial1 = pxMaterial1 = pxDefaultMaterial;
            } else {
                pxLastFoundMaterial1 = pxMaterial1 = Asura_MaterialResponse_System::GetMaterialByHashID(pxStrip->m_auMaterialResponseHashIDs[0], true);
            }
            uLastFoundMaterial1HashID = pxStrip->m_auMaterialResponseHashIDs[0];
        }
        if (pxMaterial1 != NULL) {
            if (pxMaterial1->GetDontRender()) {
                continue;
            }
            const Asura_MaterialResponse *pxMaterial2;
            if (uLastFoundMaterial2HashID == pxStrip->m_auMaterialResponseHashIDs[1]) {
                pxMaterial2 = pxLastFoundMaterial2;
            } else {
                if (pxStrip->m_auMaterialResponseHashIDs[1] == 0u) {
                    pxLastFoundMaterial2 = pxMaterial2 = pxDefaultMaterial;
                } else {
                    pxLastFoundMaterial2 = pxMaterial2 = Asura_MaterialResponse_System::GetMaterialByHashID(pxStrip->m_auMaterialResponseHashIDs[1], true);
                }
                uLastFoundMaterial2HashID = pxStrip->m_auMaterialResponseHashIDs[1];
            }

            if (pxStrip->m_uIndexBufferId != uCurrentIndexBuffer) {

                uCurrentIndexBuffer = pxStrip->m_uIndexBufferId;
                Asura_Environment_Renderer::Platform_BindIndexBuffer(uCurrentIndexBuffer);
            }


            if (pxStrip->m_uVertexBufferId != uCurrentVertexBuffer) {

                uCurrentVertexBuffer = pxStrip->m_uVertexBufferId;
                Asura_Environment_Renderer::Platform_BindVertexBuffer(uCurrentVertexBuffer, ASURA_ENV_VERTEX_TYPE_WATER);
            }


            if (Asura_Environment_Renderer::Platform_RenderWaterStrip(pxStrip, pxMaterial1, pxMaterial2, u)) {

                Asura_Environment_Renderer::s_uNumberOfStripsRendered = Asura_Environment_Renderer::s_uNumberOfStripsRendered + 1;
            }
        }
    }

    Asura_Environment_Renderer::Platform_RenderWaterCleanup();
}











































// match: 0x0114DC90
// Asura_Environment_Renderer::RenderToShadowCubemap
bool Asura_Environment_Renderer::RenderToShadowCubemap(const Asura_RenderPhotonData &xRenderData, Asura_AMatrix4x4 *pxViewProjectionMatrix, int iCubeMapFace)
{
    if (!Asura_Environment_Renderer::Platform_ShadowPreRenderSetup(&xRenderData, pxViewProjectionMatrix, true)) {
        return false;
    }
    bool bFoundAlphaTestStrip = false;
    bool bRenderedAnything = false;
    Asura_Environment_Renderer::Platform_ShadowSetupPass(ASURA_ENV_VERTEX_TYPE_SHADOW_OPAQUE, false, pxViewProjectionMatrix);
    unsigned int uCurrentVertexBuffer = 0xFFFFFFFF;
    unsigned int uCurrentIndexBuffer = 0xFFFFFFFF;
    for (xRenderData.FirstEnvShadowCaster(); xRenderData.GetCurrentEnvShadowCaster(); xRenderData.NextEnvShadowCaster()) {
        const Asura_EnvShadowCaster *pxCaster = xRenderData.GetCurrentEnvShadowCaster();
        if (pxCaster->ShouldRenderForCubemapFace(iCubeMapFace)) {
            const unsigned int uStripIndex = pxCaster->GetPrimitivesID();
            if (Asura_Environment_Renderer::IsSolidAlphaTestStrip(uStripIndex)) {
                bFoundAlphaTestStrip = true;
                break;
            }
            if (!Asura_Environment_Renderer::ShouldStripCastShadow(uStripIndex)) {
                continue;
            }
            Asura_EnvironmentRenderer_Strip *pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[uStripIndex];
            if (pxStrip->m_uIndexBufferId != uCurrentIndexBuffer) {
                uCurrentIndexBuffer = pxStrip->m_uIndexBufferId;
                Asura_Environment_Renderer::Platform_BindIndexBuffer(uCurrentIndexBuffer);
            }
            if (pxStrip->m_uVertexBufferId != uCurrentVertexBuffer) {
                uCurrentVertexBuffer = pxStrip->m_uVertexBufferId;
                Asura_Environment_Renderer::Platform_BindVertexBuffer(uCurrentVertexBuffer, ASURA_ENV_VERTEX_TYPE_SHADOW_OPAQUE);
            }
            Asura_Environment_Renderer::Platform_RenderShadowStrip(pxStrip, NULL, uStripIndex, ASURA_ENV_VERTEX_TYPE_SHADOW_OPAQUE, false);
            if (pxStrip->m_uNumberOfTriangles > 0u) {
                bRenderedAnything = true;
            }
        }
    }

    bool bAlphaSetup = false;
    if (bFoundAlphaTestStrip) {
        if (Asura_Environment_Renderer::Platform_ShadowSetupPass(ASURA_ENV_VERTEX_TYPE_SHADOW_ALPHA, false, pxViewProjectionMatrix)) {
            bAlphaSetup = true;
            uCurrentVertexBuffer = 0xFFFFFFFF;
            uCurrentIndexBuffer = 0xFFFFFFFF;
            unsigned int uCurrentMaterialHash = 0u;
            const Asura_MaterialResponse *pxMaterial1 = NULL;
            for (; xRenderData.GetCurrentEnvShadowCaster(); xRenderData.NextEnvShadowCaster()) {
                const Asura_EnvShadowCaster *pxCaster = xRenderData.GetCurrentEnvShadowCaster();
                if (pxCaster->ShouldRenderForCubemapFace(iCubeMapFace)) {
                    const unsigned int uStripIndex = pxCaster->GetPrimitivesID();
                    if (!Asura_Environment_Renderer::ShouldStripCastShadow(uStripIndex)) {
                        continue;
                    }
                    Asura_EnvironmentRenderer_Strip *pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[uStripIndex];
                    if (uCurrentMaterialHash != pxStrip->m_auMaterialResponseHashIDs[0]) {
                        uCurrentMaterialHash = pxStrip->m_auMaterialResponseHashIDs[0];
                        pxMaterial1 = Asura_MaterialResponse_System::GetMaterialByHashID(uCurrentMaterialHash, true);
                    }
                    if (pxMaterial1 == NULL) {
                        continue;
                    }
                    if (pxStrip->m_uIndexBufferId != uCurrentIndexBuffer) {
                        uCurrentIndexBuffer = pxStrip->m_uIndexBufferId;
                        Asura_Environment_Renderer::Platform_BindIndexBuffer(uCurrentIndexBuffer);
                    }
                    if (pxStrip->m_uVertexBufferId != uCurrentVertexBuffer) {
                        uCurrentVertexBuffer = pxStrip->m_uVertexBufferId;
                        Asura_Environment_Renderer::Platform_BindVertexBuffer(uCurrentVertexBuffer, ASURA_ENV_VERTEX_TYPE_SHADOW_ALPHA);
                    }
                    Asura_Environment_Renderer::Platform_RenderShadowStrip(pxStrip, pxMaterial1, uStripIndex, ASURA_ENV_VERTEX_TYPE_SHADOW_ALPHA, false);
                    if (pxStrip->m_uNumberOfTriangles > 0u) {
                        bRenderedAnything = true;
                    }
                }
            }
        }
    }

    Asura_Environment_Renderer::Platform_RenderShadowCleanup(bAlphaSetup, false);

    return bRenderedAnything;
}













































// pdbx: overlap: the first line entry of Asura_Environment_Renderer::RenderToShadowProjector is line 1218, but line 1215 is the first free one
// match: 0x0114E1D0
// Asura_Environment_Renderer::RenderToShadowProjector
void Asura_Environment_Renderer::RenderToShadowProjector(const Asura_RenderPhotonData &xRenderData, Asura_AMatrix4x4 *pxViewProjectionMatrix)
{
    if (!Asura_Environment_Renderer::Platform_ShadowPreRenderSetup(&xRenderData, pxViewProjectionMatrix, false)) {
        return;
    }
    bool bFoundAlphaTestStrip = false;
    Asura_Environment_Renderer::Platform_ShadowSetupPass(ASURA_ENV_VERTEX_TYPE_SHADOW_OPAQUE, false, pxViewProjectionMatrix);
    unsigned int uCurrentVertexBuffer = 0xFFFFFFFF;
    unsigned int uCurrentIndexBuffer = 0xFFFFFFFF;
    for (xRenderData.FirstEnvShadowCaster(); xRenderData.GetCurrentEnvShadowCaster(); xRenderData.NextEnvShadowCaster()) {
        const Asura_EnvShadowCaster *pxCaster = xRenderData.GetCurrentEnvShadowCaster();
        const unsigned int uStripIndex = pxCaster->GetPrimitivesID();
        if (Asura_Environment_Renderer::IsSolidAlphaTestStrip(uStripIndex)) {
            bFoundAlphaTestStrip = true;
            break;
        }
        if (!Asura_Environment_Renderer::ShouldStripCastShadow(uStripIndex)) {
            continue;
        }
        Asura_EnvironmentRenderer_Strip *pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[uStripIndex];
        if (pxStrip->m_uIndexBufferId != uCurrentIndexBuffer) {
            uCurrentIndexBuffer = pxStrip->m_uIndexBufferId;
            Asura_Environment_Renderer::Platform_BindIndexBuffer(uCurrentIndexBuffer);
        }
        if (pxStrip->m_uVertexBufferId != uCurrentVertexBuffer) {
            uCurrentVertexBuffer = pxStrip->m_uVertexBufferId;
            Asura_Environment_Renderer::Platform_BindVertexBuffer(uCurrentVertexBuffer, ASURA_ENV_VERTEX_TYPE_SHADOW_OPAQUE);
        }
        Asura_Environment_Renderer::Platform_RenderShadowStrip(pxStrip, NULL, uStripIndex, ASURA_ENV_VERTEX_TYPE_SHADOW_OPAQUE, false);
    }

    bool bAlphaSetup = false;
    if (bFoundAlphaTestStrip) {
        if (Asura_Environment_Renderer::Platform_ShadowSetupPass(ASURA_ENV_VERTEX_TYPE_SHADOW_ALPHA, false, pxViewProjectionMatrix)) {
            bAlphaSetup = true;
            uCurrentVertexBuffer = 0xFFFFFFFF;
            uCurrentIndexBuffer = 0xFFFFFFFF;
            unsigned int uCurrentMaterialHash = 0u;
            const Asura_MaterialResponse *pxMaterial1 = NULL;
            for (; xRenderData.GetCurrentEnvShadowCaster(); xRenderData.NextEnvShadowCaster()) {
                const Asura_EnvShadowCaster *pxCaster = xRenderData.GetCurrentEnvShadowCaster();
                const unsigned int uStripIndex = pxCaster->GetPrimitivesID();
                if (!Asura_Environment_Renderer::ShouldStripCastShadow(uStripIndex)) {
                    continue;
                }
                Asura_EnvironmentRenderer_Strip *pxStrip = &Asura_Environment_Renderer::s_pxEnvironmentStrips[uStripIndex];
                if (uCurrentMaterialHash != pxStrip->m_auMaterialResponseHashIDs[0]) {
                    uCurrentMaterialHash = pxStrip->m_auMaterialResponseHashIDs[0];
                    pxMaterial1 = Asura_MaterialResponse_System::GetMaterialByHashID(uCurrentMaterialHash, true);
                }
                if (pxMaterial1 == NULL) {
                    continue;
                }
                if (pxStrip->m_uIndexBufferId != uCurrentIndexBuffer) {
                    uCurrentIndexBuffer = pxStrip->m_uIndexBufferId;
                    Asura_Environment_Renderer::Platform_BindIndexBuffer(uCurrentIndexBuffer);
                }
                if (pxStrip->m_uVertexBufferId != uCurrentVertexBuffer) {
                    uCurrentVertexBuffer = pxStrip->m_uVertexBufferId;
                    Asura_Environment_Renderer::Platform_BindVertexBuffer(uCurrentVertexBuffer, ASURA_ENV_VERTEX_TYPE_SHADOW_ALPHA);
                }
                Asura_Environment_Renderer::Platform_RenderShadowStrip(pxStrip, pxMaterial1, uStripIndex, ASURA_ENV_VERTEX_TYPE_SHADOW_ALPHA, false);
            }
        }
    }

    Asura_Environment_Renderer::Platform_RenderShadowCleanup(bAlphaSetup, false);
}







































// pdbx: overlap: the first line entry of Asura_Environment_Renderer::RenderToCSMShadow is line 1328, but line 1325 is the first free one
// match: 0x0114E510
// Asura_Environment_Renderer::RenderToCSMShadow
void Asura_Environment_Renderer::RenderToCSMShadow(const unsigned int uMap, Asura_AMatrix4x4 *pxViewProjectionMatrix)
{

















































































































}




// match: 0x0114E540
unsigned int Asura_Environment_Renderer::GetNumberOfStrips() { return Asura_Environment_Renderer::Platform_GetNumberOfStrips(); }



// match: 0x0114E590
void Asura_Environment_Renderer::PrefetchStrip(unsigned int uStrip) { Asura_Environment_Renderer::Platform_PrefetchStrip(uStrip); }



// match: 0x0114E5E0
unsigned int Asura_Environment_Renderer::GetFlags(unsigned int uStrip) { return Asura_Environment_Renderer::GetStrip(uStrip).m_uFlags; }



// match: 0x0114E6F0
const Asura_Bounding_Box &Asura_Environment_Renderer::GetBoundingBox(unsigned int uStrip) { return Asura_Environment_Renderer::Platform_GetBoundingBox(uStrip); }



// match: 0x0114E740
const Asura_MaterialResponse *Asura_Environment_Renderer::GetMaterial(unsigned int uStrip, unsigned int uPass) { return Asura_Environment_Renderer::Platform_GetMaterial(uStrip, uPass); }


// match: 0x0114E7A0
unsigned int Asura_Environment_Renderer::GetNumberOfIndices(unsigned int uStrip)
{
    if (uStrip < Asura_Environment_Renderer::GetNumberOfStrips())
    {
        return s_pxEnvironmentStrips[uStrip].m_uNumberOfIndices;
    }
    ASURA_ASSERT(false, "Request of an invalid strip");
    return 0u;
}
// match: 0x0114E870
unsigned int Asura_Environment_Renderer::GetNumberOfVertices(unsigned int uStrip)
{
    if (uStrip < Asura_Environment_Renderer::GetNumberOfStrips())
    {
        return s_pxEnvironmentStrips[uStrip].m_uNumberOfVertices;
    }
    ASURA_ASSERT(false, "Request of an invalid strip");
    return 0u;
}


class Asura_EnvironmentBVHHelper {
public:
    // match: 0x0114EBA0
    Asura_EnvironmentBVHHelper() {}
    // match: 0x0114F8D0
    unsigned int GetNumberOfItems() { return Asura_Environment_Renderer::GetNumberOfStrips(); }

    // match: 0x0114F920
    void GetAABB(unsigned int uIndex, Asura_Bounding_Box &xAABB) { xAABB = Asura_Environment_Renderer::GetBoundingBox(uIndex); }


    // match: 0x0114F9B0
    void ReorderItems(unsigned int *puNewOrder)
    {
        ASURA_ASSERT(false, "Code bug: we're not meant to be reordering this BVH");
    }
};

// match: 0x0114E940
void Asura_Environment_Renderer::MarkStripAsVisible(unsigned int uStrip)
{
    s_pucStripVisibility[uStrip] = 0xFF;
}

// match: 0x0114E980
void Asura_Environment_Renderer::CreateBVH()
{
    ASURA_ASSERT(!s_uNumStripsForVisibility, "BVH has already been created");
    const unsigned int uNumStrips = Asura_Environment_Renderer::GetNumberOfStrips();
    Asura_Environment_Renderer::s_uNumStripsForVisibility = uNumStrips;
    Asura_Environment_Renderer::s_uStripVisibilityQueryFrameCount = 0u;


    Asura_Environment_Renderer::s_pucStripVisibility = new unsigned char[uNumStrips];
    Asura_Environment_Renderer::s_pucStripCSMVis = new unsigned char[uNumStrips];

    Asura_Environment_Renderer::s_pxPrimitivesBVH = new Asura_StaticBVH;
    Asura_EnvironmentBVHHelper xHelper;
    Asura_StaticBVH_Creator xCreate(*Asura_Environment_Renderer::s_pxPrimitivesBVH, xHelper, false);
}

// pdbx: overlap: the first line entry of Asura_Environment_Renderer::Update is line 1538, but line 1559 is the first free one
// match: 0x0114EBE0
// Asura_Environment_Renderer::Update
void Asura_Environment_Renderer::Update()
{
    Asura_CPUProfile_Renderer::SetName(27, "World Render");
    Asura_CPUProfile_Renderer::StartProfile(27);
    const unsigned int uNumStrips = Asura_Environment_Renderer::GetNumberOfStrips();
    const unsigned int uFrameNumber = Asura_Timers::GetFrameNumber();
    if (uNumStrips != 0u && Asura_Environment_Renderer::s_uStripVisibilityQueryFrameCount != uFrameNumber) {
        if (g_pxUpdateVisibilityTask != NULL) {
            g_pxUpdateVisibilityTask->SubmitTask();
        }
        Asura_Environment_Renderer::s_uStripVisibilityQueryFrameCount = uFrameNumber;
    }
    Asura_CPUProfile_Renderer::StopProfile(27);
} // pdbx: the closing brace's line entry is line 1556




// pdbx: overlap: the first line entry of Asura_Environment_Renderer::DoVisibilityTask is line 1559, but line 1578 is the first free one
// match: 0x0114ECA0
// Asura_Environment_Renderer::DoVisibilityTask
void Asura_Environment_Renderer::DoVisibilityTask()
{
    Asura_Mem::Set(Asura_Environment_Renderer::s_pucStripVisibility, 0, Asura_Environment_Renderer::s_uNumStripsForVisibility);
    Asura_Environment_Renderer::s_pxPrimitivesBVH->TestVisibility(Asura_Environment_Renderer::MarkStripAsVisible);
} // pdbx: the closing brace's line entry is line 1563
// pdbx: overlap: the first line entry of Asura_Environment_Renderer::UpdateVisibilityOfStrips is line 1566, but line 1586 is the first free one
// match: 0x0114ED10
// Asura_Environment_Renderer::UpdateVisibilityOfStrips
void Asura_Environment_Renderer::UpdateVisibilityOfStrips()
{
    if (g_pxUpdateVisibilityTask != NULL) {
        g_pxUpdateVisibilityTask->YieldUntilTaskFinished();
    }
} // pdbx: the closing brace's line entry is line 1571
// pdbx: overlap: the first line entry of Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera is line 1574, but line 1595 is the first free one
// match: 0x0114ED70
// Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera
bool Asura_Environment_Renderer::IsStripVisibleFromCurrentCamera(const unsigned int uStripIndex)
{
    return s_pucStripVisibility[uStripIndex] != 0;
}

