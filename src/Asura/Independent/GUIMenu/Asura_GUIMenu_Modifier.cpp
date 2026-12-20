#include "Asura_GUIMenu_Modifier.h"
#include "Asura_GUIMenu_Element_Base.h"
#include "Asura_GUIMenu_Widget_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_TextureManagement.h"
#include <string.h>
#include <wchar.h>



























// match: 0x00FA3E50
Asura_GUIMenu_Modifier::Asura_GUIMenu_Modifier()
    : m_uModifyState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT),
      m_uModifyType(ASURA_GUIMENU_MODIFY_TYPE_INVALID),
      m_eDataType(DATA_TYPE_NONE),
      m_pReserved(NULL)
{
}

// match: 0x00FA3EE0
Asura_GUIMenu_Modifier::Asura_GUIMenu_Modifier(const Asura_GUIMenu_Modifier &xOther)
    : m_uModifyState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT),
      m_uModifyType(ASURA_GUIMENU_MODIFY_TYPE_INVALID),
      m_eDataType(DATA_TYPE_NONE),
      m_pReserved(NULL)
{
    *this = xOther;
}
// match: 0x00FA3F80
Asura_GUIMenu_Modifier::~Asura_GUIMenu_Modifier()
{
    ReleaseExistingData();
}
// match: 0x00FA3FE0
Asura_GUIMenu_Modifier &Asura_GUIMenu_Modifier::operator=(const Asura_GUIMenu_Modifier &xOther)
{
    if (this == &xOther) {

        ASURA_ASSERT(false, "unexpected copy-to-self");
        return *this;
    }

    Copy(&xOther);
    return *this;
}



// match: 0x00FA40B0
void Asura_GUIMenu_Modifier::SetData(unsigned int uData)
{
    AllocateDataSpace(DATA_TYPE_UINT, 0);

    *m_puData = uData;
}


// match: 0x00FA4120
void Asura_GUIMenu_Modifier::SetData(int iData)
{
    AllocateDataSpace(DATA_TYPE_INT, 0);

    *m_piData = iData;
}


// match: 0x00FA4190
void Asura_GUIMenu_Modifier::SetData(float fData)
{
    AllocateDataSpace(DATA_TYPE_FLOAT, 0);

    *m_pfData = fData;
}


// match: 0x00FA4200
void Asura_GUIMenu_Modifier::SetData(const Asura_RGBA &xColourData)
{
    AllocateDataSpace(DATA_TYPE_RGBA, 0);

    *m_pxColourData = xColourData;
}


// match: 0x00FA4270
void Asura_GUIMenu_Modifier::SetData(const Asura_Vector_2 &xVector2Data)
{
    AllocateDataSpace(DATA_TYPE_VECTOR_2, 0);

    *m_pxVector2Data = xVector2Data;
}


// match: 0x00FA42E0
void Asura_GUIMenu_Modifier::SetData(const wchar_t *pwszUnicodeString)
{
    unsigned int uStringLength = 0;

    if (pwszUnicodeString) {

        uStringLength = Asura_StringUtil::GetLength(pwszUnicodeString) + 1;
        AllocateDataSpace(DATA_TYPE_UNICODE_STRING, uStringLength);

        wcsncpy(m_pwszUnicodeCharStringData, pwszUnicodeString, uStringLength);
    }
}


// match: 0x00FA4390
void Asura_GUIMenu_Modifier::SetData(const char *pcszString)
{
    unsigned int uStringLength = 0;

    if (pcszString) {

        uStringLength = Asura_StringUtil::GetLength(pcszString) + 1;
        AllocateDataSpace(DATA_TYPE_CHAR_STRING, uStringLength);

        strncpy(m_pcCharStringData, pcszString, uStringLength);
    }
}


// match: 0x00FA4440
void Asura_GUIMenu_Modifier::SetData(const Asura_GUIMenu_UV_Set &xUVSet)
{
    AllocateDataSpace(DATA_TYPE_UV_SET, 0);

    *m_pxUVSetData = xUVSet;

}


// match: 0x00FA44C0
void Asura_GUIMenu_Modifier::SetData(const Asura_GUIMenu_TextPageAndID &xTextPageAndID)
{
    AllocateDataSpace(DATA_TYPE_TEXTPAGEANDID, 0);

    *m_pxTextPageAndID = xTextPageAndID;

}


// match: 0x00FA4530
void Asura_GUIMenu_Modifier::SetTextureIndexData(int iTextureIndex)
{
    AllocateDataSpace(DATA_TYPE_TEXTUREINDEX, 0);

    *m_piData = iTextureIndex;
}



