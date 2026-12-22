#pragma once

#include "Collections/Asura_Collection_BitSet.h"
#include "Collections/Deprecated/Asura_LinkList.h"

struct Asura_AI_NavConnection;
class Asura_AI_NavVertex;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
template <typename T> class Asura_Collection_LinkedList;
class Asura_Matrix_3x3;
class Asura_ResizingMempool;
namespace Asura_Navigation { class NavigationFunctorParams; struct PathPoint; }
class Asura_Vector_3;
class Axon_Behaviour;
// guess: that this header defines the two enums: the units that use them read it, and one of them (Axon_Behaviour_BTA_Wander) does not read Asura_Nav_Types_NFParams.h
namespace Asura_Navigation {
enum Axon_NavFunctor_Types {
    AXON_SEARCHFUNCTOR_BASE = 0,
    AXON_SEARCHFUNCTOR_ASTAR_BASE = 1,
    AXON_SEARCHFUNCTOR_PATHFIND_FROMTO = 10,
    AXON_SEARCHFUNCTOR_PATHFIND_FROMTO_COMBINED = 11,
    AXON_SEARCHFUNCTOR_PATHFIND_FROMTO_WITHRANGE = 12,
    AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM = 50,
    AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM_COMBINED = 51,
    AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM_INDIRECTION = 52,
    AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM_INRANGE = 53,
    AXON_SEARCHFUNCTOR_BREADTHFIRST = 100,
    AXON_SEARCHFUNCTOR_INDIRECTION = 101,
    AXON_SEARCHFUNCTOR_INDIRECTION_TOIDEAL = 102,
    AXON_REFINEFUNCTOR_BASE = 500,
    AXON_REFINEFUNCTOR_SMOOTH = 510,
    AXON_REFINEFUNCTOR_STRIPANDSMOOTH = 511,
    AXON_SEARCHFUNCTOR_FIRSTPROJECTSPECIFIC = 1000,
};
enum Axon_NavFunctorParams_Types {
    AXON_NAVFUNCTORPARAMS_NONE = 0,
    AXON_NAVFUNCTORPARAMS_FROMTOCOMBINED = 10,
    AXON_NAVFUNCTORPARAMS_FROMTOWITHRANGE = 11,
    AXON_NAVFUNCTORPARAMS_AWAYFROM = 50,
    AXON_NAVFUNCTORPARAMS_AWAYFROMCOMBINED = 51,
    AXON_NAVFUNCTORPARAMS_AWAYFROMINDIR = 52,
    AXON_NAVFUNCTORPARAMS_AWAYFROMINRANGE = 53,
    AXON_NAVFUNCTORPARAMS_BREADTHFIRST = 100,
    AXON_NAVFUNCTORPARAMS_BREADTHFIRSTINDIR = 101,
    AXON_NAVFUNCTORPARAMS_BREADTHFIRSTINDIRTOIDEAL = 102,
    AXON_NAVFUNCTORPARAMS_FIRSTPROJECTSPECIFIC = 1000,
};
// vtable: 0x0191BCD0
class TestParams {
public:
    TestParams();
    TestParams(const Asura_Navigation::TestParams &xRHS);
    // match: 0x00B5A0A0
    virtual ~TestParams() {} // vtable +0x00
    Asura_Navigation::TestParams &operator=(const Asura_Navigation::TestParams &xRHS);
    virtual bool IsValidWaypoint(const Asura_AI_NavVertex &xWP) const; // vtable +0x04
    virtual bool IsValidLink(const Asura_AI_NavConnection &xLink) const; // vtable +0x08
    // match: 0x00B42DE0
    const Asura_Bounding_Box &GetNearestWaypointTestBB() const { return m_xNearestWaypointTestBB; }



    // match: 0x00B59F90
    virtual Asura_Navigation::TestParams *Clone() const { return new TestParams(*this); } // vtable +0x0C
    /* 0x0004 */ unsigned int m_uPathfinderFlags;
    /* 0x0008 */ float m_fActorRadius;
    /* 0x000C */ float m_fActorHeight;
    /* 0x0010 */ bool m_bRejectIsolatedWPs;
    /* 0x0011 */ bool m_bRejectNonalignedWPs;
    /* 0x0012 */ bool m_bAllowLinearSearch;
    /* 0x0014 */ Asura_Vector_3 m_xNormal;
    /* 0x0020 */ unsigned short m_usZone;
    /* 0x0024 */ Asura_Bounding_Box m_xNearestWaypointTestBB;
};
}

