#pragma once

#include "Core/Asura_BitPacker.h"
#include "Decals/Asura_Decal_System.h"

class Asura_CFX_PFX_Handle;
class Asura_CFX_SE_Handle;
class Asura_CFX_Effect_PFX_SE_Decal;
class Asura_Physics_CollisionFX_Report;
class Asura_CollisionFX_Entry;

const float fASURA_CFX_DESTROY_DELAY = 2.0f;
















































































































































// vtable: 0x019A086C
class Asura_CFX_Effect {
    friend class Asura_CollisionFX_Entry;
    /* 0x0000 */ // vfptr (<vtshape 11> *)
public:
    Asura_CFX_Effect(unsigned int);
    // match: 0x011D0F40
    // Asura_CFX_Effect::~Asura_CFX_Effect
    virtual ~Asura_CFX_Effect() {} // vtable +0x00
    virtual void Start(const Asura_Physics_CollisionFX_Report &) = 0; // vtable +0x04
    virtual void Update(const Asura_Physics_CollisionFX_Report &) = 0; // vtable +0x08
    virtual void Stop(bool) = 0; // vtable +0x0C
    // match: 0x011D1710
    // Asura_CFX_Effect::Restart
    void Restart(const Asura_Physics_CollisionFX_Report &xCollInfo) { Stop(false); Start(xCollInfo); }
    // match: 0x011D0D10
    // Asura_CFX_Effect::UpdateParameters
    virtual bool UpdateParameters(const Asura_Physics_CollisionFX_Report &xCollInfo) { return false; } // vtable +0x10


    // match: 0x011D5AE0
    float GetDestroyDelay() const { return m_fDestroyDelay; }
    void SetDestroyDelay(float);
    // match: 0x011D1DF0
    // Asura_CFX_Effect::GetUpdatePosition
    bool GetUpdatePosition() const { return (m_uFlags & 1) != 0; }
    // match: 0x011D1E40
    // Asura_CFX_Effect::GetUpdateDirection
    bool GetUpdateDirection() const { return (m_uFlags & 2) != 0; }
    // match: 0x011D2E10
    // Asura_CFX_Effect::GetAlignDecalTopWithVelocity
    bool GetAlignDecalTopWithVelocity() const { return (m_uFlags & 32) != 0; }
    // match: 0x011D13E0
    // Asura_CFX_Effect::GetShouldRestartIfFinished
    bool GetShouldRestartIfFinished() const { return (m_uFlags & 4) != 0; }
    // match: 0x011D12F0
    // Asura_CFX_Effect::GetShouldRestartAfterDelay
    bool GetShouldRestartAfterDelay() const { return (m_uFlags & 8) != 0; }
    // match: 0x011D3100
    // Asura_CFX_Effect::GetLocalEffect
    bool GetLocalEffect() const { return (m_uFlags & 64) != 0; }
    // match: 0x011D14F0
    // Asura_CFX_Effect::IsOneShot
    bool IsOneShot() const { return (m_uFlags & 128) != 0; }
    void SetFlags(unsigned int);














    // match: 0x011D5E80
    bool GetStartedState() const { return (m_uFlags & 0x01000000) != 0; }
    // match: 0x011D17A0
    // Asura_CFX_Effect::GetSlidingState
    bool GetSlidingState() const { return (m_uFlags & 0x02000000) != 0; }



    // match: 0x011D5ED0
    void SetSlidingState() { m_uFlags |= 0x02000000; }

