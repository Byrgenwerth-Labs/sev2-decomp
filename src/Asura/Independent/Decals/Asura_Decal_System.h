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
    Asura_Decal_Handler();
    virtual ~Asura_Decal_Handler();
    void Reset();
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
    static const Asura_Decal_Template *GetDecalTemplate(unsigned int);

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
    static Asura_Vector_3 &GetCurrentDecalNormal();
    static Asura_Decal_Handler &GetCurrentHandler();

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
    float GetScale() const;
    float GetRotation() const;
    unsigned int GetMatchingMaterialID() const;
protected:
    Asura_Decal_Properties_Base(const Asura_Decal_Properties_Base &);
    Asura_Decal_Properties_Base(const float, const float, const unsigned int);
    Asura_Decal_Properties_Base();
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
    Asura_DecalSet_Properties();
    Asura_DecalSet_Properties &operator=(const Asura_DecalSet_Properties &);
    void Pack(Asura_BitPacker &) const;
    void Unpack(Asura_BitUnpacker &);
    void SetDecalSetHash(const unsigned int);
    void SetDecalIndex(const int);
    unsigned int GetDecalSetHash() const;
    int GetDecalIndex() const;
    typedef Asura_Decal_Properties_Base PARENT; // 0x10AA5
private:
    /* 0x000C */ unsigned int m_uDecalSetHash;
    /* 0x0010 */ int m_iDecalIndex;
};












class Asura_DecalTemplate_Properties;
class Asura_DecalTemplateID_Properties;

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
    void SetDataAsInvalid();
    bool IsDataValid() const;
    const Asura_Decal_Template &GetDecalTemplate() const;
    void GetPosition(Asura_Vector_3 &) const;
    void GetSurfaceNormal(Asura_Vector_3 &) const;
    void GetOrientation(Asura_Matrix_3x3 &) const;
    float GetScale() const;
    unsigned int GetMatchingMaterialID() const;
    bool HasMatchingMaterialID() const;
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
