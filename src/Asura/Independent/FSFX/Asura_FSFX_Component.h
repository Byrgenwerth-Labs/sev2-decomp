#pragma once

class Asura_Chunk_Stream;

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
    virtual ~Asura_FSFX_Component();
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
    virtual bool GetTextureIsSRGB(const unsigned int) const;

protected:
    void ReadStandardHeader(Asura_Chunk_Stream &, int &, int &);
    virtual int GetVersion() const = 0;
    static Asura_FSFX_Component *Project_CreateOfType(const Asura_FSFX_Component::Type);
    static void SetViewportForFinalRender();

    int m_iPlatformsActive;
};

class Asura_FSFX_Component_Test : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_Test();
    virtual ~Asura_FSFX_Component_Test();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
    bool m_bSubtractive;
    float m_fRed;
    float m_fGreen;
    float m_fBlue;
};

class Asura_FSFX_Component_BrightnessAndContrast : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_BrightnessAndContrast();
    virtual ~Asura_FSFX_Component_BrightnessAndContrast();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
    float m_fBrightness;
    float m_fContrast;
};

class Asura_FSFX_Component_DesaturateAndTint : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_DesaturateAndTint();
    virtual ~Asura_FSFX_Component_DesaturateAndTint();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
    float m_fStrength;
    float m_fIntensityR;
    float m_fIntensityG;
    float m_fIntensityB;
};

class Asura_FSFX_Component_Noise : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_Noise();
    virtual ~Asura_FSFX_Component_Noise();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
    void SetTexture();
    virtual unsigned int GetTextureCount() const;
    virtual int GetTextureIndex(const unsigned int) const;
    virtual const char *GetTextureName(const unsigned int) const;
private:
    virtual int GetVersion() const;
    float m_fAmount;
    Asura_String m_xTextureFilename;
    int m_iTextureID;
    unsigned int m_uTextureTileX;
    unsigned int m_uTextureTileY;
    unsigned int m_uTextureHash;
};

class Asura_FSFX_Component_RadialBlur : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_RadialBlur();
    virtual ~Asura_FSFX_Component_RadialBlur();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
    float m_fSize;
    float m_fStrength;
    float m_fAngle;
    float m_fCentreX;
    float m_fCentreY;
};

class Asura_FSFX_Component_Gamma : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_Gamma();
    virtual ~Asura_FSFX_Component_Gamma();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
    float m_fAmount;
};

class Asura_FSFX_Component_RGBGamma : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_RGBGamma();
    virtual ~Asura_FSFX_Component_RGBGamma();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
    float m_fAmountR;
    float m_fAmountG;
    float m_fAmountB;
};

class Asura_FSFX_Component_SM30_Bloom : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_Bloom();
    virtual ~Asura_FSFX_Component_SM30_Bloom();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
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

class Asura_FSFX_Component_ColourMap : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_ColourMap();
    virtual ~Asura_FSFX_Component_ColourMap();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
    virtual unsigned int GetTextureCount() const;
    virtual int GetTextureIndex(const unsigned int uTemplateTextureIndex) const;
    virtual const char *GetTextureName(const unsigned int uTemplateTextureIndex) const;
private:
    virtual int GetVersion() const;
    Asura_String m_xColourMapName;
    int m_iColourMapIndex;
};

class Asura_FSFX_Component_SM30_DepthOfField : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_DepthOfField();
    virtual ~Asura_FSFX_Component_SM30_DepthOfField();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    virtual void PrintDebugInfo(unsigned int, unsigned int, unsigned int) const;
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    virtual unsigned int GetTextureCount() const;
    virtual int GetTextureIndex(const unsigned int uTemplateTextureIndex) const;
    virtual const char *GetTextureName(const unsigned int uTemplateTextureIndex) const;
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    void SetFocusDistances(const float *);
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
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

class Asura_FSFX_Component_SM30_DoubleVision : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_DoubleVision();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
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

class Asura_FSFX_Component_SM30_FishEye : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_FishEye();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    virtual unsigned int GetTextureCount() const;
    virtual int GetTextureIndex(const unsigned int uTemplateTextureIndex) const;
    virtual const char *GetTextureName(const unsigned int uTemplateTextureIndex) const;
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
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

class Asura_FSFX_Component_SM30_MotionBlur : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_SM30_MotionBlur();
    virtual ~Asura_FSFX_Component_SM30_MotionBlur();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    virtual void PrintDebugInfo(unsigned int, unsigned int, unsigned int) const;
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static bool IsActiveThisFrame();
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
    float m_fBlurAmount;
    float m_fIgnoreMovementBlur;
    float m_fDepthCutoffFrom;
    float m_fDepthCutoffTo;
};

class Asura_FSFX_Component_TextureBlend : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_TextureBlend();
    virtual ~Asura_FSFX_Component_TextureBlend();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
    virtual unsigned int GetTextureCount() const;
    virtual int GetTextureIndex(const unsigned int uTemplateTextureIndex) const;
    virtual const char *GetTextureName(const unsigned int uTemplateTextureIndex) const;
private:
    virtual int GetVersion() const;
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

class Asura_FSFX_Component_ColourCorrection : public Asura_FSFX_Component {
public:
    Asura_FSFX_Component_ColourCorrection();
    virtual ~Asura_FSFX_Component_ColourCorrection();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
private:
    virtual int GetVersion() const;
    Asura_String m_xColourLutName;
    unsigned int m_xHashID;
    enum {
        CHUNK_VERSION = 1,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 1,
    };
};
