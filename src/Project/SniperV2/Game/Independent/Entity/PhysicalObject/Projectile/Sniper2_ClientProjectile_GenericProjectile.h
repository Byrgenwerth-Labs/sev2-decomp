#pragma once

#include "Entity/PhysicalObject/Projectile/Sniper2_ClientEntity_Projectile.h"
class Asura_Animation;
class Asura_AnimationAttachment;
class Asura_AnimationAttachment_ClientContainerInstance;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Quat;
class Asura_Vector_3;
class Sniper2_GenericProjectileData;
class Sniper2_Message_GenericProjectileClientUpdate;
class Sniper2_Message_ProjectileClientUpdate;
// vtable: 0x019E6A48
// vtable: 0x019E6B00
// vtable: 0x019E6B70
class Sniper2_ClientProjectile_GenericProjectile : public Sniper2_ClientEntity_Projectile {
public:
    static Asura_Entity *Create(const Asura_Message *pxMessage);
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, float fServerTime, const bool bWithPhysics);
    virtual bool LinkToParent(const unsigned int uParentGuid, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, const unsigned int uBoneID, float fServerTime, unsigned int uUniqueID);
    virtual bool LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const unsigned int uBoneID, const Asura_Vector_3 &xPosition, float fServerTime);
    virtual bool UnlinkFromParent(float fServerTime);
    void SetTargetGuid(unsigned int);
    // match: 0x017B0640
    unsigned int GetTargetGuid() { return m_uTargetGuid; }
    // match: 0x0155C480
    const Sniper2_GenericProjectileData *GetProjectileData() const { return m_pxProjectileData; }
    // match: 0x0155C4C0
    static Sniper2_ClientProjectile_GenericProjectile *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    // match: 0x016FF220
    static const Asura_Hashed_List<Sniper2_ClientProjectile_GenericProjectile> *GetList() { return &s_xList; }
protected:
    /* 0x0088 */ Asura_Animation *m_pxAnimation;
    /* 0x008C */ const Sniper2_GenericProjectileData *m_pxProjectileData;
    /* 0x0090 */ unsigned int m_uPFXTrailHandle;
    /* 0x0094 */ bool m_bPFXAttached;
    /* 0x0098 */ float m_fScale;
    /* 0x009C */ int m_iSoundHandle;
    /* 0x00A0 */ Asura_AnimationAttachment_ClientContainerInstance *m_pxContainerAttachment;
    /* 0x00A4 */ Asura_AnimationAttachment *m_pxPFXAttachment;
    virtual void UpdateProjectileSound(); // vtable +0xB0
    Sniper2_ClientProjectile_GenericProjectile(unsigned short usClassification, const Sniper2_Message_ProjectileClientUpdate *pxData);
private:
    Sniper2_ClientProjectile_GenericProjectile(const Sniper2_ClientProjectile_GenericProjectile &);
protected:
    virtual ~Sniper2_ClientProjectile_GenericProjectile();
public:
    typedef Sniper2_ClientEntity_Projectile PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientProjectile_GenericProjectile> s_xList;
    Sniper2_ClientProjectile_GenericProjectile &operator=(const Sniper2_ClientProjectile_GenericProjectile &);
    void ProcessClientUpdate(const Sniper2_Message_GenericProjectileClientUpdate *pxData, const float fServerTime, const bool bProcessPosAndOri);
    void AttachContainerTrail();
    void DestroyTrails();
    /* 0x00A8 */ unsigned int m_uTargetGuid;












public:
};
