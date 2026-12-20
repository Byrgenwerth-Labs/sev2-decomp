#pragma once

#include "Core/Asura_HashedList.h"
#include "Knowledge/Axon_Sense.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_String;
class Asura_Vector_3;
class Sniper2_Knowledge;
class Sniper2_Knowledge_System;

// pdbx: 0x2482C, 72 bytes, vtable 0x019D4FF0
class Sniper2_Sense_Vision : public Axon_Sense<Sniper2_Knowledge> {
public:
    enum TypeInfo {
        TYPE_INFO_NOT_SET = 0,
        TYPE_INFO_ENEMY = 1,
        TYPE_INFO_ALLY = 2,
        TYPE_INFO_DEAD = 3,
        MAX_TYPE_INFOS = 4,
    };
    typedef Axon_Sense<Sniper2_Knowledge> PARENT;
    Sniper2_Sense_Vision(Sniper2_Knowledge_System *pxKnowledgeSystem);
    virtual ~Sniper2_Sense_Vision();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update(const float fTimeslice);
    virtual void PerFrameUpdate(const float fTimeslice); // vtable +0x1C
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void TargetingPrioritiesChanged(); // vtable +0x20
    float GetRange() const;
    const Asura_Hashed_List<Sniper2_Knowledge> *GetList() const;
    Asura_Hashed_List<Sniper2_Knowledge> *GetList();
    Sniper2_Knowledge *GetKnowledgeByID(unsigned int uKnowledgeID);
    bool DoesHaveMoreRecentKnowledgeOf(unsigned int uGuid, float fAge);
    void DestroyAllKnowledge();
    static const Asura_String &GetTypeString(unsigned int uType);
protected:
    virtual bool IsPointInFrustum(const Asura_Vector_3 &xPoint); // vtable +0x24
    /* 0x0020 */ float m_fRange;
    /* 0x0024 */ float m_fTanFovX;
    /* 0x0028 */ float m_fTanFovYUp;
    /* 0x002C */ float m_fTanFovYDown;
    /* 0x0030 */ float m_fRangeModifier;
    /* 0x0034 */ Asura_Hashed_List<Sniper2_Knowledge> m_xVisionList;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
