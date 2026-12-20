#include "Debugging/Asura_Textured_Quad.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Asura_Colour.h"









// match: 0x00D6B680
// Asura_Textured_Quad::Asura_Textured_Quad
Asura_Textured_Quad::Asura_Textured_Quad()
    : m_eRenderOption(SAMPLER_LINEAR)
    , m_uOpacity(0xFF)
    , m_fRangeScale(1.0f)
    , m_fMin(0.0f)
    , m_bInvertValue(false)
    , m_InfiniteColor(0)
    , m_bInvertColor(false)
{
    m_xTextureInfo.m_uWidth = 0;
    m_xTextureInfo.m_uHeight = 0;
    SetViewport(0.0f, 0.0f, 1.0f, 1.0f);
}
// match: 0x00D6B7F0
Asura_Textured_Quad::~Asura_Textured_Quad() {
    Platform_Shutdown();
}
// match: 0x00D6B850
bool Asura_Textured_Quad::Init(unsigned int uWidth, unsigned int uHeight) {
    bool bRet = Platform_Initialise(uWidth, uHeight);
    ASURA_ASSERT(bRet, "Error creating debug texture.");
    m_xTextureInfo.m_uWidth = uWidth;
    m_xTextureInfo.m_uHeight = uHeight;
    return bRet;
}


// match: 0x00D6B930
void Asura_Textured_Quad::SetViewport(const float fX, const float fY, const float fWidth, const float fHeight) {
    m_xVp.m_fX = Asura_Viewport::GetWidth() * fX;
    m_xVp.m_fY = Asura_Viewport::GetHeight() * fY;
    m_xVp.m_fWidth = Asura_Viewport::GetWidth() * fWidth;
    m_xVp.m_fHeight = Asura_Viewport::GetHeight() * fHeight;
}

// match: 0x00D6B9F0
void Asura_Textured_Quad::SetInvertValues(bool bEnabled, Asura_RGBA uInfiniteColor) {
    m_bInvertValue = bEnabled;



    m_InfiniteColor = uInfiniteColor.ToUIntARGB(false);
}

// match: 0x00D6BA60
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Asura_Textured_Quad::Update(const void *pfSource, Asura_Textured_Quad::DATATYPE eType, unsigned int uWidth, unsigned int uHeight, unsigned char uNbChannels, unsigned int eMask) {
    ASURA_ASSERT(uNbChannels == 1 || uNbChannels == 3, "Channel count can only be 1 or 3");
    Platform_Update(pfSource, eType, uWidth, uHeight, uNbChannels, eMask);
}

// match: 0x00D6BB40
void Asura_Textured_Quad::Render() {
    Platform_Render();
}
