#include "Fsfx/Asura_FSFX_Component.h"
#include "Fsfx/Asura_FSFX_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_TextureManagement.h"
#include "Debugging/Asura_DebugText.h"








































// match: 0x00F5DF40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_FSFX_Component *Asura_FSFX_Component::CreateOfType(const Asura_FSFX_Component::Type eType)
{
    switch (eType) {

        case FSFX_TEST:
        {
            return new Asura_FSFX_Component_Test();
        }
        case FSFX_BRIGHTNESS_AND_CONTRAST:
        {
            return new Asura_FSFX_Component_BrightnessAndContrast();
        }
        case FSFX_NOISE:
        {
            return new Asura_FSFX_Component_Noise();
        }
        case FSFX_RADIAL_BLUR:
        {
            return new Asura_FSFX_Component_RadialBlur();
        }
        case FSFX_GAMMA:
        {
            return new Asura_FSFX_Component_Gamma();
        }
        case FSFX_RGB_GAMMA:
        {
            return new Asura_FSFX_Component_RGBGamma();
        }
        case FSFX_DESATURATE_AND_TINT:
        {
            return new Asura_FSFX_Component_DesaturateAndTint();
        }
        case FSFX_SM30_BLOOM:
        {
            return new Asura_FSFX_Component_SM30_Bloom();
        }
        case FSFX_COLOUR_MAP:
        {
            return new Asura_FSFX_Component_ColourMap();
        }
        case FSFX_SM30_DEPTH_OF_FIELD:
        {
            return new Asura_FSFX_Component_SM30_DepthOfField();
        }
        case FSFX_SM30_FISHEYE:
        {
            return new Asura_FSFX_Component_SM30_FishEye();
        }
        case FSFX_SM30_DOUBLEVISION:
        {
            return new Asura_FSFX_Component_SM30_DoubleVision();
        }
        case FSFX_SM30_MOTION_BLUR:
        {
            return new Asura_FSFX_Component_SM30_MotionBlur();
        }
        case FSFX_TEXTURE_BLEND:
        {
            return new Asura_FSFX_Component_TextureBlend();
        }
        case FSFX_COLOUR_CORRECTION:
        {
            return new Asura_FSFX_Component_ColourCorrection();
        }

        default:
        {
            Asura_FSFX_Component *const pxNewComponent = Project_CreateOfType(eType);
            ASURA_ASSERTF(pxNewComponent, "Create rule not set for type %d in Asura_FSFX_Component::CreateOfType", eType);

            return pxNewComponent;
        }
    }
}









// match: 0x00F5E680
Asura_FSFX_Component::Asura_FSFX_Component()
{
}








// match: 0x00F5E7C0
bool Asura_FSFX_Component::IsPlatformEnabled(const Asura_FSFX_Component::Platform m_ePlatform) const
{
    return (m_iPlatformsActive & (1 << m_ePlatform)) != 0;
}
















// match: 0x00F5E820
void Asura_FSFX_Component::ReadStandardHeader(Asura_Chunk_Stream &xStream, int &iVersion, int &iSize)
{
    xStream >> iVersion;
    xStream >> iSize;
    xStream >> m_iPlatformsActive;
}
// match: 0x00F5E8A0
void Asura_FSFX_Component::SetViewportForFinalRender()
{
    Asura_FSFX_System::SetViewportForFinalRender();
}












// match: 0x00F5E970
unsigned int Asura_FSFX_Component::GetTextureCount() const
{
    return 0;
}
// match: 0x00F5E9B0
int Asura_FSFX_Component::GetTextureIndex(const unsigned int) const
{
    return ASURA_TEXTURE_INVALID;
}





// match: 0x00F5E9F0
const char *Asura_FSFX_Component::GetTextureName(const unsigned int) const
{
    return NULL;
}






// match: 0x00F5EA30
void Asura_FSFX_Component::PrintDebugInfo(unsigned int uX, unsigned int uY, unsigned int uARGB) const
{
    Asura_DebugText::AddTextBlock(uX, uY, uARGB, 0, "%s", GetTypeDesc());
}










