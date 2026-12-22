#pragma once

#include "GUIMenu/Asura_GUIMenu_Root.h"

class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
struct Asura_Message_GUIMenu_Notify;





































// pdbx: 0xF2C6, 8 bytes
struct Asura_GUIMenu_UV {
    // match: 0x00FE47A0
    void Zero()
    {
        u = 0.0f;
        v = 0.0f;
    }
    bool operator==(const Asura_GUIMenu_UV &xOther) const { return u == xOther.u && v == xOther.v; } // match: 0x00FD0CC0
    bool operator!=(const Asura_GUIMenu_UV &xOther) const { return !operator==(xOther); } // match: 0x00FD0C50
    /* 0x0000 */ float u;
    /* 0x0004 */ float v;
};


// pdbx: 0xF2BD, 16 bytes
struct Asura_GUIMenu_UV_Set {
    // match: 0x00FE4740
    void Zero()
    {
        xUV0.Zero();
        xUV1.Zero();
    }
    void Identity();
    /* 0x0000 */ Asura_GUIMenu_UV xUV0;
    /* 0x0008 */ Asura_GUIMenu_UV xUV1;
};








// vtable: 0x01969C18
class Asura_GUIMenu_Element_Base : public Asura_GUIMenu_Root {
public:
    enum Asura_GUIMenu_Overide_Element_Base_Type_Deprecated {
        ASURA_GUIMENU_ELEMENT_BASE_LOCAL_FLAG_WIDTH_DEP = 256,
        ASURA_GUIMENU_ELEMENT_BASE_LOCAL_FLAG_HEIGHT_DEP = 512,
        ASURA_GUIMENU_ELEMENT_BASE_LOCAL_FLAG_CLIP_TO_PARENT_DEP = 1024,
        ASURA_GUIMENU_ELEMENT_BASE_LOCAL_FLAG_MAX_DEP = 65536,
    };
    typedef Asura_GUIMenu_Root PARENT;
    Asura_GUIMenu_Element_Base();
    virtual ~Asura_GUIMenu_Element_Base();
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void Initialise();
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uState);
    virtual void Render(unsigned int, const Asura_Bounding_Rectangle &) = 0; // vtable +0xB4
    virtual bool Whisper(const Asura_Message_GUIMenu_Notify *pxNotify);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    virtual bool HandleMessage(const Asura_Message_GUIMenu_Notify *pxMessage);
    bool *GetClipToParentFlagPtr();
    bool GetClipToParentFlag();
    void SetClipToParentFlag(bool bShouldClip) { m_bClipToParent = bShouldClip; } // match: 0x00FD2D00
    void SetStateOverride(unsigned int uState) { m_uStateOverride = uState; } // match: 0x00FD40C0
    unsigned int GetStateOverride() const { return m_uStateOverride; } // match: 0x00FD4110




























    // match: 0x00F7FB10
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage) { return false; } // vtable +0xB8
    // match: 0x00F7FB50
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage) { return false; } // vtable +0xBC
protected:
    /* 0x00A8 */ unsigned int m_uStateOverride;
    /* 0x00AC */ bool m_bClipToParent;
};

// guess: Asura_GUIMenu_TextPageAndID: read by 3 modules; narrowest common header (61 readers)
// pdbx: 0xED98, 8 bytes
struct Asura_GUIMenu_TextPageAndID {
    /* 0x0000 */ unsigned int m_uTextPageHash;
    /* 0x0004 */ unsigned int m_uTextID;
};
