#pragma once

#include "Camera/Asura_Camera.h"
#include "Core/Asura_String.h"

class Asura_Weather_CylinderVertex {
public:
    /* 0x0000 */ float m_fX;
    /* 0x0004 */ float m_fY;
    /* 0x0008 */ float m_fZ;
    /* 0x000C */ float m_fR;
    /* 0x0010 */ float m_fG;
    /* 0x0014 */ float m_fB;
    /* 0x0018 */ float m_fA;
    /* 0x001C */ float m_fU;
    /* 0x0020 */ float m_fV;
};

class Asura_Weather_CylinderProperties {
public:
    Asura_Weather_CylinderProperties();
    ~Asura_Weather_CylinderProperties();
    void SetName(const Asura_String &);

    Asura_String m_xCylinderName;
    unsigned int m_uCylinderHash;
    Asura_String m_xTextureName;
    int m_iTextureID;
    float m_fRadius;
    float m_fBaseFadeOutDistance;
    float m_fTopFadeOutDistance;
    float m_fHeight;
    unsigned int m_uUScale;
    float m_fVScale;
    float m_fScrollSpeed;
    unsigned int m_uSegments;
    float m_fMaxAlpha;
    float m_fStrength;
    float m_fCameraOffset;
    unsigned int m_uWeatherPFXTemplate;
    float m_fWeatherPFXHeight;

    static bool NameAlreadyExists(const Asura_String &);
    static float s_fCurrentScrollPosition;
};

class Asura_Weather_System {
    friend class Asura_Chunk_WeatherSystem;
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void Render();
    static Asura_Weather_CylinderProperties &GetCurrentWeatherCylinder();
    static void SetWeatherCylinderStrength(float);






















































    // match: 0x011E9280
    // Asura_Weather_System::GetNumWeatherCylinders
    static unsigned int GetNumWeatherCylinders() { return s_uNumWeatherCylinders; }
    static Asura_Weather_CylinderProperties *GetWeatherCylinder(unsigned int);
    static void SetWeatherCylinder(const unsigned int);
private:
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static void Platform_RenderSunGlare();
    static void Platform_RenderHorizonGlare();
    static void Platform_RenderLensFlare();
    static void Platform_RenderWeatherCylinder();
    enum {
        SUNFLAG_GLARE = 1,
        SUNFLAG_LENSFLARE = 2,
        SUNFLAG_HORIZONGLARE = 4
    };
    static unsigned int s_uSunFlags;
    static Asura_Vector_3 s_xSunPos;
    static float s_fSunColourR;
    static float s_fSunColourG;
    static float s_fSunColourB;
    static float s_fHorizonGlareSizeDown;
    static float s_fHorizonGlareSizeUp;
    static void DestroyPFX();
    static void CreateVertexData(Asura_Weather_CylinderVertex *, unsigned short *);
    static unsigned int GetNumCylinderVertices(unsigned int);
    static unsigned int GetNumCylinderIndices(unsigned int);
    static void SetCylinderAlpha(Asura_Weather_CylinderVertex *, float, unsigned int);
    static void UpdateWeatherCylinder();
    static void UpdateWeatherPFX();
    static void InitialiseCylinderResources();
    static void DestroyCylinderResources();
    static void Platform_InitialiseCylinderResources();
    static void Platform_DestroyCylinderResources();
    static bool s_bPlatformDataValid;
    static unsigned int s_uCurrentWeatherCylinder;
    static unsigned int s_uNumWeatherCylinders;
    static Asura_Weather_CylinderProperties *s_pxWeatherCylinderProperties;
    static unsigned int s_auWeatherPFXHandles[4];
};
