#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"

class Asura_Chunk_Stream;
class Axon_Brain;

// vtable: 0x019CE2E8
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
    // match: 0x01496F80
    Axon_Project_Brain &GetProjectBrain() const { return static_cast<Axon_Project_Brain &>(GetBrain()); }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
