#include "ChunkSystem/Asura_Chunk_Fog.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Fog.h"

struct ChunkData {
    enum {
        VERSION = 1,
    };

    Asura_RGBA xColour;
    float fNearPlane;
    float fFarPlane;
    float fValueAtFarPlane;
    float fSkyboxValue;
    Asura_Vector_2 xGraphFogExtraPoint;
};































































// match: 0x00C29BF0
// Asura_Chunk_Fog::Process
bool Asura_Chunk_Fog::Process(int iFileHandle) const
{
    Asura_Fog::EnableFog((Flags & 1) != 0);
    Asura_Fog::EnableGraphFog((Flags & 2) != 0);

    switch (Version) {
    case ChunkData::VERSION:
        {

























            ChunkData xData;
            Asura_FileAccess::ReadData(iFileHandle, &xData, sizeof(ChunkData), false);

            Asura_Fog::SetInitialFogColour(xData.xColour);
            Asura_Fog::SetInitialFogNearPlane(xData.fNearPlane);
            Asura_Fog::SetInitialFogFarPlane(xData.fFarPlane);
            Asura_Fog::SetInitialFogValueAtFarPlane(xData.fValueAtFarPlane);
            Asura_Fog::SetInitialSkyboxFogBlendFactor(xData.fSkyboxValue);
            Asura_Fog::SetInitialGraphFogPoint(xData.xGraphFogExtraPoint);
            break;
        }

    default:
        {


        ASURA_ASSERT(false, "Unsupported version number");
        }
        break;
    }



    return true;
}