namespace Asura_Navigation {
// vtable: 0x0191BD38
class APParams {
public:
    APParams();
    APParams(const Asura_Navigation::APParams &xRHS);
    // match: 0x00B5A740
    virtual ~APParams() {} // vtable +0x00
    Asura_Navigation::APParams &operator=(const Asura_Navigation::APParams &xRHS);





    // match: 0x00B5A630
    virtual Asura_Navigation::APParams *Clone() const { return new APParams(*this); } // vtable +0x04
    /* 0x0004 */ bool m_bSphericalTestOnly;
    /* 0x0008 */ float m_fMaxCoplanarOffset;
    /* 0x000C */ float m_fMaxPerpendicularOffset;
    /* 0x0010 */ bool m_bUseNormal;
    /* 0x0014 */ Asura_Vector_3 m_xNormal;
};
}

namespace Asura_Navigation {
// addr: 0x01A3D8EC
extern const TestParams s_xDefaultTestParams;
// addr: 0x01A3D928
extern const APParams s_xDefaultAPParams;
// addr: 0x01A3D8C4
extern Asura_ResizingMempool *s_pxPathPointsMempool;
}

// guess: Asura_Navigation::AStarData: out-of-line functions in Asura_Nav_Types.cpp (13)
namespace Asura_Navigation {
// pdbx: 0x2E13, 36 bytes
struct AStarData {
    struct AStarNode;
    struct OpenListElement;
    struct AStarNode {
        /* 0x0000 */ float m_fCostToHere;
        /* 0x0004 */ float m_fCostToGoal;
        /* 0x0008 */ unsigned int m_uWPIndex;
        /* 0x000C */ unsigned int m_uHeapIndex;
        /* 0x0010 */ Asura_Navigation::AStarData::AStarNode *m_pxParent;
    };
    struct OpenListElement {
        /* 0x0000 */ unsigned int m_uTotalCost;
        /* 0x0004 */ unsigned int m_uWPIndex;
    };
    static void ShutdownAStarStorage();
    static Asura_Navigation::AStarData *AllocateAStarData(const unsigned int uNumWPs);
    static void DeallocateAStarData(Asura_Navigation::AStarData *pxASD);
    AStarData();
    AStarData(const Asura_Navigation::AStarData &xRHS);
    ~AStarData();
    unsigned int GetCapacity() const;
    void AddNodeToOpenList(Asura_Navigation::AStarData::AStarNode *pxNode);
    void ReSortNodeOnOpenList(Asura_Navigation::AStarData::AStarNode *pxNode);
    Asura_Navigation::AStarData::AStarNode *GetOpenListNode();
    Asura_Navigation::AStarData &operator=(const Asura_Navigation::AStarData &xRHS);
    /* 0x0000 */ Asura_Navigation::AStarData::AStarNode *m_pxNodeList;
    /* 0x0004 */ Asura_Collection_Dynamic_BitSet m_xTouchedBitSet;
    static const unsigned int uINVALID_HEAP_INDEX = 0;
    /* 0x0014 */ Asura_Navigation::AStarData::OpenListElement *m_pxOpenList;
    /* 0x0018 */ unsigned int m_uNumOpenListEntries;
private:
    bool Initialise(const unsigned int uNumNodes);
    void BeginSearch(const unsigned int uNumNodes);
    void EndSearch();
    /* 0x001C */ unsigned int m_uArraySize;
    /* 0x0020 */ bool m_bInUse;
    static Asura_LinkList<Asura_Navigation::AStarData> s_xAStarDataList;
};
}

namespace Asura_Navigation {
// vtable: 0x0191A3A0
class NavigationFunctor {
public:
    enum Status {
        STATUS_IN_ERROR = 0,
        STATUS_OK = 1,
        STATUS_WORKING = 2,
    };
    class RunningSearchData {
    public:
        RunningSearchData();
        /* 0x0000 */ unsigned int m_uCurrentWPID;
        /* 0x0004 */ const Asura_AI_NavVertex *m_pxCurrentWP;
        /* 0x0008 */ const Asura_AI_NavConnection *m_pxLink;
        /* 0x000C */ unsigned int m_uNextWPID;
        /* 0x0010 */ const Asura_AI_NavVertex *m_pxNextWP;
        /* 0x0014 */ const Asura_Navigation::AStarData::AStarNode *m_pxCurrentAStarNode;
    };
    // match: 0x00B5C3F0
    NavigationFunctor() : m_eStatus(STATUS_OK), m_pxTestParams(s_xDefaultTestParams.Clone()), m_pxAPParams(s_xDefaultAPParams.Clone()) {}
    // match: 0x00B46BD0
    virtual ~NavigationFunctor() { delete m_pxTestParams; delete m_pxAPParams; } // vtable +0x00





















































































