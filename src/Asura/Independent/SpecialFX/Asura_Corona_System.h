#pragma once
#include "Core/Asura_Mempool.h"

class Asura_Bounding_Box;
class Asura_Corona;
template <typename T> class Asura_DynamicBVH;
#include "Rendering/Asura_Colour.h"
#include "Core/Asura_DynamicBVH.h"
class Asura_Vector_3;
// vtable: 0x0195BF0C
class Asura_CoronaFunctor {
public:
    // match: 0x00EB16A0
    virtual ~Asura_CoronaFunctor() { } // vtable +0x00
    virtual void Execute(Asura_Corona &) = 0; // vtable +0x04
protected:
    // match: 0x00EB15E0
    Asura_CoronaFunctor() { }
private:
    Asura_CoronaFunctor(const Asura_CoronaFunctor &);
    Asura_CoronaFunctor &operator=(const Asura_CoronaFunctor &);
};
// pdbx: 0x12722, 56 bytes
class Asura_Corona {
public:
    float GetNearFadeDistance() const;
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Vector_3 m_xDirection;
    union {
        /* 0x0018 */ unsigned int m_uFlags;
        struct {
            /* 0x0018:0 */ unsigned int m_bIsHidden : 1;
            /* 0x0018:1 */ unsigned int m_bUseDirectionEffect : 1;
            /* 0x0018:2 */ unsigned int m_bScaleWithDistance : 1;
            /* 0x0018:3 */ unsigned int m_bDoNotFadeOutWithDistance : 1;
            /* 0x0018:4 */ unsigned int m_bDoNotFadeOutNear : 1;
        };
    };
    /* 0x001C */ float m_fRadius;
    /* 0x0020 */ int m_iTextureIndex;
    /* 0x0024 */ float m_fRed;
    /* 0x0028 */ float m_fGreen;
    /* 0x002C */ float m_fBlue;
    /* 0x0030 */ float m_fVolumetricDepthScale;
    void Render();
    void SetPreRenderFunctor(Asura_CoronaFunctor *pxFunctor) { m_pxPreRenderFunctor = pxFunctor; } // match: 0x00EB1510
    void SetColour(const Asura_RGBA &xColour) { m_fRed = xColour.m_fR; m_fGreen = xColour.m_fG; m_fBlue = xColour.m_fB; } // match: 0x00EB1250
protected:
    /* 0x0034 */ Asura_CoronaFunctor *m_pxPreRenderFunctor;
};
// pdbx: 0x12753, 1 bytes
class Asura_Corona_System {
    friend class Asura_Corona;
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void Render();
    static int CreateCorona();
    static int CopyCorona(int iSrcHandle);
    static void DestroyCorona(int &iHandle);
    // match: 0x00EB12C0
    static Asura_Corona *GetCoronaPointer(int iHandle) { return s_pxCoronaPool->GetPointer(iHandle); }
    static void SetPosition(const int iHandle, const Asura_Vector_3 &xPosition);
    static bool GetPosition(const int, Asura_Vector_3 &);
    static void SetDirection(const int iHandle, const Asura_Vector_3 &xDirection);
    static void SetRadius(const int iHandle, float fRadius);
    static bool GetRadius(const int, float &);
    static void SetTextureIndex(const int iHandle, int iTextureIndex);
    static void SetColour(const int iHandle, const float fRed, const float fGreen, const float fBlue);
    static void SetFlag_UseDirectionEffect(const int iHandle, bool bStatus);
    static void SetFlag_Hidden(const int iHandle, const bool bStatus);
    static void SetFlag_DontFadeWithDistance(const int iHandle, const bool bStatus);
    static void SetFlag_DontFadeNear(const int iHandle, const bool bStatus);
    static void SetVolumetricDepthScale(const int iHandle, float fVolumetricDepthScale);
    static float GetDefaultVolumetricDepthScale();
private:
    static void UpdateBVH(Asura_Corona &xCorona);
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_RenderStart();
    static void Platform_RenderCorona(const Asura_Corona *, unsigned int);
    static void Platform_RenderEnd();
    static Asura_TrackingHandlePool<Asura_Corona> *s_pxCoronaPool;
    static Asura_DynamicBVH<Asura_Corona> s_xBVH;
    static bool s_bCoronaListHasChanged;
};
// guess: CoronaBVH_BBRetrievalWrapper: out-of-line functions in Asura_Corona_System.cpp (1)
// pdbx: 0x1C556, 1 bytes
class CoronaBVH_BBRetrievalWrapper {
public:
    static void GetAABB(Asura_Corona &xCorona, Asura_Bounding_Box &xAABB);
};

// guess: CoronaBVH_RenderWrapper: out-of-line functions in Asura_Corona_System.cpp (1)
// pdbx: 0x1C55B, 1 bytes
class CoronaBVH_RenderWrapper {
public:
    void operator()(Asura_Corona &xCorona);
};













































// match: 0x00B98480
inline void Asura_Corona_System::SetPosition(const int iHandle, const Asura_Vector_3 &xPosition)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_xPosition = xPosition;
    UpdateBVH(*pxCorona);
}









// match: 0x00B98500
inline void Asura_Corona_System::SetDirection(const int iHandle, const Asura_Vector_3 &xDirection)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_xDirection = xDirection;
}
// match: 0x00D37800
inline void Asura_Corona_System::SetRadius(const int iHandle, float fRadius)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_fRadius = fRadius;
    UpdateBVH(*pxCorona);
}









// match: 0x00D37880
inline void Asura_Corona_System::SetTextureIndex(const int iHandle, int iTextureIndex)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_iTextureIndex = iTextureIndex;
}
// match: 0x00D378F0
inline void Asura_Corona_System::SetColour(const int iHandle, const float fRed, const float fGreen, const float fBlue)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_fRed = fRed;
    pxCorona->m_fGreen = fGreen;
    pxCorona->m_fBlue = fBlue;
}
// match: 0x00D37980
inline void Asura_Corona_System::SetFlag_UseDirectionEffect(const int iHandle, bool bStatus)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_bUseDirectionEffect = bStatus;
}
// match: 0x00DB5230
inline void Asura_Corona_System::SetFlag_Hidden(const int iHandle, const bool bStatus)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_bIsHidden = bStatus;
}
// match: 0x00D37A00
inline void Asura_Corona_System::SetFlag_DontFadeWithDistance(const int iHandle, const bool bStatus)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_bDoNotFadeOutWithDistance = bStatus;
}
// match: 0x011E8F10
inline void Asura_Corona_System::SetFlag_DontFadeNear(const int iHandle, const bool bStatus)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_bDoNotFadeOutNear = bStatus;
}
// match: 0x00DB49F0
inline void Asura_Corona_System::SetVolumetricDepthScale(const int iHandle, float fVolumetricDepthScale)
{
    Asura_Corona *pxCorona = s_pxCoronaPool->GetPointer(iHandle);
    if (!pxCorona) { return; }

    pxCorona->m_fVolumetricDepthScale = fVolumetricDepthScale;
}
