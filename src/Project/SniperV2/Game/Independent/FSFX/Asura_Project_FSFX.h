#pragma once

#include "FSFX/Asura_FSFX_Component.h"

class Sniper2_FSFX_Component_DisplacementMap : public Asura_FSFX_Component {
public:
    Sniper2_FSFX_Component_DisplacementMap();
    virtual ~Sniper2_FSFX_Component_DisplacementMap();
    virtual Asura_FSFX_Component *CreateCopy();
    virtual void Platform_Render(const float fIntensity);
    static Asura_FSFX_Component::Type GetTypeID();
    virtual Asura_FSFX_Component::Type GetType();
    static const char *GetTypeDescID();
    virtual const char *GetTypeDesc() const;
    virtual void Deserialize(Asura_Chunk_Stream &);
    void UpdateTexture();
    void SetTexture(const Asura_String &, int);
    virtual unsigned int GetTextureCount() const;
    virtual int GetTextureIndex(const unsigned int) const;
    virtual const char *GetTextureName(const unsigned int) const;
    virtual bool GetTextureIsSRGB(const unsigned int) const;

private:
    static int s_iReferences;
    static void Platform_Initialise();
    static void Platform_Shutdown();

    Asura_String m_xTextureFilename;
    unsigned int m_uTextureHash;
    int m_iTextureID;
    float m_fAmount;

    virtual int GetVersion() const;
};
