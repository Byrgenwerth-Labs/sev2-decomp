#pragma once

#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_ServerContainerInstance.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"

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






// vtable: 0x019519F4
class Asura_ContainerWrapper_ClientInstance {
public:
    // match: 0x00E1A620
    Asura_ContainerWrapper_ClientInstance() : m_pxParent(NULL), m_pxContainerAttachment(NULL), m_bAttachedToMarkerPoint(false), m_bReplaceSkin(false), m_bDisableWhenLinkedToParent(false), m_bDisabled(false) {}
    // match: 0x00E1A6A0
    void SetParent(Asura_ClientEntity_PhysicalObject *pxParent) { m_pxParent = pxParent; }
    unsigned int GetGuid() const { return m_pxParent != NULL ? m_pxParent->GetGuid() : ASURA_GUID_UNREGISTERED; } // match: 0x00F138A0
    // match: 0x00E1A760
    virtual ~Asura_ContainerWrapper_ClientInstance() { Destroy(); } // vtable +0x00
    void CreateAndLinkToMarker(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, unsigned int uMarkerHash);
    void CreateAndLinkToBone(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, int iBone, bool bReplaceSkin);
    void Destroy();
    void ChangeState(const Asura_Container_InputState &xInputState);
    void ChangeAnim(unsigned int uOldSkinHash, unsigned int uNewAnimHash);
    void ChangeSkinAndAnim(unsigned int uOldSkinHash, unsigned int uNewSkinHash, unsigned int uNewAnimHash);
    void Update();






















    // match: 0x00E1AAC0
    bool HasBeenCreated() const { return m_pxContainerAttachment != NULL; }
    bool IsAttachedToMarker() const;


    // match: 0x00E1B080
    void SetDisableWhenLinkedToParentEntity(bool bFlag) { m_bDisableWhenLinkedToParent = bFlag; }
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



















// vtable: 0x01953AC0
class Asura_ContainerWrapper_ServerInstance {
public:
    // match: 0x00E41500
    Asura_ContainerWrapper_ServerInstance() : m_pxParent(NULL), m_pxServerInstance(NULL) {}
    // match: 0x00E416C0
    virtual ~Asura_ContainerWrapper_ServerInstance() { Destroy(); } // vtable +0x00
    // match: 0x00E41600
    void SetParent(Asura_ServerEntity_PhysicalObject *pxParent) { m_pxParent = pxParent; }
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