// match: 0x00F5EAC0
Asura_FSFX_Component_Test::Asura_FSFX_Component_Test()
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_fRed = m_fGreen = m_fBlue = 0.0f;
    m_bSubtractive = false;
}





// match: 0x00F5ED90
Asura_FSFX_Component *Asura_FSFX_Component_Test::CreateCopy()
{
    Asura_FSFX_Component_Test *pxComp = new Asura_FSFX_Component_Test();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F5EF40
void Asura_FSFX_Component_Test::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    if (iVersion == GetVersion()) {
        xStream >> m_bSubtractive;
        xStream >> m_fRed;
        xStream >> m_fGreen;
        xStream >> m_fBlue;
    } else {






        ASURA_ASSERT(0, "Asura_FSFX_Component_Test version not supported. Skipping");
        xStream.Skip(iSize);
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size missmatch in Asura_FSFX_Component_Test::Deserialize");
}


































// match: 0x00F5F180
Asura_FSFX_Component_BrightnessAndContrast::Asura_FSFX_Component_BrightnessAndContrast()
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_fBrightness = m_fContrast = 0.0f;
}





// match: 0x00F5F450
Asura_FSFX_Component *Asura_FSFX_Component_BrightnessAndContrast::CreateCopy()
{
    Asura_FSFX_Component_BrightnessAndContrast *pxComp = new Asura_FSFX_Component_BrightnessAndContrast();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F5F590
void Asura_FSFX_Component_BrightnessAndContrast::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    if (iVersion == GetVersion()) {
        xStream >> m_fBrightness;
        xStream >> m_fContrast;
    } else {






        ASURA_ASSERT(0, "Asura_FSFX_Component_BrightnessAndContrast version not supported. Skipping");
        xStream.Skip(iSize);
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size missmatch in Asura_FSFX_Component_BrightnessAndContrast::Deserialize");
}































// match: 0x00F5F7B0
Asura_FSFX_Component_DesaturateAndTint::Asura_FSFX_Component_DesaturateAndTint()
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_fStrength = 50.0f;
    m_fIntensityR = 100.0f;
    m_fIntensityG = 100.0f;
    m_fIntensityB = 100.0f;
}





// match: 0x00F5FAA0
Asura_FSFX_Component *Asura_FSFX_Component_DesaturateAndTint::CreateCopy()
{
    Asura_FSFX_Component_DesaturateAndTint *pxComp = new Asura_FSFX_Component_DesaturateAndTint();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F5FC00
void Asura_FSFX_Component_DesaturateAndTint::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    if (iVersion == GetVersion()) {
        xStream >> m_fStrength;
        xStream >> m_fIntensityR;
        xStream >> m_fIntensityG;
        xStream >> m_fIntensityB;
    } else {






        ASURA_ASSERT(0, "Asura_FSFX_Component_DesaturateAndTint version not supported. Skipping");
        xStream.Skip(iSize);
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size missmatch in Asura_FSFX_Component_DesaturateAndTint::Deserialize");
}

































// match: 0x00F5FE40
Asura_FSFX_Component_Noise::Asura_FSFX_Component_Noise()
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_fAmount = 0.0f;
    m_uTextureHash = 0;
    m_iTextureID = -1;
    m_xTextureFilename = "";
    m_uTextureTileX = 32;
    m_uTextureTileY = 32;
}





// match: 0x00F60160
void Asura_FSFX_Component_Noise::SetTexture()
{
    if (m_uTextureHash == 0) {
        m_iTextureID = -1;
        return;
    }
    m_iTextureID = Asura_Texture_Management::GetIndexFromHashID(m_uTextureHash);

































    ASURA_ASSERT(this->m_iTextureID != ASURA_TEXTURE_INVALID, "");
}

// match: 0x00F60240
unsigned int Asura_FSFX_Component_Noise::GetTextureCount() const
{
    return 1;
}
// match: 0x00F60280
int Asura_FSFX_Component_Noise::GetTextureIndex(const unsigned int) const
{
    return m_iTextureID;
}