// match: 0x00FA45A0
unsigned int Asura_GUIMenu_Modifier::GetUIntData() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_UINT, "Asura_GUIMenu_Modifier::GetUIntData - the stored data is not UINT type.");

    return *m_puData;
}


// match: 0x00FA4650
int Asura_GUIMenu_Modifier::GetIntData() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_INT, "Asura_GUIMenu_Modifier::GetIntData - the stored data is not INT type.");

    return *m_piData;
}


// match: 0x00FA4700
float Asura_GUIMenu_Modifier::GetFloatData() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_FLOAT, "Asura_GUIMenu_Modifier::GetFloatData - the stored data is not FLOAT type.");

    return *m_pfData;
}


// match: 0x00FA47B0
Asura_RGBA Asura_GUIMenu_Modifier::GetColourData() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_RGBA, "Asura_GUIMenu_Modifier::GetColourData - the stored data is not RGBA type.");

    return *m_pxColourData;

}


// match: 0x00FA4870
Asura_Vector_2 Asura_GUIMenu_Modifier::GetVector2Data() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_VECTOR_2, "Asura_GUIMenu_Modifier::GetVector2Data - the stored data is not Asura_Vector_2 type.");

    return *m_pxVector2Data;
}


// match: 0x00FA4930
wchar_t *Asura_GUIMenu_Modifier::GetUnicodeCharStringData() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_UNICODE_STRING, "Asura_GUIMenu_Modifier::GetUnicodeCharStringData - the stored data is not Asura_UnicodeChar* type.");

    return m_pwszUnicodeCharStringData;
}


// match: 0x00FA49E0
char *Asura_GUIMenu_Modifier::GetCharStringData() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_CHAR_STRING, "Asura_GUIMenu_Modifier::GetCharStringData - the stored data is not char* type.");

    return m_pcCharStringData;
}


// match: 0x00FA4A90
Asura_GUIMenu_UV_Set *Asura_GUIMenu_Modifier::GetUVSetData() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_UV_SET, "Asura_GUIMenu_Modifier::GetUVSetData - the stored data is not Asura_GUIMenu_UV_Set type.");

    return m_pxUVSetData;
}


// match: 0x00FA4B40
int Asura_GUIMenu_Modifier::GetTextureIndexData() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_TEXTUREINDEX, "Asura_GUIMenu_Modifier::GetTextureIndexData - the stored data is not TEXTUREINDEX type.");

    return *m_piData;
}


// match: 0x00FA4BF0
Asura_GUIMenu_TextPageAndID Asura_GUIMenu_Modifier::GetTextPageAndIDData() const
{
    ASURA_ASSERT(m_eDataType == DATA_TYPE_TEXTPAGEANDID, "Asura_GUIMenu_Modifier::GetTextPageAndIDData - the stored data is not Asura_GUIMenu_TextPageAndID type.");

    return *m_pxTextPageAndID;
}



