#include "Physics/Sniper2_Collision_Descriptor.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Dynamics/Asura_Collision_Object.h"




















// data: 0x01E68198
Asura_TemplateHashTree<Sniper2_Collision_Descriptor> Sniper2_Collision_Descriptor::s_xHashTree;

// match: 0x01760F20
const Sniper2_Collision_Descriptor *Sniper2_Collision_Descriptor::GetDataByHash(const unsigned int uHash)
{
    Sniper2_Collision_Descriptor *pxData = s_xHashTree.GetDataByHash(uHash, false);
    if (!pxData) {

        pxData = s_xHashTree.AddNode(uHash);
        ASURA_ASSERT(pxData != NULL, "Unable to add new collision descriptor to tree");
        if (pxData) {
            pxData->InitialiseFromBlueprint(uHash);
        }
    }
    return pxData;
}

// match: 0x01761010
void Sniper2_Collision_Descriptor::Initialise()
{
    unsigned int uNumBlueprints = Asura_Blueprint_System::GetNumBlueprintsInType(0x5BCDCA76);
    for (unsigned int u = 0; u < uNumBlueprints; ++u) {
        Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetChildBlueprint(0x5BCDCA76, 0x2E06D1, false, u);
        if (pxBlueprint) {
            GetDataByHash(pxBlueprint->GetHashID());
        }
    }
}

// match: 0x017610D0
Sniper2_Collision_Descriptor::Sniper2_Collision_Descriptor()
    : m_pxCollisionBox(NULL),
      m_eCollisionProxy(Asura_Physics_Object::COLLISION_PROXY_OBB)
{
}




// match: 0x01761120
void Sniper2_Collision_Descriptor::InitialiseFromBlueprint(const unsigned int uBlueprintHash)
{
    Asura_Value xValue;

    Asura_Bounding_Box xBB;
    xBB.Zero();
    xBB.Grow(0.1f);
    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x5BCDCA76, uBlueprintHash);
    if (pxBlueprint) {

        if (pxBlueprint->GetParameterValueByHashID(0x47E96FB3, xValue)) {
            xBB.MinX = xValue.GetFloatValue();
        }


        if (pxBlueprint->GetParameterValueByHashID(0x47E96EC5, xValue)) {
            xBB.MaxX = xValue.GetFloatValue();
        }


        if (pxBlueprint->GetParameterValueByHashID(0x47E9E412, xValue)) {
            xBB.MinY = xValue.GetFloatValue();
        }


        if (pxBlueprint->GetParameterValueByHashID(0x47E9E324, xValue)) {
            xBB.MaxY = xValue.GetFloatValue();
        }


        if (pxBlueprint->GetParameterValueByHashID(0x47EA5871, xValue)) {
            xBB.MinZ = xValue.GetFloatValue();
        }


        if (pxBlueprint->GetParameterValueByHashID(0x47EA5783, xValue)) {
            xBB.MaxZ = xValue.GetFloatValue();
        }


        if (pxBlueprint->GetParameterValueByHashID(0xED23327C, xValue)) {
            unsigned int uNum = xValue.GetIntValue();
            ASURA_ASSERT(uNum < Asura_Physics_Object::NUM_COLLISION_PROXIES, "Not a CollisionProxy");
            if (uNum < Asura_Physics_Object::NUM_COLLISION_PROXIES) {
                m_eCollisionProxy = static_cast<Asura_Physics_Object::COLLISION_PROXY>(uNum);
            }
        }




    } else {
        ASURA_ASSERTF(false, "Unable to get collision proxy BP with hash ID 0x%08x", uBlueprintHash);
    }

    m_pxCollisionBox = new Asura_Collision_Box(xBB);
}

// match: 0x017614A0
void Sniper2_Collision_Descriptor::Shutdown()
{
    s_xHashTree.Reset();
}
