#pragma once

#include "Core/Asura_TextureFlags.h"

enum ASURA_TRANSLUCENCY_MODE {
    ASURA_TRANSLUCENCY_OFF = 0,
    ASURA_TRANSLUCENCY_NORMAL = 1,
    ASURA_TRANSLUCENCY_INVCOLOUR = 2,
    ASURA_TRANSLUCENCY_COLOUR = 3,
    ASURA_TRANSLUCENCY_DOUBLECOLOUR = 4,
    ASURA_TRANSLUCENCY_GLOWING = 5,
    ASURA_TRANSLUCENCY_DARKENINGCOLOUR = 6,
    ASURA_TRANSLUCENCY_JUSTSETZ = 7,
    ASURA_TRANSLUCENCY_ALPHACOMPARE = 8,
    ASURA_TRANSLUCENCY_UGH = 9,
    ASURA_TRANSLUCENCY_NOT_SET = 10,
    ASURA_TRANSLUCENCY_SPECIAL_HEATHAZE = 11,
    ASURA_TRANSLUCENCY_MINIMUM = 12,
    ASURA_TRANSLUCENCY_ADD = 13,
    ASURA_TRANSLUCENCY_ACCUMULATE = 14,
    ASURA_TRANSLUCENCY_NUM_MODES = 15
};

enum ASURA_ZBUFFERCMP_ID {
    ASURA_ZBUFFERCMP_LESSEQUAL = 0,
    ASURA_ZBUFFERCMP_ALWAYS = 1,
    ASURA_ZBUFFERCMP_EQUALS = 2,
    ASURA_ZBUFFERCMP_GREATER = 3
};

enum ASURA_TEXTUREOP_ID {
    ASURA_TEXTUREOP_SINGLE_PASS = 0,
    ASURA_TEXTUREOP_SINGLE_PASS_2X = 1,
    ASURA_TEXTUREOP_DIFFUSE = 2,
    ASURA_TEXTUREOP_MODULATE = 3,
    ASURA_TEXTUREOP_UNUSED2 = 4,
    ASURA_TEXTUREOP_SELFILLUMINATE = 5,
    ASURA_TEXTUREOP_UNUSED3 = 6,
    ASURA_TEXTUREOP_UNUSED4 = 7,
    ASURA_TEXTUREOP_OPAQUE = 8,
    ASURA_TEXTUREOP_UNUSED5 = 9,
    ASURA_TEXTUREOP_UNUSED6 = 10,
    ASURA_TEXTUREOP_UNUSED7 = 11,
    ASURA_TEXTUREOP_UNUSED8 = 12,
    ASURA_TEXTUREOP_UNUSED9 = 13,
    ASURA_TEXTUREOP_WHITE = 14,
    ASURA_TEXTUREOP_UNUSED10 = 15,
    ASURA_TEXTUREOP_UNUSED11 = 16,
    ASURA_TEXTUREOP_UNUSED12 = 17,
    ASURA_TEXTUREOP_UNUSED13 = 18,
    ASURA_TEXTUREOP_VIEWTEXTURECOLOUR = 19,
    ASURA_TEXTUREOP_VIEWTEXTUREALPHA = 20,
    ASURA_TEXTUREOP_CUSTOM = 21,
    ASURA_TEXTUREOP_INVALID = 22,
    ASURA_TEXTUREOP_NUM_MODES = 23
};

enum ASURA_CULLMODE_ID {
    ASURA_CULLMODE_NONE = 0,
    ASURA_CULLMODE_CW = 1,
    ASURA_CULLMODE_CCW = 2
};

class Asura_Render_States {
public:

    void ResetTextureIndexToLast(const unsigned int);
    void RequestTextureIndex(const int, const int);
    // match: 0x01171310
    // Asura_Render_States::RequestWireFrameMode
    void RequestWireFrameMode(bool bWireFrameMode)
    {
        if (WireFrameMode != bWireFrameMode) {
            SetWireFrameMode(bWireFrameMode);
        }
    }
    void RequestDitheringMode(bool);
    void RequestZBufferEnabled(bool);
    void RequestZBufferCompareMode(ASURA_ZBUFFERCMP_ID);
    void RequestZBufferWriteEnabled(bool);
    bool GetZBufferWriteEnabled();
    void RequestTranslucencyMode(ASURA_TRANSLUCENCY_MODE);
    void InvalidateTextureOpMode();
    void RequestTextureOpMode(ASURA_TEXTUREOP_ID);
    // match: 0x00F85620
    void RequestAlphaTest(bool b, int iRefValue)
    {
        if (AlphaTest != b || m_iAlphaTestRef != iRefValue) {
            m_iAlphaTestRef = iRefValue;
            SetAlphaTest(b);
        }
    }
    void RequestCullMode(ASURA_CULLMODE_ID);
    void RequestStencilEnabled(bool);











    // match: 0x014F6210
    void ResetAll()
    {
        for (int i = 0; i < 16; ++i) {
            SetTextureIndex(i, -1);
        }
        SetWireFrameMode(false);
        SetDitheringMode(true);
        SetZBufferEnabled(true);
        SetZBufferCompareMode(ASURA_ZBUFFERCMP_LESSEQUAL);
        SetZBufferWriteEnabled(true);
        SetAlphaBlending(false);
        SetTranslucencyMode(ASURA_TRANSLUCENCY_OFF);
        SetTextureOpMode(ASURA_TEXTUREOP_SINGLE_PASS);
        SetAlphaTest(true);
        SetCullMode(ASURA_CULLMODE_NONE);
        m_iAlphaTestRef = 10;
        SetStencilEnabled(false);
    }
private:
    void SetTextureIndex(int, int);
    void SetWireFrameMode(bool);
    void SetDitheringMode(bool);
    void SetZBufferEnabled(bool);
    void SetZBufferCompareMode(ASURA_ZBUFFERCMP_ID);
    void SetZBufferWriteEnabled(bool);
    void SetAlphaBlending(bool);
    void SetTranslucencyMode(ASURA_TRANSLUCENCY_MODE);
    void SetTextureOpMode(ASURA_TEXTUREOP_ID);
    void SetAlphaTest(bool);
    void SetCullMode(ASURA_CULLMODE_ID);
    void SetStencilEnabled(bool);
    int TextureIndex[16];
    bool WireFrameMode;
    bool DitheringMode;
    bool ZBufferEnabled;
    ASURA_ZBUFFERCMP_ID ZBufferCompareMode;
    bool ZBufferWriteEnabled;
    bool AlphaBlendingEnabled;
    ASURA_TRANSLUCENCY_MODE TranslucencyMode;
    ASURA_TEXTUREOP_ID TextureOpMode;
    bool AlphaTest;
    bool DynamicLights;
    ASURA_CULLMODE_ID m_eCullMode;
    int m_iAlphaTestRef;
    bool StencilEnabled;
};


// match: 0x00D57F70
inline void Asura_Render_States::RequestZBufferEnabled(bool b)
{
    if (ZBufferEnabled != b) { SetZBufferEnabled(b); }
}
inline void Asura_Render_States::RequestZBufferCompareMode(ASURA_ZBUFFERCMP_ID mode)
{
    // match: 0x00F80A10
    if (ZBufferCompareMode != mode) { SetZBufferCompareMode(mode); }
}
inline void Asura_Render_States::RequestZBufferWriteEnabled(bool b)
{
    // match: 0x00D57FE0
    if (ZBufferWriteEnabled != b) { SetZBufferWriteEnabled(b); }
}



























// match: 0x011E6FA0

inline void Asura_Render_States::RequestStencilEnabled(bool b)
{
    if (StencilEnabled != b) {
        SetStencilEnabled(b);
    }
}
