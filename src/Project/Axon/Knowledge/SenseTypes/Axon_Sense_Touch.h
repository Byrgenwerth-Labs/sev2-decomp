#pragma once

#include "Core/Asura_HashedList.h"
#include "Knowledge/Axon_Sense.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_3;
struct Axon_Knowledge;
template <typename T> class Axon_Knowledge_System;

// pdbx: 0x3A1E, 60 bytes, vtable 0x01A24B84
class Axon_Sense_Touch : public Axon_Sense<Axon_Knowledge> {
public:
    enum AxonTouchSenseDamageTypes {
        DAMAGE_TYPE_DAMAGE = 0,
        DAMAGE_TYPE_TOUCH = 1,
        FIRST_PROJECT_DAMAGE_TYPE = 100,
    };
    Axon_Sense_Touch(Axon_Knowledge_System<Axon_Knowledge> *pxKnowledgeSystem);
    virtual ~Axon_Sense_Touch();
    // match: 0x0188ED90
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint) {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update(const float fTimeslice);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void NewTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance, const float fThreatValue); // vtable +0x1C
    static void SetTouchDuration(const float);
    const Asura_Hashed_List<Axon_Knowledge> *GetList() const;
    void DestroyAllKnowledge();
protected:
    virtual bool ShouldCullTouch(const unsigned int uGuid); // vtable +0x20
    virtual void AddTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance, const float fThreatValue); // vtable +0x24
    /* 0x0020 */ float m_fSensitivity;
    /* 0x0024 */ float m_fModifier;
    /* 0x0028 */ Asura_Hashed_List<Axon_Knowledge> m_xTouchList;
    static float s_fTouchDuration;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
