#pragma once

class Asura_Chunk_Stream;
// vtable: 0x01966F90
class Asura_FSFX_Component {
public:
    enum Type {
        FSFX_TEST = 0,
        FSFX_BRIGHTNESS_AND_CONTRAST = 1,
        FSFX_NOISE = 2,
        FSFX_RADIAL_BLUR = 4,
        FSFX_GAMMA = 7,
        FSFX_RGB_GAMMA = 8,
        FSFX_DESATURATE_AND_TINT = 9,
        FSFX_SM30_BLOOM = 10,
        FSFX_COLOUR_MAP = 11,
        FSFX_SM30_DEPTH_OF_FIELD = 12,
        FSFX_SM30_FISHEYE = 13,
        FSFX_SM30_DOUBLEVISION = 14,
        FSFX_SM30_MOTION_BLUR = 15,
        FSFX_TEXTURE_BLEND = 16,
        FSFX_COLOUR_CORRECTION = 17,
        FSFX_FIRST_PROJECT_SPECIFIC = 1000
    };

    enum Platform {
        FSFX_PLATFORM_PC = 0,
        FSFX_PLATFORM_PS2 = 1,
        FSFX_PLATFORM_XB = 2,
        FSFX_PLATFORM_PSP = 3,
        FSFX_PLATFORM_PS3 = 4,
        FSFX_PLATFORM_XB360 = 5,
        FSFX_PLATFORM_WII = 6,
        NUM_PLATFORMS = 7
    };

    static Asura_FSFX_Component *CreateOfType(const Asura_FSFX_Component::Type);
    Asura_FSFX_Component();
    // match: 0x00F5E780
    virtual ~Asura_FSFX_Component() {}
    virtual Asura_FSFX_Component *CreateCopy() = 0;
    virtual void Platform_Render(const float) = 0;
    virtual void PrintDebugInfo(unsigned int, unsigned int, unsigned int) const;
    virtual Asura_FSFX_Component::Type GetType() = 0;
    bool IsPlatformEnabled(const Asura_FSFX_Component::Platform) const;
    virtual const char *GetTypeDesc() const = 0;
    virtual void Deserialize(Asura_Chunk_Stream &) = 0;
    virtual unsigned int GetTextureCount() const;
    virtual int GetTextureIndex(const unsigned int) const;
    virtual const char *GetTextureName(const unsigned int) const;
    // match: 0x00F5E6D0
    virtual bool GetTextureIsSRGB(const unsigned int) const { return true; }

protected:
    void ReadStandardHeader(Asura_Chunk_Stream &, int &, int &);
    virtual int GetVersion() const = 0;
    static Asura_FSFX_Component *Project_CreateOfType(const Asura_FSFX_Component::Type);
    static void SetViewportForFinalRender();

    int m_iPlatformsActive;
};
// vtable: 0x01966FCC
class Asura_FSFX_Component_Test : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_Test();
    // match: 0x00F5ED30
    virtual ~Asura_FSFX_Component_Test() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F5EBC0
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_TEST; }
    // match: 0x00F5EB70
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F5EC40
    static const char *GetTypeDescID() { return "Test Effect"; }
    // match: 0x00F5EBF0
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F5EC80
    virtual int GetVersion() const { return 1; }
    bool m_bSubtractive;
    float m_fRed;
    float m_fGreen;
    float m_fBlue;
};
// vtable: 0x019670D4
class Asura_FSFX_Component_BrightnessAndContrast : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_BrightnessAndContrast();
    // match: 0x00F5F3F0
    virtual ~Asura_FSFX_Component_BrightnessAndContrast() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F5F270
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_BRIGHTNESS_AND_CONTRAST; }
    // match: 0x00F5F220
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F5F300
    static const char *GetTypeDescID() { return "Brightness And Contrast"; }
    // match: 0x00F5F2B0
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F5F340
    virtual int GetVersion() const { return 1; }
    float m_fBrightness;
    float m_fContrast;
};
// vtable: 0x019671E4
class Asura_FSFX_Component_DesaturateAndTint : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_DesaturateAndTint();
    // match: 0x00F5FA40
    virtual ~Asura_FSFX_Component_DesaturateAndTint() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F5F8C0
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_DESATURATE_AND_TINT; }
    // match: 0x00F5F870
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F5F950
    static const char *GetTypeDescID() { return "Desaturate And Tint"; }
    // match: 0x00F5F900
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F5F990
    virtual int GetVersion() const { return 1; }
    float m_fStrength;
    float m_fIntensityR;
    float m_fIntensityG;
    float m_fIntensityB;
};
// vtable: 0x019672E8
class Asura_FSFX_Component_Noise : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_Noise();
    // match: 0x00F600F0
    virtual ~Asura_FSFX_Component_Noise() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F5FF70
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_NOISE; }
    // match: 0x00F5FF20
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F60000
    static const char *GetTypeDescID() { return "Noise"; }
    // match: 0x00F5FFB0
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
    void SetTexture();
    virtual unsigned int GetTextureCount() const;
    virtual int GetTextureIndex(const unsigned int) const;
    virtual const char *GetTextureName(const unsigned int) const;
