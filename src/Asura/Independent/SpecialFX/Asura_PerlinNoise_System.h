#pragma once

class Asura_PerlinNoise_System {
public:
    static void Initialise();
    static float GetNoise(float fValue, float *pfGradient = NULL);
    static float GetNoise2D(const float *afVec, Asura_Vector_2 *pxGradient = NULL);
    static float GetNoise3D(const float *afVec);
    static void CalculateNoiseVector(const Asura_Vector_3 &xPosition, Asura_Vector_3 &xVector);
    static void CalculateNoiseVector(const Asura_AVector3 &xPosition, Asura_AVector3 &xVector);
    static void CalculateNoiseVector(const Asura_Vector_3 &xPosition, const float fTime, Asura_Vector_3 &xVector);
    static void CalculateNoiseVector(const Asura_AVector3 &xPosition, const float fTime, Asura_AVector3 &xVector);

private:
    static float Noise3DHelper(int iBX0, int iBX1, int iBY0, int iBY1, int iBZ0, int iBZ1, float fRX0, float fRX1, float fRY0, float fRY1, float fRZ0, float fRZ1);

    static int s_aiPermutation[34];
    static Asura_Vector_3 s_axGradients[34];
    static bool s_bNoiseInitialised;
};