    // match: 0x011D2400
    // Asura_CFX_Effect::SetCreatedSEState
    void SetCreatedSEState() { m_uFlags |= 0x04000000; }
    // match: 0x011D1BC0
    // Asura_CFX_Effect::SetCreatedPFXState
    void SetCreatedPFXState() { m_uFlags |= 0x08000000; }
    // match: 0x011D1C10
    // Asura_CFX_Effect::SetUpdatedPositionState
    void SetUpdatedPositionState() { m_uFlags |= 0x10000000; }
    // match: 0x011D1C60
    // Asura_CFX_Effect::SetUpdatedNormalState
    void SetUpdatedNormalState() { m_uFlags |= 0x20000000; }
    // match: 0x011D2950
    // Asura_CFX_Effect::SetUpdatedVolumeState
    void SetUpdatedVolumeState() { m_uFlags |= 0x40000000; }
    bool GetCreatedSEState();
    bool GetCreatedPFXState();
    bool GetUpdatedPositionState();
    bool GetUpdatedNormalState();
    bool GetUpdatedVolumeState();
    // match: 0x011D6DA0
    void ClearCreatedUpdatedFlags() { m_uFlags &= ~0x7C000000u; }
    // match: 0x011D6DF0
    unsigned int GetStateFlags() const { return m_uFlags & 0xFF000000u; }
    // match: 0x01693700
    void SetMinMaxRepeatDelay(float fMinRepeatDelay, float fMaxRepeatDelay)
    {
        m_fMinRepeatDelay = fMinRepeatDelay;
        m_fMaxRepeatDelay = fMaxRepeatDelay;
    }

    void SetLastFaceID(const Asura_Physics_CollisionFX_Report &);
    // match: 0x011D0D50
    // Asura_CFX_Effect::GetPFXHandle
    virtual Asura_CFX_PFX_Handle *GetPFXHandle() { return NULL; } // vtable +0x14
    // match: 0x011D0D90
    // Asura_CFX_Effect::GetSEHandle
    virtual Asura_CFX_SE_Handle *GetSEHandle() { return NULL; } // vtable +0x18
    // match: 0x011D1F70
    // Asura_CFX_Effect::GetLastPosition
    const Asura_Vector_3 &GetLastPosition() const { return m_xLastPosition; }
    void SetLastPosition(const Asura_Physics_CollisionFX_Report &);
    // match: 0x011D0DD0
    // Asura_CFX_Effect::StartClient
    virtual void StartClient(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal) {} // vtable +0x1C
    // match: 0x011D0E10
    // Asura_CFX_Effect::UpdateClient
    virtual void UpdateClient(const Asura_Vector_3 *pxPosition, const Asura_Vector_3 *pxNormal, const float *pfVolumeScale) {} // vtable +0x20
    // match: 0x011D0E50
    // Asura_CFX_Effect::StopClient
    virtual void StopClient() {} // vtable +0x24
    // match: 0x011D0E90
    // Asura_CFX_Effect::ReleaseHandles
    virtual void ReleaseHandles() {} // vtable +0x28
    // match: 0x011D2450
    // Asura_CFX_Effect::GetEntry
    const Asura_CollisionFX_Entry *GetEntry() const { return m_pxEntry; }
protected:
    void SetNextRepeatTime();
    bool ShouldRestart(bool) const;
    bool HasRepeatDelayExpired() const;
    void SetStartedState(bool);

























    // match: 0x011D4870
    void SetEntry(const Asura_CollisionFX_Entry *pxEntry) { m_pxEntry = pxEntry; }
    bool CheckForRestart(const Asura_Physics_CollisionFX_Report &, bool);
    /* 0x0004 */ const Asura_CollisionFX_Entry *m_pxEntry;
    /* 0x0008 */ float m_fDestroyDelay;
    /* 0x000C */ unsigned int m_uFlags;
    /* 0x0010 */ float m_fMinRepeatDelay;
    /* 0x0014 */ float m_fMaxRepeatDelay;
    /* 0x0018 */ float m_fNextRepeatTime;
    /* 0x001C */ unsigned int m_uLastFaceID;
    /* 0x0020 */ Asura_Vector_3 m_xLastPosition;
};


























class Asura_CFX_PFX_Handle {
public:
    Asura_CFX_PFX_Handle(unsigned int, unsigned int);
    void Start(Asura_CFX_Effect &, const Asura_Vector_3 &, const Asura_Vector_3 &, unsigned int);
    void Start(Asura_CFX_Effect &, const Asura_Physics_CollisionFX_Report &);
    void Update(Asura_CFX_Effect &);
    void Update(Asura_CFX_Effect &, const Asura_Physics_CollisionFX_Report &);
    void Stop(bool);
    bool IsPlaying() const;
    const Asura_Bounding_Box *GetBoundingBox() const;



