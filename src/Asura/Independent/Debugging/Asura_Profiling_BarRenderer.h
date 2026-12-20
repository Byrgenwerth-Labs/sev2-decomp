#pragma once

class Asura_Profiling_BarRenderer_Data;

class Asura_Profiling_BarRenderer {
public:
    static void Render(Asura_Profiling_BarRenderer_Data &);
    static void SetDivisionCountReductionDelay(float);
    static void SetDivisionCountIncreaseDelay(float);
    static void SetMaxDivisions(int);
    static void SetTargetFrameRate(float);
};

class Asura_Profiling_BarRenderer_Data {
    friend class Asura_Profiling_BarRenderer;
public:
    Asura_Profiling_BarRenderer_Data();
    void SetBackgroundColours(const unsigned int *, unsigned int);
    void SetBarColours(const unsigned int *, unsigned int, unsigned int);
    void SetUseDefaultBackgroundColours();
    void SetYOffset(float);
    void SetNewFrameData(float, const float *, unsigned int);
private:
    const unsigned int *m_puBackgroundARGBs;
    unsigned int m_uNumBackgroundARGBs;
    const unsigned int *m_puBarARGBs;
    unsigned int m_uNumBarARGBs;
    unsigned int m_uFrameRemainderARGB;
    float m_fYOffset;
    float m_fTotalFrameTime;
    const float *m_pfTimers;
    unsigned int m_uNumTimers;
};