// match: 0x00F602C0
const char *Asura_FSFX_Component_Noise::GetTextureName(const unsigned int) const
{
    return m_xTextureFilename.GetString();
}







// match: 0x00F60320
Asura_FSFX_Component *Asura_FSFX_Component_Noise::CreateCopy()
{
    Asura_FSFX_Component_Noise *pxComp = new Asura_FSFX_Component_Noise();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F604A0
void Asura_FSFX_Component_Noise::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    m_iTextureID = ASURA_TEXTURE_INVALID;
    m_xTextureFilename = "";
    switch (iVersion) {
        case 3:
        {
            xStream >> m_uTextureHash;
            xStream >> m_fAmount;
            xStream >> m_uTextureTileX;
            xStream >> m_uTextureTileY;
            xStream.SkipString();
            break;
        }
        case 2:
        {
            xStream >> m_fAmount;
            xStream >> m_uTextureTileX;
            xStream >> m_uTextureTileY;
            xStream >> m_xTextureFilename;
            m_uTextureHash = Asura_GetHashID_IgnoreExtension(m_xTextureFilename.GetString());
            m_xTextureFilename.MakeNull();
            break;
        }
        case 1:
        {
            xStream >> m_fAmount;
            break;
        }
        default:
        {














            ASURA_ASSERT(0, "Asura_FSFX_Component_Noise version not supported. Skipping");
            xStream.Skip(iSize);
            break;
        }
    }

    ASURA_ASSERTF(xStream.GetPosition() == (uPos + iSize), "Size missmatch in Asura_FSFX_Component_Noise::Deserialize. File = 0x%08X Calculated = 0x%08X", xStream.GetPosition(), uPos + iSize);
    SetTexture();
}



































// match: 0x00F60800
Asura_FSFX_Component_RadialBlur::Asura_FSFX_Component_RadialBlur()
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_fSize = 1.0f;
    m_fStrength = 0.0f;
    m_fAngle = 0.0f;
    m_fCentreX = 0.0f;
    m_fCentreY = 0.0f;
}





// match: 0x00F60B00
Asura_FSFX_Component *Asura_FSFX_Component_RadialBlur::CreateCopy()
{
    Asura_FSFX_Component_RadialBlur *pxComp = new Asura_FSFX_Component_RadialBlur();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F60C70
void Asura_FSFX_Component_RadialBlur::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    if (iVersion == GetVersion()) {
        xStream >> m_fSize;
        xStream >> m_fStrength;
        xStream >> m_fAngle;
        xStream >> m_fCentreX;
        xStream >> m_fCentreY;
    } else {






        ASURA_ASSERT(0, "Asura_FSFX_Component_RadialBlur version not supported. Skipping");
        xStream.Skip(iSize);
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size missmatch in Asura_FSFX_Component_RadialBlur::Deserialize");
}

































// match: 0x00F60ED0
Asura_FSFX_Component_Gamma::Asura_FSFX_Component_Gamma()
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_fAmount = 1.0f;
}





// match: 0x00F61180
Asura_FSFX_Component *Asura_FSFX_Component_Gamma::CreateCopy()
{
    Asura_FSFX_Component_Gamma *pxComp = new Asura_FSFX_Component_Gamma();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F612B0
void Asura_FSFX_Component_Gamma::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    if (iVersion == GetVersion()) {
        xStream >> m_fAmount;
    } else {






        ASURA_ASSERT(0, "Asura_FSFX_Component_Gamma version not supported. Skipping");
        xStream.Skip(iSize);
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size missmatch in Asura_FSFX_Component_Gamma::Deserialize");
}































// match: 0x00F614C0
Asura_FSFX_Component_RGBGamma::Asura_FSFX_Component_RGBGamma()
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_fAmountR = 1.0f;
    m_fAmountG = 1.0f;
    m_fAmountB = 1.0f;
}





