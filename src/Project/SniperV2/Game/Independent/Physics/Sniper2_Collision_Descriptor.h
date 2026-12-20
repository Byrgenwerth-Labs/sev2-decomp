#pragma once

#include "Physics/Asura_Physics_Object.h"

class Asura_Collision_Box;
template <typename T> class Asura_TemplateHashTree;

// pdbx: 0x10DA8, 8 bytes
class Sniper2_Collision_Descriptor {
public:
    Sniper2_Collision_Descriptor();
private:
    Sniper2_Collision_Descriptor(const Sniper2_Collision_Descriptor &);
public:
    ~Sniper2_Collision_Descriptor();
    void InitialiseFromBlueprint(const unsigned int uBlueprintHash);
    const Asura_Collision_Box *GetCollisionBox() const;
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
