#include "ChunkSystem/Asura_Chunk_MaterialResponseOverrides.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_MaterialResponse_System.h"



























































// match: 0x00C3FD10
bool Asura_Chunk_MaterialResponseOverrides::Process(const int iFileHandle) const
{
    if (Version > 1) {

        ASURA_ASSERT(false, "Unexpected chunk version found.");
        return false;
    } else {
        Asura_Chunk_File_Stream xStream(iFileHandle);
        unsigned int uNumOverrideMaps;
        xStream >> uNumOverrideMaps;

        for (unsigned int u = 0; u < uNumOverrideMaps; ++u) {
            unsigned int uNumOverrides;
            unsigned int uOverrideMapHash;
            xStream >> uOverrideMapHash;
            xStream >> uNumOverrides;

            Asura_MaterialResponse_OverrideMap *pxOverrideMap = Asura_MaterialResponse_System::GetOverrideMap(uOverrideMapHash);
            if (!pxOverrideMap) {
                pxOverrideMap = Asura_MaterialResponse_System::CreateOverrideMap(uOverrideMapHash, uNumOverrides);
            }

            for (unsigned int v = 0; v < uNumOverrides; ++v) {
                unsigned int uMaterialHash;
                unsigned int uOverrideHash;
                xStream >> uMaterialHash;
                xStream >> uOverrideHash;

                Asura_MaterialResponse_Override *pxOverride = pxOverrideMap->GetOverride(uMaterialHash);
                if (!pxOverride) {
                    pxOverride = pxOverrideMap->CreateOverride(uMaterialHash);
                    pxOverride->SetOverrideHashID(uOverrideHash);
                }
            }
        }

        return true;
    }
}