// match: 0x00F617A0
Asura_FSFX_Component *Asura_FSFX_Component_RGBGamma::CreateCopy()
{
    Asura_FSFX_Component_RGBGamma *pxComp = new Asura_FSFX_Component_RGBGamma();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F618F0
void Asura_FSFX_Component_RGBGamma::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    if (iVersion == GetVersion()) {
        xStream >> m_fAmountR;
        xStream >> m_fAmountG;
        xStream >> m_fAmountB;
    } else {






        ASURA_ASSERT(0, "Asura_FSFX_Component_RGBGamma version not supported. Skipping");
        xStream.Skip(iSize);
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size missmatch in Asura_FSFX_Component_RGBGamma::Deserialize");
}

































// match: 0x00F61B20
Asura_FSFX_Component_SM30_Bloom::Asura_FSFX_Component_SM30_Bloom()
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_fRBloomThreshold = 0.5f;
    m_fGBloomThreshold = 0.5f;
    m_fBBloomThreshold = 0.5f;
    m_fROutputCol = 1.0f;
    m_fGOutputCol = 0.6f;
    m_fBOutputCol = 0.2f;
    m_fBlurRadius = 2.0f;
    m_iBlurPasses = 2;
    m_fSaturation = 0.5f;
    m_bAccumulate = true;
    m_fAccumFade = 0.3f;
    m_bShowBlurBuffer = false;
    m_fInputScale = 0.5f;
}










// match: 0x00F61EA0
Asura_FSFX_Component *Asura_FSFX_Component_SM30_Bloom::CreateCopy()
{
    Asura_FSFX_Component_SM30_Bloom *pxComp = new Asura_FSFX_Component_SM30_Bloom();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F62080
void Asura_FSFX_Component_SM30_Bloom::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    if (iVersion == GetVersion()) {
        xStream >> m_fRBloomThreshold;
        xStream >> m_fGBloomThreshold;
        xStream >> m_fBBloomThreshold;
        xStream >> m_fROutputCol;
        xStream >> m_fGOutputCol;
        xStream >> m_fBOutputCol;
        xStream >> m_fBlurRadius;
        xStream >> m_fSaturation;
        xStream >> m_bAccumulate;
        xStream >> m_fAccumFade;
        xStream >> m_iBlurPasses;
        xStream >> m_bShowBlurBuffer;
        xStream >> m_fInputScale;
    } else {






        ASURA_ASSERT(0, "Asura_FSFX_Component_SM30_Bloom version not supported. Skipping");
        xStream.Skip(iSize);
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size mismatch in Asura_FSFX_Component_SM30_Bloom::Deserialize");
}






























// match: 0x00F62370
Asura_FSFX_Component_SM30_DepthOfField::Asura_FSFX_Component_SM30_DepthOfField()
    : m_fBlurRadius(2.0f),
      m_iBlurPasses(2),
      m_fBlurDesaturate(0.0f),
      m_fBleedScale(1.25f),
      m_bShowBlurBuffer(false),
      m_iTextureMapIndex(-1),
      m_afTextureOffsetU(0.0f),
      m_afTextureOffsetV(0.0f),
      m_afTextureScaleU(1.0f),
      m_afTextureScaleV(1.0f),
      m_bUseAspectCorrection(false)
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_afDistances[0] = 0.0f;
    m_afDistances[1] = 10.0f;
    m_afDistances[2] = 50.0f;
    m_afDistances[3] = 60.0f;
}





