#include "Rendering\Asura_SortedRender.h"
#include "Animation\Asura_Animation.h"
#include "Animation\Asura_Hierarchy.h"
#include "Camera\Asura_Camera.h"
#include "Core\Asura_TextureFlags.h"
#include "Debugging\Asura_CPUProfile_Renderer.h"
#include <stdlib.h>

// data: 0x01BE2808
bool Asura_SortedRender::s_bActive = false;
// data: 0x01BE280C
int Asura_SortedRender::s_iQueueSize = 0;
// data: 0x01BE2000
Asura_SortedRenderItem *Asura_SortedRender::s_apxRenderQueue[ASURA_SORTEDRENDER_QUEUESIZE];
// data: 0x01BE1FFC
Asura_SortedRender_CustomRenderer *Asura_SortedRender::s_pxCustomRendererStack = NULL;
// data: 0x01BE1FF8
Asura_SortedRender_CustomRenderer *Asura_SortedRender::s_pxCustomRendererList = NULL;
// data: 0x01BE2810
unsigned int Asura_SortedRender::s_uStorageUsed = 0;
// data: 0x01BD1FF8
char Asura_SortedRender::s_acRenderItemStorage[ASURA_SORTEDRENDER_STORAGESIZE];
// data: 0x01A30018
int Asura_SortedRender::s_iFirstTransparentItem = -1;
// data: 0x01BE2809
bool Asura_SortedRender::s_bTransparentPass = false;
// data: 0x01BE280A
bool Asura_SortedRender::s_bIsInstancingOn = false;
// data: 0x01BE280B
bool Asura_SortedRender::s_bIsFirstInstanceObject = false;
// data: 0x01BE2814
int Asura_SortedRender::s_iCurrentInstanceStrip = 0;
// data: 0x01BE2818
int Asura_SortedRender::s_iCurrentInstanceCamera = 0;
// data: 0x01BE281C
int Asura_SortedRender::s_iCurrentInstanceObject = 0;
// data: 0x01BE2820
int Asura_SortedRender::s_iCurrentInstanceNumStrips = 0;
// data: 0x01BE2824
int Asura_SortedRender::s_iCurrentInstanceNumObjects = 0;
// data: 0x01BE2800
static unsigned int g_uMaxSortedRenderStorageUsed = 0;
// data: 0x01BE2804
static int g_iMaxSortedRenderQueueSize = 0;

void SetSortedRenderItemZoneHashID(Asura_SortedRenderItem *pxItem);
void SetHandlersForSortedRenderer(const Asura_SortedRenderItem *pxItem);

























// match: 0x0116F330
Asura_SortedRender_CustomRenderer::Asura_SortedRender_CustomRenderer()
{
    m_pxStackPrevious = NULL;
    m_pxNextToRender = NULL;
    m_bIsInRenderList = false;
}
// match: 0x0116F510
void Asura_SortedRender_CustomRenderer::ClearFromRender()
{
    Asura_SortedRender_CustomRenderer *pxNextRenderer;
    for (Asura_SortedRender_CustomRenderer *pxRenderer = this; pxRenderer != NULL; pxRenderer = pxNextRenderer) {
        pxNextRenderer = pxRenderer->m_pxNextToRender;
        pxRenderer->m_pxNextToRender = NULL;
        pxRenderer->m_bIsInRenderList = false;
    }
}

// match: 0x0116F580
void Asura_SortedRender_CustomRenderer::AddToStack(Asura_SortedRender_CustomRenderer *&pxStackPrevious, Asura_SortedRender_CustomRenderer *&pxPrevRender)
{
    ASURA_ASSERT(m_pxStackPrevious == NULL, "Tried to push a custom renderer twice");
    ASURA_ASSERT(!m_bIsInRenderList, "Tried to push a custom renderer twice");
    if (m_pxStackPrevious != NULL) {
        return;
    }
    m_pxStackPrevious = pxStackPrevious;
    pxStackPrevious = this;
    if (!m_bIsInRenderList) {
        m_bIsInRenderList = true;
        m_pxNextToRender = pxPrevRender;
        pxPrevRender = this;
    }
}
// match: 0x0116F6E0
void Asura_SortedRender::PushCustomRenderer(Asura_SortedRender_CustomRenderer *pxCustomRenderer) { pxCustomRenderer->AddToStack(s_pxCustomRendererStack, s_pxCustomRendererList); }


