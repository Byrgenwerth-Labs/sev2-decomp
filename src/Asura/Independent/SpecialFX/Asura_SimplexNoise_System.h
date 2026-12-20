#pragma once

class Asura_SimplexNoise_System {
public:
    static void Initialise();
    static float GetNoise(const Asura_Vector_3 &);
    static float GetNoise(const Asura_Vector_2 &);
    static void CalculateNoiseVector(const Asura_AVector3 &, const float, Asura_AVector3 &);
    static void CalculateNoiseVector(const Asura_Vector_3 &, const float, Asura_Vector_3 &);
    static void CalculateNoiseVector(const Asura_AVector3 &, Asura_AVector3 &);
    static void CalculateNoiseVector(const Asura_Vector_3 &, Asura_Vector_3 &);
private:
    static bool s_bNoiseInitialised;
};

extern int g_aiPermutation[32];
extern Asura_Vector_3 g_axGradients[12];
