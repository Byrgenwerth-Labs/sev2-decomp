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