// match: 0x0116F740
void Asura_SortedRender::PopCustomRenderer()
{
    ASURA_ASSERT(s_pxCustomRendererStack, "Called PopCustomRenderer when nothing on the stack");
    if (s_pxCustomRendererStack == NULL) {
        return;
    }
    Asura_SortedRender_CustomRenderer *pxCustomRenderer = s_pxCustomRendererStack;
    s_pxCustomRendererStack = pxCustomRenderer->m_pxStackPrevious;
    pxCustomRenderer->m_pxStackPrevious = NULL;
}



// match: 0x0116F820
void Asura_SortedRender::Start()
{
    ASURA_ASSERT(!s_bActive, "");
    s_bActive = true;
    s_iQueueSize = 0;
    s_uStorageUsed = 0;
    s_iFirstTransparentItem = -1;
    s_bTransparentPass = false;
}


// match: 0x0116F900
void Asura_SortedRender::End()
{
    ASURA_ASSERT(s_bActive, "");
    if (!s_bActive) {
        return;
    }
    s_bActive = false;
    if (s_iQueueSize == 0) {
        return;
    }
    Asura_CPUProfile_Renderer::SetName(28, "Entity Render");
    Asura_CPUProfile_Renderer::StartProfile(28);
    qsort(s_apxRenderQueue, s_iQueueSize, sizeof(Asura_SortedRenderItem *), CompareItems);
    s_bTransparentPass = false;
    s_iFirstTransparentItem = -1;
    unsigned int uLastObjectHashID = 0;
    int iObjectListStart = 0;
    int iCurrentListLength = 0;
    bool bIsInstancingEnabled = Asura_Hierarchy_System::IsInstancingEnabled();
    Platform_BeginRender();
    {
        for (int i = 0; i < s_iQueueSize; i++) {
            const bool bTransparent = (s_apxRenderQueue[i]->m_uSortKey & 0x80000000) != 0;
            if (bTransparent && s_iFirstTransparentItem < 0) {
                s_iFirstTransparentItem = i;
            }
            if (!bIsInstancingEnabled) {
                s_apxRenderQueue[i]->RenderItem();
            } else {
                unsigned int uObjectHashID = s_apxRenderQueue[i]->m_uSecondSortKey;
                if (uObjectHashID == 0) {
                    Platform_RenderItems(iObjectListStart, iCurrentListLength);
                    iCurrentListLength = 0;
                    uLastObjectHashID = 0;
                    Platform_RenderItems(i, 1);
                } else if (uObjectHashID != uLastObjectHashID) {
                    if (uLastObjectHashID != 0) {
                        Platform_RenderItems(iObjectListStart, iCurrentListLength);
                    }
                    iObjectListStart = i;
                    iCurrentListLength = 1;
                    uLastObjectHashID = uObjectHashID;
                } else {
                    iCurrentListLength++;
                }
            }
        }
        if (bIsInstancingEnabled) {
            Platform_RenderItems(iObjectListStart, iCurrentListLength);
        }
    }
    if (s_pxCustomRendererList != NULL) {
        for (Asura_SortedRender_CustomRenderer *pxRenderer = s_pxCustomRendererList; pxRenderer != NULL; pxRenderer = pxRenderer->m_pxNextToRender) {
            pxRenderer->RenderOpaque();
        }
    }
    Platform_EndRender();
    Asura_CPUProfile_Renderer::StopProfile(28);
}

































// match: 0x0116FC50
int Asura_SortedRender::CompareItems(const void *pItem1, const void *pItem2)
{
    const Asura_SortedRenderItem *const pxItem1 = *static_cast<const Asura_SortedRenderItem *const *>(pItem1);
    const Asura_SortedRenderItem *const pxItem2 = *static_cast<const Asura_SortedRenderItem *const *>(pItem2);
    const unsigned int uSortKey1 = pxItem1->m_uSortKey;
    const unsigned int uSortKey2 = pxItem2->m_uSortKey;
    const unsigned int uSecondSortKey1 = pxItem1->m_uSecondSortKey;
    const unsigned int uSecondSortKey2 = pxItem2->m_uSecondSortKey;
    return (uSortKey1 < uSortKey2) ? -1 : ((uSortKey1 == uSortKey2) ? ((uSecondSortKey1 < uSecondSortKey2) ? -1 : ((uSecondSortKey1 == uSecondSortKey2) ? 0 : 1)) : 1);
}








