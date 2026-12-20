#pragma once

#include "Collections/Deprecated/Asura_LinkList.h"
#include "FSFX/Asura_FSFX_Component.h"

class Asura_Chunk_Stream;

class Asura_FSFX_Template {
public:
    Asura_FSFX_Template();
    ~Asura_FSFX_Template();

    void Render(const float) const;
    static int Platform_GetPlatformFlag();

    // match: 0x00F679B0
    unsigned int GetNameHash() const { return m_xNameHash; }
    // match: 0x00F66C00
    const char *GetName() const { return m_xName.GetString(); }
    // match: 0x00F667F0
    int GetPriority() const { return m_iPriority; }
    // match: 0x00F67270
    bool IsEnvironmentalEffect() const { return m_bIsEnvironmentalEffect; }
    void SetAsEnvironmentalEffect(bool bIsEnvironmentalEffect) { m_bIsEnvironmentalEffect = bIsEnvironmentalEffect; }

    Asura_ListElt<Asura_FSFX_Component *> *GetComponentList() const;
    void ReadFromChunkStream(Asura_Chunk_Stream &, const int);

    // match: 0x00D444B0
    float GetX() const { return m_fX; }
    // match: 0x00D444F0
    float GetY() const { return m_fY; }
    // match: 0x00D44530
    float GetWidth() const { return m_fWidth; }
    // match: 0x00D44570
    float GetHeight() const { return m_fHeight; }
    void SetViewport(const float, const float, const float, const float);

private:
    void ClearComponentList();

    unsigned int m_xNameHash;
    Asura_String m_xName;
    Asura_LinkList<Asura_FSFX_Component *> m_xComponentList;
    int m_iPriority;
    float m_fX;
    float m_fY;
    float m_fWidth;
    float m_fHeight;
    bool m_bIsEnvironmentalEffect;
};
