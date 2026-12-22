#pragma once

#include "Entity/Asura_Entity.h"
#include "Entity/ParticleGenerator/Asura_Entity_PFX_Effect_Data.h"

class Asura_Any_Type;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Vector_3;

#define ASURA_SERVERENTITY_PFX_EFFECT_VERSION 11

// vtable: 0x01950808
// pdbx: 0x1582D, 168 bytes, vtable 0x01950808
class Asura_ServerEntity_PFX_Effect : public Asura_Entity_Server {
public:
    typedef Asura_Entity_Server PARENT;
    static Asura_ServerEntity_PFX_Effect *FindEntity(unsigned int);
    // match: 0x00D86C70
    static const Asura_Hashed_List<Asura_ServerEntity_PFX_Effect> *GetList() { return &s_xList; }
    Asura_ServerEntity_PFX_Effect(unsigned short usClassification, unsigned int uGuid);
    Asura_ServerEntity_PFX_Effect(unsigned short usClassification, unsigned int uGuid, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xDir);
    virtual ~Asura_ServerEntity_PFX_Effect();
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    unsigned int GetTemplateHashID() const;
    // match: 0x00E0ECF0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00E0F720
    bool IsActive() const { return IsEntityActive(); }
    // match: 0x00E0FAE0
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    float GetAge() const;
    // match: 0x00D903C0
    float CalculateSquaredDistanceTo(const Asura_Vector_3 &xPosition) const { Asura_Vector_3 xDistance = m_xPosition - xPosition; return xDistance.MagnitudeSquared(); }
protected:
    void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    /* 0x0028 */ Asura_Vector_3 m_xPosition;
    /* 0x0034 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x0058 */ Asura_Entity_PFX_Effect_Data m_xPFXEffectData;
private:
    static Asura_Hashed_List<Asura_ServerEntity_PFX_Effect> s_xList;
};