private:
    // match: 0x00F60040
    virtual int GetVersion() const { return 3; }
    float m_fAmount;
    Asura_String m_xTextureFilename;
    int m_iTextureID;
    unsigned int m_uTextureTileX;
    unsigned int m_uTextureTileY;
    unsigned int m_uTextureHash;
};
// vtable: 0x01967448
class Asura_FSFX_Component_RadialBlur : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_RadialBlur();
    // match: 0x00F60AA0
    virtual ~Asura_FSFX_Component_RadialBlur() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F60920
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_RADIAL_BLUR; }
    // match: 0x00F608D0
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F609B0
    static const char *GetTypeDescID() { return "Radial Blur"; }
    // match: 0x00F60960
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F609F0
    virtual int GetVersion() const { return 1; }
    float m_fSize;
    float m_fStrength;
    float m_fAngle;
    float m_fCentreX;
    float m_fCentreY;
};
// vtable: 0x0196752C
class Asura_FSFX_Component_Gamma : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_Gamma();
    // match: 0x00F61120
    virtual ~Asura_FSFX_Component_Gamma() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F60FA0
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_GAMMA; }
    // match: 0x00F60F50
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F61030
    static const char *GetTypeDescID() { return "Gamma Adjust"; }
    // match: 0x00F60FE0
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F61070
    virtual int GetVersion() const { return 1; }
    float m_fAmount;
};
// vtable: 0x01967608
class Asura_FSFX_Component_RGBGamma : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_RGBGamma();
    // match: 0x00F61740
    virtual ~Asura_FSFX_Component_RGBGamma() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F615C0
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_RGB_GAMMA; }
    // match: 0x00F61570
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F61650
    static const char *GetTypeDescID() { return "Gamma Adjust (RGB)"; }
    // match: 0x00F61600
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F61690
    virtual int GetVersion() const { return 1; }
    float m_fAmountR;
    float m_fAmountG;
    float m_fAmountB;
};
// vtable: 0x019676F4
class Asura_FSFX_Component_SM30_Bloom : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_Bloom();
    // match: 0x00F61E40
    virtual ~Asura_FSFX_Component_SM30_Bloom() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    // match: 0x00F61CC0
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_SM30_BLOOM; }
    // match: 0x00F61C70
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F61D50
    static const char *GetTypeDescID() { return "Advanced Bloom (SM3.0)"; }
    // match: 0x00F61D00
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F61D90
    virtual int GetVersion() const { return 1; }
    float m_fRBloomThreshold;
    float m_fGBloomThreshold;
    float m_fBBloomThreshold;
    float m_fROutputCol;
    float m_fGOutputCol;
    float m_fBOutputCol;
    float m_fBlurRadius;
    int m_iBlurPasses;
    float m_fSaturation;
    bool m_bAccumulate;
    float m_fAccumFade;
    bool m_bShowBlurBuffer;
    float m_fInputScale;
};
// vtable: 0x019679B8
class Asura_FSFX_Component_ColourMap : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_ColourMap();
    // match: 0x00F638E0
    virtual ~Asura_FSFX_Component_ColourMap() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F63680
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_COLOUR_MAP; }
    // match: 0x00F63630
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F63710
    static const char *GetTypeDescID() { return "Colour Map"; }
    // match: 0x00F636C0
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
    // match: 0x00F63750
    virtual unsigned int GetTextureCount() const { return 1; }
    // match: 0x00F63790
    virtual int GetTextureIndex(const unsigned int) const { return m_iColourMapIndex; }
    // match: 0x00F637D0
    virtual const char *GetTextureName(const unsigned int) const { return m_xColourMapName.GetString(); }