// match: 0x00F62810
Asura_FSFX_Component *Asura_FSFX_Component_SM30_DepthOfField::CreateCopy()
{
    Asura_FSFX_Component_SM30_DepthOfField *pxComp = new Asura_FSFX_Component_SM30_DepthOfField();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F62A30
void Asura_FSFX_Component_SM30_DepthOfField::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    Asura_Chunk_Stream_ReadHelper<CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(iVersion, CHUNK_VERSION)) {
        return;
    }
    xReadHelper.Read(1, m_fBlurRadius);
    xReadHelper.Read(1, m_iBlurPasses);
    xReadHelper.Read(1, m_bShowBlurBuffer);
    xReadHelper.Read(1, m_fBlurDesaturate);
    xReadHelper.Read(1, m_afDistances[0]);
    xReadHelper.Read(1, m_afDistances[1]);
    xReadHelper.Read(1, m_afDistances[2]);
    xReadHelper.Read(1, m_afDistances[3]);
    xReadHelper.Read(1, m_fBleedScale);
    xReadHelper.Read(2, m_xTextureMapName);
    xReadHelper.Read(2, m_afTextureOffsetU);
    xReadHelper.Read(2, m_afTextureOffsetV);
    xReadHelper.Read(2, m_afTextureScaleU);
    xReadHelper.Read(2, m_afTextureScaleV);
    xReadHelper.Read(3, m_bUseAspectCorrection);
    if (iVersion >= 2) {
        bool bWasNew = false;
        m_iTextureMapIndex = Asura_Texture_Management::AddTexture(m_xTextureMapName.GetString(), &bWasNew);
        if (bWasNew) {
            Asura_Texture_Management::LoadTextures();
        }
    }
}







// match: 0x00F62CD0
void Asura_FSFX_Component_SM30_DepthOfField::SetFocusDistances(const float *afDistances)
{
    Asura_Mem::Copy(m_afDistances, afDistances, sizeof(m_afDistances));
}













































// match: 0x00F62D40
void Asura_FSFX_Component_SM30_DepthOfField::PrintDebugInfo(unsigned int uX, unsigned int uY, unsigned int uARGB) const
{
    Asura_DebugText::AddTextBlock(uX, uY, uARGB, 0, "%s: distances=(%.02f,%.02f,%.02f,%.02f); blur=(%.02f, %i)",
        GetTypeDesc(),
        m_afDistances[0], m_afDistances[1], m_afDistances[2], m_afDistances[3],
        m_fBlurRadius, m_iBlurPasses);
}













// match: 0x00F62E40
Asura_FSFX_Component_SM30_MotionBlur::Asura_FSFX_Component_SM30_MotionBlur()
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
    m_fBlurAmount = 0.5f;
    m_fIgnoreMovementBlur = 0.0f;
    m_fDepthCutoffFrom = 1.2f;
    m_fDepthCutoffTo = 0.8f;
}




// match: 0x00F63130
Asura_FSFX_Component *Asura_FSFX_Component_SM30_MotionBlur::CreateCopy()
{
    Asura_FSFX_Component_SM30_MotionBlur *pxComp = new Asura_FSFX_Component_SM30_MotionBlur();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F63290
void Asura_FSFX_Component_SM30_MotionBlur::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    if (iVersion == GetVersion()) {
        xStream >> m_fBlurAmount;
        xStream >> m_fIgnoreMovementBlur;
        xStream >> m_fDepthCutoffFrom;
        xStream >> m_fDepthCutoffTo;
    } else {






        ASURA_ASSERT(0, "Asura_FSFX_Component_SM30_MotionBlur version not supported. Skipping");
        xStream.Skip(iSize);
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size mismatch in Asura_FSFX_Component_SM30_MotionBlur::Deserialize");
}
























// match: 0x00F634D0
void Asura_FSFX_Component_SM30_MotionBlur::PrintDebugInfo(unsigned int uX, unsigned int uY, unsigned int uARGB) const
{
    Asura_DebugText::AddTextBlock(uX, uY, uARGB, 0, "%s: amount=%.02f; depth cut-offs=(%.02f, %.02f)",
        GetTypeDesc(), m_fBlurAmount, m_fDepthCutoffFrom, m_fDepthCutoffTo);
}















// match: 0x00F635A0
Asura_FSFX_Component_ColourMap::Asura_FSFX_Component_ColourMap()
    : m_iColourMapIndex(-1)
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
}




