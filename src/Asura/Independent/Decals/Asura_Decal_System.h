#pragma once

#include "Core/Asura_Maths.h"

class Asura_Decal_CreationParams;
class Asura_Decal_Material;
class Asura_Decal_Template;
class Asura_SphericalHarmonics_Order2_RGB;
class Asura_Vector_2;
















class Asura_Decal_Vertex {
public:
    Asura_Vector_3 m_xPosition;
    float m_fU;
    float m_fV;
};











// vtable: 0x019BA954
class Asura_DecalBuffer {
protected:
    // match: 0x013C61B0
    Asura_DecalBuffer() {}

public:
    // match: 0x013C6270
    virtual ~Asura_DecalBuffer() {}
};




// vtable: 0x019BAEB8
class Asura_Decal_Handler {
public:
    // match: 0x013C9F00
    Asura_Decal_Handler() : m_pxFirstDecalBuffer(NULL) {}
    // match: 0x013C9FC0
    virtual ~Asura_Decal_Handler() { Reset(); }
    // match: 0x013CA020
    void Reset()
    {
        delete m_pxFirstDecalBuffer;
        m_pxFirstDecalBuffer = NULL;
    }
    virtual void Platform_Render();
    void Platform_AddStrip(const Asura_Decal_Vertex *, unsigned int, const Asura_SphericalHarmonics_Order2_RGB &, const Asura_Decal_Template *);

protected:
    Asura_DecalBuffer *m_pxFirstDecalBuffer;
};

class Asura_Decal_System {
public:
    static void Initialise();
    static void Reset();
    static void ResetBeforeLoad();
    static void Shutdown();
    static void Render();
    static void RenderDebugInfo();
    static void AddDecal(const Asura_Decal_CreationParams &, bool);
    // match: 0x013C8B30
    static const Asura_Decal_Template *GetDecalTemplate(unsigned int uTemplateID) { return Project_GetDecalTemplate(uTemplateID); }

private:
    static unsigned int ClipPolyToPlane(Asura_Decal_Vertex *, unsigned int, Asura_Decal_Vertex *, Asura_Vector_3 &, float);
    static void Project_SetupTemplates();
    static const Asura_Decal_Template *Project_GetDecalTemplate(unsigned int);
    static void ResetHandlerCallback(unsigned int, Asura_Decal_Handler *);
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();

public:
    static void CalculateNormalTangentAndBinormal(const Asura_Vector_3 *, const Asura_Vector_2 *, Asura_Vector_3 &, Asura_Vector_3 &, Asura_Vector_3 &);
    static const Asura_Decal_Material *Project_GetDecalMaterial(unsigned int);
    static Asura_Vector_3 s_xCurrentDecalNormal;
    // match: 0x013CF290
    static Asura_Vector_3 &GetCurrentDecalNormal() { return s_xCurrentDecalNormal; }
    // match: 0x013CA1B0
    static Asura_Decal_Handler &GetCurrentHandler() { return *s_pxHandler; }

private:
    static Asura_Decal_Handler *s_pxHandler;
};

class Asura_BitPacker;
class Asura_BitUnpacker;

class Asura_Decal_Properties_Base {
public:
    void SetScale(const float);
    void SetRotation(const float);
    void SetMatchingMaterialID(const unsigned int);
    // match: 0x013C9550
    float GetScale() const { return m_fScale; }
    // match: 0x013C8FD0
    float GetRotation() const { return m_fRotation; }
    // match: 0x013C9590
    unsigned int GetMatchingMaterialID() const { return m_uMatchingMaterialID; }
protected:
    Asura_Decal_Properties_Base(const Asura_Decal_Properties_Base &);
    Asura_Decal_Properties_Base(const float, const float, const unsigned int);
    // match: 0x011D2A90
    // Asura_Decal_Properties_Base::Asura_Decal_Properties_Base
    Asura_Decal_Properties_Base() : m_fScale(1.0f), m_fRotation(0.0f), m_uMatchingMaterialID(0u) {}
    Asura_Decal_Properties_Base &operator=(const Asura_Decal_Properties_Base &);
    void Pack(Asura_BitPacker &) const;
    void Unpack(Asura_BitUnpacker &);
    float m_fScale;
    float m_fRotation;
    unsigned int m_uMatchingMaterialID;
};























class Asura_DecalSet_Properties : public Asura_Decal_Properties_Base {
    // base Asura_Decal_Properties_Base at 0
public:
    Asura_DecalSet_Properties(const Asura_DecalSet_Properties &);
    Asura_DecalSet_Properties(const unsigned int, const int, const float, const float, const unsigned int);
    // match: 0x011D2A20
    // Asura_DecalSet_Properties::Asura_DecalSet_Properties
    Asura_DecalSet_Properties() : m_uDecalSetHash(0u), m_iDecalIndex(-1) {}
    Asura_DecalSet_Properties &operator=(const Asura_DecalSet_Properties &);
    void Pack(Asura_BitPacker &) const;
    void Unpack(Asura_BitUnpacker &);
    void SetDecalSetHash(const unsigned int);
    void SetDecalIndex(const int);
    // match: 0x011D2DD0
    // Asura_DecalSet_Properties::GetDecalSetHash
    unsigned int GetDecalSetHash() const { return m_uDecalSetHash; }
    // match: 0x013C8DB0
    int GetDecalIndex() const { return m_iDecalIndex; }
    typedef Asura_Decal_Properties_Base PARENT; // 0x10AA5
private:
    /* 0x000C */ unsigned int m_uDecalSetHash;
    /* 0x0010 */ int m_iDecalIndex;
};

