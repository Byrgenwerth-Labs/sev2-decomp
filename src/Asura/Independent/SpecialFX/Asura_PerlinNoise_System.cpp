#include "SpecialFX/Asura_PerlinNoise_System.h"









// data: 0x01BEC390
int Asura_PerlinNoise_System::s_aiPermutation[34];
// data: 0x01BEC418
bool Asura_PerlinNoise_System::s_bNoiseInitialised = false;



// match: 0x011E2420
void Asura_PerlinNoise_System::Initialise()
{
    ASURA_ASSERT(!s_bNoiseInitialised, "Noise system already initialised");
    if (s_bNoiseInitialised) return;
    s_bNoiseInitialised = true;

    int i, j, k;

    for (i = 0; i < 16; i++)
    {
        s_aiPermutation[i] = i;
        s_axGradients[i].RandomDirection();
    }

    while (--i)
    {
        k = s_aiPermutation[i];
        s_aiPermutation[i] = s_aiPermutation[j = Asura_Random::GetIntU() % 16];
        s_aiPermutation[j] = k;
    }

    for (i = 0; i < 18; i++)
    {
        s_aiPermutation[16 + i] = s_aiPermutation[i];
        s_axGradients[16 + i] = s_axGradients[i];
    }
}
// data: 0x01BEC420
Asura_Vector_3 Asura_PerlinNoise_System::s_axGradients[34];

// match: 0x011E28B0
static float s_curve(float fValue)
{
    return fValue * fValue * (3.0f - 2.0f * fValue);
}

// match: 0x011E2900
static float lerp(float fScale, float fValue1, float fValue2)
{
    return fValue1 + fScale * (fValue2 - fValue1);
}






// match: 0x011E2940
static void Setup(const float fInput, int &iLowGrid, int &iHighGrid, float &fOffsetFromLow, float &fOffsetFromHigh)
{
    const float fTemp = fInput + 4096.0f;
    const int iTemp = Asura_Maths::FloatToInt_Chop(fTemp);
    iLowGrid = iTemp & 15;
    iHighGrid = iLowGrid + 1;
    fOffsetFromLow = fTemp - (float)iTemp;
    fOffsetFromHigh = fOffsetFromLow - 1.0f;
}
// match: 0x011E25F0
float Asura_PerlinNoise_System::GetNoise(float fValue, float *pfGradient)
{
    ASURA_ASSERT(s_bNoiseInitialised, "Noise system not initialised");
    int iBX0, iBX1;
    float fRX0, fRX1;
    float fU, fV;
    float afVec[1];
    afVec[0] = fValue;

    Setup(afVec[0], iBX0, iBX1, fRX0, fRX1);

    fU = fRX0 * s_axGradients[s_aiPermutation[iBX0]].x;
    fV = fRX1 * s_axGradients[s_aiPermutation[iBX1]].x;

    if (pfGradient != NULL)
    {
        *pfGradient = s_axGradients[s_aiPermutation[iBX0]].x * (1.0f - 9.0f * fRX0 * fRX0 + 8.0f * fRX0 * fRX0 * fRX0)
            - s_axGradients[s_aiPermutation[iBX1]].x * (6.0f * fRX0 - 15.0f * fRX0 * fRX0 + 8.0f * fRX0 * fRX0 * fRX0);
    }

    return lerp(s_curve(fRX0), fU, fV);
}




