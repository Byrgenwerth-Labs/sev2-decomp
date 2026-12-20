#pragma once

#include "AI/Asura_AI_Navigation.h"
#include "Core/Asura_HashedList.h"

class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
namespace Asura_Navigation { class NavigationFunctor; }
namespace Asura_Navigation { class NavigationFunctorParams; }
class Asura_Vector_3;
class Sniper2_ServerEntity_Actor;

// vtable: 0x01A0E238
// pdbx: 0xFEF3, 24 bytes, vtable 0x01A0E238
class Sniper2_AttractorWaypointData {
public:
    struct WaypointAndNodes {
        /* 0x0000 */ unsigned short m_usWPID;
        /* 0x0004 */ unsigned int m_uBlueprintHashID;
        // match: 0x017A4BD0
        unsigned int GetGuid() const { return m_usWPID; }
        // match: 0x017A51F0
        bool IsDestroyed() const { return false; }
    };
    Sniper2_AttractorWaypointData();
    // match: 0x017A2DC0
    virtual ~Sniper2_AttractorWaypointData() {} // vtable +0x00
    virtual void DestroyLookupData(); // vtable +0x04
    virtual Asura_Blueprint *GetBlueprintFromWPIndex(const unsigned short usWPIndex); // vtable +0x08
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x0C
private:
    /* 0x0004 */ Asura_Hashed_List<Sniper2_AttractorWaypointData::WaypointAndNodes> m_xAttractorWaypointList;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};

// vtable 0x01A0E250: relocation CRC differs (inherited Asura_AI_Navigation_System vtable slot)
// pdbx: 0xFF3F, 4 bytes, vtable 0x01A0E250
class Sniper2_Navigation_System : public Asura_AI_Navigation_System {
public:
    typedef Asura_AI_Navigation_System PARENT;
    Sniper2_Navigation_System();
    virtual ~Sniper2_Navigation_System();
    static Sniper2_Navigation_System *GetInstance();
    static Sniper2_AttractorWaypointData &GetAttractorWaypointData();
    static unsigned int GetProximityScore(const Sniper2_ServerEntity_Actor *pxActor, const unsigned int uWaypointId, const float fEvaluationRange, const float fScoreModifer);
    static unsigned int GetWaypointLOFToThreatScore(const Sniper2_ServerEntity_Actor *pxActor, const unsigned int uWaypointID, const unsigned int uScoreIfInLOF);
    static unsigned int GetWaypointIsNotBeyondActorScore(const Sniper2_ServerEntity_Actor *pxActor1, const Sniper2_ServerEntity_Actor *pxActor2, const unsigned int uWaypointID, const unsigned int uScore);
    static unsigned int GetPreferredFightingRangeScore(const Sniper2_ServerEntity_Actor *pxActor, const unsigned int uWaypointID, const float fMinRange, float fMaxRange, const unsigned int uScore);
    static unsigned int GetWaypointLOFToPositionScore(const Asura_Vector_3 &xPosition, const unsigned int uWaypointID, const unsigned int uScoreIfInLOF);
    static unsigned int GetExposureScore(const unsigned int uWaypointID, const float fThreshold, const unsigned int uScore);
    static unsigned int GetPreferredRangeScore(const Asura_Vector_3 &xPosition, const unsigned int uWaypointID, const float fMinRange, float fMaxRange, const unsigned int uScore);
    static unsigned int GetProvidesCoverFromScore(const unsigned int uTargetWPID, const unsigned int uWaypointID, const unsigned int uScore);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNavigationFunctorParams(const int iType);
protected:
    virtual unsigned int DetermineLargestNavigationFunctorSize();
    virtual Asura_Navigation::NavigationFunctor *CreateNavigationFunctorHere(const int iType, void *pMemory);
    virtual void ThisRenderWaypoints(const unsigned int uColour, const unsigned int uNumSegments, const unsigned int uNumSlices);
    static bool CreateWaypointTreeCallback(unsigned int, Asura_Bounding_Box *, Asura_Vector_3 *);
    static Sniper2_AttractorWaypointData s_xAttractorWaypointData;
};









// match: 0x0146A4A0
inline Sniper2_AttractorWaypointData &Sniper2_Navigation_System::GetAttractorWaypointData() { return Sniper2_Navigation_System::s_xAttractorWaypointData; }
