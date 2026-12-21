#pragma once

#include "AI/Asura_Nav_Types.h"
#include "AI/Asura_Nav_Types_NFParams.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

struct Asura_AI_NavConnection;
class Asura_AI_NavVertex;
class Asura_Chunk_Stream;
template <typename T> class Asura_List;
class Asura_Vector_3;
class Axon_Behaviour;
class Sniper2_ServerEntity_Actor;
class Sniper2_ServerEntity_AnchorPoint;

namespace Asura_Navigation {
// pdbx: 0xD2E7, 68 bytes, vtable 0x01A0DE4C
class Sniper2_TestParams : public Asura_Navigation::TestParams {
public:
    typedef Asura_Navigation::TestParams PARENT;
    Sniper2_TestParams();
    virtual bool IsValidWaypoint(const Asura_AI_NavVertex &xWP) const;
    virtual bool IsValidLink(const Asura_AI_NavConnection &xLink) const;
    virtual Asura_Navigation::TestParams *Clone() const;
    Asura_Navigation::Sniper2_TestParams &operator=(const Asura_Navigation::TestParams &);
    /* 0x003C */ Sniper2_ServerEntity_Actor *m_pxActor;
    /* 0x0040 */ Sniper2_ServerEntity_AnchorPoint *m_pxActorAnchor;
};
}

namespace Asura_Navigation {
// pdbx: 0xD2F9, 36 bytes
struct Sniper2_PosEvalParams {
    Sniper2_PosEvalParams();
    Sniper2_PosEvalParams(unsigned int, unsigned int, float);
    Sniper2_PosEvalParams(unsigned int, unsigned int, float, float, float);
    Sniper2_PosEvalParams(unsigned int, unsigned int, float, const Asura_Vector_3 &);
    /* 0x0000 */ unsigned int m_uActorGuid;
    /* 0x0004 */ unsigned int m_uStartWaypointID;
    /* 0x0008 */ unsigned int m_uTestWPID;
    /* 0x000C */ float m_fEvaluationRange;
    /* 0x0010 */ float m_fMinEngagmentRange;
    /* 0x0014 */ float m_fMaxEngagmentRange;
    /* 0x0018 */ Asura_Vector_3 m_xPosition;
};
}

namespace Asura_Navigation {
// pdbx: 0xD352, 32 bytes
struct Sniper2_FindPositionParams {
    Sniper2_FindPositionParams();
    Sniper2_FindPositionParams(unsigned int, unsigned int, float);
    Sniper2_FindPositionParams(unsigned int, unsigned int, float, const Asura_Vector_3 &);
    Sniper2_FindPositionParams(unsigned int, unsigned int, unsigned int, float);
    Sniper2_FindPositionParams(unsigned int, unsigned int, unsigned int, float, const Asura_Vector_3 &);
    /* 0x0000 */ unsigned int m_uActorGuid;
    /* 0x0004 */ unsigned int m_uTargetGuid;
    /* 0x0008 */ unsigned int m_uStartWaypointID;
    /* 0x000C */ unsigned int m_uTestWPID;
    /* 0x0010 */ float m_fEvaluationRange;
    /* 0x0014 */ Asura_Vector_3 m_xPosition;
};
}
namespace Asura_Navigation {
// pdbx: 0xD3AB, 76 bytes, vtable 0x01A0E130
class Sniper2_BreadthFirst_PositionSelector_Functor : public Asura_Navigation::BreadthFirstFunctor {
public:
    typedef Asura_Navigation::BreadthFirstFunctor PARENT;
    Sniper2_BreadthFirst_PositionSelector_Functor();
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual bool HasFoundPosition() const; // vtable +0x34
    bool SetSearchStartPosition(const Asura_Vector_3 &xStartPosition);
    // match: 0x014A52C0
    const Asura_Vector_3 &GetBestPosition() const { return m_xBestPosition; }
protected:
    /* 0x0034 */ Asura_Vector_3 m_xStartPosition;
    /* 0x0040 */ Asura_Vector_3 m_xBestPosition;
};
}

