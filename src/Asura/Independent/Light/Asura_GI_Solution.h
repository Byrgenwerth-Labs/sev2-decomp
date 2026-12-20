#pragma once

class Asura_RGBA;
class Asura_SphericalHarmonics_Order2_RGB;
class Asura_Vector_3;

class Asura_GI_IrradianceSample {
    friend class Asura_GI_Solution_Handler;
    friend class Asura_Chunk_GI_Solution;

    // match: 0x0101E970
    unsigned int GetPlaneAxis() const { return m_uPlaneSplitFlag & 3; }

    union {
        float m_afPosition[3];
        struct {
            unsigned int m_uDummyValueX;
            unsigned int m_uPlaneSplitFlag;
            unsigned int m_uDummyValueZ;
        };
    };
    float m_afCoefficients[12];
};

























































class Asura_GI_Solution_Handler {
    friend class Asura_Chunk_GI_Solution;

public:
    Asura_GI_Solution_Handler();
    ~Asura_GI_Solution_Handler();
    void Initialise();
    void Reset();
    void Shutdown();
    void GetStaticIrradiance(Asura_SphericalHarmonics_Order2_RGB &, const Asura_Vector_3 &);
    void GetDynamicIrradiance(Asura_SphericalHarmonics_Order2_RGB &, const Asura_Vector_3 &);
    void GetTotalIrradiance(Asura_SphericalHarmonics_Order2_RGB &, const Asura_Vector_3 &);
    void CalculateDiffuseAtPoint(Asura_RGBA &, const Asura_Vector_3 &);
    void CalculateDiffuseAtPoint(Asura_RGBA &, const Asura_Vector_3 &, const Asura_Vector_3 &, bool);
    unsigned int GetNumberOfSamples();
    void DebugDrawGISamples();

private:
    unsigned int m_uNumberOfSamples;
    Asura_GI_IrradianceSample *m_pxSamples;
    const Asura_GI_IrradianceSample **m_ppxProximalSamples;
    float *m_fProximalSampleDistancesSquared;
};















class Asura_GI_Solution {
public:
    static void DoDebugOverlay(void *const);
    static void Initialise();
    static void Reset();
    static void Shutdown();
    // match: 0x01020390
    static void GetStaticIrradiance(Asura_SphericalHarmonics_Order2_RGB &xResult, const Asura_Vector_3 &xPosition)
    {
        GetCurrentHandler().GetStaticIrradiance(xResult, xPosition);
    }

    // match: 0x010203F0
    static void GetDynamicIrradiance(Asura_SphericalHarmonics_Order2_RGB &xResult, const Asura_Vector_3 &xPosition)
    {
        GetCurrentHandler().GetDynamicIrradiance(xResult, xPosition);
    }
    static void GetTotalIrradiance(Asura_SphericalHarmonics_Order2_RGB &, const Asura_Vector_3 &);
    static void CalculateDiffuseAtPoint(Asura_RGBA &, const Asura_Vector_3 &);
    static void CalculateDiffuseAtPoint(Asura_RGBA &, const Asura_Vector_3 &, const Asura_Vector_3 &, bool);




























































    // match: 0x00C2DEB0
    static Asura_GI_Solution_Handler &GetCurrentHandler() { return s_xHandler; }

    static Asura_SphericalHarmonics_Order2_RGB s_xSHForCurrentRender;
    static Asura_SphericalHarmonics_Order2_RGB s_xStaticSHForCurrentRender;
    static Asura_SphericalHarmonics_Order2_RGB s_xDynamicSHForCurrentRender;

private:
    static Asura_GI_Solution_Handler s_xHandler;
};
