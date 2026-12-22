#pragma once

#include "Collections/Deprecated/Asura_List.h"
#include "Core/Axon_Project_System.h"
#include "Knowledge/Axon_Sense.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_String;
class Asura_Vector_3;
class Sniper2_Knowledge;
class Sniper2_Knowledge_System;

enum Sniper2_Sound_Types {
    SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP = 65536,
    SNIPER2_SOUND_TYPE_THROWN_OBJECT = 65537,
    SNIPER2_SOUND_TYPE_SNIPER_FIRE = 65538,
    SNIPER2_SOUND_TYPE_SNIPER_RICOCHET = 65539,
    SNIPER2_SOUND_TYPE_ENVIRONMENTAL = 65540,
    SNIPER2_SOUND_TYPE_GRENADE = 65541,
    SNIPER2_SOUND_TYPE_MAX = 65542,
    SNIPER2_NUM_SOUND_TYPES = 6
};

// guess: its header (that of the enum it names)
const unsigned int s_uSNIPER2_AI_SOUND_TYPE_ENUM_HASH = 0xE30ED2C5;













// vtable: 0x019D488C
class Sniper2_Sense_Hearing : public Axon_Sense<Sniper2_Knowledge> {
public:
    typedef Axon_Sense<Sniper2_Knowledge> PARENT;
    Sniper2_Sense_Hearing(Sniper2_Knowledge_System *pxKnowledgeSystem);
    virtual ~Sniper2_Sense_Hearing();
    // match: 0x014C7650
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint) {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update(const float fTimeslice);
    // match: 0x014C7690
    virtual void PerFrameUpdate(const float fTimeslice) {} // vtable +0x1C
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x014C76D0
    virtual void TargetingPrioritiesChanged() {} // vtable +0x20
    virtual Sniper2_Knowledge *FindExistingKnowledge(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID); // vtable +0x24
    const Asura_List<Sniper2_Knowledge> *GetList() const;
    // match: 0x01453380
    Asura_List<Sniper2_Knowledge> *GetList() { return &m_xSoundList; }
    Sniper2_Knowledge *GetKnowledgeByID(unsigned int uKnowledgeID);
    Asura_Vector_3 GetPositionOffsetForSoundType(const Asura_Vector_3 &xSourcePosition, unsigned int uSoundType);
    void DestroyAllKnowledge();
    static const Asura_String &GetTypeString(unsigned int uType);
    static unsigned int GetSoundTypeValueByIndex(unsigned int uIndex);
    static unsigned int GetMaxSoundTypes();
protected:
    virtual bool ShouldCullSound(const Axon_Project_Sound_Registry::ProjectSoundEntry *pxEntry); // vtable +0x28
    virtual bool ShouldCullOnRange(unsigned int uSoundType, float fDistanceToSoundSquared); // vtable +0x2C
    virtual bool ShouldCullOnType(unsigned int uSoundType, const Asura_Vector_3 &xPositionOfSound); // vtable +0x30
    virtual bool ShouldCullOnSource(unsigned int uSoundType, unsigned int uSourceGuid); // vtable +0x34
    /* 0x0020 */ float m_fSensitivity;
    /* 0x0024 */ float m_fModifier;
    /* 0x0028 */ Asura_List<Sniper2_Knowledge> m_xSoundList;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