// match: 0x011E2BA0
float Asura_PerlinNoise_System::GetNoise2D(const float *afVec, Asura_Vector_2 *pxGradient)
{
    ASURA_ASSERT(s_bNoiseInitialised, "Noise system not initialised");
    int iBX0, iBX1, iBY0, iBY1, iB00, iB10, iB01, iB11;
    float fRX0, fRX1, fRY0, fRY1, fSX, fSY, fA, fB, fBX, fU, fV, fAX = 0.0f;
    Asura_Vector_3 *pxQ00, *pxQ01, *pxQ10, *pxQ11;
    int i, j;

    Setup(afVec[0], iBX0, iBX1, fRX0, fRX1);
    Setup(afVec[1], iBY0, iBY1, fRY0, fRY1);

    i = s_aiPermutation[iBX0];
    j = s_aiPermutation[iBX1];

    iB00 = s_aiPermutation[i + iBY0];
    iB10 = s_aiPermutation[j + iBY0];
    iB01 = s_aiPermutation[i + iBY1];
    iB11 = s_aiPermutation[j + iBY1];

    fSX = s_curve(fRX0);
    fSY = s_curve(fRY0);

    pxQ00 = &s_axGradients[iB00]; fU = fRX0 * pxQ00->x + fRY0 * pxQ00->y;
    pxQ10 = &s_axGradients[iB10]; fV = fRX1 * pxQ10->x + fRY0 * pxQ10->y;
    fA = lerp(fSX, fU, fV);
    if (pxGradient) fAX = 6.0f * fRX0 * fRX1 * (fU - fV) + lerp(fSX, pxQ00->x, pxQ10->x);

    pxQ01 = &s_axGradients[iB01]; fU = fRX0 * pxQ01->x + fRY1 * pxQ01->y;
    pxQ11 = &s_axGradients[iB11]; fV = fRX1 * pxQ11->x + fRY1 * pxQ11->y;
    fB = lerp(fSX, fU, fV);
    if (pxGradient)
    {
        fBX = 6.0f * fRX0 * fRX1 * (fU - fV) + lerp(fSX, pxQ01->x, pxQ11->x);

        pxGradient->x = lerp(fSY, fAX, fBX);
        pxGradient->y = 6.0f * fRY0 * fRY1 * (fA - fB) + (1.0f - fSY) * lerp(fSX, pxQ00->y, pxQ10->y) + fSY * lerp(fSX, pxQ01->y, pxQ11->y);
    }

    return lerp(fSY, fA, fB);
}



// match: 0x011E37E0
float Asura_PerlinNoise_System::Noise3DHelper(int iBX0, int iBX1, int iBY0, int iBY1, int iBZ0, int iBZ1, float fRX0, float fRX1, float fRY0, float fRY1, float fRZ0, float fRZ1)
{
    int iB00, iB10, iB01, iB11;
    float fSX, fSY, fSZ, fA, fB, fC, fD, fU, fV;
    Asura_Vector_3 *pxQ = NULL;
    int i, j;

    i = s_aiPermutation[iBX0];
    j = s_aiPermutation[iBX1];

    iB00 = s_aiPermutation[i + iBY0];
    iB10 = s_aiPermutation[j + iBY0];
    iB01 = s_aiPermutation[i + iBY1];
    iB11 = s_aiPermutation[j + iBY1];

    fSX = s_curve(fRX0);
    fSY = s_curve(fRY0);
    fSZ = s_curve(fRZ0);

    pxQ = &s_axGradients[iB00] + iBZ0; fU = fRX0 * pxQ->x + fRY0 * pxQ->y + fRZ0 * pxQ->z;
    pxQ = &s_axGradients[iB10] + iBZ0; fV = fRX1 * pxQ->x + fRY0 * pxQ->y + fRZ0 * pxQ->z;
    fA = lerp(fSX, fU, fV);

    pxQ = &s_axGradients[iB01] + iBZ0; fU = fRX0 * pxQ->x + fRY1 * pxQ->y + fRZ0 * pxQ->z;
    pxQ = &s_axGradients[iB11] + iBZ0; fV = fRX1 * pxQ->x + fRY1 * pxQ->y + fRZ0 * pxQ->z;
    fB = lerp(fSX, fU, fV);

    fC = lerp(fSY, fA, fB);

    pxQ = &s_axGradients[iB00] + iBZ1; fU = fRX0 * pxQ->x + fRY0 * pxQ->y + fRZ1 * pxQ->z;
    pxQ = &s_axGradients[iB10] + iBZ1; fV = fRX1 * pxQ->x + fRY0 * pxQ->y + fRZ1 * pxQ->z;
    fA = lerp(fSX, fU, fV);

    pxQ = &s_axGradients[iB01] + iBZ1; fU = fRX0 * pxQ->x + fRY1 * pxQ->y + fRZ1 * pxQ->z;
    pxQ = &s_axGradients[iB11] + iBZ1; fV = fRX1 * pxQ->x + fRY1 * pxQ->y + fRZ1 * pxQ->z;
    fB = lerp(fSX, fU, fV);

    fD = lerp(fSY, fA, fB);

    return lerp(fSZ, fC, fD);
}

































































































