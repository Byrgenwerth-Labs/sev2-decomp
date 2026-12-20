#include "SpecialFX/Asura_SimplexNoise_System.h"

// data: 0x01BEC6A8
bool Asura_SimplexNoise_System::s_bNoiseInitialised = false;

// data: 0x01BEC628
int g_aiPermutation[32];



















// data: 0x01BEC6B0
Asura_Vector_3 g_axGradients[12] =
{
    Asura_Vector_3(0, 1, 1),
    Asura_Vector_3(0, 1, -1),
    Asura_Vector_3(0, -1, 1),
    Asura_Vector_3(0, -1, -1),
    Asura_Vector_3(1, 0, 1),
    Asura_Vector_3(1, 0, -1),
    Asura_Vector_3(-1, 0, 1),
    Asura_Vector_3(-1, 0, -1),
    Asura_Vector_3(1, 1, 0),
    Asura_Vector_3(1, -1, 0),
    Asura_Vector_3(-1, 1, 0),
    Asura_Vector_3(-1, -1, 0)
};


































// match: 0x011E4310
void Asura_SimplexNoise_System::Initialise()
{
    ASURA_ASSERT(!s_bNoiseInitialised, "Noise system already initialised");
    if (s_bNoiseInitialised) { return; }
    s_bNoiseInitialised = true;


    for (unsigned int u = 0; u < 16; ++u) {

        g_aiPermutation[u] = u;
    }
    int iCounter = 16;
    while (--iCounter) {

        const int iBackup = g_aiPermutation[iCounter];

        const int iRandom = Asura_Random::GetIntU(0, 15);
        g_aiPermutation[iCounter] = g_aiPermutation[iRandom];
        g_aiPermutation[iRandom] = iBackup;
    }

    for (unsigned int u = 0; u < 16; ++u) {

        g_aiPermutation[u + 16] = g_aiPermutation[u];
    }

}
// match: 0x011E44A0
float Asura_SimplexNoise_System::GetNoise(const Asura_Vector_2 &xValue)
{
    ASURA_ASSERT(0.f, "2D simplex noise not yet implemented");
    return 0.0f;
}
// match: 0x011E4550
float GetContributionFromVertex(const Asura_Vector_3 &xOffset, const int iX, const int iY, const int iZ)
{
    const float fT = 0.6f - xOffset.MagnitudeSquared();
    if (fT > 0.0f) {

        const float fTSq = fT * fT;
        const float fScale = 8.0f * fTSq * fTSq;

        const int iXMod = iX & 15;
        const int iYMod = iY & 15;
        const int iZMod = iZ & 15;
        const int iGradientIndex = g_aiPermutation[iXMod + g_aiPermutation[iYMod + g_aiPermutation[iZMod]]];
        const Asura_Vector_3 &xGradient = g_axGradients[iGradientIndex % 12u];
        return fScale * (xGradient * xOffset);
    }














    return 0.0f;
}
// match: 0x011E4670
// stop: VC9 $T9999/$T10000 temp sort wrap at current PCH symbol count (identical code & reloc CRC)
float Asura_SimplexNoise_System::GetNoise(const Asura_Vector_3 &xValue)
{
    float fSum = 0.0f;

    const float fSkewFactor = 1.0f / 3.0f;
    const float fSkewOffset = (xValue.x + xValue.y + xValue.z) * fSkewFactor;

    const int iCellX = Asura_Maths::FloatToInt_Chop(xValue.x + fSkewOffset);
    const int iCellY = Asura_Maths::FloatToInt_Chop(xValue.y + fSkewOffset);
    const int iCellZ = Asura_Maths::FloatToInt_Chop(xValue.z + fSkewOffset);

    const float fUnskewFactor = 1.0f / 6.0f;
    Asura_Vector_3 xUnskewFactor(fUnskewFactor, fUnskewFactor, fUnskewFactor);

    const float fUnskewOffset = (iCellX + iCellY + iCellZ) * fUnskewFactor;
    Asura_Vector_3 xUnskewOffset(fUnskewOffset, fUnskewOffset, fUnskewOffset);
    Asura_Vector_3 xCellCoords(static_cast<float>(iCellX), static_cast<float>(iCellY), static_cast<float>(iCellZ));
    Asura_Vector_3 xOffset0 = xValue - xCellCoords + xUnskewOffset;
    fSum += GetContributionFromVertex(xOffset0, iCellX, iCellY, iCellZ);


    const unsigned int uHighest = xOffset0.x >= xOffset0.z ? (xOffset0.x >= xOffset0.y ? 0 : 1) : (xOffset0.y >= xOffset0.z ? 1 : 2);
    const unsigned int uLowest = xOffset0.x < xOffset0.z ? (xOffset0.x < xOffset0.y ? 0 : 1) : (xOffset0.y < xOffset0.z ? 1 : 2);

    unsigned int auSimplexVertex[3] = { 0, 0, 0 };


    ++auSimplexVertex[uHighest];
    Asura_Vector_3 xVertex1Coords(static_cast<float>(auSimplexVertex[0]), static_cast<float>(auSimplexVertex[1]), static_cast<float>(auSimplexVertex[2]));
    Asura_Vector_3 xOffset1 = xOffset0 - xVertex1Coords + xUnskewFactor;
    fSum += GetContributionFromVertex(xOffset1, iCellX + auSimplexVertex[0], iCellY + auSimplexVertex[1], iCellZ + auSimplexVertex[2]);


    ++auSimplexVertex[3 - uHighest - uLowest];
    Asura_Vector_3 xVertex2Coords(static_cast<float>(auSimplexVertex[0]), static_cast<float>(auSimplexVertex[1]), static_cast<float>(auSimplexVertex[2]));
    Asura_Vector_3 xOffset2 = xOffset0 - xVertex2Coords + xUnskewFactor * 2.0f;
    fSum += GetContributionFromVertex(xOffset2, iCellX + auSimplexVertex[0], iCellY + auSimplexVertex[1], iCellZ + auSimplexVertex[2]);

    // Both the second and third offsets use twice the unskew factor.
    ++auSimplexVertex[uLowest];
    Asura_Vector_3 xVertex3Coords(static_cast<float>(auSimplexVertex[0]), static_cast<float>(auSimplexVertex[1]), static_cast<float>(auSimplexVertex[2]));
    Asura_Vector_3 xOffset3 = xOffset0 - xVertex3Coords + xUnskewFactor * 2.0f;
    fSum += GetContributionFromVertex(xOffset3, iCellX + auSimplexVertex[0], iCellY + auSimplexVertex[1], iCellZ + auSimplexVertex[2]);


    return 2.0f * fSum;
}