private:
    // match: 0x00F63830
    virtual int GetVersion() const { return 0; }
    Asura_String m_xColourMapName;
    int m_iColourMapIndex;
};
// vtable: 0x019677E8
class Asura_FSFX_Component_SM30_DepthOfField : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_DepthOfField();
    // match: 0x00F627A0
    virtual ~Asura_FSFX_Component_SM30_DepthOfField() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    virtual void PrintDebugInfo(unsigned int, unsigned int, unsigned int) const;
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    // match: 0x00F62540
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_SM30_DEPTH_OF_FIELD; }
    // match: 0x00F624F0
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F62580
    virtual unsigned int GetTextureCount() const { return 1; }
    // match: 0x00F625C0
    virtual int GetTextureIndex(const unsigned int) const { return m_iTextureMapIndex; }
    // match: 0x00F62600
    virtual const char *GetTextureName(const unsigned int) const { return m_xTextureMapName.GetString(); }
    // match: 0x00F626B0
    static const char *GetTypeDescID() { return "Depth of Field (SM3.0)"; }
    // match: 0x00F62660
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    void SetFocusDistances(const float *);
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F626F0
    virtual int GetVersion() const { return CHUNK_VERSION; }
    float m_afDistances[4];
    float m_fBlurRadius;
    int m_iBlurPasses;
    float m_fBlurDesaturate;
    float m_fBleedScale;
    bool m_bShowBlurBuffer;
    float m_fInputScale;
    Asura_String m_xTextureMapName;
    int m_iTextureMapIndex;
    float m_afTextureOffsetU;
    float m_afTextureOffsetV;
    float m_afTextureScaleU;
    float m_afTextureScaleV;
    bool m_bUseAspectCorrection;
    enum {
        CHUNK_VERSION = 3,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 1,
    };
};
// vtable: 0x01967A9C
class Asura_FSFX_Component_SM30_DoubleVision : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_DoubleVision();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F63EA0
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_SM30_DOUBLEVISION; }
    // match: 0x00F63E50
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    // match: 0x00F63F30
    static const char *GetTypeDescID() { return "Double Vision"; }
    // match: 0x00F63EE0
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F63F70
    virtual int GetVersion() const { return 1; }
    float m_fSpeed1;
    float m_fPhase1;
    float m_fSpeed2;
    float m_fPhase2;
    float m_fOrigXOffset1;
    float m_fOrigYOffset1;
    float m_fOrigXScale1;
    float m_fOrigYScale1;
    float m_fOrigXOffset2;
    float m_fOrigYOffset2;
    float m_fOrigXScale2;
    float m_fOrigYScale2;
};
// vtable: 0x01967B98
class Asura_FSFX_Component_SM30_FishEye : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_FishEye();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F64700
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_SM30_FISHEYE; }
    // match: 0x00F646B0
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F64740
    virtual unsigned int GetTextureCount() const { return 1; }
    // match: 0x00F64780
    virtual int GetTextureIndex(const unsigned int) const { return m_iTextureMapIndex; }
    // match: 0x00F647C0
    virtual const char *GetTextureName(const unsigned int) const { return m_xTextureMapName.GetString(); }
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    // match: 0x00F64870
    static const char *GetTypeDescID() { return "FishEye"; }
    // match: 0x00F64820
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F648B0
    virtual int GetVersion() const { return CHUNK_VERSION; }
    enum FishEye_Type {
        Gnomonical = 0,
        Linear = 1,
        EqualArea = 2,
        Stereographic = 3,
    };
    enum FishEye_Flags {
        DynamicSine = 1,
    };
    float m_fXScale;
    float m_fYScale;
    float m_fFov;
    float m_fMultiplier;
    int m_eType;
    unsigned int m_uFlags;
    float m_fMinMultiplier;
    float m_fMaxMultiplier;
    float m_fSpeed;
    float m_fSineClip;
    Asura_String m_xTextureMapName;
    int m_iTextureMapIndex;
    float m_afTextureOffsetU;
    float m_afTextureOffsetV;
    float m_afTextureScaleU;
    float m_afTextureScaleV;
    bool m_bUseAspectCorrection;
    enum {
        CHUNK_VERSION = 5,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 1,
    };
};
// vtable: 0x0196788C
class Asura_FSFX_Component_SM30_MotionBlur : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_MotionBlur();
    // match: 0x00F630D0
    virtual ~Asura_FSFX_Component_SM30_MotionBlur() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    virtual void PrintDebugInfo(unsigned int, unsigned int, unsigned int) const;
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static bool IsActiveThisFrame();
    // match: 0x00F62F50
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_SM30_MOTION_BLUR; }
    // match: 0x00F62F00
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F62FE0
    static const char *GetTypeDescID() { return "Motion Blur"; }
    // match: 0x00F62F90
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F63020
    virtual int GetVersion() const { return 3; }
    float m_fBlurAmount;
    float m_fIgnoreMovementBlur;
    float m_fDepthCutoffFrom;
    float m_fDepthCutoffTo;
};
// vtable: 0x01967BE0
class Asura_FSFX_Component_TextureBlend : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_TextureBlend();
    // match: 0x00F65260
    virtual ~Asura_FSFX_Component_TextureBlend() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F65000
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_TEXTURE_BLEND; }
    // match: 0x00F64FB0
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F65090
    static const char *GetTypeDescID() { return "Texture Blend"; }
    // match: 0x00F65040
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
    // match: 0x00F650D0
    virtual unsigned int GetTextureCount() const { return 1; }
    // match: 0x00F65110
    virtual int GetTextureIndex(const unsigned int) const { return m_iTextureMapIndex; }
    // match: 0x00F65150
    virtual const char *GetTextureName(const unsigned int) const { return m_xTextureMapName.GetString(); }