// match: 0x00F63950
Asura_FSFX_Component *Asura_FSFX_Component_ColourMap::CreateCopy()
{
    Asura_FSFX_Component_ColourMap *pxComp = new Asura_FSFX_Component_ColourMap();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F63A90
void Asura_FSFX_Component_ColourMap::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    if (iVersion == GetVersion()) {
        xStream >> m_xColourMapName;
        bool bWasNew = false;
        m_iColourMapIndex = Asura_Texture_Management::AddTexture(m_xColourMapName.GetString(), &bWasNew);
        if (bWasNew) {
            Asura_Texture_Management::LoadTextures();
        }
    } else {









        ASURA_ASSERT(0, "Asura_FSFX_Component_ColourMap version not supported. Skipping");
        xStream.Skip(iSize);
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size mismatch in Asura_FSFX_Component_ColourMap::Deserialize");
}



























// match: 0x00F63CF0
Asura_FSFX_Component_SM30_DoubleVision::Asura_FSFX_Component_SM30_DoubleVision()
    : m_fSpeed1(0.0f),
      m_fPhase1(0.0f),
      m_fSpeed2(0.0f),
      m_fPhase2(0.0f),
      m_fOrigXOffset1(0.0f),
      m_fOrigYOffset1(0.0f),
      m_fOrigXScale1(0.0f),
      m_fOrigYScale1(0.0f),
      m_fOrigXOffset2(0.0f),
      m_fOrigYOffset2(0.0f),
      m_fOrigXScale2(0.0f),
      m_fOrigYScale2(0.0f)
{ m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1; }


// match: 0x00F64070
Asura_FSFX_Component *Asura_FSFX_Component_SM30_DoubleVision::CreateCopy()
{
    Asura_FSFX_Component_SM30_DoubleVision *pxComp = new Asura_FSFX_Component_SM30_DoubleVision(); *pxComp = *this; return pxComp; }



// match: 0x00F64240
void Asura_FSFX_Component_SM30_DoubleVision::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    unsigned int uPos = xStream.GetPosition();
    switch (iVersion) {
        case 1:
        {
            xStream >> m_fOrigXOffset1;
            xStream >> m_fOrigYOffset1;
            xStream >> m_fOrigXScale1;
            xStream >> m_fOrigYScale1;
            xStream >> m_fSpeed1;
            xStream >> m_fPhase1;
            xStream >> m_fOrigXOffset2;
            xStream >> m_fOrigYOffset2;
            xStream >> m_fOrigXScale2;
            xStream >> m_fOrigYScale2;
            xStream >> m_fSpeed2;
            xStream >> m_fPhase2;
            break;
        }
        default:
        {






            ASURA_ASSERT(false, "Asura_FSFX_Component_SM30_DoubleVision version not supported. Skipping.");
            xStream.Skip(iSize);
            break;
        }
    }

    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size mismatch in Asura_FSFX_Component_SM30_DoubleVision::Deserialize.");
}



















// match: 0x00F64510
Asura_FSFX_Component_SM30_FishEye::Asura_FSFX_Component_SM30_FishEye()
    : m_fXScale(1.0f),
      m_fYScale(1.0f),
      m_fFov(Pi / 2.0f),
      m_fMultiplier(1.0f),
      m_eType(Linear),
      m_uFlags(0),
      m_fMinMultiplier(0.0f),
      m_fMaxMultiplier(1.0f),
      m_fSpeed(1.0f),
      m_fSineClip(0.0f),
      m_iTextureMapIndex(-1),
      m_afTextureOffsetU(0.0f),
      m_afTextureOffsetV(0.0f),
      m_afTextureScaleU(1.0f),
      m_afTextureScaleV(1.0f),
      m_bUseAspectCorrection(false)
{ m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1; }


