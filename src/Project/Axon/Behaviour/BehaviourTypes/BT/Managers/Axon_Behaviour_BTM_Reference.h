#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// pdbx: 0x24602, 68 bytes, vtable 0x01A1C1E0
class Axon_Behaviour_BTM_Reference : public Axon_Behaviour_BTM_Base {
public:
    typedef Axon_Behaviour_BTM_Base PARENT;
    Axon_Behaviour_BTM_Reference(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual Axon_Behaviour::CanRunResult CanRun();
    bool DestroyReferencedTree();
protected:
    virtual bool Activate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    virtual unsigned int GetDebugTextColour() const;
private:
    bool CreateReferencedTree();
    /* 0x0040 */ unsigned int m_uCurrentBTHashID;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};


























// match: 0x01854F40
inline unsigned int Axon_Behaviour_BTM_Reference::GetDebugTextColour() const { return 0xFF808080; }
