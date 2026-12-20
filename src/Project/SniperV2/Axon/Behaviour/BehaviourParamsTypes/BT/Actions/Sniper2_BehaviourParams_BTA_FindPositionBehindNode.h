#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Blackboard/Asura_Blackboard_System.h"

class Asura_Chunk_Stream;

// vtable: 0x019D1430
class Sniper2_BehaviourParams_BTA_FindPositionBehindNode : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_FindPositionBehindNode(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
































    // match: 0x014AE1E0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014AE230
    static const char *GetTypeNameStatic() { return "Find Position Behind Node"; }
    /* 0x0020 */ Axon_MetaValue m_xNodeGuid;
    /* 0x0040 */ Axon_MetaValue m_xDistance;
    /* 0x0060 */ Asura_Blackboard_Var_Ref m_xBlackboardVarPos;
private:
    void OnVarSelectionIndexChanged();
    static const unsigned int uCURRENT_CHUNK_VERSION = 6;
};
