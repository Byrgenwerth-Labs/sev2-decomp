#pragma once
#define ASURA_DYNAMIC_BB_DEFAULT (-1)
#include "Animation/Asura_Animation.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Physics/Asura_Physics_Object.h"
class Asura_Collision_Object;
// guess: Asura_Dynamic_Extents: out-of-line functions in Asura_Dynamic_Extents.cpp (4)
// pdbx: 0x168CC, 1 bytes
class Asura_Dynamic_Extents {
public:
    typedef const Asura_Collision_Object *(__cdecl *PFN_Extents_Handler)(int, unsigned int);
    static const Asura_Collision_Object *GetCollisionObject(int iIndex, unsigned int uGuid);
    static void SetExtentsHandler(const Asura_Collision_Object *(__cdecl *pfnHandler)(int, unsigned int));
    static const Asura_Collision_Object *GetDefaultBox();
protected:
    static const Asura_Collision_Object *GetCollisionObjectForShape(const unsigned int);
    static const Asura_Collision_Object *GetCollisionObjectForEntity(const unsigned int uGuid);
private:
    static const Asura_Collision_Object *(__cdecl *s_pfnProjectHandler)(int, unsigned int);
};