// match: 0x00FA4CC0
bool Asura_GUIMenu_Modifier::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion;
    xStream >> uChunkVersion;

    if (uChunkVersion > 3) {


        ASURA_ASSERTF(false, "GUIMenu Modifier version unknown (%u > %u)", uChunkVersion, 3);
        return false;
    }

    unsigned int uSpare, uCount;
    int iSpare;
    float fSpare;
    Asura_RGBA xColSpare;
    Asura_Vector_2 xVecSpare;
    Asura_GUIMenu_UV_Set xUVSet;

    if (uChunkVersion >= 1) {

        m_xActivationConditions.ReadFromChunkStream(xStream);
    }

    xStream >> m_uModifyState;
    xStream >> m_uModifyType;
    xStream >> uSpare;

    m_eDataType = static_cast<MODIFIER_TYPE>(uSpare);

    if (uChunkVersion < 3) {

        if (m_uModifyType == ASURA_GUIMENU_MODIFY_TEXT_ID) {

            ASURA_ASSERT(m_eDataType == DATA_TYPE_INT, "Unexpected data type for old text ID modified");

            m_eDataType = DATA_TYPE_TEXTPAGEANDID;

            Asura_GUIMenu_TextPageAndID xTextPageAndID;
            xTextPageAndID.m_uTextPageHash = 0;
            xStream >> xTextPageAndID.m_uTextID;
            SetData(xTextPageAndID);

            return true;
        }
    }

    switch (m_eDataType) {

    case DATA_TYPE_UINT: {

        xStream >> uSpare;
        SetData(uSpare);
        break;
    }

    case DATA_TYPE_INT: {

        xStream >> iSpare;
        SetData(iSpare);
        break;
    }

    case DATA_TYPE_FLOAT: {

        xStream >> fSpare;
        SetData(fSpare);
        break;
    }

    case DATA_TYPE_RGBA: {

        xStream >> xColSpare.m_fR;
        xStream >> xColSpare.m_fG;
        xStream >> xColSpare.m_fB;
        xStream >> xColSpare.m_fA;
        SetData(xColSpare);
        break;
    }

    case DATA_TYPE_VECTOR_2: {

        xStream >> xVecSpare.x;
        xStream >> xVecSpare.y;
        if (uChunkVersion < 2) {
            xStream >> fSpare;
        }
        SetData(xVecSpare);
        break;
    }


    case DATA_TYPE_UNICODE_STRING: {
        unsigned int uStrLen;

        xStream >> uStrLen;
        wchar_t *pwszSpare = new wchar_t[uStrLen + 1];

        for (uCount = 0; uCount < uStrLen; ++uCount) {

            xStream >> pwszSpare[uCount];
            pwszSpare[uCount + 1] = 0;
        }
        SetData(pwszSpare);
        delete[] pwszSpare;
        break;
    }

    case DATA_TYPE_CHAR_STRING: {
        unsigned int uStrLen;

        xStream >> uStrLen;
        char *pcSpare = new char[uStrLen + 1];

        for (uCount = 0; uCount < uStrLen; ++uCount) {

            xStream >> pcSpare[uCount];
            pcSpare[uCount + 1] = 0;
        }

        SetData(pcSpare);
        delete[] pcSpare;
        break;
    }


    case DATA_TYPE_UV_SET: {

        xStream >> xUVSet.xUV0.u;
        xStream >> xUVSet.xUV0.v;
        xStream >> xUVSet.xUV1.u;
        xStream >> xUVSet.xUV1.v;
        SetData(xUVSet);
        break;
    }



    case DATA_TYPE_TEXTUREINDEX: {
        char szTextureName[256];

        xStream.ReadString(szTextureName, sizeof(szTextureName));

        int iTextureIndex = -1;

        if (szTextureName[0]) {





            iTextureIndex = Asura_Texture_Management::AddTexture(szTextureName, NULL);
        }








        SetTextureIndexData(iTextureIndex);
        break;
    }

    case DATA_TYPE_TEXTPAGEANDID: {
        Asura_GUIMenu_TextPageAndID xTextPageAndID;
        xStream >> xTextPageAndID.m_uTextPageHash;
        xStream >> xTextPageAndID.m_uTextID;
        SetData(xTextPageAndID);
        break;
    }






    case DATA_TYPE_NONE: {
        break;
    }
    default: {

        ASURA_ASSERT(0, "Unhandled case");
        break;
    }
    }
    return true;
}



// match: 0x00FA5520
void Asura_GUIMenu_Modifier::Copy(const Asura_GUIMenu_Modifier *pxOriginalModifier)
{
    m_xActivationConditions.Copy(&pxOriginalModifier->m_xActivationConditions);
    m_uModifyState = pxOriginalModifier->m_uModifyState;
    m_uModifyType = pxOriginalModifier->m_uModifyType;


    switch (pxOriginalModifier->m_eDataType) {
    case DATA_TYPE_NONE:

        ASURA_ASSERT(0, "Attempting to copy a modifier that hasn't been assigned a type yet");
        break;
    case DATA_TYPE_UINT:
        SetData(pxOriginalModifier->GetUIntData());
        break;
    case DATA_TYPE_INT:
        SetData(pxOriginalModifier->GetIntData());
        break;
    case DATA_TYPE_FLOAT:
        SetData(pxOriginalModifier->GetFloatData());
        break;
    case DATA_TYPE_RGBA:
        SetData(pxOriginalModifier->GetColourData());
        break;
    case DATA_TYPE_VECTOR_2:
        SetData(pxOriginalModifier->GetVector2Data());
        break;
    case DATA_TYPE_UNICODE_STRING:
        SetData(pxOriginalModifier->GetUnicodeCharStringData());
        break;
    case DATA_TYPE_CHAR_STRING:
        SetData(pxOriginalModifier->GetCharStringData());
        break;
    case DATA_TYPE_UV_SET:
        SetData(*pxOriginalModifier->GetUVSetData());
        break;
    case DATA_TYPE_TEXTUREINDEX:
        SetTextureIndexData(pxOriginalModifier->GetTextureIndexData());
        break;
    case DATA_TYPE_TEXTPAGEANDID:
        SetData(pxOriginalModifier->GetTextPageAndIDData());
        break;

    default:
        ASURA_ASSERT(0, "Attempting to copy a modifier that has an unknown type.");
        break;
    }
}









































































































































































































































































































































































































