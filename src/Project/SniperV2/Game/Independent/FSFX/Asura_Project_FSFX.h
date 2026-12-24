#pragma once

#include "FSFX/Asura_FSFX_Component.h"
#include "Core/Asura_String.h"
// guess: Sniper2_FSFX_Type: its values are the types of the two classes below; its type record stands among those of a unit that reads this header
// pdbx: 0xB2F6, 4 bytes
enum Sniper2_FSFX_Type {
    SNIPER2_FSFX_DISPLACEMENT_MAP = 1000,
    SNIPER2_FSFX_USE_STENCIL = 1001,
};

// vtable: 0x019FB150
class Sniper2_FSFX_Component_UseStencil : public Asura_FSFX_Component {
public:
    Sniper2_FSFX_Component_UseStencil();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float fIntensity);

    // match: 0x016749D0
    static Asura_FSFX_Component::Type GetTypeID() { return static_cast<Asura_FSFX_Component::Type>(SNIPER2_FSFX_USE_STENCIL); }
    // match: 0x01674980
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }

    // match: 0x01674A60
    static const char *GetTypeDescID() { return "SEV2 - Use Stencil Buffer"; }
    // match: 0x01674A10
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }

    virtual void Deserialize(Asura_Chunk_Stream &xStream);

    unsigned int GetBitsToCheck() const;
    unsigned int GetBitValues() const;
    void SetBitsToCheck(unsigned int uBits);
    void SetBitValues(unsigned int uBits);

private:
    // match: 0x01674AA0
    virtual int GetVersion() const { return 1; }

    unsigned int m_uBitsToCheck;
    unsigned int m_uBitValues;
};
// vtable: 0x019FB250
class Sniper2_FSFX_Component_DisplacementMap : public Asura_FSFX_Component {
public:
    Sniper2_FSFX_Component_DisplacementMap();
    virtual ~Sniper2_FSFX_Component_DisplacementMap();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float fIntensity);

    // match: 0x01675080
    static Asura_FSFX_Component::Type GetTypeID() { return static_cast<Asura_FSFX_Component::Type>(SNIPER2_FSFX_DISPLACEMENT_MAP); }
    // match: 0x01675030
    virtual Asura_FSFX_Component::Type GetType() { return GetTypeID(); }

    // match: 0x01675110
    static const char *GetTypeDescID() { return "Sniper2 - DisplacementMap"; }
    // match: 0x016750C0
    virtual const char *GetTypeDesc() const { return GetTypeDescID(); }

    virtual void Deserialize(Asura_Chunk_Stream &xStream);
    void UpdateTexture();
    void SetTexture(const Asura_String &xTextureName, int iNewTexture);

    // match: 0x01675150
    virtual unsigned int GetTextureCount() const { return 1; }
    // match: 0x01675190
    virtual int GetTextureIndex(const unsigned int uIndex) const { return m_iTextureID; }
    // match: 0x016751D0
    virtual const char *GetTextureName(const unsigned int uIndex) const { return m_xTextureFilename.GetString(); }
    // match: 0x01675230
    virtual bool GetTextureIsSRGB(const unsigned int uIndex) const { return false; }

private:
    static int s_iReferences;
    static void Platform_Initialise();
    static void Platform_Shutdown();

    Asura_String m_xTextureFilename;
    unsigned int m_uTextureHash;
    int m_iTextureID;
    float m_fAmount;

    // match: 0x01675270
    virtual int GetVersion() const { return 1; }
};
