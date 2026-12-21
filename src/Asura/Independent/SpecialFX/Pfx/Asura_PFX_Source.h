#pragma once

#include "SpecialFX/Pfx/Asura_PFX_Volume.h"

class Asura_Bounding_Box;
template <typename T> class Asura_Collection_Vector;
template <typename T> class Asura_Graph;
class Asura_Matrix_3x3;
class Asura_PFX_Effect;
class Asura_PFX_Particle;
class Asura_PFX_Particle_Template;
class Asura_PFX_Source_Template;
class Asura_PFX_Trail_Source;
class Asura_Photon;
class Asura_RGBA;
class Asura_RandomGenerator;
template <typename T> class Asura_Spline;
class Asura_Vector_3;

// vtable: 0x019A29AC
// pdbx: 0x93E3, 60 bytes, vtable 0x019A29AC
class Asura_PFX_Source {
public:
    typedef Asura_Collection_Vector<Asura_Photon *> PhotonCollection;
    // match: 0x011FB590
    Asura_PFX_Source(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash)
        : m_pxEffect(pxEffect), m_uTemplateNameHash(uTemplateNameHash), m_xPosition(xPosition), m_xDirection(xDirection)
    {
    }
    // match: 0x011FB6A0
    virtual ~Asura_PFX_Source() {} // vtable +0x00
    virtual void Update(bool, const Asura_Spline<Asura_Vector_3> *) = 0; // vtable +0x04
    virtual void Render() = 0; // vtable +0x08
    virtual void Stop(bool) = 0; // vtable +0x0C
    virtual void Restart() = 0; // vtable +0x10
    virtual void ExpandBoundingBox(Asura_Bounding_Box &, const float) const = 0; // vtable +0x14
    virtual bool IsRunning() const = 0; // vtable +0x18
    virtual void SetPosAndOri(const Asura_Vector_3 &, const Asura_Matrix_3x3 *, const bool) = 0; // vtable +0x1C
    virtual void SetAge(const float) = 0; // vtable +0x20
    virtual void Pregenerate(const float) = 0; // vtable +0x24
    virtual void UpdatePhotons(Asura_Collection_Vector<Asura_Photon *> &, unsigned int &) const = 0; // vtable +0x28
    virtual bool GetRandomSpawnPosition(Asura_Vector_3 &, float) const = 0; // vtable +0x2C
    virtual unsigned int GetRenderSortKey(const unsigned int) const = 0; // vtable +0x30
    const Asura_Vector_3 &GetPosition() const;
protected:
    // match: 0x011FDA60
    Asura_RandomGenerator *GetRNG() const { return Asura_Random::GetSharedGenerator(); }
    /* 0x0004 */ Asura_PFX_Effect *m_pxEffect;
    /* 0x0008 */ unsigned int m_uTemplateNameHash;
    /* 0x000C */ Asura_Vector_3 m_xPosition;
    /* 0x0018 */ Asura_Matrix_3x3 m_xDirection;
};

// vtable: 0x019A296C
// pdbx: 0x94E0, 140 bytes, vtable 0x019A296C
class Asura_PFX_Particle_Source : public Asura_PFX_Source {
public:
    typedef Asura_PFX_Source PARENT;
    Asura_PFX_Particle_Source(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash, const Asura_PFX_Volume &xVolume);
    virtual ~Asura_PFX_Particle_Source();
    virtual void Update(bool bVisible, const Asura_Spline<Asura_Vector_3> *pxSpline);
    virtual void Render();
    virtual void Stop(bool bImmediate);
    virtual void Restart();
    virtual void ExpandBoundingBox(Asura_Bounding_Box &xOutputBB, const float fEffectLifeTime) const;
    // match: 0x011FB6E0
    virtual bool IsRunning() const { return m_uNumParticles > 0; }
    virtual void SetPosAndOri(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 *pxOri, const bool bForceMoveParticles);
    virtual void SetAge(const float fAgeInSeconds);
    virtual void Pregenerate(const float fEffectLifetime);
    virtual void UpdatePhotons(Asura_Collection_Vector<Asura_Photon *> &xPhotons, unsigned int &uPhotonIndex) const;
    virtual bool GetRandomSpawnPosition(Asura_Vector_3 &xPosition, float fTime) const;
    virtual unsigned int GetRenderSortKey(const unsigned int uSourceIndex) const;
    void SetTrailSource(Asura_PFX_Trail_Source *pxTrailSource);
    // match: 0x011F01A0
    unsigned int GetNumParticles() const { return m_uNumParticles; }
    // match: 0x012004C0
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x01200500
    const Asura_Matrix_3x3 &GetOrientation() const { return m_xDirection; }
    // match: 0x01699A30
    const Asura_PFX_Volume &GetVolume() const { return m_xVolume; }
    // match: 0x0169A510
    void SetVolume(const Asura_PFX_Volume &xVolume) { m_xVolume = xVolume; }
    // match: 0x01699200
    float GetAge() const { return m_fAge; }
    const Asura_PFX_Source_Template *GetSourceTemplate() const;
    const Asura_PFX_Particle_Template *GetParticleTemplate() const;
protected:
    void UpdateTemplates();
    void Platform_PrepareRenderData();
    /* 0x003C */ Asura_PFX_Volume m_xVolume;
    /* 0x005C */ Asura_PFX_Particle *m_pxParticles;
    /* 0x0060 */ unsigned int m_uMaxParticles;
    /* 0x0064 */ unsigned int m_uNumParticles;
    /* 0x0068 */ const Asura_PFX_Source_Template *m_pxTemplate;
    /* 0x006C */ const Asura_PFX_Particle_Template *m_pxParticleTemplate;
    /* 0x0070 */ float m_fParticleReleaseCounter;
    /* 0x0074 */ float m_fAge;
    /* 0x0078 */ float m_fRangeTimer;
    /* 0x007C */ float m_fReleaseRate;
    /* 0x0080 */ Asura_PFX_Trail_Source *m_pxTrailSource;
    union {
        /* 0x0084 */ unsigned int m_uFlags;
        struct {
            /* 0x0084:0 */ unsigned int m_bInRange : 1;
            /* 0x0084:1 */ unsigned int m_bHasDoneBurst : 1;
        };
    };
    /* 0x0088 */ void *m_pPlatformRenderData;
    void Generate(float fStart, float fDuration);
    void CreateParticle(float fReleaseTimer, bool bPlaySounds);
private:
    void RemoveParticle(unsigned int uParticle);
    void RemoveAllParticles();
    void GetGraphMax(const Asura_Graph<Asura_Vector_3> &xGraph, float &fMaxX, float &fMaxY, const float fLifetimeProportion) const;
    float GetEffectiveGraphProportion(const Asura_Graph<float> &xGraph) const;
    float GetEffectiveGraphProportion(const Asura_Graph<Asura_RGBA> &xGraph, const float fReferenceValue) const;
    void ApplyGravity(Asura_Bounding_Box &xBB, const Asura_Vector_3 &xTravel) const;
    float CalculateTravel(const float fGravity, const float fTimeToReachTerminal, const float fLifetime) const;
};

extern unsigned int g_uParticlesAllocatedInSources;
extern unsigned int g_uParticlesUsedInSources;
