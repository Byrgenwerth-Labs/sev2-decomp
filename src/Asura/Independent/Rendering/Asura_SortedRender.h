#pragma once

#define ASURA_SORTEDRENDER_QUEUESIZE 512
#define ASURA_SORTEDRENDER_STORAGESIZE 65536

class Asura_Animation;
class Asura_Vector_3;

enum Asura_SortedRenderItem_Type {
    ASURA_SORTEDRENDERITEM_TYPE_SHAPE_unused_in_retail = 0,
    ASURA_SORTEDRENDERITEM_TYPE_ANIMATION_SMOOTH_SKIN = 1,
    ASURA_SORTEDRENDERITEM_TYPE_ANIMATION_HIERARCHICAL = 2,
    ASURA_SORTEDRENDERITEM_TYPE_TOOLSMESH = 3,
    ASURA_SORTEDRENDERITEM_TYPE_TOOLSCUBOID = 4,
    ASURA_SORTEDRENDERITEM_NUM_TYPES = 5
};

struct Asura_SortedRenderItem {
    void RenderItem() const;
    void SetupSortKey(int, bool);
    void SetupDepthSortKey(int, const Asura_Vector_3 &, bool);
    void SetupSecondSortKey(unsigned int);
    unsigned int Platform_GetSortBias() const;
    Asura_SortedRenderItem_Type m_eType;
    unsigned int m_uSortKey;
    unsigned int m_uSecondSortKey;
};

struct Asura_SortedRenderItem_Animation : public Asura_SortedRenderItem {
    void Render() const;
    Asura_Animation *m_pxAnimation;
    unsigned int m_uCamVisFlags;
    unsigned int m_uRenderFlags;
};

// vtable: 0x01999F10
class Asura_SortedRender_CustomRenderer {
    friend class Asura_SortedRender;
public:
    Asura_SortedRender_CustomRenderer();
    // match: 0x0116F4D0
    virtual ~Asura_SortedRender_CustomRenderer() {}
    // match: 0x0116F3A0
    virtual bool ShouldReplaceAsuraRender(Asura_Animation *pxAnimation) { return false; }
    // match: 0x0116F3E0
    virtual void RenderOpaque() {}
    // match: 0x0116F420
    virtual void RenderTransparent() {}

private:
    Asura_SortedRender_CustomRenderer *m_pxStackPrevious;
    Asura_SortedRender_CustomRenderer *m_pxNextToRender;
    bool m_bIsInRenderList;
    void AddToStack(Asura_SortedRender_CustomRenderer *&, Asura_SortedRender_CustomRenderer *&);
    void ClearFromRender();
};

class Asura_SortedRender {
public:
    static void Start();
    static void End();
    static void RenderTransparentItems();
    // match: 0x00B79DD0
    static bool IsTransparentPass() { return s_bTransparentPass; }











    // match: 0x011E5CC0
    static void SetTransparentPass(bool bIsTansparentPASS) { s_bTransparentPass = bIsTansparentPASS; }

    // match: 0x00BC8720
    static bool IsActive() { return s_bActive; }
    static void AddAnimation(Asura_Animation *, unsigned int, unsigned int);
    static void SetObjectInstancing(bool);
    static void SetIsFirstInstanceObject(bool);
    static void SetCurrentInstanceStrip(int);
    static void SetCurrentInstanceCamera(int);
    static void SetCurrentInstanceObject(int);
    static void SetCurrentInstanceNumStrips(int);
    static void SetCurrentInstanceNumObjects(int);
    static bool GetIsFirstInstanceObject();


























    // match: 0x00BC8760
    static bool IsObjectInstanced() { return s_bIsInstancingOn; }
    // match: 0x00BC87A0
    static int GetCurrentInstanceStrip() { return s_iCurrentInstanceStrip; }
    static int GetCurrentInstanceCamera();
    static int GetCurrentInstanceObject();
    static int GetCurrentInstanceNumStrips();
    static int GetCurrentInstanceNumObjects();
    static bool IsLastInstancedStrip();
    static bool IsLastInstancedObject();
    static void PushCustomRenderer(Asura_SortedRender_CustomRenderer *);
    static void PopCustomRenderer();

protected:
    static void *AllocateSpace(unsigned int);
    static void Platform_BeginRender();
    static void Platform_EndRender();
    static void Platform_RenderItems(int, int);
    static bool s_bActive;
    static int s_iQueueSize;
    static Asura_SortedRenderItem *s_apxRenderQueue[512];
    static Asura_SortedRender_CustomRenderer *s_pxCustomRendererStack;
    static Asura_SortedRender_CustomRenderer *s_pxCustomRendererList;
    static unsigned int s_uStorageUsed;
    static char s_acRenderItemStorage[65536];
    static int CompareItems(const void *, const void *);
    static int s_iFirstTransparentItem;
    static bool s_bTransparentPass;
    static bool s_bIsInstancingOn;
    static bool s_bIsFirstInstanceObject;
    static int s_iCurrentInstanceStrip;
    static int s_iCurrentInstanceCamera;
    static int s_iCurrentInstanceObject;
    static int s_iCurrentInstanceNumStrips;
    static int s_iCurrentInstanceNumObjects;
};
