#pragma once

#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_ServerContainerInstance.h"

class Asura_Animation;
class Asura_AnimationAttachment;
class Asura_AnimationAttachment_ContainerData;
class Asura_ClientEntity_PhysicalObject;
class Asura_ContainerTraversalFlags;
class Asura_Container_InputState;
class Asura_Container_Mesh;
class Asura_ServerEntity_PhysicalObject;

// guess: SNIPER2_PICKUP_ITEM_TYPE: read by 10 modules; narrowest common header (15 readers)
// pdbx: 0x11FCA, 4 bytes
enum SNIPER2_PICKUP_ITEM_TYPE {
    PICKUP_ITEM_TYPE_UNSET = 0,
    PICKUP_ITEM_TYPE_GRENADE = 1,
    PICKUP_ITEM_TYPE_TRAP = 2,
    PICKUP_ITEM_TYPE_HEALTH = 3,
    PICKUP_NUM_ITEM_TYPES = 4,
};

// guess: SNIPER2_PICKUP_TYPE: read by 10 modules; narrowest common header (15 readers)
// pdbx: 0x24BF0, 4 bytes
enum SNIPER2_PICKUP_TYPE {
    PICKUP_TYPE_UNSET = 0,
    PICKUP_TYPE_AMMO = 1,
    PICKUP_TYPE_WEAPON = 2,
    PICKUP_TYPE_ITEM = 3,
    PICKUP_TYPE_CRATE = 4,
    PICKUP_TYPE_GOLD = 5,
    PICKUP_TYPE_NUM_PICKUPS = 6,
};

// pdbx: 0x11FFA, 16 bytes, vtable 0x019519F4
class Asura_ContainerWrapper_ClientInstance {
public:
    Asura_ContainerWrapper_ClientInstance();
    void SetParent(Asura_ClientEntity_PhysicalObject *pxParent);
    unsigned int GetGuid() const;
    virtual ~Asura_ContainerWrapper_ClientInstance(); // vtable +0x00
    void CreateAndLinkToMarker(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, unsigned int uMarkerHash);
    void CreateAndLinkToBone(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, int iBone, bool bReplaceSkin);
    void Destroy();
    void ChangeState(const Asura_Container_InputState &xInputState);
    void ChangeAnim(unsigned int uOldSkinHash, unsigned int uNewAnimHash);
    void ChangeSkinAndAnim(unsigned int uOldSkinHash, unsigned int uNewSkinHash, unsigned int uNewAnimHash);
    void Update();
    bool HasBeenCreated() const;
    bool IsAttachedToMarker() const;
    void SetDisableWhenLinkedToParentEntity(bool bFlag);
    void SetHideMeshes();
    unsigned int GetInputStateHash(unsigned int uIndex) const;
    void RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled);
protected:
    void SetModifyDontRenderFlag(bool bApplyFlag, bool bRemoveFlag);
    void SetDisabled(bool bDisabled);
    Asura_AnimationAttachment_ContainerData *GetCommonData() const;
    /* 0x0004 */ Asura_ClientEntity_PhysicalObject *m_pxParent;
    /* 0x0008 */ Asura_AnimationAttachment *m_pxContainerAttachment;
    /* 0x000C */ bool m_bAttachedToMarkerPoint;
    /* 0x000D */ bool m_bReplaceSkin;
    /* 0x000E */ bool m_bDisableWhenLinkedToParent;
    /* 0x000F */ bool m_bDisabled;
};

// pdbx: 0x12010, 52 bytes, vtable 0x01953AC0
class Asura_ContainerWrapper_ServerInstance {
public:
    Asura_ContainerWrapper_ServerInstance();
    virtual ~Asura_ContainerWrapper_ServerInstance(); // vtable +0x00
    void SetParent(Asura_ServerEntity_PhysicalObject *pxParent);
    unsigned int GetGuid() const;
    void Create(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, bool bReplaceSkin);
    void Destroy();
    bool HasBeenCreated() const;
    unsigned int GetContainerHash() const;
    const Asura_Container_InputState &GetInputState() const;
protected:
    /* 0x0004 */ Asura_ServerEntity_PhysicalObject *m_pxParent;
    /* 0x0008 */ Asura_ServerContainerInstance_Interface m_xInterface;
    /* 0x0030 */ Asura_ServerContainerInstance *m_pxServerInstance;
};

// guess: Asura_Container_ClientFunctor_ChangeAnim: out-of-line functions in Asura_ContainerWrapper.cpp (6)
// pdbx: 0x1EA96, 20 bytes, vtable 0x01961B04
class Asura_Container_ClientFunctor_ChangeAnim : public Asura_Container_ClientFunctor_NonConst {
public:
    Asura_Container_ClientFunctor_ChangeAnim(unsigned int uOldSkinHash, unsigned int uNewSkinHash, unsigned int uNewAnimHash);
    virtual ~Asura_Container_ClientFunctor_ChangeAnim();
    virtual void Process(Asura_ClientContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
protected:
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *pxEntry);
    void CreateAnimation(Asura_ClientContainerInstance_Mesh *pxInstance, const Asura_Container_Mesh *pxMeshContainer, Asura_Animation *pxAnimation, unsigned int uAnim, float fTweenTime);
    /* 0x0008 */ unsigned int m_uOldSkinHash;
    /* 0x000C */ unsigned int m_uNewSkinHash;
    /* 0x0010 */ unsigned int m_uNewAnimHash;
};

// guess: Asura_Container_ServerFunctor_FindMesh: out-of-line functions in Asura_ContainerWrapper.cpp (8)
// pdbx: 0x1EAAA, 16 bytes, vtable 0x01961B9C
class Asura_Container_ServerFunctor_FindMesh : public Asura_Container_ServerFunctor {
public:
    Asura_Container_ServerFunctor_FindMesh();
    virtual ~Asura_Container_ServerFunctor_FindMesh();
    virtual void Process(const Asura_ServerContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
    unsigned int GetSkinHash() const;
    unsigned int GetAnimHash() const;
protected:
    void ProcessMesh(const Asura_ServerContainerInstance_Mesh *pxEntry);
    static unsigned int GetDepth(unsigned int uUniqueID);
    /* 0x0008 */ const Asura_Container_Mesh *m_pxBestMesh;
    /* 0x000C */ unsigned int m_uBestDepth;
};
