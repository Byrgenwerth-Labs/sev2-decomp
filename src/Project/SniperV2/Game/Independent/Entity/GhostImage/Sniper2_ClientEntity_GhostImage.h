#pragma once

#include "Animation/Sniper2_Animation_ProjectData.h"
#include "Entity/Asura_Entity_Renderable.h"

class Asura_Animation;
class Asura_Bounding_Box;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_RGBA;

// guess: Sniper2_ClientEntity_GhostImage: out-of-line functions in Sniper2_ClientEntity_GhostImage.cpp (9)
// pdbx: 0x14D7E, 152 bytes
// vtable: 0x019EFDA0
// vtable: 0x019EFE10
class Sniper2_ClientEntity_GhostImage : public Asura_Entity_Renderable {
public:
    Sniper2_ClientEntity_GhostImage(unsigned short uClassification);
    virtual ~Sniper2_ClientEntity_GhostImage();
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    static Sniper2_ClientEntity_GhostImage *FindEntity(unsigned int);
    static const Asura_Hashed_List<Sniper2_ClientEntity_GhostImage> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void Render();
    virtual void GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const;
    void SetGhostImageSkin(Asura_Animation *);
    static void SetAlbedoModifier(const Asura_Animation *const pxAnim, const unsigned int uContext, Asura_RGBA &xColour);
private:
    void PlaySkinEffect();
    /* 0x0058 */ bool m_bIsVisible;
    /* 0x0059 */ bool m_bCanRender;
    /* 0x005A */ bool m_bCopyAnim;
    /* 0x005B */ bool m_bJustCreated;
    /* 0x005C */ unsigned int m_uOwnerGuid;
    /* 0x0060 */ Sniper2_Animation_ProjectData m_xAnimProjectData;
    static unsigned int s_uGhostImage;
    static Asura_Hashed_List<Sniper2_ClientEntity_GhostImage> s_xList;
public:
    typedef Asura_Entity_Renderable PARENT;
};