    // match: 0x014819F0
    void SetTestParams(const Asura_Navigation::TestParams &xParams) {
        delete m_pxTestParams;
        m_pxTestParams = xParams.Clone();
    }
    // match: 0x01481AC0
    void SetAPParams(const Asura_Navigation::APParams &xParams) {
        delete m_pxAPParams;
        m_pxAPParams = xParams.Clone();
    }
    // match: 0x00B5D640
    const Asura_Navigation::TestParams &GetTestParams() const {
        ASURA_ASSERT(m_pxTestParams, "GetTestParams - this should never be NULL");
        return *m_pxTestParams;
    }
    const Asura_Navigation::APParams &GetAPParams() const;
    // match: 0x00B5C6E0
    Asura_Navigation::NavigationFunctor::Status GetStatus() const { return m_eStatus; }
    // match: 0x00B46CF0
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const { return false; } // vtable +0x04
    Asura_Navigation::NavigationFunctorParams *GetNFParams();
    // match: 0x00B469F0
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams) {} // vtable +0x08
protected:
    // match: 0x00B46D30
    virtual bool VerifyInputData() { return m_pxTestParams && m_pxAPParams; } // vtable +0x0C
    // match: 0x00B46A30
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams() { return NULL; } // vtable +0x10
    // match: 0x00B46A70
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams) {} // vtable +0x14
    // match: 0x00B5CA30
    void SetStatus(Asura_Navigation::NavigationFunctor::Status eStatus) { m_eStatus = eStatus; }
