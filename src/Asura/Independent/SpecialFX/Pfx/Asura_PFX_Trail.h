#pragma once

#include "Collections/Deprecated/Asura_RingBuffer.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "SpecialFX/Pfx/Asura_PFX_Source.h"

class Asura_AVector3;
class Asura_Bounding_Box;
template <typename T> class Asura_Collection_Vector;
class Asura_HermiteSpline;
class Asura_Matrix_3x3;
class Asura_PFX_Effect;
class Asura_PFX_Trail_Template;
class Asura_Photon;
class Asura_RGBA;
template <typename T> class Asura_Spline;
class Asura_Vector_3;

// guess: Asura_PFX_Trail_Element: read by 6 modules; narrowest common header (6 readers)
// pdbx: 0x1C295, 32 bytes
class Asura_PFX_Trail_Element {
public:
    /* 0x0000 */ Asura_AVector3 m_xPosition;
    /* 0x0010 */ Asura_AVector3 m_xDirection;
};

// pdbx: 0x1327A, 44 bytes
class Asura_PFX_Trail {
public:
    Asura_PFX_Trail(const Asura_PFX_Trail_Template *pxTemplate);
    ~Asura_PFX_Trail();
    void InitialiseFromSpline(const Asura_Spline<Asura_Vector_3> *pxSpline);
    void InitialiseFromRay(const Asura_AVector3 &xStartPos, const Asura_AVector3 &xDir, const float fLength);
    void Update(const bool bShouldAge);
    void UpdatePosition(const Asura_AVector3 &xPos, const Asura_Matrix_3x3 *pxOri);
    void Reset(const Asura_AVector3 &xStartPos, const Asura_AVector3 &xDir);
    void Restart();
    void SetPath(const Asura_Vector_3 *pxPositions, const unsigned int uNumPositions, const Asura_Vector_3 *pxDirections);
    // match: 0x01214050
    const Asura_RingBuffer<Asura_PFX_Trail_Element,0> &GetElements() const { return m_xElements; }
    const Asura_PFX_Trail_Template *GetTemplate() const;
    bool IsFinished() const;
    // match: 0x01214090
    float GetAge() const { return m_fAge; }
    // match: 0x012140D0
    float GetReleaseTimer() const { return m_fReleaseTimer; }
    void Teleport(const Asura_AVector3 &xDelta);
    float GetAlpha() const;
    // match: 0x01214DD0
    void SetAlpha(const float fAlpha) { m_fAlpha = fAlpha; }
    // match: 0x012161C0
    void *GetPlatformRenderData() const { return m_pPlatformRenderData; }
    // match: 0x01214920
    void SetPlatformRenderData(void *pRenderData) { m_pPlatformRenderData = pRenderData; }
    void Platform_PrepareRenderData(const unsigned int uCameraFlags, ASURA_PFX_RENDER_TYPE eRenderType, const Asura_RGBA &xLightColour);
    void *PrepareRenderData(const unsigned int uCameraFlags, ASURA_PFX_RENDER_TYPE eRenderType, void *pUser, Asura_AVector3 &xCameraPos, void *(__cdecl *AllocateCallback)(void *, unsigned int, unsigned int), void (__cdecl *AddTrailVerticesCallback)(void *, const Asura_AVector3 &, Asura_AVector3 &, const float, const float)) const;
protected:
    void AddElement(const Asura_AVector3 &xPos, const Asura_AVector3 &xDir);
    void InsertElement(const Asura_AVector3 &xPos, const Asura_AVector3 &xDelta, const Asura_AVector3 &xDir, const Asura_AVector3 &xPrevDir, const float fProportion, const Asura_HermiteSpline *pxSpline);
    Asura_PFX_Trail_Element *GetLastElement();
    /* 0x0000 */ float m_fAge;
    /* 0x0004 */ float m_fReleaseTimer;
    /* 0x0008 */ float m_fAlpha;
    /* 0x000C */ const Asura_PFX_Trail_Template *m_pxTemplate;
    /* 0x0010 */ Asura_RingBuffer<Asura_PFX_Trail_Element,0> m_xElements;
    /* 0x0028 */ void *m_pPlatformRenderData;
public:
    static void ResetRenderedCount();
    static unsigned int GetRenderedCount();
    static void AddToTrailElementsRendered(unsigned int);
private:
    static unsigned int s_uNumTrailElementsRendered;
};

// pdbx: 0x1324F, 80 bytes, vtable 0x019A3594
class Asura_PFX_Trail_Source : public Asura_PFX_Source {
public:
    typedef Asura_PFX_Source PARENT;
    Asura_PFX_Trail_Source(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash);
    virtual ~Asura_PFX_Trail_Source();
    virtual void Update(bool bVisible, const Asura_Spline<Asura_Vector_3> *pxSpline);
    virtual void Render();
    virtual void Stop(bool bImmediate);
    virtual void Restart();
    virtual void ExpandBoundingBox(Asura_Bounding_Box &xOutputBB, const float fEffectLifeTime) const;
    virtual bool IsRunning() const;
    virtual void SetPosAndOri(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 *pxOri, const bool bForceMoveParticles);
    virtual void SetAge(const float fAgeInSeconds);
    // match: 0x012146C0
    virtual void Pregenerate(const float fEffectLifetime) {}
    // match: 0x01214700
    virtual void UpdatePhotons(Asura_Collection_Vector<Asura_Photon *> &xPhotons, unsigned int &uPhotonIndex) const {}
    virtual bool GetRandomSpawnPosition(Asura_Vector_3 &xPosition, float fTime) const;
    virtual unsigned int GetRenderSortKey(const unsigned int uSourceIndex) const;
    void SetMaxTrails(unsigned int uNumTrails);
    void DeleteTrails();
    // match: 0x01200BC0
    void SetSpawningFromParticles(bool bEnabled) { m_bSpawningFromParticles = bEnabled; }
    void AddTrail(const Asura_AVector3 &xPosition);
    void RemoveTrail(unsigned int uTrailIndex);
    void RemoveAllTrails();
    void UpdateTrail(unsigned int uTrailIndex, const Asura_AVector3 &xPosition);
    void SetRay(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xPath);
    void SetPath(const Asura_Vector_3 *pxPositions, const unsigned int uNumPositions, const Asura_Vector_3 *pxDirections);
    const Asura_PFX_Trail_Template *GetTrailTemplate() const;
    void ClaimPlatformRenderdata(unsigned int uIndex);
    void SetAlpha(float fAlpha);
protected:
    /* 0x003C */ Asura_PFX_Trail **m_ppxTrails;
    /* 0x0040 */ unsigned int m_uNumTrails;
    /* 0x0044 */ unsigned int m_uNumActiveTrails;
    /* 0x0048 */ bool m_bSpawningFromParticles;
    /* 0x0049 */ bool m_bSpawnedFromSpline;
    /* 0x004A */ bool m_bSetExternally;
    /* 0x004C */ const Asura_PFX_Trail_Template *m_pxTemplate;
};
