#pragma once

#include "Knowledge/Axon_Knowledge_System.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
struct Axon_Knowledge;
class Axon_Sense_Hearing;
class Axon_Sense_Touch;
class Axon_Sense_Vision;

// vtable: 0x01A24878
class Axon_Knowledge_System_Standard : public Axon_Knowledge_System<Axon_Knowledge> {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    Axon_Knowledge_System_Standard();
    virtual ~Axon_Knowledge_System_Standard();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Initialise();
    virtual void Update(const float fTimeslice);
    virtual void Shutdown();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void DestroyAllKnowledge(); // vtable +0x24

























    // match: 0x0188BDE0
    virtual Axon_Knowledge *GetBestKnowledge() const { return NULL; } // vtable +0x28
    virtual void RenderDebugInfo();
    const Axon_Sense_Vision *GetVisionSense() const;
    const Axon_Sense_Hearing *GetHearingSense() const;
    const Axon_Sense_Touch *GetTouchSense() const;
protected:
    virtual Axon_Sense_Vision *CreateVisionSense(); // vtable +0x2C
    virtual void DestroyVisionSense(Axon_Sense_Vision *&pxSense); // vtable +0x30
    virtual Axon_Sense_Hearing *CreateHearingSense(); // vtable +0x34
    virtual void DestroyHearingSense(Axon_Sense_Hearing *&pxSense); // vtable +0x38
    virtual Axon_Sense_Touch *CreateTouchSense(); // vtable +0x3C
    virtual void DestroyTouchSense(Axon_Sense_Touch *&pxSense); // vtable +0x40
    /* 0x0004 */ Axon_Sense_Vision *m_pxVision;
    /* 0x0008 */ Axon_Sense_Hearing *m_pxHearing;
    /* 0x000C */ Axon_Sense_Touch *m_pxTouch;
};
