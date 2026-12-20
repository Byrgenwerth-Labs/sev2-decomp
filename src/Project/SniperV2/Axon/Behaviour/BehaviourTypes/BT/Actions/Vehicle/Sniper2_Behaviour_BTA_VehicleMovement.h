#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Sniper2_Behaviour_Tank_Movement;
class Sniper2_Behaviour_Truck_Movement;
class Sniper2_Brain_Vehicle;

// pdbx: 0x16FE6, 72 bytes, vtable 0x019CF558
class Sniper2_Behaviour_BTA_VehicleMovement : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_VehicleMovement(Sniper2_Brain_Vehicle &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    Sniper2_Brain_Vehicle &GetVehicleBrain();
private:
    /* 0x003C */ Sniper2_Brain_Vehicle &m_xVehicleBrain;
    /* 0x0040 */ Sniper2_Behaviour_Tank_Movement *m_pxTankMovementChild;
    /* 0x0044 */ Sniper2_Behaviour_Truck_Movement *m_pxTruckMovementChild;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
