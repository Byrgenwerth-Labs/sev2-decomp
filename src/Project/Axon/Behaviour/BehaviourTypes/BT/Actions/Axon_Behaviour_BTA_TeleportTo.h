#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Matrix_3x3;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_TeleportTo: out-of-line functions in Axon_Behaviour_BTA_TeleportTo.cpp (9)
// pdbx: 0x519A, 72 bytes, vtable 0x01A16148
class Axon_Behaviour_BTA_TeleportTo : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_TeleportTo(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    void Teleport(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    bool GetTeleportToPosition(Asura_Vector_3 &xPosition) const;
    bool GetTeleportToOrientation(Asura_Matrix_3x3 &xOrientation) const;
private:
    /* 0x003C */ Asura_Vector_3 m_xTeleportToPosition;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