private:
    // match: 0x00F651B0
    virtual int GetVersion() const { return CHUNK_VERSION; }
    Asura_String m_xTextureMapName;
    int m_iTextureMapIndex;
    float m_fTextureBlendAmount;
    float m_afTextureOffsetU;
    float m_afTextureOffsetV;
    float m_afTextureScaleU;
    float m_afTextureScaleV;
    float m_fTextureRotation;
    int m_iBlendMode;
    bool m_bUseAspectCorrection;
    enum {
        CHUNK_VERSION = 1,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 0,
    };
};
// vtable: 0x01967C2C
class Asura_FSFX_Component_ColourCorrection : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_ColourCorrection();
    // match: 0x00F65910
    virtual ~Asura_FSFX_Component_ColourCorrection() {}
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    // match: 0x00F65790
    static Asura_FSFX_Component::Type GetTypeID() { return FSFX_COLOUR_CORRECTION; }
    // match: 0x00F65740
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }
    // match: 0x00F65820
    static const char *GetTypeDescID() { return "Colour Correction"; }
    // match: 0x00F657D0
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    // match: 0x00F65860
    virtual int GetVersion() const { return CHUNK_VERSION; }
    Asura_String m_xColourLutName;
    unsigned int m_xHashID;
    enum {
        CHUNK_VERSION = 1,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 1,
    };
};
