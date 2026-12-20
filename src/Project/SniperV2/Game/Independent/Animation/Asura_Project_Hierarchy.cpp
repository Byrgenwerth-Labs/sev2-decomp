#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Animation.h"




















// match: 0x014D6EE0
// Asura_Hierarchy_System::Project_Initialise
void Asura_Hierarchy_System::Project_Initialise()
{
}
// match: 0x014D6F10
void Asura_Hierarchy_System::Project_Shutdown()
{
}
// match: 0x014D6F40
void Asura_Hierarchy_System::Project_Reset()
{
}

// match: 0x014D6F70
void Asura_Hierarchy_System::Project_RenderSkin(const Asura_Animation *pxAnim, unsigned int uCamVisFlags, unsigned int uRenderFlags)
{
    Asura_Hierarchy_System::Platform_RenderSkin(pxAnim, pxAnim->GetAlpha(), uCamVisFlags, uRenderFlags);
}

// match: 0x014D6FE0
void Asura_Hierarchy_System::Project_RenderHierarchy(const Asura_Animation *pxAnim, unsigned int uCamVisFlags, unsigned int uRenderFlags)
{
    Asura_Hierarchy_System::Platform_RenderHierarchy(pxAnim, uCamVisFlags, uRenderFlags);
}

// match: 0x014D7040
Asura_Hierarchy_Skin *Asura_Hierarchy_System::Project_AllocateSkin()
{
    return new Asura_Hierarchy_Skin;
}
