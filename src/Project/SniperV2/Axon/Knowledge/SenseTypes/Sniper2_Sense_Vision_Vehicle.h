#pragma once

#include "Knowledge/SenseTypes/Sniper2_Sense_Vision.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_Knowledge;
class Sniper2_Knowledge_System_Vehicle;
class Sniper2_ServerEntity_PhysicalObject;

// pdbx: 0x2369E, 144 bytes, vtable 0x019D541C
class Sniper2_Sense_Vision_Vehicle : public Sniper2_Sense_Vision {
public:
    enum VIEW_ANGLES {
        VIEW_ANGLE_HORIZONTAL = 0,
        VIEW_ANGLE_VERTICAL_DOWN = 1,
        VIEW_ANGLE_VERTICAL_UP = 2,
        VIEW_ANGLE_MAX_ANGLES = 3,
    };
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    typedef Sniper2_Sense_Vision PARENT;
    Sniper2_Sense_Vision_Vehicle(Sniper2_Knowledge_System_Vehicle *pxKnowledgeSystem);
    virtual ~Sniper2_Sense_Vision_Vehicle();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update(const float fTimeslice);
    virtual void TargetingPrioritiesChanged();
    virtual const Sniper2_Knowledge *GetVisionKnowledgeOfActor(const unsigned int uActorGuid) const; // vtable +0x28
    virtual void RenderDebugInfo();
    void AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge);
    bool IsPositioninBodyFOV(const Asura_Vector_3 &xTestPosition);
    unsigned int GetCupolaMarkerHash() const;
    bool ShouldCullOnLOS(const Sniper2_ServerEntity_PhysicalObject *pxThreatActor);
protected:
    Sniper2_Knowledge_System_Vehicle *GetVehicleKnowledgeSystem();
    virtual Sniper2_Knowledge *AddKnowledgeToList(const Sniper2_ServerEntity_PhysicalObject *pxThreatActor, const Asura_Vector_3 &xUsToThreatVec, const float fUsToThreatDist, Sniper2_Knowledge *pxKnowledge); // vtable +0x2C
    void DepricatedCurrentKnowledge(const float fTimeslice);
    void AddNewKnowledge(const Sniper2_ServerEntity_PhysicalObject *pxThreat);
    void AddNewActorKnowledge();
    void AddNewVehicleKnowledge();
    bool IsCorrectClassification(unsigned int uClassification);
    void InitaliseFOVCones();
    void SetFOVConesToBody();
    void SetFOVConesToTurret();
    void SetFOVConesToCupola();
    virtual bool ShouldCullOnFOV(const float fRange, const Asura_Vector_3 &xThreatPos); // vtable +0x30
private:
    /* 0x0048 */ Sniper2_Knowledge_System_Vehicle *m_pxKnowledgeSystem;
    /* 0x004C */ unsigned int m_uBodyViewPortMarkerHash;
    /* 0x0050 */ unsigned int m_uTurretViewPortMarkerHash;
    /* 0x0054 */ unsigned int m_uCupolaViewPortMarkerHash;
    /* 0x0058 */ float m_fBodyViewportRange;
    /* 0x005C */ float m_fTurretViewportRange;
    /* 0x0060 */ float m_fCupolaViewportRange;
    /* 0x0064 */ float m_fBodyVieportAngles[3];
    /* 0x0070 */ float m_fTurretVieportAngles[3];
    /* 0x007C */ float m_fCupolaVieportAngles[3];
    /* 0x0088 */ float m_fVisonCanSeeTimer;
    /* 0x008C */ float m_fKnowledgeLifetime;
public:
};

// match: 0x014C6AA0
inline unsigned int Sniper2_Sense_Vision_Vehicle::GetCupolaMarkerHash() const { return m_uCupolaViewPortMarkerHash; }