    // match: 0x011D7A90
    void SetFlag(unsigned int uFlag) { m_uPFXFlags |= uFlag; }
    void ClearFlag(unsigned int);
    // match: 0x011D6E40
    const Asura_Vector_3 &GetLastNormal() const { return m_xLastNormal; }
    /* 0x0000 */ unsigned int m_uPFXHash;
    /* 0x0004 */ unsigned int m_uPFXFlags;
    /* 0x0008 */ unsigned int m_uPFXEffectID;
    /* 0x000C */ Asura_Vector_3 m_xLastNormal;
};








class Asura_CFX_SE_Handle {
public:
    Asura_CFX_SE_Handle(unsigned int, float);
    void Start(Asura_CFX_Effect &, const Asura_Vector_3 &);
    void Start(Asura_CFX_Effect &, const Asura_Physics_CollisionFX_Report &);
    void Update(Asura_CFX_Effect &, const Asura_Vector_3 &);
    void Update(Asura_CFX_Effect &, const Asura_Physics_CollisionFX_Report &);
    void Stop(bool);
    void ReleaseHandle();
    bool IsPlaying() const;
    void SetVolumeScale(Asura_CFX_Effect &, float, bool);
    // match: 0x011D3E00
    // Asura_CFX_SE_Handle::GetVolumeScale
    float GetVolumeScale() const { return m_fVolumeScale; }
    unsigned int m_uSEHash;
    int m_iSoundHandle;
private:
    float m_fVolumeScale;
};













class Asura_CFX_Decal_Handle {
public:
    Asura_CFX_Decal_Handle(const Asura_DecalSet_Properties *);
    Asura_CFX_Decal_Handle(const Asura_DecalSet_Properties &);
    // match: 0x011D9A10
    Asura_CFX_Decal_Handle(const Asura_CFX_Decal_Handle &xOther)
        : m_xProperties(xOther.m_xProperties), m_bCreatedDecalSuccessfully(false)
    {}
    void Reset();
    void Start(const Asura_CFX_Effect_PFX_SE_Decal &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 *);
    void Start(Asura_CFX_Effect_PFX_SE_Decal &, const Asura_Physics_CollisionFX_Report &);





    // match: 0x011D9CA0
    void Pack(Asura_BitPacker &xPacker) const { m_xProperties.Pack(xPacker); }
    // match: 0x011D9E10
    void Unpack(Asura_BitUnpacker &xUnpacker) { m_xProperties.Unpack(xUnpacker); }
    // match: 0x011D4210
    // Asura_CFX_Decal_Handle::GetProperties
    const Asura_DecalSet_Properties &GetProperties() const { return m_xProperties; }
    Asura_DecalSet_Properties &GetProperties();
    // match: 0x011D4170
    // Asura_CFX_Decal_Handle::GetCreatedDecalSuccessfully
    bool GetCreatedDecalSuccessfully() const { return m_bCreatedDecalSuccessfully; }
    void SetCreatedDecalSuccessfully(bool);
private:
    /* 0x0000 */ Asura_DecalSet_Properties m_xProperties;
    /* 0x0014 */ bool m_bCreatedDecalSuccessfully;
};





























































// vtable: 0x019A0B40
class Asura_CFX_Effect_PFX_Sound_Event : public Asura_CFX_Effect {
    // base Asura_CFX_Effect at 0
public:
    Asura_CFX_Effect_PFX_Sound_Event(unsigned int, unsigned int, unsigned int, float);
    virtual void Start(const Asura_Physics_CollisionFX_Report &);
    virtual void Update(const Asura_Physics_CollisionFX_Report &);
    virtual void Stop(bool);
    virtual void ReleaseHandles();
    unsigned int GetPFXHash() const;
    unsigned int GetSEHash() const;
    void SetPFXHash(unsigned int);
    void SetSEHash(unsigned int);
    // match: 0x011D7A30
    void SetPFXFlag(unsigned int uFlag) { m_xPFXHandle.SetFlag(uFlag); }
    void ClearPFXFlag(unsigned int);
    void SetVolumeScale(float, bool);




    // match: 0x01692350
    float GetVolumeScale() const { return m_xSEHandle.GetVolumeScale(); }