namespace Asura_Navigation {
// pdbx: 0xD3C1, 88 bytes, vtable 0x01A0E0EC
class Sniper2_BreadthFirst_WithLOFAtRange_Functor : public Asura_Navigation::Sniper2_BreadthFirst_PositionSelector_Functor {
public:
    typedef Asura_Navigation::Sniper2_BreadthFirst_PositionSelector_Functor PARENT;
    Sniper2_BreadthFirst_WithLOFAtRange_Functor();
    virtual ~Sniper2_BreadthFirst_WithLOFAtRange_Functor();
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
    virtual bool HasFoundPosition() const;
    unsigned int GetBestWPID() const;
protected:
    virtual bool VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
    /* 0x004C */ bool m_bHasLOF;
    /* 0x0050 */ unsigned int m_uBestWaypointID;
    /* 0x0054 */ float m_fBestScore;
};
}

// guess: Asura_Navigation::Sniper2FindLeastExposureFunctor: out-of-line functions in Sniper2_Nav_Types.cpp (9)
namespace Asura_Navigation {
// pdbx: 0xD371, 104 bytes, vtable 0x01A0E084
class Sniper2FindLeastExposureFunctor : public Asura_Navigation::BreadthFirstFunctor {
public:
    enum {
        MAX_STORED_BEST_WAYPOINTS = 2,
    };
    struct WPInfo {
        /* 0x0000 */ unsigned int m_uWPID;
        /* 0x0004 */ unsigned int m_uScore;
    };
    typedef Asura_Navigation::BreadthFirstFunctor PARENT;
    typedef unsigned int __cdecl WaypointScoringFn(Asura_Navigation::Sniper2_FindPositionParams);
    Sniper2FindLeastExposureFunctor();
    Sniper2FindLeastExposureFunctor(const unsigned int uStartWPID, const float fRange, Asura_Navigation::Sniper2_FindPositionParams xParams, unsigned int (__cdecl *pfnWaypointScoringFn)(Asura_Navigation::Sniper2_FindPositionParams));
    virtual ~Sniper2FindLeastExposureFunctor();
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    void SetTestParams(Asura_Navigation::Sniper2_FindPositionParams xParams);
    void SetScoreFunctor(unsigned int (__cdecl *pfnWaypointScoringFn)(Asura_Navigation::Sniper2_FindPositionParams));
    unsigned int GetBestWaypointID();
    unsigned int GetBestWaypointID(unsigned int);
protected:
    virtual bool VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData);
private:
    /* 0x0034 */ unsigned int (__cdecl *m_pfnWaypointScoringFn)(Asura_Navigation::Sniper2_FindPositionParams);
    /* 0x0038 */ Asura_Navigation::Sniper2_FindPositionParams m_xPosEvalParams;
    /* 0x0058 */ unsigned int m_uBestScores[2];
    /* 0x0060 */ unsigned int m_uBestWaypoints[2];
    static void RenderWpInfo();
    static void DestroyList();
public:
protected:
    static Asura_List<Asura_Navigation::Sniper2FindLeastExposureFunctor::WPInfo> s_xFindPositionWPInfoList;
};
}

// guess: Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor: out-of-line functions in Sniper2_Nav_Types.cpp (8)
namespace Asura_Navigation {
// pdbx: 0xFF9F, 72 bytes, vtable 0x01A0DED8
class Sniper2FromToWithThreatLOFDataPathFindFunctor : public Asura_Navigation::FromToPathFindFunctor {
public:
    typedef Asura_Navigation::FromToPathFindFunctor PARENT;
    Sniper2FromToWithThreatLOFDataPathFindFunctor();
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
    bool SetLOFAvoidWaypointID(const Asura_Vector_3 &xAvoidPosition);
protected:
    virtual float CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData);
    virtual float EstimateCostToGoal(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
    /* 0x0044 */ unsigned short m_usAvoidWaypointID;
};
}

