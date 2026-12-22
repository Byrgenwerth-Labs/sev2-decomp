#pragma once

#include "Physics/Asura_Physics_Object.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Dynamics/Asura_Collision_Object.h"

// pdbx: 0x10DA8, 8 bytes
class Sniper2_Collision_Descriptor {
public:
    Sniper2_Collision_Descriptor();
private:
    Sniper2_Collision_Descriptor(const Sniper2_Collision_Descriptor &);
public:
    // match: 0x017618A0
    ~Sniper2_Collision_Descriptor()
    {
        delete m_pxCollisionBox;
    }
    void InitialiseFromBlueprint(const unsigned int uBlueprintHash);
    // match: 0x01559460
    const Asura_Collision_Box *GetCollisionBox() const { return m_pxCollisionBox; }
    Asura_Physics_Object::COLLISION_PROXY GetCollisionProxy() const;
    static const Sniper2_Collision_Descriptor *GetDataByHash(const unsigned int uHash);
    static void Shutdown();
    static void Initialise();
private:
    /* 0x0000 */ Asura_Collision_Box *m_pxCollisionBox;
    /* 0x0004 */ Asura_Physics_Object::COLLISION_PROXY m_eCollisionProxy;
    static Asura_TemplateHashTree<Sniper2_Collision_Descriptor> s_xHashTree;
    Sniper2_Collision_Descriptor &operator=(const Sniper2_Collision_Descriptor &);
};
