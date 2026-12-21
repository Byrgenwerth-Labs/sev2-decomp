#pragma once

class Asura_RGBA;
// vtable: 0x01944E50
class Asura_Textured_Quad {
public:
    enum RENDER_OPTION {
        SAMPLER_NEAREST = 0,
        SAMPLER_LINEAR = 1
    };

    enum DATATYPE {
        DATA_BYTE = 1,
        DATA_FLOAT = 2
    };

    enum CHANNEL_MASK {
        CHANNEL_RED = 0xFF0000,
        CHANNEL_GREEN = 0x00FF00,
        CHANNEL_BLUE = 0x0000FF,
        CHANNEL_RGB = 0xFFFFFF
    };

    struct TextureInfo {
        unsigned int m_uWidth;
        unsigned int m_uHeight;
    };

    struct Viewport {
        float m_fX;
        float m_fY;
        float m_fWidth;
        float m_fHeight;
    };

    Asura_Textured_Quad();
    virtual ~Asura_Textured_Quad();
    void SetViewport(const float, const float, const float, const float);
    bool Init(unsigned int, unsigned int);
    void Update(const void *, DATATYPE, unsigned int, unsigned int, unsigned char, unsigned int);
    void Render();
    // match: 0x013A75B0
    void SetOpacity(unsigned int uOpacity) { m_uOpacity = uOpacity; }
    // match: 0x013A7600
    void SetRangeScale(float fRangeScale, float fMin)
    {
        m_fRangeScale = fRangeScale;
        m_fMin = fMin;
    }
    // match: 0x013A7660
    void SetRenderOption(RENDER_OPTION eRenderOption) { m_eRenderOption = eRenderOption; }
    void SetInvertValues(bool, Asura_RGBA);
    // match: 0x013A76B0
    void SetInvertColors(bool bEnabled) { m_bInvertColor = bEnabled; }

private:
    float ReadValue(const void *&, DATATYPE);
    bool Platform_Initialise(unsigned int, unsigned int);
    void Platform_SetViewport(const float, const float, const float, const float);
    void Platform_Update(const void *, DATATYPE, unsigned int, unsigned int, unsigned char, unsigned int);
    void Platform_Render();
    void Platform_Shutdown();

    RENDER_OPTION m_eRenderOption;
    TextureInfo m_xTextureInfo;
    TextureInfo m_xDataInfo;
    Viewport m_xVp;
    unsigned int m_uOpacity;
    float m_fRangeScale;
    float m_fMin;
    bool m_bInvertValue;
    unsigned int m_InfiniteColor;
    bool m_bInvertColor;
};