private:
    /* 0x0004 */ Asura_Navigation::NavigationFunctor::Status m_eStatus;
    /* 0x0008 */ Asura_Navigation::TestParams *m_pxTestParams;
    /* 0x000C */ Asura_Navigation::APParams *m_pxAPParams;
};
}
namespace Asura_Navigation {
// vtable: 0x0191BF74
class SearchFunctor : public Asura_Navigation::NavigationFunctor {
public:
    // match: 0x00B5C370
    SearchFunctor() : m_pxWPs(NULL), m_uNumWPs(0u) {}
    // match: 0x00B5C4F0
    virtual ~SearchFunctor() {}
    virtual Asura_Navigation::NavigationFunctor::Status Search() = 0; // vtable +0x18
    virtual Asura_Navigation::NavigationFunctor::Status BeginIterativeSearch() = 0; // vtable +0x1C
    virtual Asura_Navigation::NavigationFunctor::Status IterateSearch(unsigned int) = 0; // vtable +0x20
    virtual Asura_Navigation::NavigationFunctor::Status StopSearch() = 0; // vtable +0x24
    virtual bool IsSearchInvalidated(const Asura_Collection_LinkedList<unsigned int> &) const = 0; // vtable +0x28
    void SetInputBuffer(const Asura_AI_NavVertex *, unsigned int);
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
protected:
    virtual bool VerifyInputData();
    // match: 0x00B5CA80
    void GetInputBuffer(const Asura_AI_NavVertex *&pxWPs, unsigned int &uNumWPs) const
    {
        pxWPs = m_pxWPs;
        uNumWPs = m_uNumWPs;
    }
private:
    /* 0x0010 */ const Asura_AI_NavVertex *m_pxWPs;
    /* 0x0014 */ unsigned int m_uNumWPs;
public:
    typedef Asura_Navigation::NavigationFunctor PARENT;
};
}
namespace Asura_Navigation {
// vtable: 0x0191BF20
class AStarFunctor : public Asura_Navigation::SearchFunctor {
public:
    AStarFunctor();
    virtual ~AStarFunctor();
    virtual Asura_Navigation::NavigationFunctor::Status Search();
    virtual Asura_Navigation::NavigationFunctor::Status BeginIterativeSearch();
    virtual Asura_Navigation::NavigationFunctor::Status IterateSearch(unsigned int uNumIterations);
    virtual Asura_Navigation::NavigationFunctor::Status StopSearch();
    virtual bool IsSearchInvalidated(const Asura_Collection_LinkedList<unsigned int> &xChangedWPIDs) const;
    // match: 0x00B5E4B0
    void SetStartWPID(const unsigned int uStartWPID) { m_uStartWPID = uStartWPID; }
    // match: 0x0180C780
    void SetOutputBuffer(Asura_LinkList<Asura_Navigation::PathPoint> &xPath) { m_pxPath = &xPath; }
    // match: 0x0180C7D0
    unsigned int GetConnectionGeneration() const { return m_uConnectionGeneration; }
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
protected:
    virtual bool VerifyInputData();
    virtual float EstimateCostToGoal(const Asura_Navigation::NavigationFunctor::RunningSearchData &) = 0; // vtable +0x2C
    virtual bool ShouldIgnoreLink(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData); // vtable +0x30
    virtual float CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &) = 0; // vtable +0x34
    virtual bool GoalAchieved(const Asura_Navigation::NavigationFunctor::RunningSearchData &) = 0; // vtable +0x38
    virtual bool PostSearchProcessing(); // vtable +0x3C
    bool SetLinkIndices();
    bool AddStartPosition();
    // match: 0x00B5CAE0
    unsigned int GetStartWPID() const { return m_uStartWPID; }
    virtual const Asura_Vector_3 &GetStartPosition() const = 0; // vtable +0x40
    // match: 0x00B5DD60
    unsigned int GetPathfinderFlags() const { return GetTestParams().m_uPathfinderFlags; }
    Asura_Navigation::AStarData &GetAStarData();
    // match: 0x00B5E340
    Asura_LinkList<Asura_Navigation::PathPoint> *GetPath() const { return m_pxPath; }
private:
    bool AllocateAStarData(const unsigned int);
    void DeallocateAStarData();
    /* 0x0018 */ unsigned int m_uStartWPID;
    /* 0x001C */ Asura_LinkList<Asura_Navigation::PathPoint> *m_pxPath;
    /* 0x0020 */ Asura_Navigation::AStarData *m_pxAStarData;
    /* 0x0024 */ unsigned int m_uConnectionGeneration;
public:
    typedef Asura_Navigation::SearchFunctor PARENT;
};
}
namespace Asura_Navigation {
// vtable: 0x0191C068
class FromToPathFindFunctor : public Asura_Navigation::AStarFunctor {
public:
    FromToPathFindFunctor();
    virtual ~FromToPathFindFunctor();
    bool SetFromToPos(const Asura_Vector_3 &xFrom, const Asura_Vector_3 &xTo);
    void SetFromToWPIDs(const unsigned int uFromWPID, const unsigned int uToWPID);
    void SetFromToPosAndWPID(const Asura_Vector_3 &xFrom, const unsigned int uFromWPID, const Asura_Vector_3 &xTo, const unsigned int uToWPID);
    // match: 0x00B5DB30
    virtual const Asura_Vector_3 &GetStartPosition() const { return m_xFromPos; }
    // match: 0x00B5DB70
    virtual const Asura_Vector_3 &GetDestinationPosition() const { return m_xToPos; } // vtable +0x44
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
protected:
    virtual bool VerifyInputData();
    virtual float EstimateCostToGoal(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual float CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual bool GoalAchieved(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual bool PostSearchProcessing();
    bool AddDestinationPosition();
    unsigned int GetFromWPID() const;
    unsigned int GetToWPID() const;
    /* 0x0028 */ Asura_Vector_3 m_xFromPos;
    /* 0x0034 */ Asura_Vector_3 m_xToPos;
private:
    /* 0x0040 */ unsigned int m_uToWPID;
public:
    typedef Asura_Navigation::AStarFunctor PARENT;
};
}
namespace Asura_Navigation {
// vtable: 0x0191C2B8
class FromToWithRangePathFindFunctor : public Asura_Navigation::FromToPathFindFunctor {
public:
    FromToWithRangePathFindFunctor();
    virtual ~FromToWithRangePathFindFunctor();
    // match: 0x01818C80
    void SetBasePos(const Asura_Vector_3 &xBasePos) { m_xBasePos = xBasePos; }
    // match: 0x01818CE0
    void SetIdealRange(const float fIdealRange) { m_fIdealRangeSq = fIdealRange * fIdealRange; }
    void SetSmallerThenRangeMultiplier(const float);
    void SetLargerThenRangeMultiplier(const float);
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VerifyInputData();
    virtual float CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
    const Asura_Vector_3 &GetBasePos() const;
    float GetIdealRangeSq() const;
private:
    /* 0x0044 */ Asura_Vector_3 m_xBasePos;
    /* 0x0050 */ float m_fIdealRangeSq;
    /* 0x0054 */ float m_fSmallerThanRangeMultiplier;
    /* 0x0058 */ float m_fLargerThanRangeMultiplier;
public:
    typedef Asura_Navigation::FromToPathFindFunctor PARENT;
};
}
namespace Asura_Navigation {
// vtable: 0x0191C310
class AwayFromPathFindFunctor : public Asura_Navigation::AStarFunctor {
public:
    AwayFromPathFindFunctor();
    virtual ~AwayFromPathFindFunctor();
    void SetAvoidPosAndDistance(const Asura_Vector_3 &xOrigin, const float fDistance);
    bool SetFromPos(const Asura_Vector_3 &xFrom);
    void SetFromWPID(const unsigned int uFromWPID);
    void SetFromPosAndWPID(const Asura_Vector_3 &xFrom, const unsigned int uFromWPID);
    unsigned int GetFromWPID() const;
    // match: 0x00B61A70
    const Asura_Vector_3 &GetAvoidPos() const { return m_xAvoidPos; }
    float GetDist() const;
    float GetDistSq() const;
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VerifyInputData();
    virtual float EstimateCostToGoal(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual float CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual bool GoalAchieved(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
    // match: 0x00B5FE90
    virtual const Asura_Vector_3 &GetStartPosition() const { return m_xFromPos; }
private:
    /* 0x0028 */ Asura_Vector_3 m_xFromPos;
    /* 0x0034 */ Asura_Vector_3 m_xAvoidPos;
    /* 0x0040 */ float m_fDist;
    /* 0x0044 */ float m_fDistSq;
public:
    typedef Asura_Navigation::AStarFunctor PARENT;
};
}

namespace Asura_Navigation {
// vtable: 0x0191C3E8
class AwayFromInDirPathFindFunctor : public Asura_Navigation::AwayFromPathFindFunctor {
public:
    AwayFromInDirPathFindFunctor();
    void SetDirection(const Asura_Vector_3 &);
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VerifyInputData();
    // match: 0x00B61490
    virtual float EstimateCostToGoal(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData) { return 0.0f; }
    virtual float CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
    const Asura_Vector_3 &GetDirection() const;
    /* 0x0048 */ Asura_Vector_3 m_xDirection;
public:
    typedef Asura_Navigation::AwayFromPathFindFunctor PARENT;
};
}

namespace Asura_Navigation {
// vtable: 0x0191C480
class AwayFromInRangePathFindFunctor : public Asura_Navigation::AwayFromPathFindFunctor {
public:
    AwayFromInRangePathFindFunctor();
    virtual ~AwayFromInRangePathFindFunctor();
    // match: 0x01827B40
    void SetMaxDistanceFromCenter(const float fDistance) { m_fMaxDistanceFromCenterSQ = fDistance * fDistance; }
    // match: 0x01827B90
    void SetCentralPosition(const Asura_Vector_3 &xPosition) { m_xCentralPosition = xPosition; }
    const Asura_Vector_3 &GetCentralPosition() const;
    float GetMaxDistanceFromCenterSQ() const;
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VerifyInputData();
    virtual bool ShouldIgnoreLink(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual bool GoalAchieved(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
private:
    /* 0x0048 */ float m_fMaxDistanceFromCenterSQ;
    /* 0x004C */ Asura_Vector_3 m_xCentralPosition;
public:
    typedef Asura_Navigation::AwayFromPathFindFunctor PARENT;
};

// vtable: 0x0191C4F0
class BreadthFirstFunctor : public Asura_Navigation::SearchFunctor {
public:
    BreadthFirstFunctor();
    virtual Asura_Navigation::NavigationFunctor::Status Search();
    virtual Asura_Navigation::NavigationFunctor::Status BeginIterativeSearch();
    virtual Asura_Navigation::NavigationFunctor::Status IterateSearch(unsigned int uNumIterations);
    virtual Asura_Navigation::NavigationFunctor::Status StopSearch();
    virtual bool IsSearchInvalidated(const Asura_Collection_LinkedList<unsigned int> &xChangedWPIDs) const;
    bool SetStartPosition(const Asura_Vector_3 &xPos);
    // match: 0x0179F060
    void SetStartWPID(const unsigned int uWPID) { m_uStartWPID = uWPID; }
    // match: 0x0179F0B0
    void SetRange(const float fRange) { m_fRange = fRange; }
    unsigned int GetConnectionGeneration() const;
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VerifyInputData();
    // match: 0x00B624D0
    virtual bool ShouldIgnoreLink(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData) { return false; } // vtable +0x2C
    // match: 0x00B62510
    virtual bool VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData) { return false; } // vtable +0x30
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
    // match: 0x017A15F0
    unsigned int GetStartWPID() const { return m_uStartWPID; }
    float GetRange() const;
private:
    void AddWIPDToOpenList(const unsigned int uWPID);
    unsigned int GetOpenListWPID();
    /* 0x0018 */ unsigned int m_uStartWPID;
    /* 0x001C */ float m_fRange;
    /* 0x0020 */ unsigned int m_uCurrentWPID;
    /* 0x0024 */ Asura_Navigation::AStarData *m_pxAStarData;
    /* 0x0028 */ unsigned int m_uOpenListFront;
    /* 0x002C */ unsigned int m_uOpenListBack;
    /* 0x0030 */ unsigned int m_uConnectionGeneration;
public:
    typedef Asura_Navigation::SearchFunctor PARENT;
};


// vtable: 0x0191C530
class InDirectionFunctor : public Asura_Navigation::SearchFunctor {
public:
    InDirectionFunctor();
    virtual Asura_Navigation::NavigationFunctor::Status Search();
    virtual Asura_Navigation::NavigationFunctor::Status BeginIterativeSearch();
    virtual Asura_Navigation::NavigationFunctor::Status IterateSearch(unsigned int uNumIterations);
    virtual Asura_Navigation::NavigationFunctor::Status StopSearch();
    virtual bool IsSearchInvalidated(const Asura_Collection_LinkedList<unsigned int> &xChangedWPIDs) const;
    bool SetStartPosition(const Asura_Vector_3 &xPos);
    void SetStartWPID(const unsigned int uWPID);
    // match: 0x01818D30
    void SetRange(const float fRange) { m_fRangeSq = fRange * fRange; }
    // match: 0x01818D80
    void SetDirection(const Asura_Vector_3 &xDirection) { m_xDirection = xDirection; }
    unsigned int GetConnectionGeneration() const;
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VerifyInputData();
    virtual bool ShouldIgnoreLink(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData); // vtable +0x2C
    virtual float CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData); // vtable +0x30
    // match: 0x00B63320
    virtual bool VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData) { return false; } // vtable +0x34
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
    unsigned int GetStartWPID() const;
    // match: 0x00B64830
    const Asura_Vector_3 &GetStartPosition() const { return m_xStartPosition; }
    const Asura_Vector_3 &GetDirection() const;
    float GetRange() const;
private:
    /* 0x0018 */ unsigned int m_uStartWPID;
    /* 0x001C */ Asura_Vector_3 m_xStartPosition;
    /* 0x0028 */ float m_fRangeSq;
    /* 0x002C */ Asura_Vector_3 m_xDirection;
    /* 0x0038 */ unsigned int m_uCurrentWPID;
    /* 0x003C */ Asura_Navigation::AStarData *m_pxAStarData;
    /* 0x0040 */ unsigned int m_uOpenListFront;
    /* 0x0044 */ unsigned int m_uOpenListBack;
    /* 0x0048 */ unsigned int m_uConnectionGeneration;
public:
    typedef Asura_Navigation::SearchFunctor PARENT;
};
}

namespace Asura_Navigation {
// vtable: 0x0191C59C
class InDirectionToIdealFunctor : public Asura_Navigation::InDirectionFunctor {
public:
    InDirectionToIdealFunctor();
    // match: 0x01818DE0
    void SetIdealDistance(const float fIdealDistance) { m_fIdealDistanceSq = fIdealDistance * fIdealDistance; }
    // match: 0x01818E30
    unsigned int GetBestWPID() const { return m_uBestWPID; }
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VerifyInputData();
    virtual bool VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
private:
    /* 0x004C */ float m_fIdealDistanceSq;
    /* 0x0050 */ unsigned int m_uBestWPID;
public:
    typedef Asura_Navigation::InDirectionFunctor PARENT;
};
}

namespace Asura_Navigation {
// vtable: 0x0191C5E0
class PathRefineFunctor : public Asura_Navigation::NavigationFunctor {
public:
    PathRefineFunctor();
    virtual Asura_Navigation::NavigationFunctor::Status Refine(); // vtable +0x18
    virtual Asura_Navigation::NavigationFunctor::Status BeginIterativeRefine() = 0; // vtable +0x1C
    virtual Asura_Navigation::NavigationFunctor::Status IterateRefine(unsigned int) = 0; // vtable +0x20
    virtual Asura_Navigation::NavigationFunctor::Status StopRefine() = 0; // vtable +0x24
    // match: 0x0180C810
    void SetWorkingBuffer(Asura_LinkList<Asura_Navigation::PathPoint> &xPath) { m_pxPath = &xPath; }
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
protected:
    virtual bool VerifyInputData();
    // match: 0x00B65920
    Asura_LinkList<Asura_Navigation::PathPoint> *GetPath() const { return m_pxPath; }
private:
    /* 0x0010 */ Asura_LinkList<Asura_Navigation::PathPoint> *m_pxPath;
public:
    typedef Asura_Navigation::NavigationFunctor PARENT;
};
}
namespace Asura_Navigation {
// vtable: 0x0191A35C
class PathSmoothFunctor : public Asura_Navigation::PathRefineFunctor {
public:
    // match: 0x00B46990
    PathSmoothFunctor() {}
    // match: 0x00B46B20
    virtual ~PathSmoothFunctor() {}
    virtual Asura_Navigation::NavigationFunctor::Status BeginIterativeRefine();
    virtual Asura_Navigation::NavigationFunctor::Status IterateRefine(unsigned int uNumIterations);
    virtual Asura_Navigation::NavigationFunctor::Status StopRefine();
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
protected:
    virtual bool AnnotatePath(); // vtable +0x28
    virtual bool PostRefineProcessing(); // vtable +0x2C
    bool UpdateLinkIndices();
    virtual bool WaypointIsValidForRemoval(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData); // vtable +0x30
    virtual bool LinkIsValidForRemoval(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData); // vtable +0x34
    unsigned int GetPathfinderFlags() const;
    // match: 0x00B667D0
    float GetActorRadius() const { return GetTestParams().m_fActorRadius; }
    // match: 0x00B66830
    float GetActorHeight() const { return GetTestParams().m_fActorHeight; }
public:
    typedef Asura_Navigation::PathRefineFunctor PARENT;
};
}
namespace Asura_Navigation {
// vtable: 0x0191C390
class AwayFromCombinedPathFindFunctor : public Asura_Navigation::AwayFromPathFindFunctor {
public:
    AwayFromCombinedPathFindFunctor();
    virtual ~AwayFromCombinedPathFindFunctor();
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VerifyInputData();
    virtual float CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
private:
    /* 0x0048 */ bool m_bUseLOF;
    /* 0x004C */ float m_fLOFWeight;
    /* 0x0050 */ bool m_bHasLOF;
    /* 0x0054 */ unsigned int m_uLOFToWPID;
    /* 0x0058 */ bool m_bUseOpenClosed;
    /* 0x005C */ float m_fOCWeight;
    /* 0x0060 */ float m_fOCIdealDistance;
    /* 0x0064 */ float m_fOCNormalisingFactor;
    /* 0x0068 */ bool m_bUseAvoid;
    /* 0x006C */ float m_fAvoidWeight;
    /* 0x0070 */ float m_fAvoidRangeSq;
    /* 0x0074 */ Asura_Vector_3 m_xAvoidPosition;
public:
    typedef Asura_Navigation::AwayFromPathFindFunctor PARENT;
};
}

namespace Asura_Navigation {
// vtable: 0x0191C138
class FromToCombinedPathFindFunctor : public Asura_Navigation::FromToPathFindFunctor {
public:
    FromToCombinedPathFindFunctor();
    virtual ~FromToCombinedPathFindFunctor();
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VerifyInputData();
    virtual float CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
private:
    /* 0x0044 */ bool m_bUseLOF;
    /* 0x0048 */ float m_fLOFWeight;
    /* 0x004C */ bool m_bHasLOF;
    /* 0x0050 */ unsigned int m_uLOFToWPID;
    /* 0x0054 */ bool m_bUseOpenClosed;
    /* 0x0058 */ float m_fOCWeight;
    /* 0x005C */ float m_fOCIdealDistance;
    /* 0x0060 */ float m_fOCNormalisingFactor;
    /* 0x0064 */ bool m_bUseAvoid;
    /* 0x0068 */ float m_fAvoidWeight;
    /* 0x006C */ float m_fAvoidRangeSq;
    /* 0x0070 */ Asura_Vector_3 m_xAvoidPosition;
public:
    typedef Asura_Navigation::FromToPathFindFunctor PARENT;
};
}

namespace Asura_Navigation {
// pdbx: 0x2EB5, 16 bytes
struct PathPoint {
    enum ConstructionFlags {
        WAYPOINT_POINT = 1,
    };
    void Initialise();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0000 */ unsigned short m_usWPID;
    /* 0x0002 */ unsigned char m_ucLinkIndex;
    /* 0x0003 */ unsigned char m_ucFlags;
    /* 0x0004 */ Asura_Vector_3 m_xPosition;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
}

namespace Asura_Navigation {
// vtable: 0x0191A3BC
class PathStripAndSmoothFunctor : public Asura_Navigation::PathSmoothFunctor {
public:
    virtual Asura_Navigation::NavigationFunctor::Status BeginIterativeRefine();
    virtual Asura_Navigation::NavigationFunctor::Status IterateRefine(unsigned int uNumIterations);
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
protected:
    virtual bool RemoveRedundantWaypoints(); // vtable +0x38
    void FindTargetElt(Asura_ListElt<Asura_Navigation::PathPoint> *pxBaseElt, Asura_ListElt<Asura_Navigation::PathPoint> *&pxTargetElt);
    Asura_ListElt<Asura_Navigation::PathPoint> *FindEndElt(Asura_ListElt<Asura_Navigation::PathPoint> *pxBeginElt, float &fDistance, const float fPrevDistance);
    /* 0x0014 */ unsigned int m_uIterationStep;
public:
    typedef Asura_Navigation::PathSmoothFunctor PARENT;
};

// addr: 0x00B66B80
float GetPathLength(const Asura_LinkList<Asura_Navigation::PathPoint> &xPath);
// addr: 0x00B66CE0
float GetPathLengthAfter(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint, const Asura_Vector_3 &xPosition);
// addr: 0x00B67C40
void RenderPath(const Asura_LinkList<Asura_Navigation::PathPoint> &xPath, unsigned int uOverridePPColourValue = 0);
}

namespace Asura_Navigation {
    void Initialise();
    void Shutdown();

