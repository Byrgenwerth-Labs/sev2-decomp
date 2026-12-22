#pragma once

#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"

class Asura_Chunk_Stream;
struct Asura_GUIMenu_TextPageAndID;
struct Asura_GUIMenu_UV_Set;
class Asura_RGBA;
class Asura_Vector_2;

// guess: ASURA_GUIMENU_MODIFY_TYPE: read by 108 modules; narrowest common header (108 readers)
// pdbx: 0xED6C, 4 bytes
enum ASURA_GUIMENU_MODIFY_TYPE {
    ASURA_GUIMENU_MODIFY_TYPE_INVALID = 0,
    ASURA_GUIMENU_MODIFY_POSITION = 1,
    ASURA_GUIMENU_MODIFY_COLOUR = 2,
    ASURA_GUIMENU_MODIFY_TRANSLUCENCY_MODE = 3,
    ASURA_GUIMENU_MODIFY_WIDTH = 4,
    ASURA_GUIMENU_MODIFY_HEIGHT = 5,
    ASURA_GUIMENU_MODIFY_TEXT_STRING = 6,
    ASURA_GUIMENU_MODIFY_TEXT_OFFSET_X = 7,
    ASURA_GUIMENU_MODIFY_TEXT_OFFSET_Y = 8,
    ASURA_GUIMENU_MODIFY_TEXT_RENDER_FLAGS = 9,
    ASURA_GUIMENU_MODIFY_TEXT_ID = 10,
    ASURA_GUIMENU_MODIFY_FONT_SCALE = 11,
    ASURA_GUIMENU_MODIFY_FONT_NAME = 12,
    ASURA_GUIMENU_MODIFY_TEXTURE = 13,
    ASURA_GUIMENU_MODIFY_UVS = 14,
    ASURA_GUIMENU_MODIFY_ALPHA_SCALED = 15,
    ASURA_GUIMENU_MODIFY_WIDTH_SCALED = 16,
    ASURA_GUIMENU_MODIFY_HEIGHT_SCALED = 17,
    ASURA_GUIMENU_MODIFY_TEXT_SCROLL_RATE = 18,
    ASURA_GUIMENU_MODIFY_IMAGE_ROTATE = 19,
    ASURA_GUIMENU_MODIFY_POSITION_RELATIVE = 20,
    ASURA_GUIMENU_MODIFY_SIZE_SCALE = 21,
    ASURA_GUIMENU_MODIFY_IMAGE_GOURAUD_COLOURS = 22,
    ASURA_GUIMENU_MODIFY_DISABLE_GLOBAL_AUDIO = 23,
    ASURA_GUIMENU_MODIFY_TEXT_DF_RENDER_TOLERANCE = 24,
    ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_OFFSET = 25,
    ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_MINMAX = 26,
    ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_COLOUR = 27,
    ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_MINMAX = 28,
    ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_COLOUR = 29,
    ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_INNERALPHA = 30,
    ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_THICKNESS = 31,
    ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_COLOUR = 32,
    ASURA_GUIMENU_NUM_MODIFY_TYPES = 33,
};
// pdbx: 0xED96, 32 bytes
class Asura_GUIMenu_Modifier {
public:
    enum MODIFIER_TYPE {
        DATA_TYPE_NONE = 0,
        DATA_TYPE_UINT = 1,
        DATA_TYPE_INT = 2,
        DATA_TYPE_FLOAT = 3,
        DATA_TYPE_RGBA = 4,
        DATA_TYPE_VECTOR_2 = 5,
        DATA_TYPE_UNICODE_STRING = 6,
        DATA_TYPE_CHAR_STRING = 7,
        DATA_TYPE_UV_SET = 8,
        DATA_TYPE_TEXTUREINDEX = 9,
        DATA_TYPE_TEXTPAGEANDID = 10,
    };
    Asura_GUIMenu_Modifier();
    Asura_GUIMenu_Modifier(const Asura_GUIMenu_Modifier &xOther);
    ~Asura_GUIMenu_Modifier();
    Asura_GUIMenu_Modifier &operator=(const Asura_GUIMenu_Modifier &xOther);
    // match: 0x00FAE370
    void SetStateToModify(unsigned int uModifyState) { m_uModifyState = uModifyState; }
    // match: 0x00F891B0
    unsigned int GetStateBeingModified() const { return m_uModifyState; }
    // match: 0x00F891F0
    bool IsActivationConditionMet() const { return m_xActivationConditions.IsConditionMet(); }
    // match: 0x00F89240
    ASURA_GUIMENU_MODIFY_TYPE GetModifyType() const { return static_cast<ASURA_GUIMENU_MODIFY_TYPE>(m_uModifyType); }
    // match: 0x00FAE3C0
    void SetModifyType(ASURA_GUIMENU_MODIFY_TYPE eModifyType) { m_uModifyType = eModifyType; }
    Asura_GUIMenu_Modifier::MODIFIER_TYPE GetDataType() const;
    void SetData(unsigned int uData);
    void SetData(int iData);
    void SetData(float fData);
    void SetData(const Asura_RGBA &xColourData);
    void SetData(const Asura_Vector_2 &xVector2Data);
    void SetData(const wchar_t *pwszUnicodeString);
    void SetData(const char *pcszString);
    void SetData(const Asura_GUIMenu_UV_Set &xUVSet);
    void SetData(const Asura_GUIMenu_TextPageAndID &xTextPageAndID);
    void SetTextureIndexData(int iTextureIndex);
    unsigned int GetUIntData() const;
    int GetIntData() const;
    float GetFloatData() const;
    Asura_RGBA GetColourData() const;
    Asura_Vector_2 GetVector2Data() const;
    wchar_t *GetUnicodeCharStringData() const;
    char *GetCharStringData() const;
    Asura_GUIMenu_UV_Set *GetUVSetData() const;
    int GetTextureIndexData() const;
    Asura_GUIMenu_TextPageAndID GetTextPageAndIDData() const;
    void Copy(const Asura_GUIMenu_Modifier *pxOriginalModifier);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    static Asura_GUIMenu_Modifier::MODIFIER_TYPE GetDataTypeForModifyType(ASURA_GUIMENU_MODIFY_TYPE eModifyType);
    static const char *GetModifyTypeName(ASURA_GUIMENU_MODIFY_TYPE eModifyType);
private:
    void ReleaseExistingData();
    void AllocateDataSpace(Asura_GUIMenu_Modifier::MODIFIER_TYPE eNewDataType, unsigned int uStringAllocationSize);
    /* 0x0000 */ Asura_GUIMenu_ConditionVarManager m_xActivationConditions;
    /* 0x0010 */ unsigned int m_uModifyState;
    /* 0x0014 */ unsigned int m_uModifyType;
    /* 0x0018 */ Asura_GUIMenu_Modifier::MODIFIER_TYPE m_eDataType;
    union {
        /* 0x001C */ unsigned int *m_puData;
        /* 0x001C */ int *m_piData;
        /* 0x001C */ float *m_pfData;
        /* 0x001C */ Asura_RGBA *m_pxColourData;
        /* 0x001C */ Asura_Vector_2 *m_pxVector2Data;
        /* 0x001C */ wchar_t *m_pwszUnicodeCharStringData;
        /* 0x001C */ char *m_pcCharStringData;
        /* 0x001C */ Asura_GUIMenu_UV_Set *m_pxUVSetData;
        /* 0x001C */ Asura_GUIMenu_TextPageAndID *m_pxTextPageAndID;
        /* 0x001C */ void *m_pReserved;
    };
};
