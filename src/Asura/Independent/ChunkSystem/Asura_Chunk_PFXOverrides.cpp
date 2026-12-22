#include "ChunkSystem/Asura_Chunk_PFXOverrides.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"























































// match: 0x00C4E380
template <typename T, int N>
static void LoadOverridesFromStream(Asura_ResourceSetWithOverride<T, N> &xResourceSet, Asura_Chunk_Stream &xStream)
{
    unsigned int uNumOverrideMaps;
    xStream >> uNumOverrideMaps;
    for (unsigned int u = 0; u < uNumOverrideMaps; u++) {
        unsigned int uNumOverrides;
        unsigned int uOverrideMapHash;
        xStream >> uOverrideMapHash;

        Asura_ResourceSetOverrideMap<T> *pxOverrideMap = xResourceSet.GetOverrideMapByHash(uOverrideMapHash);
        if (pxOverrideMap == NULL) {
            pxOverrideMap = xResourceSet.AllocateOverrideMap(uOverrideMapHash);
        }

        xStream >> uNumOverrides;

        for (unsigned int v = 0; v < uNumOverrides; v++) {
            unsigned int uTemplateHash;
            unsigned int uOverrideHash;
            xStream >> uTemplateHash;
            xStream >> uOverrideHash;

            if (uTemplateHash == 0) {
                continue;
            }
            unsigned int uOverrideNewHash = pxOverrideMap->GetOverride(uTemplateHash);
            if (uOverrideNewHash == uTemplateHash) {
                pxOverrideMap->CreateOverride(uTemplateHash, uOverrideHash);
            }
        }
    }
}


















// match: 0x00C4E130
bool Asura_Chunk_PFXOverrides::Process(const int iFileHandle) const
{
    if (Version > 2)
    {
        ASURA_ASSERT(false, "Unexpected chunk version found.");
        return false;
    } else {
        Asura_Chunk_File_Stream xStream(iFileHandle);
        LoadOverridesFromStream(Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::GetResourceSet(), xStream);
        LoadOverridesFromStream(Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template, 10>::GetResourceSet(), xStream);
        if (Version >= 2) {
            LoadOverridesFromStream(Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template, 6>::GetResourceSet(), xStream);
        }
        return true;
    }
}
