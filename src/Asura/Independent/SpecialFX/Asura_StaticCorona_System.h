#pragma once

#include "Core/Asura_Maths.h"

class Asura_StaticCorona {
    friend class Asura_StaticCorona_Handler;

public:
    void Initialise();
    void UpdateCorona();
    void DeleteCorona();
    const Asura_StaticCorona &operator=(const Asura_StaticCorona &xCorona);

    float m_fRed;
    float m_fGreen;
    float m_fBlue;
    float m_fRadius;
    int m_iTextureID;
    float m_fVolumetricDepthScale;
    Asura_Vector_3 m_xPosition;
    Asura_Vector_3 m_xDirection;
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bUseDirectionEffect : 1;
            unsigned int m_bDontFadeWithDistance : 1;
            unsigned int m_bDontFadeNear : 1;
            unsigned int m_bUnused : 1;
            unsigned int m_uSpareBits : 27;
            unsigned int m_bNotAllocated : 1;
        };
    };
private:
    int m_iCoronaHandle;
};


























































































class Asura_StaticCorona_Handler {
public:
    // match: 0x011E9000
    Asura_StaticCorona_Handler()
    {





    }
    // match: 0x011E9040
    ~Asura_StaticCorona_Handler() {




    }

    void Initialise();
    void Shutdown();
    void Reset();
    int AllocateOnLoad(int iNumberOfCoronas);
    Asura_StaticCorona *GetCorona(int iIndex);
    int GetNumberOfCoronas();
    bool IncreaseAllocation(int iAmount);

private:
    int m_iArraySize;
    int m_iNumberOfCoronas;
    Asura_StaticCorona *m_pxCoronas;
};



















class Asura_StaticCorona_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();


    // match: 0x00C1A3A0
    static int AllocateOnLoad(int iNumberOfCoronas) { return GetCurrentHandler().AllocateOnLoad(iNumberOfCoronas); }
    // match: 0x00C1A400
    static Asura_StaticCorona *GetCorona(int iIndex) { return GetCurrentHandler().GetCorona(iIndex); }
    static int GetNumberOfCoronas();














































    // match: 0x00C1A460
    static Asura_StaticCorona_Handler &GetCurrentHandler() { return s_xHandler; }

private:
    static bool IncreaseAllocation(int iAmount);
    static Asura_StaticCorona_Handler s_xHandler;
};
