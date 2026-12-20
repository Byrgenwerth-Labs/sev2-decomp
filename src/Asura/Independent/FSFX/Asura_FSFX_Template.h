#pragma once

#include "Collections/Deprecated/Asura_LinkList.h"

class Asura_Chunk_Stream;
class Asura_FSFX_Component;

// pdbx: 0xB4D8, 52 bytes
class Asura_FSFX_Template {
public:
    Asura_FSFX_Template();
    ~Asura_FSFX_Template();
    void Render(const float fIntensity) const;
    static int Platform_GetPlatformFlag();
    unsigned int GetNameHash() const;
    const char *GetName() const;
    int GetPriority() const;
    bool IsEnvironmentalEffect() const;
    void SetAsEnvironmentalEffect(bool);
    Asura_ListElt<Asura_FSFX_Component *> *GetComponentList() const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const int iVersion);
    float GetX() const;
    float GetY() const;
    float GetWidth() const;
    float GetHeight() const;
    void SetViewport(const float fX, const float fY, const float fWidth, const float fHeight);
private:
    void ClearComponentList();
    /* 0x0000 */ unsigned int m_xNameHash;
    /* 0x0004 */ Asura_String m_xName;
    /* 0x0010 */ Asura_LinkList<Asura_FSFX_Component *> m_xComponentList;
    /* 0x001C */ int m_iPriority;
    /* 0x0020 */ float m_fX;
    /* 0x0024 */ float m_fY;
    /* 0x0028 */ float m_fWidth;
    /* 0x002C */ float m_fHeight;
    /* 0x0030 */ bool m_bIsEnvironmentalEffect;
};