// match: 0x00FA57F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_GUIMenu_Modifier::ReleaseExistingData()
{
    switch (m_eDataType) {

    case DATA_TYPE_UINT:
        if (m_puData) {

            delete m_puData;
            m_puData = NULL;
        }
        break;

    case DATA_TYPE_INT:
    case DATA_TYPE_TEXTUREINDEX:
        if (m_piData) {

            delete m_piData;
            m_piData = NULL;
        }
        break;

    case DATA_TYPE_FLOAT:
        if (m_pfData) {

            delete m_pfData;
            m_pfData = NULL;
        }
        break;

    case DATA_TYPE_RGBA:
        if (m_pxColourData) {

            delete m_pxColourData;
            m_pxColourData = NULL;
        }
        break;

    case DATA_TYPE_VECTOR_2:
        if (m_pxVector2Data) {

            delete m_pxVector2Data;
            m_pxVector2Data = NULL;
        }
        break;

    case DATA_TYPE_UNICODE_STRING:
        if (m_pwszUnicodeCharStringData) {

            delete[] m_pwszUnicodeCharStringData;
            m_pwszUnicodeCharStringData = NULL;
        }
        break;

    case DATA_TYPE_CHAR_STRING:
        if (m_pcCharStringData) {

            delete[] m_pcCharStringData;
            m_pcCharStringData = NULL;
        }
        break;

    case DATA_TYPE_UV_SET:
        if (m_pxUVSetData) {

            delete m_pxUVSetData;
            m_pxUVSetData = NULL;
        }
        break;

    case DATA_TYPE_TEXTPAGEANDID:
        if (m_pxTextPageAndID) {

            delete m_pxTextPageAndID;
            m_pxTextPageAndID = NULL;
        }
        break;


    case DATA_TYPE_NONE:
    default:
        ASURA_ASSERT(NULL == m_pReserved, "Asura_GUIMenu_Modifier::ReleaseExistingData - no data type set but data appears to be present.");
        m_pReserved = NULL;
        break;
    }
}


// match: 0x00FA5B60
void Asura_GUIMenu_Modifier::AllocateDataSpace(Asura_GUIMenu_Modifier::MODIFIER_TYPE eNewDataType, unsigned int uStringAllocationSize)
{
    ReleaseExistingData();

    switch (eNewDataType) {

    case DATA_TYPE_UINT:
        m_puData = new unsigned int;
        break;

    case DATA_TYPE_INT:
    case DATA_TYPE_TEXTUREINDEX:
        m_piData = new int;
        break;

    case DATA_TYPE_FLOAT:
        m_pfData = new float;
        break;

    case DATA_TYPE_RGBA:
        m_pxColourData = new Asura_RGBA;
        break;

    case DATA_TYPE_VECTOR_2:
        m_pxVector2Data = new Asura_Vector_2;
        break;

    case DATA_TYPE_UNICODE_STRING:
        m_pwszUnicodeCharStringData = new wchar_t[uStringAllocationSize];
        break;

    case DATA_TYPE_CHAR_STRING:
        m_pcCharStringData = new char[uStringAllocationSize];
        break;

    case DATA_TYPE_UV_SET:
        m_pxUVSetData = new Asura_GUIMenu_UV_Set;
        break;

    case DATA_TYPE_TEXTPAGEANDID:
        m_pxTextPageAndID = new Asura_GUIMenu_TextPageAndID;
        break;

    default:
        m_pReserved = NULL;
        break;
    }

    m_eDataType = eNewDataType;
}