// match: 0x0116FD50
void Asura_SortedRender::RenderTransparentItems()
{
    Asura_CPUProfile_Renderer::SetName(28, "Entity Render");
    Asura_CPUProfile_Renderer::StartProfile(28);
    if (s_iQueueSize > 0 && s_iFirstTransparentItem >= 0) {
        s_bTransparentPass = true;
        Platform_BeginRender();
        {
            for (int i = s_iFirstTransparentItem; i < s_iQueueSize; i++) {
                s_apxRenderQueue[i]->RenderItem();
            }
        }
        if (s_pxCustomRendererList != NULL) {
            for (Asura_SortedRender_CustomRenderer *pxRenderer = s_pxCustomRendererList; pxRenderer != NULL; pxRenderer = pxRenderer->m_pxNextToRender) {
                pxRenderer->RenderTransparent();
            }
            s_pxCustomRendererList->ClearFromRender();
            s_pxCustomRendererList = NULL;
        }
        Platform_EndRender();
        s_bTransparentPass = false;
        s_iFirstTransparentItem = -1;
    } else {
        s_bTransparentPass = true;
        if (s_pxCustomRendererList != NULL) {
            for (Asura_SortedRender_CustomRenderer *pxRenderer = s_pxCustomRendererList; pxRenderer != NULL; pxRenderer = pxRenderer->m_pxNextToRender) {
                pxRenderer->RenderTransparent();
            }
            s_pxCustomRendererList->ClearFromRender();
            s_pxCustomRendererList = NULL;
        }
        s_bTransparentPass = false;
    }
    Asura_CPUProfile_Renderer::StopProfile(28);
}


















// match: 0x0116FF20
void *Asura_SortedRender::AllocateSpace(unsigned int uSize)
{
    ASURA_ASSERT(uSize>=sizeof(Asura_SortedRenderItem) && uSize < ASURA_SORTEDRENDER_STORAGESIZE, "");
    if (uSize + s_uStorageUsed > ASURA_SORTEDRENDER_STORAGESIZE || s_iQueueSize >= ASURA_SORTEDRENDER_QUEUESIZE) {



        ASURA_ASSERT(uSize+s_uStorageUsed <= ASURA_SORTEDRENDER_STORAGESIZE, "Not enough space to store details of all items that need to be sorted.");
        ASURA_ASSERT(s_iQueueSize < ASURA_SORTEDRENDER_QUEUESIZE, "Too many items to sort this frame");
        End();
        Start();
    }
    Asura_SortedRenderItem *pxReturn = static_cast<Asura_SortedRenderItem *>(static_cast<void *>(&s_acRenderItemStorage[s_uStorageUsed]));
    s_uStorageUsed += uSize;
    g_uMaxSortedRenderStorageUsed = Asura_Maths::Max<unsigned int>(g_uMaxSortedRenderStorageUsed, s_uStorageUsed);
    g_iMaxSortedRenderQueueSize = Asura_Maths::Max<int>(g_iMaxSortedRenderQueueSize, s_iQueueSize);
    s_apxRenderQueue[s_iQueueSize++] = pxReturn;
    return pxReturn;
}










// match: 0x011705C0
void SetSortedRenderItemZoneHashID(Asura_SortedRenderItem *pxItem)
{
}




































