// match: 0x011E2A00
void Asura_PerlinNoise_System::CalculateNoiseVector(const Asura_Vector_3 &xPosition, Asura_Vector_3 &xVector)
{
    const float afVec0[2] = { xPosition[1], xPosition[2] };
    xVector[0] = GetNoise2D(afVec0, NULL);
    const float afVec1[2] = { xPosition[2], xPosition[0] };
    xVector[1] = GetNoise2D(afVec1, NULL);
    const float afVec2[2] = { xPosition[0], xPosition[1] };
    xVector[2] = GetNoise2D(afVec2, NULL);
}

// match: 0x011E3200
void Asura_PerlinNoise_System::CalculateNoiseVector(const Asura_AVector3 &xPosition, Asura_AVector3 &xVector)
{
    const float afVec0[2] = { xPosition.GetY(), xPosition.GetZ() };
    xVector.SetX(GetNoise2D(afVec0, NULL));
    const float afVec1[2] = { xPosition.GetZ(), xPosition.GetX() };
    xVector.SetY(GetNoise2D(afVec1, NULL));
    const float afVec2[2] = { xPosition.GetX(), xPosition.GetY() };
    xVector.SetZ(GetNoise2D(afVec2, NULL));
}

// match: 0x011E3360
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Asura_PerlinNoise_System::CalculateNoiseVector(const Asura_Vector_3 &xPosition, const float fTime, Asura_Vector_3 &xVector)
{
    ASURA_ASSERT(s_bNoiseInitialised, "Noise system not initialised");
    int iBX0, iBX1, iBY0, iBY1, iBZ0, iBZ1, iBT0, iBT1;
    float fRX0, fRX1, fRY0, fRY1, fRZ0, fRZ1, fRT0, fRT1;
    Setup(xPosition[0], iBX0, iBX1, fRX0, fRX1);
    Setup(xPosition[1], iBY0, iBY1, fRY0, fRY1);
    Setup(xPosition[2], iBZ0, iBZ1, fRZ0, fRZ1);
    Setup(fTime, iBT0, iBT1, fRT0, fRT1);

    xVector[0] = Noise3DHelper(iBY0, iBY1, iBZ0, iBZ1, iBT0, iBT1, fRY0, fRY1, fRZ0, fRZ1, fRT0, fRT1);
    xVector[1] = Noise3DHelper(iBZ0, iBZ1, iBX0, iBX1, iBT0, iBT1, fRZ0, fRZ1, fRX0, fRX1, fRT0, fRT1);
    xVector[2] = Noise3DHelper(iBX0, iBX1, iBY0, iBY1, iBT0, iBT1, fRX0, fRX1, fRY0, fRY1, fRT0, fRT1);
}


// match: 0x011E3DA0
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Asura_PerlinNoise_System::CalculateNoiseVector(const Asura_AVector3 &xPosition, const float fTime, Asura_AVector3 &xVector)
{
    ASURA_ASSERT(s_bNoiseInitialised, "Noise system not initialised");
    int iBX0, iBX1, iBY0, iBY1, iBZ0, iBZ1, iBT0, iBT1;
    float fRX0, fRX1, fRY0, fRY1, fRZ0, fRZ1, fRT0, fRT1;
    Setup(xPosition.GetX(), iBX0, iBX1, fRX0, fRX1);
    Setup(xPosition.GetY(), iBY0, iBY1, fRY0, fRY1);
    Setup(xPosition.GetZ(), iBZ0, iBZ1, fRZ0, fRZ1);
    Setup(fTime, iBT0, iBT1, fRT0, fRT1);

    xVector.SetX(Noise3DHelper(iBY0, iBY1, iBZ0, iBZ1, iBT0, iBT1, fRY0, fRY1, fRZ0, fRZ1, fRT0, fRT1));
    xVector.SetY(Noise3DHelper(iBZ0, iBZ1, iBX0, iBX1, iBT0, iBT1, fRZ0, fRZ1, fRX0, fRX1, fRT0, fRT1));
    xVector.SetZ(Noise3DHelper(iBX0, iBX1, iBY0, iBY1, iBT0, iBT1, fRX0, fRX1, fRY0, fRY1, fRT0, fRT1));
}