// match: 0x00FA5ED0
Asura_GUIMenu_Modifier::MODIFIER_TYPE Asura_GUIMenu_Modifier::GetDataTypeForModifyType(ASURA_GUIMENU_MODIFY_TYPE eModifyType)
{
    switch (eModifyType) {

    case ASURA_GUIMENU_MODIFY_POSITION: return DATA_TYPE_VECTOR_2;
    case ASURA_GUIMENU_MODIFY_COLOUR: return DATA_TYPE_RGBA;
    case ASURA_GUIMENU_MODIFY_TRANSLUCENCY_MODE: return DATA_TYPE_INT;
    case ASURA_GUIMENU_MODIFY_WIDTH: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_HEIGHT: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_TEXT_STRING: return DATA_TYPE_UNICODE_STRING;
    case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_X: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_Y: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_TEXT_RENDER_FLAGS: return DATA_TYPE_UINT;
    case ASURA_GUIMENU_MODIFY_TEXT_ID: return DATA_TYPE_TEXTPAGEANDID;
    case ASURA_GUIMENU_MODIFY_FONT_SCALE: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_FONT_NAME: return DATA_TYPE_CHAR_STRING;
    case ASURA_GUIMENU_MODIFY_TEXTURE: return DATA_TYPE_TEXTUREINDEX;
    case ASURA_GUIMENU_MODIFY_UVS: return DATA_TYPE_UV_SET;
    case ASURA_GUIMENU_MODIFY_ALPHA_SCALED: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_WIDTH_SCALED: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_HEIGHT_SCALED: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_TEXT_SCROLL_RATE: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_IMAGE_ROTATE: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_POSITION_RELATIVE: return DATA_TYPE_VECTOR_2;
    case ASURA_GUIMENU_MODIFY_SIZE_SCALE: return DATA_TYPE_VECTOR_2;
    case ASURA_GUIMENU_MODIFY_DISABLE_GLOBAL_AUDIO: return DATA_TYPE_INT;
    case ASURA_GUIMENU_MODIFY_TEXT_DF_RENDER_TOLERANCE: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_OFFSET: return DATA_TYPE_VECTOR_2;
    case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_MINMAX: return DATA_TYPE_VECTOR_2;
    case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_COLOUR: return DATA_TYPE_RGBA;
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_MINMAX: return DATA_TYPE_VECTOR_2;
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_COLOUR: return DATA_TYPE_RGBA;
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_INNERALPHA: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_THICKNESS: return DATA_TYPE_FLOAT;
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_COLOUR: return DATA_TYPE_RGBA;
    default: {

        ASURA_ASSERT(false, "invalid modify type");
        return DATA_TYPE_NONE;
    }
    }
}


// match: 0x00FA61C0
const char *Asura_GUIMenu_Modifier::GetModifyTypeName(ASURA_GUIMENU_MODIFY_TYPE eModifyType)
{
    switch (eModifyType) {

    case ASURA_GUIMENU_MODIFY_POSITION: return "Position";
    case ASURA_GUIMENU_MODIFY_COLOUR: return "Colour";
    case ASURA_GUIMENU_MODIFY_TRANSLUCENCY_MODE: return "Translucency Mode";
    case ASURA_GUIMENU_MODIFY_WIDTH: return "Width";
    case ASURA_GUIMENU_MODIFY_HEIGHT: return "Height";
    case ASURA_GUIMENU_MODIFY_TEXT_STRING: return "Text String";
    case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_X: return "Text X offset";
    case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_Y: return "Text Y offset";
    case ASURA_GUIMENU_MODIFY_TEXT_RENDER_FLAGS: return "Text render flags";
    case ASURA_GUIMENU_MODIFY_TEXT_ID: return "Text ID";
    case ASURA_GUIMENU_MODIFY_FONT_SCALE: return "Font Scale";
    case ASURA_GUIMENU_MODIFY_FONT_NAME: return "Font";
    case ASURA_GUIMENU_MODIFY_TEXTURE: return "Texture";
    case ASURA_GUIMENU_MODIFY_UVS: return "UVs";
    case ASURA_GUIMENU_MODIFY_ALPHA_SCALED: return "Alpha Scale";
    case ASURA_GUIMENU_MODIFY_WIDTH_SCALED: return "Width Scale";
    case ASURA_GUIMENU_MODIFY_HEIGHT_SCALED: return "Height Scale";
    case ASURA_GUIMENU_MODIFY_TEXT_SCROLL_RATE: return "Text Scroll Rate";
    case ASURA_GUIMENU_MODIFY_IMAGE_ROTATE: return "Image Rotate";
    case ASURA_GUIMENU_MODIFY_POSITION_RELATIVE: return "Relative Position";
    case ASURA_GUIMENU_MODIFY_SIZE_SCALE: return "Size Scale";
    case ASURA_GUIMENU_MODIFY_DISABLE_GLOBAL_AUDIO: return "Disable Sound Effects";
    case ASURA_GUIMENU_MODIFY_TEXT_DF_RENDER_TOLERANCE: return "DF Render Tolerance";
    case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_OFFSET: return "DF Dropshadow Offset";
    case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_MINMAX: return "DF Dropshadow Min/Max";
    case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_COLOUR: return "DF Dropshadow Colour";
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_MINMAX: return "DF Outerglow Min/Max";
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_COLOUR: return "DF Outerglow Colour";
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_INNERALPHA: return "DF Outerglow Inner Alpha";
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_THICKNESS: return "DF Outline Thickness";
    case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_COLOUR: return "DF Outline Colour";
    default: {

        ASURA_ASSERT(false, "invalid type");
        return "unknown";
    }
    }
}
