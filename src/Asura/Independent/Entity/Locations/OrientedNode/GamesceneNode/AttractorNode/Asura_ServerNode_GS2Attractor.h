#pragma once

#include "Blueprint/Asura_Blueprint_System.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Asura_ServerNode_GS2Node.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_ServerEntity_PhysicalObject;
class Asura_String;
class Axon_BehaviourParams;
class Axon_BehaviourTree;

// pdbx: 0x8DB6, 164 bytes
class Asura_ServerNode_GS2Attractor : virtual public Asura_ServerNode_GS2Node {
public:
    enum RangePreference {
        NONE = 0,
        CLOSEST = 1,
        FURTHEST = 2,
        NUM_RANGE_PREFERENCES = 3,
    };
    struct PhyObjAndRange;
    class CmpPhyObjAndRanges;
    class CmpPhyObjAndRangesReverse;
    struct PhyObjAndRange {
        /* 0x0000 */ const Asura_ServerEntity_PhysicalObject *m_pxPhyObj;
        /* 0x0004 */ float m_fRangeSq;
    };
    class CmpPhyObjAndRanges {
    public:
        bool operator()(const Asura_ServerNode_GS2Attractor::PhyObjAndRange &xLHS, const Asura_ServerNode_GS2Attractor::PhyObjAndRange &xRHS) const;
    };
    class CmpPhyObjAndRangesReverse {
    public:
        bool operator()(const Asura_ServerNode_GS2Attractor::PhyObjAndRange &xLHS, const Asura_ServerNode_GS2Attractor::PhyObjAndRange &xRHS) const;
    };
    typedef Asura_ServerNode_GS2Node PARENT;
    Asura_ServerNode_GS2Attractor(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerNode_GS2Attractor();
    virtual void OnEntityActivateMessage();
    virtual void OnEntityDeactivateMessage();
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    Axon_BehaviourTree *GetEnRouteBT() const;
    Axon_BehaviourParams *GetBespokeEnRouteBTParams() const;

    int GetAttractRangePreference() const;

    const Asura_Blueprint_Reference &GetSpecificBlueprintRef() const;
    void SetAttractedGuid(const unsigned int uAttractedGuid);
    unsigned int GetAttractedGuid() const;
    bool IsAttractingSomething() const;
    void StopAttractingMe(const unsigned int uAttractedGuid);
    static Asura_Entity *Create(const unsigned int uGuid);
    static Asura_Hashed_List<Asura_ServerNode_GS2Attractor> *GetList();
    static Asura_ServerNode_GS2Attractor *FindEntity(const unsigned int uGuid, const bool bIgnoreDestroyedEntities);
protected:
    virtual void SendAttractionPulse(); // vtable +0x00
    virtual void CancelAttraction(); // vtable +0x04
    virtual void SendAttractionPulseToEntity(const Asura_ServerEntity_PhysicalObject *const pxPhysicalObject) const; // vtable +0x08
private:
    void GetDefaultEnRouteBTName(Asura_String &xName);
public:
protected:
    /* 0x0008 */ unsigned int m_uGuidMask;
private:
    /* 0x000C */ float m_fPulseTimer;
    /* 0x0010 */ float m_fAttractRange;
    /* 0x0014 */ int m_iAttractRangePreference;
    /* 0x0018 */ int m_iAttractType;
    /* 0x001C */ unsigned int m_uSpecificGuid;
    /* 0x0020 */ Asura_Blueprint_Reference m_xSpecificBPRef;
    /* 0x0028 */ unsigned int m_uAttractedGuid;
    /* 0x002C */ unsigned int m_uEnRouteBTHashID;
    /* 0x0030 */ bool m_bUsingBespokeEnRouteBT;
public:
    // match: 0x0161B0D0
    float GetAttractRange() const { return m_fAttractRange; }
    // match: 0x0161B110
    int GetAttractType() const { return m_iAttractType; }
    unsigned int GetSpecificGuid() const { return m_uSpecificGuid; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static Asura_Hashed_List<Asura_ServerNode_GS2Attractor> s_xList;
};

// guess: Axon_Msg_GS2_Attractor_Node_Pulse: read by 2 modules; narrowest common header (6 readers)
// pdbx: 0x8E78, 4 bytes
struct Axon_Msg_GS2_Attractor_Node_Pulse {
    /* 0x0000 */ unsigned int m_uAttractorGuid;
};