// match: 0x00F649C0
Asura_FSFX_Component *Asura_FSFX_Component_SM30_FishEye::CreateCopy()
{
    Asura_FSFX_Component_SM30_FishEye *pxComp = new Asura_FSFX_Component_SM30_FishEye();
    *pxComp = *this;
    return pxComp;
}
// match: 0x00F64BE0
void Asura_FSFX_Component_SM30_FishEye::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    Asura_Chunk_Stream_ReadHelper<CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(iVersion, CHUNK_VERSION)) {
        return;
    }
    xReadHelper.Read(1, m_fXScale);
    xReadHelper.Read(1, m_fYScale);
    xReadHelper.Read(1, m_fFov);
    xReadHelper.Read(1, m_fMultiplier);
    xReadHelper.Read(1, m_eType);
    xReadHelper.Read(2, m_uFlags);
    xReadHelper.Read(2, m_fMinMultiplier);
    xReadHelper.Read(2, m_fMaxMultiplier);
    xReadHelper.Read(2, m_fSpeed);
    xReadHelper.Read(3, m_fSineClip);
    xReadHelper.Read(4, m_xTextureMapName);
    xReadHelper.Read(4, m_afTextureOffsetU);
    xReadHelper.Read(4, m_afTextureOffsetV);
    xReadHelper.Read(4, m_afTextureScaleU);
    xReadHelper.Read(4, m_afTextureScaleV);
    xReadHelper.Read(5, m_bUseAspectCorrection);
    if (iVersion >= 4) {
        bool bWasNew = false;
        m_iTextureMapIndex = Asura_Texture_Management::AddTexture(m_xTextureMapName.GetString(), &bWasNew);
        if (bWasNew) {
            Asura_Texture_Management::LoadTextures();
        }
    }
}















































// match: 0x00F64E90
Asura_FSFX_Component_TextureBlend::Asura_FSFX_Component_TextureBlend()
    : m_iTextureMapIndex(-1),
      m_fTextureBlendAmount(1.0f),
      m_afTextureOffsetU(0.0f),
      m_afTextureOffsetV(0.0f),
      m_afTextureScaleU(1.0f),
      m_afTextureScaleV(1.0f),
      m_fTextureRotation(0.0f),
      m_iBlendMode(2),
      m_bUseAspectCorrection(false)
{ m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1; }






// match: 0x00F652D0
Asura_FSFX_Component *Asura_FSFX_Component_TextureBlend::CreateCopy()
{
    Asura_FSFX_Component_TextureBlend *pxComp = new Asura_FSFX_Component_TextureBlend();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F65490
void Asura_FSFX_Component_TextureBlend::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    Asura_Chunk_Stream_ReadHelper<CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(iVersion, CHUNK_VERSION)) {
        return;
    }
    xReadHelper.Read(0, m_xTextureMapName);
    xReadHelper.Read(0, m_fTextureBlendAmount);
    xReadHelper.Read(0, m_afTextureOffsetU);
    xReadHelper.Read(0, m_afTextureOffsetV);
    xReadHelper.Read(0, m_afTextureScaleU);
    xReadHelper.Read(0, m_afTextureScaleV);
    xReadHelper.Read(0, m_fTextureRotation);
    xReadHelper.Read(0, m_iBlendMode);
    xReadHelper.Read(1, m_bUseAspectCorrection);
    bool bWasNew = false;
    m_iTextureMapIndex = Asura_Texture_Management::AddTexture(m_xTextureMapName.GetString(), &bWasNew);
    if (bWasNew) {
        Asura_Texture_Management::LoadTextures();
    }
}












































// match: 0x00F656B0
Asura_FSFX_Component_ColourCorrection::Asura_FSFX_Component_ColourCorrection()
    : m_xHashID(0)
{
    m_iPlatformsActive = (1 << NUM_PLATFORMS) - 1;
}




// match: 0x00F65980
Asura_FSFX_Component *Asura_FSFX_Component_ColourCorrection::CreateCopy()
{
    Asura_FSFX_Component_ColourCorrection *pxComp = new Asura_FSFX_Component_ColourCorrection();
    *pxComp = *this;
    return pxComp;
}




// match: 0x00F65AC0
void Asura_FSFX_Component_ColourCorrection::Deserialize(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);
    Asura_Chunk_Stream_ReadHelper<CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(iVersion, CHUNK_VERSION)) {
        return;
    }
    xReadHelper.Read(1, m_xColourLutName);
    m_xHashID = Asura_GetHashID_IgnoreExtension(m_xColourLutName.GetString());
}
