#pragma once

#include "Knowledge/SenseTypes/Sniper2_Sense_Vision.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Vehicle.h"
#include "Knowledge/Sniper2_Knowledge_System.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_Brain_Vehicle;
class Sniper2_Knowledge;
class Sniper2_Sense_Hearing;
class Sniper2_Sense_Touch;
class Sniper2_ServerEntity_Vehicle;

// vtable: 0x019D4728
// pdbx: 0xD959, 124 bytes, vtable 0x019D4728
class Sniper2_Knowledge_System_Vehicle : public Sniper2_Knowledge_System {
public:
    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
    typedef Sniper2_Knowledge_System PARENT;
    Sniper2_Knowledge_System_Vehicle(Sniper2_Brain_Vehicle &xBrain);
    virtual ~Sniper2_Knowledge_System_Vehicle();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Initialise();
    virtual void Update(const float fTimeslice);
    virtual void Shutdown();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x014C39B0
    virtual Sniper2_Knowledge *GetBestMGKnowledge() const { return m_pxBestMGThreatKnowledge; } // vtable +0x4C
    // match: 0x014C39F0
    virtual Sniper2_Knowledge *GetBestTurretKnowledge() const { return m_pxBestTurretThreatKnowledge; } // vtable +0x50
    virtual Sniper2_Knowledge *GetBestTruckKnowledge() const; // vtable +0x54
    virtual void RenderDebugInfo();
    void UpdateBestTankKnowledge();
    void UpdateShootAtKnowledge();
    void UpdateBestMGKnowledgeOnly();
    void UpdateBestTurretKnowledgeOnly();
    void UpdateBestTruckKnowledge();
    Sniper2_Brain_Vehicle &GetBrain() const;
    void UpdatePositionAndDirection(Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection);
    Sniper2_ServerEntity_Vehicle *GetOwnerVehicle();
    bool IsMGThreatInBodyFOV();
    void AddNewKnowledge(Sniper2_Knowledge *pxKnowledge);
    Sniper2_Sense_Vision_Vehicle *GetVehicleVisionSense();
    void SetTargetChanged(bool bVal);
    bool GetTargetChanged() const;
protected:
    virtual Sniper2_Sense_Vision_Vehicle *CreateVisionSense();
    virtual Sniper2_Sense_Hearing *CreateHearingSense();
    virtual Sniper2_Sense_Touch *CreateTouchSense();
    /* 0x0054 */ Sniper2_Brain_Vehicle &m_xBrain;
    /* 0x0058 */ Sniper2_ServerEntity_Vehicle *m_pxOwnerVehicle;
private:
    /* 0x005C */ Sniper2_Knowledge *m_pxBestMGThreatKnowledge;
    /* 0x0060 */ Sniper2_Knowledge *m_pxBestTurretThreatKnowledge;
    /* 0x0064 */ Sniper2_Knowledge *m_pxBestTruckThreatKnowledge;
    /* 0x0068 */ Sniper2_Knowledge *m_pxTurretShootAtKnowledge;
    /* 0x006C */ Sniper2_Knowledge *m_pxMGBodyShootAtKnowledge;
    /* 0x0070 */ bool m_bTargetChanged;
    /* 0x0074 */ unsigned int m_uLastTargetGuid;
    /* 0x0078 */ bool m_bSentEventOnThreat;
    /* 0x0079 */ bool m_bTweenStoreExists;
    bool UpdateOwnerVehicle();
public:
};
// match: 0x014C3A30
inline Sniper2_Knowledge *Sniper2_Knowledge_System_Vehicle::GetBestTruckKnowledge() const { return m_pxBestTruckThreatKnowledge; }










// match: 0x014C4190
inline Sniper2_Brain_Vehicle &Sniper2_Knowledge_System_Vehicle::GetBrain() const { return m_xBrain; }


// match: 0x014C3E50
inline Sniper2_ServerEntity_Vehicle *Sniper2_Knowledge_System_Vehicle::GetOwnerVehicle() { return m_pxOwnerVehicle; }



// match: 0x0149FEE0
inline void Sniper2_Knowledge_System_Vehicle::SetTargetChanged(bool bVal) { m_bTargetChanged = bVal; }
// match: 0x014A0040
inline bool Sniper2_Knowledge_System_Vehicle::GetTargetChanged() const { return m_bTargetChanged; }
