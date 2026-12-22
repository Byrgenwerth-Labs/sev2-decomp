#pragma once

#include "Knowledge/Axon_Knowledge_System.h"
#include "Knowledge/Sniper2_Knowledge_Settings.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Axon_Brain;
class Sniper2_Knowledge;
class Sniper2_Sense_Hearing;
class Sniper2_Sense_Touch;
class Sniper2_Sense_Vision;

// vtable: 0x019D42A8
class Sniper2_Knowledge_System : public Axon_Knowledge_System<Sniper2_Knowledge> {
    friend class Sniper2_Knowledge_Settings;
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    class TargetPriority {
    public:
        TargetPriority();
        /* 0x0000 */ int m_iTargetingPriority;
        /* 0x0004 */ int m_iTargetType;
        /* 0x0008 */ unsigned int m_uTargetAllegiance;
        /* 0x000C */ unsigned int m_uSpecificTargetGuid;
    };
    typedef Axon_Knowledge_System<Sniper2_Knowledge> PARENT;
    Sniper2_Knowledge_System(Axon_Brain &xBrain);
    virtual ~Sniper2_Knowledge_System();








































    // match: 0x014BDDC0
    virtual bool Verify() { return true; } // vtable +0x24
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Initialise();
    virtual void Update(const float fTimeslice);
    virtual void PerFrameUpdate(const float fTimeslice); // vtable +0x28
    virtual void Shutdown();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x014BDE00
    virtual Sniper2_Knowledge *GetBestKnowledge() const { return NULL; } // vtable +0x2C
    virtual void RenderDebugInfo();
    virtual void RenderKnowledge(); // vtable +0x30


    // match: 0x015E2990
    const Sniper2_Sense_Vision *GetVisionSense() const { return m_pxVision; }
    const Sniper2_Sense_Hearing *GetHearingSense() const;
    const Sniper2_Sense_Touch *GetTouchSense() const;
    const Sniper2_Knowledge_Settings &GetSettings() const;
    // match: 0x014C0B10
    Axon_Brain &GetBrain() const { return m_xBrain; }
    Sniper2_Knowledge *GetKnowledgeByID(unsigned int uKnowledgeID);
    // match: 0x01544BA0
    const Sniper2_Knowledge_System::TargetPriority &GetTargetPriority() const { return m_xTargetingData; }
    bool ShouldIgnoreKnowledge(const Sniper2_Knowledge *pxKnowledge) const;
    bool ShouldIgnoreTarget(unsigned int uSourceGuid) const;
    bool IsPriorityTarget(unsigned int uSourceGuid) const;
protected:
    virtual Sniper2_Sense_Vision *CreateVisionSense(); // vtable +0x34
    virtual void DestroyVisionSense(Sniper2_Sense_Vision *&pxSense); // vtable +0x38
    virtual Sniper2_Sense_Hearing *CreateHearingSense(); // vtable +0x3C
    virtual void DestroyHearingSense(Sniper2_Sense_Hearing *&pxSense); // vtable +0x40
    virtual Sniper2_Sense_Touch *CreateTouchSense(); // vtable +0x44
    virtual void DestroyTouchSense(Sniper2_Sense_Touch *&pxSense); // vtable +0x48
    /* 0x0004 */ Axon_Brain &m_xBrain;
    /* 0x0008 */ Sniper2_Knowledge_Settings m_xSettings;
    /* 0x0038 */ Sniper2_Sense_Vision *m_pxVision;
    /* 0x003C */ Sniper2_Sense_Hearing *m_pxHearing;
    /* 0x0040 */ Sniper2_Sense_Touch *m_pxTouch;
    /* 0x0044 */ Sniper2_Knowledge_System::TargetPriority m_xTargetingData;
public:
};
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Sniper2_Knowledge_System::TargetPriority &xValue);
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Sniper2_Knowledge_System::TargetPriority &xValue);

// match: 0x0145A490
inline const Sniper2_Knowledge_Settings &Sniper2_Knowledge_System::GetSettings() const { return m_xSettings; }