    float GetPathLengthAfter(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint);

    void UpdateNearestPositionOnPath(const Asura_ListElt<Asura_Navigation::PathPoint> *&pxCurrentPathPoint, const Asura_Vector_3 &xPosition, float fLookAheadDistance, Asura_Vector_3 &xPathPosition, bool &bIsDestination, const Asura_ListElt<Asura_Navigation::PathPoint> **pxPathPoint = NULL);
    void GetNearestPositionOnPath(const Asura_ListElt<Asura_Navigation::PathPoint> *pxCurrentPathPoint, const Asura_Vector_3 &xPosition, float fLookAheadDistance, Asura_Vector_3 &xPathPosition, bool &bIsDestination, const Asura_ListElt<Asura_Navigation::PathPoint> **pxPathPoint = NULL);
    void UpdateNearestPositionOnPath(const Asura_ListElt<Asura_Navigation::PathPoint> *&pxCurrentPathPoint, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, float fLookAheadDistance, Asura_Vector_3 &xPathPosition, bool &bIsDestination, const Asura_ListElt<Asura_Navigation::PathPoint> **pxPathPoint = NULL);
    void GetNearestPositionOnPath(const Asura_ListElt<Asura_Navigation::PathPoint> *pxCurrentPathPoint, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, float fLookAheadDistance, Asura_Vector_3 &xPathPosition, bool &bIsDestination, const Asura_ListElt<Asura_Navigation::PathPoint> **pxPathPoint = NULL);

    void RenderPathWPs(const Asura_LinkList<Asura_Navigation::PathPoint> &xPath, unsigned int uARGB = 0xFFFFFFFF);
    void *AllocatePathPointNode();
    void DeallocatePathPointNode(void *pNode);
    bool ValidatePath(const Asura_LinkList<Asura_Navigation::PathPoint> &xPathToTest);
    bool IsPointInPath(const Asura_LinkList<Asura_Navigation::PathPoint> &xPathToTest, const Asura_ListElt<Asura_Navigation::PathPoint> *pxPointToTest);
}

namespace Asura_Navigation {
// match: 0x0186E540
inline Asura_Navigation::NavigationFunctorParams *NavigationFunctor::GetNFParams()
{
    Asura_Navigation::NavigationFunctorParams *pxNFParams = CreateNFParams();
    if (pxNFParams != NULL)
    {
        FillNFParams(*pxNFParams);
    }
    return pxNFParams;
}
}
