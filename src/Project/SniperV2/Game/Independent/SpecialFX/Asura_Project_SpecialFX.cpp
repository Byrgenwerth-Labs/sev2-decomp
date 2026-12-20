#include "SpecialFX/Asura_SpecialFX.h"
#include "SpecialFX/Sniper2_SkinEffect.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Decals/Asura_Decal_System.h"
#include "Decals/Asura_Decal_Manager.h"























// match: 0x016919F0
void Asura_SpecialFX_System::Project_Initialise()
{
}

// match: 0x01691A20
void Asura_SpecialFX_System::Project_Shutdown()
{
}

// match: 0x01691A50
void Asura_SpecialFX_System::Project_Reset()
{
}

// match: 0x01691A80
void Asura_SpecialFX_System::Project_Update()
{
}

// match: 0x01691AB0
void Asura_SpecialFX_System::Project_Render()
{
}

// match: 0x01691AE0
void Asura_SpecialFX_System::Project_RenderLate()
{
    Sniper2_SkinEffect::RenderTransparentPasses();
}

// match: 0x01691B30
void Asura_SpecialFX_System::Project_RenderPostToneMap()
{
}

// match: 0x01691B60
void Asura_Decal_System::Project_SetupTemplates()
{
}

// match: 0x01691B90
const Asura_Decal_Template *Asura_Decal_System::Project_GetDecalTemplate(unsigned int uDecalTemplateID)
{
    return Asura_Decal_Manager::GetDecalTemplate(uDecalTemplateID);
}

// match: 0x01691BE0
const Asura_Decal_Material *Asura_Decal_System::Project_GetDecalMaterial(unsigned int uDecalMaterialID)
{
    return Asura_Decal_Manager::GetDecalMaterial(uDecalMaterialID);
}
