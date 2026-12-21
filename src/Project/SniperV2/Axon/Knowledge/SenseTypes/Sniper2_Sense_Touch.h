#pragma once
#include "Core/Asura_HashedList.h"
#include "Knowledge/Axon_Sense.h"
class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_Knowledge;
class Sniper2_Knowledge_System;
class Sniper2_Knowledge_System_Actor;
// pdbx: 0x24DF7, 60 bytes, vtable 0x019D4BF0
class Sniper2_Sense_Touch : public Axon_Sense<Sniper2_Knowledge> {
public:
    enum Sniper2TouchSenseDamageTypes {
        DAMAGE_TYPE_DAMAGE = 0,
        DAMAGE_TYPE_TOUCH = 1,
    };
    typedef Axon_Sense<Sniper2_Knowledge> PARENT;
    Sniper2_Sense_Touch(Sniper2_Knowledge_System *pxKnowledgeSystem);
    virtual ~Sniper2_Sense_Touch();
    // match: 0x014CC070
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint) { }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update(const float fTimeslice);
    // match: 0x014CC0B0
    virtual void PerFrameUpdate(const float fTimeslice) { } // vtable +0x1C
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x014CC0F0
    virtual void TargetingPrioritiesChanged() { } // vtable +0x20
    virtual void NewTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance); // vtable +0x24
    // match: 0x014C0520
    const Asura_Hashed_List<Sniper2_Knowledge> *GetList() const { return &m_xTouchList; }
    Sniper2_Knowledge *GetKnowledgeByID(unsigned int uKnowledgeID);
    void DestroyAllKnowledge();
    static void SetTouchDuration(const float fDuration);
protected:
    virtual bool ShouldCullTouch(const unsigned int uGuid); // vtable +0x28
    // match: 0x014CC130
    virtual Sniper2_Knowledge_System_Actor *GetActorKnowledgeSystem() { return NULL; } // vtable +0x2C
    virtual void AddTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance); // vtable +0x30
    /* 0x0020 */ float m_fSensitivity;
    /* 0x0024 */ float m_fModifier;
    /* 0x0028 */ Asura_Hashed_List<Sniper2_Knowledge> m_xTouchList;
    static float s_fTouchDuration;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};










// match: 0x014CDE60
inline void Sniper2_Sense_Touch::SetTouchDuration(const float fDuration) { s_fTouchDuration = fDuration; }
