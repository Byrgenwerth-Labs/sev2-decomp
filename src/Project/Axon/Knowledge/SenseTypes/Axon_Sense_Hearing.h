#pragma once

#include "Collections/Deprecated/Asura_List.h"
#include "Core/Axon_Sound_Registry.h"
#include "Knowledge/Axon_Sense.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
struct Axon_Knowledge;
template <typename T> class Axon_Knowledge_System;

// vtable: 0x01A249D8
class Axon_Sense_Hearing : public Axon_Sense<Axon_Knowledge> {
public:
    Axon_Sense_Hearing(Axon_Knowledge_System<Axon_Knowledge> *pxKnowledgeSystem);
    virtual ~Axon_Sense_Hearing();
    // match: 0x0188CF70
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint) {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update(const float fTimeslice);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    const Asura_List<Axon_Knowledge> *GetList() const;
    void DestroyAllKnowledge();
protected:
    virtual bool ShouldCullSound(const Axon_Sound_Registry::SoundEntry *pxEntry); // vtable +0x1C
    /* 0x0020 */ float m_fSensitivity;
    /* 0x0024 */ float m_fModifier;
    /* 0x0028 */ Asura_List<Axon_Knowledge> m_xSoundList;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
