#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"
#include "Core/Sniper2_TacticalNavigation.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Project_Brain;

// vtable: 0x019CBDA8
// pdbx: 0x17365, 92 bytes, vtable 0x019CBDA8
class Sniper2_Behaviour_BTA_CreateTacticalRoute : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_CreateTacticalRoute(Axon_Project_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void Deactivate();
    bool CalculateTacticalRoute();
    Axon_Project_Brain &GetProjectBrain();
private:
    /* 0x003C */ Axon_Project_Brain &m_xProjectBrain;
    /* 0x0040 */ Asura_Vector_3 m_xDestinationPos;
    /* 0x004C */ Asura_Vector_3 m_xStartPosition;
    /* 0x0058 */ RouteType m_eRouteType;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};




























// match: 0x01486B30
inline Axon_Project_Brain &Sniper2_Behaviour_BTA_CreateTacticalRoute::GetProjectBrain() { return m_xProjectBrain; }
