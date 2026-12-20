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
    virtual ~Asura_CFX_Effect(); // vtable +0x00
    virtual void Start(const Asura_Physics_CollisionFX_Report &) = 0; // vtable +0x04
    virtual void Update(const Asura_Physics_CollisionFX_Report &) = 0; // vtable +0x08
    virtual void Stop(bool) = 0; // vtable +0x0C
    void Restart(const Asura_Physics_CollisionFX_Report &);
    virtual bool UpdateParameters(const Asura_Physics_CollisionFX_Report &); // vtable +0x10


    // match: 0x011D5AE0
    float GetDestroyDelay() const { return m_fDestroyDelay; }
    void SetDestroyDelay(float);
    bool GetUpdatePosition() const;
    bool GetUpdateDirection() const;
    bool GetAlignDecalTopWithVelocity() const;
    bool GetShouldRestartIfFinished() const;
    bool GetShouldRestartAfterDelay() const;
    bool GetLocalEffect() const;
    bool IsOneShot() const;
    void SetFlags(unsigned int);


















    // match: 0x011D5E80
    bool GetStartedState() const { return (m_uFlags & 0x01000000) != 0; }
    bool GetSlidingState() const;



    // match: 0x011D5ED0
    void SetSlidingState() { m_uFlags |= 0x02000000; }

    void SetCreatedSEState();
    void SetCreatedPFXState();
    void SetUpdatedPositionState();
    void SetUpdatedNormalState();
    void SetUpdatedVolumeState();
    bool GetCreatedSEState();
    bool GetCreatedPFXState();
    bool GetUpdatedPositionState();
    bool GetUpdatedNormalState();
    bool GetUpdatedVolumeState();


    // match: 0x011D6DA0
    void ClearCreatedUpdatedFlags() { m_uFlags &= ~0x7C000000u; }
    // match: 0x011D6DF0
    unsigned int GetStateFlags() const { return m_uFlags & 0xFF000000u; }
    void SetMinMaxRepeatDelay(float, float);
    void SetLastFaceID(const Asura_Physics_CollisionFX_Report &);
    virtual Asura_CFX_PFX_Handle *GetPFXHandle(); // vtable +0x14
    virtual Asura_CFX_SE_Handle *GetSEHandle(); // vtable +0x18
    const Asura_Vector_3 &GetLastPosition() const;
    void SetLastPosition(const Asura_Physics_CollisionFX_Report &);
    virtual void StartClient(const Asura_Vector_3 &, const Asura_Vector_3 &); // vtable +0x1C
    virtual void UpdateClient(const Asura_Vector_3 *, const Asura_Vector_3 *, const float *); // vtable +0x20
    virtual void StopClient(); // vtable +0x24
    virtual void ReleaseHandles(); // vtable +0x28
    const Asura_CollisionFX_Entry *GetEntry() const;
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
    float GetVolumeScale() const;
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
    const Asura_DecalSet_Properties &GetProperties() const;
    Asura_DecalSet_Properties &GetProperties();
    bool GetCreatedDecalSuccessfully() const;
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
    float GetVolumeScale() const;
    virtual Asura_CFX_PFX_Handle *GetPFXHandle();
    virtual Asura_CFX_SE_Handle *GetSEHandle();
    virtual void StartClient(const Asura_Vector_3 &, const Asura_Vector_3 &);
    virtual void UpdateClient(const Asura_Vector_3 *, const Asura_Vector_3 *, const float *);
    virtual void StopClient();
protected:
    /* 0x002C */ Asura_CFX_PFX_Handle m_xPFXHandle;
    /* 0x0044 */ Asura_CFX_SE_Handle m_xSEHandle;
};
