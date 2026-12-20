#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_PlayMove.h"

class Asura_Chunk_Stream;
class Axon_Brain;
class Axon_Project_Brain;

// pdbx: 0x17270, 72 bytes, vtable 0x019CD340
class Sniper2_Behaviour_BTA_PlayMove : public Axon_Behaviour_BTA_PlayMove {
public:
    typedef Axon_Behaviour_BTA_PlayMove PARENT;
    Sniper2_Behaviour_BTA_PlayMove(Axon_Brain &xBrain);
    virtual ~Sniper2_Behaviour_BTA_PlayMove();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Deactivate();
protected:
    Axon_Project_Brain &GetProjectBrain() const;
    virtual bool UpdateMessageData();
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
