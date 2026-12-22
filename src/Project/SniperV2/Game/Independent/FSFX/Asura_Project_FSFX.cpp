#include "FSFX/Asura_Project_FSFX.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_TextureManagement.h"

// data: 0x01E66D38
int Sniper2_FSFX_Component_DisplacementMap::s_iReferences = 0;




























// match: 0x016747B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_FSFX_Component *Asura_FSFX_Component::Project_CreateOfType(const Type eType) {
    switch (static_cast<int>(eType)) {


    case FSFX_FIRST_PROJECT_SPECIFIC + 1:
        return new Sniper2_FSFX_Component_UseStencil;


    case FSFX_FIRST_PROJECT_SPECIFIC:
        return new Sniper2_FSFX_Component_DisplacementMap;

    default:
        break;
    }

    return NULL;
}

// match: 0x016748F0
Sniper2_FSFX_Component_UseStencil::Sniper2_FSFX_Component_UseStencil()
: m_uBitsToCheck(0), m_uBitValues(0)
{
    m_iPlatformsActive = 127;
}




// match: 0x01674BA0
Asura_FSFX_Component *Sniper2_FSFX_Component_UseStencil::CreateCopy() {
    Sniper2_FSFX_Component_UseStencil *pxComp = new Sniper2_FSFX_Component_UseStencil;
    *pxComp = *this;
    return pxComp;
}

// match: 0x01674CE0
void Sniper2_FSFX_Component_UseStencil::Deserialize(Asura_Chunk_Stream &xStream) {
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);

    unsigned int uPos = xStream.GetPosition();

    switch (iVersion) {
    case 1: {
        xStream >> m_uBitsToCheck;
        xStream >> m_uBitValues;
        m_uBitsToCheck &= 1;
        m_uBitValues &= 1;
        break; }

    default: {






        ASURA_ASSERT(false, "Sniper2_FSFX_Component_UseStencil version not supported. Skipping.");
        xStream.Skip(iSize);
        break; }
    }


    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size mismatch in Sniper2_FSFX_Component_UseStencil::Deserialize.");
}






















// match: 0x01674F20
Sniper2_FSFX_Component_DisplacementMap::Sniper2_FSFX_Component_DisplacementMap()
{
    m_iPlatformsActive = 127;
    m_fAmount = 0.0f;
    m_xTextureFilename = "";
    m_uTextureHash = 0;
    m_iTextureID = ASURA_TEXTURE_INVALID;

    if (s_iReferences++ == 0) {
        Platform_Initialise();
    }
}

// match: 0x01675320
Sniper2_FSFX_Component_DisplacementMap::~Sniper2_FSFX_Component_DisplacementMap()
{
    if (--s_iReferences == 0) {
        Platform_Shutdown();
    }
}



// match: 0x016753A0
Asura_FSFX_Component *Sniper2_FSFX_Component_DisplacementMap::CreateCopy() {
    Sniper2_FSFX_Component_DisplacementMap *pxComp = new Sniper2_FSFX_Component_DisplacementMap;
    *pxComp = *this;
    return pxComp;
}

// match: 0x01675500
void Sniper2_FSFX_Component_DisplacementMap::Deserialize(Asura_Chunk_Stream &xStream) {
    int iVersion;
    int iSize;
    ReadStandardHeader(xStream, iVersion, iSize);

    unsigned int uPos = xStream.GetPosition();

    m_iTextureID = ASURA_TEXTURE_INVALID;
    m_xTextureFilename = "";
    m_fAmount = 0.0f;

    switch (iVersion) {
    case 1: {
        xStream >> m_uTextureHash;
        xStream >> m_fAmount;
        xStream.SkipString();
        UpdateTexture();
        break; }

    default: {









        ASURA_ASSERT(false, "Sniper2_FSFX_Component_DisplacementMap version not supported. Skipping.");
        xStream.Skip(iSize);
        break; }
    }


    ASURA_ASSERT(xStream.GetPosition() == uPos + iSize, "Size mismatch in Sniper2_FSFX_Component_DisplacementMap::Deserialize.");
}



















// match: 0x01675760
void Sniper2_FSFX_Component_DisplacementMap::SetTexture(const Asura_String &xTextureName, int iNewTexture)
{
    m_iTextureID = iNewTexture;
    m_xTextureFilename = xTextureName;
    m_uTextureHash = (m_iTextureID != -1 && m_iTextureID != ASURA_TEXTURE_INVALID) ? Asura_GetHashID_IgnoreExtension(m_xTextureFilename.GetString()) : 0;
}


// match: 0x01675820
void Sniper2_FSFX_Component_DisplacementMap::UpdateTexture() {


































    if (m_uTextureHash == 0) {
        m_iTextureID = -1;
        return; }
    m_iTextureID = Asura_Texture_Management::GetIndexFromHashID(m_uTextureHash);
    ASURA_ASSERT(this->m_iTextureID != ASURA_TEXTURE_INVALID, "");
}
