#include "Animation/Asura_Hierarchy.h"




















// match: 0x013E3AB0
// Asura_Hierarchy_Skin::Platform_GetTextureIndex
int Asura_Hierarchy_Skin::Platform_GetTextureIndex() const { return -1; }

// match: 0x013E3AF0
// Asura_Hierarchy_Skin::Platform_GetMaterials
unsigned int Asura_Hierarchy_Skin::Platform_GetMaterials(const unsigned int uMaxMaterials, unsigned int *puMaterials) const { return 0; }

// match: 0x013E3B30
// Asura_Hierarchy_Skin::Platform_AnyMaterialMatchesProperty
bool Asura_Hierarchy_Skin::Platform_AnyMaterialMatchesProperty(bool (__cdecl *pfnMatch)(const unsigned int)) const { return false; }

// match: 0x013E3B70
// Asura_Hierarchy_System::Platform_RenderHierarchy
void Asura_Hierarchy_System::Platform_RenderHierarchy(const Asura_Animation *pxAnim, unsigned int uCamVisFlags, unsigned int uRenderFlags) {}

// match: 0x013E3BA0
// Asura_Hierarchy_System::Platform_RenderSkin
void Asura_Hierarchy_System::Platform_RenderSkin(const Asura_Animation *pxAnim, float fAlpha, unsigned int uCamVisFlags, unsigned int uRenderFlags) {}

// match: 0x013E3BD0
// Asura_Hierarchy_System::Platform_Initialise
void Asura_Hierarchy_System::Platform_Initialise() {}

// match: 0x013E3C00
// Asura_Hierarchy_System::Platform_Reset
void Asura_Hierarchy_System::Platform_Reset() {}

// match: 0x013E3C30
// Asura_Hierarchy_System::Platform_Shutdown
void Asura_Hierarchy_System::Platform_Shutdown() {}

// match: 0x013E3C60
// Asura_Hierarchy_System::Platform_RenderInstanceHierarchyDecal
void Asura_Hierarchy_System::Platform_RenderInstanceHierarchyDecal(const Asura_Animation *pxAnim, unsigned int uCamVisFlags) {}