class Asura_DecalTemplateID_Properties : public Asura_Decal_Properties_Base {
    Asura_DecalTemplateID_Properties();
public:
    Asura_DecalTemplateID_Properties(const Asura_DecalTemplateID_Properties &);
    Asura_DecalTemplateID_Properties(const unsigned int, const float, const float, const unsigned int);
    Asura_DecalTemplateID_Properties &operator=(const Asura_DecalTemplateID_Properties &);
    void Pack(Asura_BitPacker &) const;
    void Unpack(Asura_BitUnpacker &);
    void SetDecalTemplateID(const unsigned int);
    // match: 0x013C8AF0
    unsigned int GetDecalTemplateID() const { return m_uDecalTemplateID; }
    typedef Asura_Decal_Properties_Base PARENT;
private:
    /* 0x000C */ unsigned int m_uDecalTemplateID;
};

class Asura_DecalTemplate_Properties : public Asura_Decal_Properties_Base {
    Asura_DecalTemplate_Properties();
public:
    Asura_DecalTemplate_Properties(const Asura_DecalTemplate_Properties &);
    Asura_DecalTemplate_Properties(const Asura_Decal_Template &, const float, const float, const unsigned int);
    // match: 0x013C8BF0
    const Asura_Decal_Template &GetDecalTemplate() const { return m_xDecalTemplate; }
    typedef Asura_Decal_Properties_Base PARENT;
private:
    /* 0x000C */ const Asura_Decal_Template &m_xDecalTemplate;
    Asura_DecalTemplate_Properties &operator=(const Asura_DecalTemplate_Properties &);
};

class Asura_Decal_CreationParams {
    Asura_Decal_CreationParams();
public:
    Asura_Decal_CreationParams(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_DecalTemplate_Properties &);
    Asura_Decal_CreationParams(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_DecalTemplate_Properties &);
    Asura_Decal_CreationParams(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_DecalTemplate_Properties &);
    Asura_Decal_CreationParams(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_DecalTemplateID_Properties &);
    Asura_Decal_CreationParams(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_DecalTemplateID_Properties &);
    Asura_Decal_CreationParams(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_DecalTemplateID_Properties &);
    Asura_Decal_CreationParams(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_DecalSet_Properties &);
    Asura_Decal_CreationParams(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_DecalSet_Properties &);
    Asura_Decal_CreationParams(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_DecalSet_Properties &);
    Asura_Decal_CreationParams(const Asura_Decal_CreationParams &);
    // match: 0x013C95D0
    void SetDataAsInvalid() { m_pxDecalTemplate = NULL; }
    // match: 0x013CBCB0
    bool IsDataValid() const { return m_pxDecalTemplate != NULL; }
    // match: 0x013CBD00
    const Asura_Decal_Template &GetDecalTemplate() const { return *m_pxDecalTemplate; }
    // match: 0x013CBD40
    void GetPosition(Asura_Vector_3 &xPosition) const { xPosition = m_xPosition; }
    // match: 0x013CBDA0
    void GetSurfaceNormal(Asura_Vector_3 &xNormal) const { xNormal = m_xOrientation.GetColumn2(); }
    // match: 0x013CBE10
    void GetOrientation(Asura_Matrix_3x3 &xOrientation) const { xOrientation = m_xOrientation; }
    // match: 0x013CBE70
    float GetScale() const { return m_fScale; }
    // match: 0x013CBEB0
    unsigned int GetMatchingMaterialID() const { return m_uMatchingMaterialID; }
    // match: 0x013CBEF0
    bool HasMatchingMaterialID() const { return m_uMatchingMaterialID != 0; }
private:
    /* 0x0000 */ const Asura_Decal_Template *m_pxDecalTemplate;
    /* 0x0004 */ Asura_Vector_3 m_xPosition;
    /* 0x0010 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x0034 */ float m_fScale;
    /* 0x0038 */ unsigned int m_uMatchingMaterialID;
    Asura_Decal_CreationParams &operator=(const Asura_Decal_CreationParams &);
    const Asura_Decal_Template *InitialiseDecalTemplate(const Asura_DecalSet_Properties &);
    const Asura_Decal_Template *InitialiseDecalTemplate(const Asura_DecalTemplate_Properties &);
    const Asura_Decal_Template *InitialiseDecalTemplate(const Asura_DecalTemplateID_Properties &);
    void UpdateOrientation(const Asura_Decal_Template &, const Asura_Decal_Properties_Base &, const Asura_Vector_3 &);
    bool InitialiseOrientation(const Asura_Decal_Template &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Decal_Properties_Base &);
    bool InitialiseOrientation(const Asura_Decal_Template &, const Asura_Vector_3 &, const Asura_Decal_Properties_Base &);
};
