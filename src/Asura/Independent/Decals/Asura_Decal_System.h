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