    // match: 0x011D3870
    // Asura_CFX_Effect_PFX_Sound_Event::GetPFXHandle
    virtual Asura_CFX_PFX_Handle *GetPFXHandle() { return &m_xPFXHandle; }
    // match: 0x011D38B0
    // Asura_CFX_Effect_PFX_Sound_Event::GetSEHandle
    virtual Asura_CFX_SE_Handle *GetSEHandle() { return &m_xSEHandle; }
    virtual void StartClient(const Asura_Vector_3 &, const Asura_Vector_3 &);
    virtual void UpdateClient(const Asura_Vector_3 *, const Asura_Vector_3 *, const float *);
    virtual void StopClient();
protected:
    /* 0x002C */ Asura_CFX_PFX_Handle m_xPFXHandle;
    /* 0x0044 */ Asura_CFX_SE_Handle m_xSEHandle;
};

// vtable: 0x019A0AD8
class Asura_CFX_Effect_PFX : public Asura_CFX_Effect {
public:
    Asura_CFX_Effect_PFX(unsigned int, unsigned int);
    virtual void Start(const Asura_Physics_CollisionFX_Report &);
    virtual void Update(const Asura_Physics_CollisionFX_Report &);
    virtual void Stop(bool);
    unsigned int GetPFXHash() const;
    // match: 0x011D31D0
    // Asura_CFX_Effect_PFX::GetPFXHandle
    virtual Asura_CFX_PFX_Handle *GetPFXHandle() { return &m_xPFXHandle; }
protected:
    /* 0x002C */ Asura_CFX_PFX_Handle m_xPFXHandle;
};

// vtable: 0x019A0B0C
class Asura_CFX_Effect_Sound_Event : public Asura_CFX_Effect {
public:
    Asura_CFX_Effect_Sound_Event(unsigned int, unsigned int, float);
    virtual void Start(const Asura_Physics_CollisionFX_Report &);
    virtual void Update(const Asura_Physics_CollisionFX_Report &);
    virtual void Stop(bool);
    virtual void ReleaseHandles();
    unsigned int GetSEHash() const;
    void SetVolumeScale(float, bool);
    float GetVolumeScale() const;
    // match: 0x011D34E0
    // Asura_CFX_Effect_Sound_Event::GetSEHandle
    virtual Asura_CFX_SE_Handle *GetSEHandle() { return &m_xSEHandle; }
protected:
    /* 0x002C */ Asura_CFX_SE_Handle m_xSEHandle;
};

// vtable: 0x019A0B74
class Asura_CFX_Effect_PFX_SE_Decal : public Asura_CFX_Effect_PFX_Sound_Event {
    typedef Asura_CFX_Effect_PFX_Sound_Event PARENT;
public:
    Asura_CFX_Effect_PFX_SE_Decal(unsigned int, unsigned int, const Asura_DecalSet_Properties *, unsigned int, float);
    virtual void Start(const Asura_Physics_CollisionFX_Report &);
    virtual void Update(const Asura_Physics_CollisionFX_Report &);
    virtual void Stop(bool);
    virtual void ReleaseHandles();
    // match: 0x011D41B0
    // Asura_CFX_Effect_PFX_SE_Decal::GetDecalSetHash
    unsigned int GetDecalSetHash() const { return m_xDecalHandle.GetProperties().GetDecalSetHash(); }
    int GetDecalIndex() const;
    unsigned int GetMatchingMaterialID() const;
    const Asura_Vector_3 &GetTopDirection() const;
    bool GetCreatedDecalSuccessfully() const;
    void SetCreatedDecalSuccessfully(bool);
    void SetDecalSetHash(unsigned int);
    void SetDecalIndex(int);
    // match: 0x011D2E60
    // Asura_CFX_Effect_PFX_SE_Decal::SetTopDirection
    void SetTopDirection(const Asura_Vector_3 &xTopDirection) { m_xTopDirection = xTopDirection; }
    virtual void StartClient(const Asura_Vector_3 &, const Asura_Vector_3 &);
protected:
    /* 0x0050 */ Asura_CFX_Decal_Handle m_xDecalHandle;
    /* 0x0068 */ Asura_Vector_3 m_xTopDirection;
};
