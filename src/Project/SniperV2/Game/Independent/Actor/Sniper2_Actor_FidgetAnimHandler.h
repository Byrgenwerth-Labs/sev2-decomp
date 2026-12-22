#pragma once

#include "Core/MetaElements/Asura_MetaTag_Query.h"

class Axon_GS2_AnimSequenceData_Handler;
class Sniper2_ClientEntity_Actor;
// vtable: 0x01A04FF8
class Sniper2_Actor_FidgetAnimHandler {
public:
    Sniper2_Actor_FidgetAnimHandler(Sniper2_ClientEntity_Actor &xOwner);
    virtual ~Sniper2_Actor_FidgetAnimHandler(); // vtable +0x00
    virtual void Update(); // vtable +0x04
    void PlayBespokeFidget(unsigned int uAnim);
    bool IsPlayingFidget() const;
    static void AddConsoleVariables();
    // match: 0x0174CCD0
    static float GetRestMinTimerOverride() { return s_fRestMinOverride; }
    // match: 0x0174CD10
    static float GetRestMaxTimerOverride() { return s_fRestMaxOverride; }
protected:
    /* 0x0004 */ Sniper2_ClientEntity_Actor &m_xOwner;
private:
    unsigned int GetFidgetAnimTemplateID();
    void CreateAnimSequenceHandler();
    void DestroyAnimSequenceHandler();
    /* 0x0008 */ Axon_GS2_AnimSequenceData_Handler *m_pxAnimSequenceHandler;
    /* 0x000C */ Asura_MetaTag_Query m_xLastContext;
    /* 0x0090 */ unsigned int m_uLastFrameFidgetAnimTemplate;
    /* 0x0094 */ float m_fFidgetTimer;
    /* 0x0098 */ float m_fIdleTimer;
    static float s_fRestMinOverride;
    static float s_fRestMaxOverride;
};
