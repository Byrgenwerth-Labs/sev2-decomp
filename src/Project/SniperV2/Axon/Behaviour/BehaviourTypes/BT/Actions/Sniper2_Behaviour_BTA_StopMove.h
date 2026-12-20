#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Axon_Brain;
class Axon_Project_Brain;

// pdbx: 0x170FC, 60 bytes, vtable 0x019CE2E8
class Sniper2_Behaviour_BTA_StopMove : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_StopMove(Axon_Brain &xBrain);
    virtual ~Sniper2_Behaviour_BTA_StopMove();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
protected:
    Axon_Project_Brain &GetProjectBrain() const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
