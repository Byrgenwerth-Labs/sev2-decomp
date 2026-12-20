#pragma once

#include "Core/Asura_HashedList.h"
#include "Knowledge/Axon_Sense.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_3;
struct Axon_Knowledge;
template <typename T> class Axon_Knowledge_System;

// pdbx: 0x3812, 72 bytes, vtable 0x01A24D74
class Axon_Sense_Vision : public Axon_Sense<Axon_Knowledge> {
public:
    Axon_Sense_Vision(Axon_Knowledge_System<Axon_Knowledge> *pxKnowledgeSystem);
    virtual ~Axon_Sense_Vision();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update(const float fTimeslice);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    float GetRange() const;
    const Asura_Hashed_List<Axon_Knowledge> *GetList() const;
    void DestroyAllKnowledge();
protected:
    virtual bool ShouldCullOnRange(const float fRange, const Asura_Vector_3 &xToEntity); // vtable +0x1C
    virtual bool ShouldCullOnFOV(const float fRange, const Asura_Vector_3 &xToEntity); // vtable +0x20
    virtual bool IsPointInFrustum(const Asura_Vector_3 &xPoint); // vtable +0x24
    /* 0x0020 */ float m_fRange;
    /* 0x0024 */ float m_fTanFovX;
    /* 0x0028 */ float m_fTanFovYUp;
    /* 0x002C */ float m_fTanFovYDown;
    /* 0x0030 */ float m_fRangeModifier;
    /* 0x0034 */ Asura_Hashed_List<Axon_Knowledge> m_xVisionList;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