// match: 0x011E4F20
void Asura_SimplexNoise_System::CalculateNoiseVector(const Asura_Vector_3 &xPosition, Asura_Vector_3 &xVector)
{
    xVector[0] = GetNoise(Asura_Vector_2(xPosition[1], xPosition[2]));
    xVector[1] = GetNoise(Asura_Vector_2(xPosition[2], xPosition[0]));
    xVector[2] = GetNoise(Asura_Vector_2(xPosition[0], xPosition[1]));
}

// match: 0x011E5070
void Asura_SimplexNoise_System::CalculateNoiseVector(const Asura_AVector3 &xPosition, Asura_AVector3 &xVector)
{
    xVector.SetX(GetNoise(Asura_Vector_2(xPosition.GetY(), xPosition.GetZ())));
    xVector.SetY(GetNoise(Asura_Vector_2(xPosition.GetZ(), xPosition.GetX())));
    xVector.SetZ(GetNoise(Asura_Vector_2(xPosition.GetX(), xPosition.GetY())));
}


// match: 0x011E5180
void Asura_SimplexNoise_System::CalculateNoiseVector(const Asura_Vector_3 &xPosition, const float fTime, Asura_Vector_3 &xVector)
{
    xVector[0] = GetNoise(Asura_Vector_3(xPosition[1], xPosition[2], fTime));
    xVector[1] = GetNoise(Asura_Vector_3(xPosition[2], xPosition[0], fTime));
    xVector[2] = GetNoise(Asura_Vector_3(xPosition[0], xPosition[1], fTime));
}


// match: 0x011E52F0
void Asura_SimplexNoise_System::CalculateNoiseVector(const Asura_AVector3 &xPosition, const float fTime, Asura_AVector3 &xVector)
{
    xVector.SetX(GetNoise(Asura_Vector_3(xPosition.GetY(), xPosition.GetZ(), fTime)));
    xVector.SetY(GetNoise(Asura_Vector_3(xPosition.GetZ(), xPosition.GetX(), fTime)));
    xVector.SetZ(GetNoise(Asura_Vector_3(xPosition.GetX(), xPosition.GetY(), fTime)));
}