// match: 0x01170150
void Asura_SortedRender::AddAnimation(Asura_Animation *pxAnimation, unsigned int uCamVisFlags, unsigned int uRenderFlags)
{
    ASURA_ASSERT(s_bActive, "");
    if (!s_bActive) return;

    const Asura_Hierarchy_Skin *pxSkin = pxAnimation->GetSkin(0);
    ASURA_ASSERT(pxSkin, "");

    if (s_pxCustomRendererStack != NULL && s_pxCustomRendererStack->ShouldReplaceAsuraRender(pxAnimation)) {

        return;
    }






    const bool bAlpha = (1.0f != pxAnimation->GetAlpha()) || pxSkin->HasAnyTransparentMaterials(pxAnimation->GetRespectMaterialOverrides());



    Asura_SortedRenderItem_Type eType = pxSkin->IsSkinnedModel() ? ASURA_SORTEDRENDERITEM_TYPE_ANIMATION_SMOOTH_SKIN : ASURA_SORTEDRENDERITEM_TYPE_ANIMATION_HIERARCHICAL;


    if (bAlpha) {


        unsigned int uCamBit = 1 << (Asura_Camera::GetNumberOfCameras() - 1);
        for (int iCam = Asura_Camera::GetNumberOfCameras(); iCam--; uCamBit >>= 1) {


            if (!(uCamBit & uCamVisFlags)) continue;



            if (Asura_Hierarchy_System::ShouldJustRenderForCurCam() && iCam != static_cast<int>(Asura_Camera::GetCameraIndex())) {

                continue;
            }


            Asura_SortedRenderItem_Animation *pxAnimItem = static_cast<Asura_SortedRenderItem_Animation *>(AllocateSpace(sizeof(Asura_SortedRenderItem_Animation)));
            ASURA_ASSERT(pxAnimItem, "");

            pxAnimItem->m_eType = eType;
            pxAnimItem->m_pxAnimation = pxAnimation;
            pxAnimItem->m_uCamVisFlags = uCamBit;
            pxAnimItem->m_uRenderFlags = uRenderFlags;

            SetSortedRenderItemZoneHashID(pxAnimItem);

            pxAnimItem->SetupDepthSortKey(iCam, pxAnimation->GetPosition(), true);
        }
    }
    else {



































        Asura_SortedRenderItem_Animation *pxAnimItem = static_cast<Asura_SortedRenderItem_Animation *>(AllocateSpace(sizeof(Asura_SortedRenderItem_Animation)));
        ASURA_ASSERT(pxAnimItem, "");

            pxAnimItem->m_eType = eType;
            pxAnimItem->m_pxAnimation = pxAnimation;
            pxAnimItem->m_uCamVisFlags = uCamVisFlags;
            pxAnimItem->m_uRenderFlags = uRenderFlags;

            SetSortedRenderItemZoneHashID(pxAnimItem);

            const int iSortKey = pxSkin->Platform_GetTextureIndex();
            pxAnimItem->SetupSortKey(iSortKey, bAlpha);

            if (Asura_Hierarchy_System::IsInstancingEnabled()) {


                const unsigned int uSecondSortKey = pxSkin->GetHashID();
                pxAnimItem->SetupSecondSortKey(uSecondSortKey);
            }
    }
}





















































































// match: 0x011705F0
void Asura_SortedRenderItem::SetupDepthSortKey(int iCam, const Asura_Vector_3 &xPos, bool bAlpha)
{
    Asura_Camera::SetCameraIndex(iCam);
    float fDistance = (xPos - *Asura_Camera::GetPosition()).Magnitude();
    if (fDistance > 2000000.0f) {
        fDistance = 2000000.0f;
    }
    if (bAlpha) {
        m_uSortKey = 0x7FFFFFFF - Asura_Maths::FloatToInt(fDistance * 1000.0f);
    } else {
        m_uSortKey = Asura_Maths::FloatToInt(fDistance * 1000.0f);
    }
    if (bAlpha) {
        m_uSortKey |= 0x80000000;
    }
    m_uSecondSortKey = 0;
}












// match: 0x01170850
void Asura_SortedRenderItem::SetupSortKey(int iTexID, bool bAlpha)
{



    ASURA_ASSERT(-1 == ASURA_TEXTURE_NONE && ASURA_TEXTURE_NONE <= iTexID, "");
    unsigned int uSortKey = iTexID + 1;
    uSortKey |= (Platform_GetSortBias() << 16);
    if (bAlpha) {
        uSortKey |= 0x80000000;
    }
    m_uSortKey = uSortKey;
    m_uSecondSortKey = 0;
}














// match: 0x01170950
void Asura_SortedRenderItem::SetupSecondSortKey(unsigned int uKey)
{
    m_uSecondSortKey = uKey;
}
// match: 0x011709A0
// stop: relocation CRC: ucIgnore scope 6, ours 5; one more scope before the assert, no PDB block or line entry shows whose
void Asura_SortedRenderItem::RenderItem() const {
    switch (m_eType) {
    case ASURA_SORTEDRENDERITEM_TYPE_ANIMATION_SMOOTH_SKIN:
    case ASURA_SORTEDRENDERITEM_TYPE_ANIMATION_HIERARCHICAL:

            static_cast<const Asura_SortedRenderItem_Animation *>(this)->Render();

        break;
    default:


















        ASURA_ASSERT(false, "Invalid item type.");
        break;
    }
}





// match: 0x01170B00
void SetHandlersForSortedRenderer(const Asura_SortedRenderItem *pxItem)
{
}





// match: 0x01170A80
void Asura_SortedRenderItem_Animation::Render() const
{
    SetHandlersForSortedRenderer(this);
    Asura_Hierarchy_System::Render(m_pxAnimation, m_uCamVisFlags, m_uRenderFlags);
}