// guess: Asura_Navigation::Sniper2FromToWithThreatLOFNFParams: out-of-line functions in Sniper2_Nav_Types.cpp (5)
namespace Asura_Navigation {
// pdbx: 0xFF66, 40 bytes, vtable 0x01A0DEC4
class Sniper2FromToWithThreatLOFNFParams : public Asura_Navigation::NavigationFunctorParams {
public:
    Sniper2FromToWithThreatLOFNFParams();
    Asura_Navigation::Sniper2FromToWithThreatLOFNFParams &operator=(const Asura_Navigation::Sniper2FromToWithThreatLOFNFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x0008 */ Axon_MetaValue m_xLOFAvoidPosition;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
public:
    typedef Asura_Navigation::NavigationFunctorParams PARENT;
};
}

// guess: Asura_Navigation::Sniper2PositionEvalFunctor: out-of-line functions in Sniper2_Nav_Types.cpp (9)
namespace Asura_Navigation {
// pdbx: 0xD318, 108 bytes, vtable 0x01A0E044
class Sniper2PositionEvalFunctor : public Asura_Navigation::BreadthFirstFunctor {
public:
    enum {
        MAX_STORED_BEST_WAYPOINTS = 2,
    };
    struct WPInfo {
        /* 0x0000 */ unsigned int m_uWPID;
        /* 0x0004 */ unsigned int m_uScore;
    };
    typedef Asura_Navigation::BreadthFirstFunctor PARENT;
    typedef unsigned int __cdecl WaypointScoringFn(Asura_Navigation::Sniper2_PosEvalParams);
    Sniper2PositionEvalFunctor();
    Sniper2PositionEvalFunctor(const unsigned int uStartWPID, const float fRange, Asura_Navigation::Sniper2_PosEvalParams xParams, unsigned int (__cdecl *pfnWaypointScoringFn)(Asura_Navigation::Sniper2_PosEvalParams));
    virtual ~Sniper2PositionEvalFunctor();
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    void SetTestParams(Asura_Navigation::Sniper2_PosEvalParams xParams);
    void SetScoreFunctor(unsigned int (__cdecl *pfnWaypointScoringFn)(Asura_Navigation::Sniper2_PosEvalParams));
    unsigned int GetBestWaypointID();
    unsigned int GetBestWaypointID(unsigned int);
    static void RenderWpInfo();
    static void DestroyList();
protected:
    virtual bool VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData);
private:
    /* 0x0034 */ unsigned int (__cdecl *m_pfnWaypointScoringFn)(Asura_Navigation::Sniper2_PosEvalParams);
    /* 0x0038 */ Asura_Navigation::Sniper2_PosEvalParams m_xPosEvalParams;
    /* 0x005C */ unsigned int m_uBestScores[2];
    /* 0x0064 */ unsigned int m_uBestWaypoints[2];
public:
private:
    static Asura_List<Asura_Navigation::Sniper2PositionEvalFunctor::WPInfo> s_xWPInfoList;
};
}

// guess: Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams: out-of-line functions in Sniper2_Nav_Types.cpp (5)
namespace Asura_Navigation {
// pdbx: 0xFF8A, 16 bytes, vtable 0x01A0E0C4
class Sniper2_BreadthFirst_WithLOFAtRange_NFParams : public Asura_Navigation::BreadthFirstNFParams {
public:
    typedef Asura_Navigation::BreadthFirstNFParams PARENT;
    Sniper2_BreadthFirst_WithLOFAtRange_NFParams(const int iType);
    Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams &operator=(const Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x000C */ bool m_bHasLOF;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}

// guess: Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor: out-of-line functions in Sniper2_Nav_Types.cpp (7)
namespace Asura_Navigation {
// pdbx: 0x249E3, 100 bytes, vtable 0x01A0E174
class Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor : public Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor {
public:
    typedef Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor PARENT;
    Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor();
    virtual ~Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor();
    virtual bool IsBaseOrDerivativeOf(const int iSearchFunctorType) const;
    virtual void SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams);
protected:
    virtual bool VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNFParams();
    virtual void FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams);
    /* 0x0058 */ Asura_Vector_3 m_xDirection;
};
}

// guess: Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams: out-of-line functions in Sniper2_Nav_Types.cpp (5)
namespace Asura_Navigation {
// pdbx: 0x249CF, 80 bytes, vtable 0x01A0E0D8
class Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams : public Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams {
public:
    typedef Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams PARENT;
    Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams(const int iType);
    Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams &operator=(const Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const;
    /* 0x0010 */ Axon_MetaValue m_xDirectionSource;
    /* 0x0030 */ Axon_MetaValue m_xDirectionDestination;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
}
