#include "Entity/PhysicalObject/Asura_Dynamic_Extents.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"




















// data: 0x01BA30F4
static Asura_Collision_Box g_xDefaultBox(-0.3f, 0.3f, -1.8f, 0.0f, -0.3f, 0.3f);

// data: 0x01BA30E8
const Asura_Collision_Object *(__cdecl *Asura_Dynamic_Extents::s_pfnProjectHandler)(int, unsigned int) = NULL;




// match: 0x00E1E140
// Asura_Dynamic_Extents::GetCollisionObject
const Asura_Collision_Object *Asura_Dynamic_Extents::GetCollisionObject(int iIndex, unsigned int uGuid)
{
    const Asura_Collision_Object *pxCollisionObject;


    if (s_pfnProjectHandler == NULL)
    {
        pxCollisionObject = NULL;
    }
    else
    {
        pxCollisionObject = s_pfnProjectHandler(iIndex, uGuid);
    }


    if (pxCollisionObject == NULL)
    {
        pxCollisionObject = GetCollisionObjectForEntity(uGuid);
    }


    if (pxCollisionObject == NULL)
    {
        return &g_xDefaultBox;
    }
    else
    {
        return pxCollisionObject;
    }
}


// match: 0x00E1E1F0
// Asura_Dynamic_Extents::SetExtentsHandler
void Asura_Dynamic_Extents::SetExtentsHandler(const Asura_Collision_Object *(__cdecl *pfnHandler)(int, unsigned int))
{
    s_pfnProjectHandler = pfnHandler;
}


// match: 0x00E1E230
// Asura_Dynamic_Extents::GetDefaultBox
const Asura_Collision_Object *Asura_Dynamic_Extents::GetDefaultBox()
{
    return &g_xDefaultBox;
}






// match: 0x00E1E270
// Asura_Dynamic_Extents::GetCollisionObjectForEntity
const Asura_Collision_Object *Asura_Dynamic_Extents::GetCollisionObjectForEntity(const unsigned int uGuid)
{
    const Asura_ServerEntity_PhysicalObject *pxEntity = Asura_ServerEntity_PhysicalObject::FindEntity(uGuid);

    if (pxEntity == NULL)
    {
        return NULL;
    }
    else
    {
        const unsigned int uSkinHash = pxEntity->GetSkinID(0);

        if (uSkinHash == 0)
        {
            return NULL;
        }
        else
        {
            Asura_Hierarchy_Skin *pxSkin = Asura_Animation_System::GetSkinByHash(uSkinHash);


            if (pxSkin == NULL)
            {
                return NULL;
            }
            else
            {







                return pxSkin->GetCollisionObject();
            }
        }
    }
}
