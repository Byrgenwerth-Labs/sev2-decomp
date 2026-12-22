#pragma once
#include "Core/Asura_StaticBVH.h"
#include "AI/Asura_Nav_Types.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Spline.h"
#include "Core/Asura_StaticBVH.h"
#include "Core/Asura_Timers.h"
#include "Visibility/Asura_Visibility_System.h"

#define ASURA_INVALID_WAYPOINT_ID 65535
#define ASURA_AI_MAX_LINK_LENGTH 650.0f
#define ASURA_AI_MAX_WAYPOINT_RADIUS 650.0f

class Asura_AI_LOFData;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
template <typename T> class Asura_Collection_LinkedList;
class Asura_Container_ClientFunctor_GetBlockedLinks;
template <typename T> class Asura_LinkList;
namespace Asura_Navigation { class NavigationFunctorParams; }
class Asura_ResizingMempool;
class Asura_StaticBVH;
class Asura_Vector_3;
class Sniper2TestTreeFunctor;

// addr: 0x01A2C030
extern const char *s_aszAIConnectionFlagsStrings[5];
// addr: 0x01A3C9F0
extern const Asura_Vector_3 s_axNormalTable[255];

enum ASURA_AI_CONNECTION_FLAGS {
    ASURA_AI_CONNECTION_FLAGS_BLOCKED = 1,
    ASURA_AI_CONNECTION_FLAGS_FALL = 2,
    ASURA_AI_CONNECTION_FLAGS_LANE = 4,
    ASURA_AI_CONNECTION_FLAGS_GS2 = 8,
    ASURA_AI_CONNECTION_FLAGS_BLANK = 16,
    ASURA_AI_CONNECTION_FLAGS_BEGIN_PROJECT_SPECIFIC = 256,
};
// guess: its header (that of the connection flags it mirrors)
enum ASURA_AI_PATHFINDER_FLAGS {
    ASURA_AI_PATHFINDER_FLAGS_NOBLOCKED = 1,
    ASURA_AI_PATHFINDER_FLAGS_NOFALL = 2,
    ASURA_AI_PATHFINDER_FLAGS_NOLANE = 4,
    ASURA_AI_PATHFINDER_FLAGS_NOGS2 = 8,
    ASURA_AI_PATHFINDER_FLAGS_IGNOREZONES = 16,
    ASURA_AI_PATHFINDER_FLAGS_BEGIN_PROJECT_SPECIFIC = 65536,
};
struct Asura_AI_NavConnection {















































































































    // match: 0x00B46120
    Asura_AI_NavConnection() : m_usIndex(0), m_usFlags(0), m_usBlockCount(0), m_usLength(0) {}
    // match: 0x00B3E7C0
    unsigned int GetIndex() const { return m_usIndex; }
    // match: 0x00B412C0
    unsigned int GetFlags() const { return m_usFlags; }
    unsigned int GetBlockCount() const;
    // match: 0x00B5E040
    float GetLength() const { return m_usLength * 0.01f; }
    // match: 0x00B5A470
    bool IsBlocked() const { return (m_usFlags & ASURA_AI_CONNECTION_FLAGS_BLOCKED) ? true : false; }
    bool IsFall() const;
    bool IsLane() const;
    bool IsGS2() const;
    void SetIndex(const unsigned int); void SetFlags(const unsigned int); void SetBlockCount(const unsigned int);
    // match: 0x00C42CB0
    void SetLength(const float fLength)
    {

        ASURA_ASSERT(fLength <= ASURA_AI_MAX_LINK_LENGTH, "Asura_AI_NavConnection::SetLength - link length is too long");
        m_usLength = static_cast<unsigned short>(static_cast<int>(fLength * 100.0f));
    }
    /* 0x0000 */ unsigned short m_usIndex;
    /* 0x0002 */ unsigned short m_usFlags;
    /* 0x0004 */ unsigned short m_usBlockCount;
private:
    /* 0x0006 */ unsigned short m_usLength;
};
class Asura_AI_NavConnection_Index {
public:


    // match: 0x00E39100
    bool operator!=(const Asura_AI_NavConnection_Index &xRHS) const
    {
        return m_usWaypointIndex != xRHS.m_usWaypointIndex || m_usConnectionIndex != xRHS.m_usConnectionIndex;
    }
    // match: 0x00F2C660
    bool operator==(const Asura_AI_NavConnection_Index &xRHS) const
    {
        return m_usWaypointIndex == xRHS.m_usWaypointIndex && m_usConnectionIndex == xRHS.m_usConnectionIndex;
    }
    // match: 0x00F34560
    bool operator<(const Asura_AI_NavConnection_Index &xRHS) const
    {
        return m_usWaypointIndex < xRHS.m_usWaypointIndex ||
            (m_usWaypointIndex == xRHS.m_usWaypointIndex && m_usConnectionIndex < xRHS.m_usConnectionIndex);
    }
    /* 0x0000 */ unsigned short m_usWaypointIndex;
    /* 0x0002 */ unsigned short m_usConnectionIndex;
};
class Asura_AI_NavVertex {
    friend class Asura_Chunk_Navigation;
public:







































    // match: 0x00B46190
    Asura_AI_NavVertex() : m_xPosition(Asura_Maths::ZeroVector3), m_pxConnections(NULL), m_usZone(0), m_usFlags(0), m_ucNumConnections(0), m_ucNormalIndex(0), m_usRadius(0) {}
    unsigned int GetID() const;
    // match: 0x00B5A4C0
    unsigned int GetZone() const { return m_usZone; }
    // match: 0x00B3F800
    unsigned int GetFlags() const { return m_usFlags; }
    const Asura_Vector_3 &GetNormal() const;
    // match: 0x00B3DBF0
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x00B3EA90
    float GetRadius() const { return m_usRadius * 0.01f; }
    // match: 0x00B40BF0
    unsigned int GetNumLinks() const { return m_ucNumConnections; }
    // match: 0x00B41300
    const Asura_AI_NavConnection &GetLink(const unsigned int uIndex) const { return m_pxConnections[uIndex]; }
    Asura_AI_NavConnection &GetLink(const unsigned int);
    // match: 0x00B5D170
    const Asura_AI_NavConnection *GetLinkPtr(const unsigned int uIndex) const { return &m_pxConnections[uIndex]; }
    // match: 0x00B45470
    const Asura_AI_NavConnection *GetLinkTo(const unsigned int uWPIndex) const
    {
        for (unsigned char uc = 0; uc < m_ucNumConnections; uc++) {

            if (m_pxConnections[uc].GetIndex() == uWPIndex) {

                return &m_pxConnections[uc];
            }
        }
        return NULL;
    }
    Asura_AI_NavConnection *GetLinkTo(const unsigned int);
    Asura_AI_NavVertex *GetLinkedWaypoint(const unsigned int uLinkIndex) const;



    // match: 0x00B45220
    void SetChanged() { m_usFlags |= 2; }
    // match: 0x00B41F90
    void UnsetChanged() { m_usFlags &= ~2; }
    void SetZone(const unsigned int);
    void SetFlags(const unsigned int); void SetNormal(const Asura_Vector_3 &xNormal); void SetPosition(const Asura_Vector_3 &);
    // match: 0x00C42D80
    void SetRadius(const float fRadius)
    {

        ASURA_ASSERT(fRadius <= ASURA_AI_MAX_WAYPOINT_RADIUS, "Asura_AI_NavVertex::SetRadius - radius is too large");
        m_usRadius = static_cast<unsigned short>(static_cast<int>(fRadius * 100.0f));
    }
    void SetNumLinks(const unsigned int);
    bool IsSlopeWaypoint() const;
    // match: 0x00B45270
    bool IsChanged() const { return (m_usFlags & 2) != 0; }
    bool IsCeilingWaypoint() const;
    bool IsWallWaypoint() const;
    bool Contains(const Asura_Vector_3 &xPosition, float *pfDistanceSq) const;
    Asura_AI_NavVertex &operator=(const Asura_AI_NavVertex &xOther);
    bool operator==(const Asura_AI_NavVertex &) const;
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_AI_NavConnection *m_pxConnections;
    /* 0x0010 */ unsigned short m_usZone;
    /* 0x0012 */ unsigned short m_usFlags;
    /* 0x0014 */ unsigned char m_ucNumConnections;
private:
    /* 0x0015 */ unsigned char m_ucNormalIndex;
    /* 0x0016 */ unsigned short m_usRadius;
};
// vtable: 0x019199A4
class GS2WaypointData {
public:
    GS2WaypointData();




































    // match: 0x00B3EE40
    virtual ~GS2WaypointData() {} // vtable +0x00
    virtual bool CalculateGS2LookupData(); // vtable +0x04
    virtual bool GetGS2NodeGuidsFromWPIndex(const unsigned short usWPIndex, const unsigned int *&puNodeGuids, int &iNumNodesGuids); // vtable +0x08
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x0C
    void DestroyGS2LookupData();
    struct WaypointAndNodes {
        /* 0x0000 */ unsigned short m_usWPID;
        /* 0x0002 */ unsigned short m_usNumNodes;
        /* 0x0004 */ unsigned int *m_puGS2NodeGuids;









        // match: 0x00B4A590
        unsigned int GetGuid() const { return m_usWPID; }
        // match: 0x00B4BD50
        bool IsDestroyed() const { return false; }
    };
private:
    /* 0x0004 */ Asura_Hashed_List<GS2WaypointData::WaypointAndNodes> m_xGS2WaypointList;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
// vtable: 0x01919BC8
class Asura_AI_Navigation_System {
    friend class Asura_Chunk_WaypointingSettings; friend class Asura_Chunk_Navigation; friend struct Asura_AI_Nav_BVHCreator;
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();











    // match: 0x00B40450
    static Asura_AI_Navigation_System *GetInstance() { return s_pxThis; }
    static void RenderWaypoints(const unsigned int uColour, const unsigned int uNumSegments, const unsigned int uNumSlices);
    static void RenderLinks(const unsigned int uColour);
    static void RenderBlockedLinks(const unsigned int uColour);
    static unsigned int GetPathPointColour(const Asura_Navigation::PathPoint &xPoint);
    static void PrintAllocations();
    static bool IsInitialised();





    // match: 0x00B3C8C0
    static unsigned short GetNumberOfWaypoints() { return s_usNumWaypoints; }
    static unsigned int GetNumberOfConnections();
    static unsigned int GetNearestWaypointID(const Asura_Vector_3 &xPosition, const Asura_Navigation::TestParams &xTestParams);
    static Asura_AI_NavVertex *GetNearestWaypoint(const Asura_Vector_3 &xPosition, const Asura_Navigation::TestParams &xParams);
    static void UpdateNearestWaypointID(const Asura_Vector_3 &xPosition, unsigned int &uCurrentWaypointID, const Asura_Navigation::TestParams &xParams);
    static bool ResolveToValidPosition(Asura_Vector_3 &xPosition, const Asura_Navigation::TestParams &xParams);
    static bool PositionIsInWaypointSpace(const Asura_Vector_3 &xPosition, const Asura_Navigation::TestParams &xParams);
    static bool PositionIsInsideWaypoint(const Asura_Vector_3 &xPosition, const unsigned int uWPID);
    static bool AtPosition(const Asura_Vector_3 &xCurrentPosition, const Asura_Vector_3 &xDesiredPosition, const Asura_Navigation::APParams &xParams);
    static bool LineSegmentIsInWaypointSpace(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xFinish, const Asura_Navigation::TestParams &xParams);
    class CStyleCallbackWrapper {
    public:






















        // match: 0x00E39240
        CStyleCallbackWrapper(void (__cdecl *pfnCallback)(const unsigned int)) : m_pfnCallback(pfnCallback) {}
        // match: 0x00E3ED80
        void operator()(const unsigned int uNodeIndex)
        {
            m_pfnCallback(uNodeIndex);
        }
        void SetRayParams(const Asura_Vector_3 &, const Asura_Vector_3 &, float *);
        const Asura_Vector_3 &GetRayOrigin() const;
        const Asura_Vector_3 &GetRayDirection() const;
        float GetCurrentMaxDistance() const;
    private:
        /* 0x0000 */ void (__cdecl *m_pfnCallback)(const unsigned int);
        /* 0x0004 */ Asura_Vector_3 m_xRayOrigin;
        /* 0x0010 */ Asura_Vector_3 m_xRayDirection;
        /* 0x001C */ float m_fCurrentMaxDistance;
    };
    static void SearchWaypoints(const Asura_Vector_3 &, const Asura_Vector_3 &, float *, void (__cdecl *)(const unsigned int));











    // match: 0x00E39190
    static void SearchWaypoints(const Asura_Bounding_Box &xBB, void (__cdecl *pfnCallback)(const unsigned int))
    {
        CStyleCallbackWrapper xWrapper(pfnCallback);
        s_xWaypointTree.TestAABB(xBB, xWrapper);
    }


    template <typename T>
    class OldFunctorWrapper {
    public:

        // match: 0x01471570
        OldFunctorWrapper(T &xOldFunctor) : m_xOldFunctor(xOldFunctor) {}
        // match: 0x01472220
        void operator()(const unsigned int uNodeIndex)
        {
            m_xOldFunctor.VisitNode(uNodeIndex);
        }
        // match: 0x00B514A0
        void SetRayParams(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance)
        {
            m_xRayOrigin = xRayOrigin;
            m_xRayDirection = xRayDirection;
            m_fCurrentMaxDistance = pfDistance ? *pfDistance : -LargeFloat;
        }
        // match: 0x00B57720
        const Asura_Vector_3 &GetRayOrigin() const { return m_xRayOrigin; }
        // match: 0x00B57760
        const Asura_Vector_3 &GetRayDirection() const { return m_xRayDirection; }
        // match: 0x00B577A0
        float GetCurrentMaxDistance() const { return m_fCurrentMaxDistance; }
    private:
        OldFunctorWrapper &operator=(const OldFunctorWrapper &);
        T &m_xOldFunctor; Asura_Vector_3 m_xRayOrigin; Asura_Vector_3 m_xRayDirection; float m_fCurrentMaxDistance;
    };
    // match: 0x00B4E880
    template <typename T>
    static void SearchWaypoints(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, T &xObject)
    {
        OldFunctorWrapper<T> xWrapper(xObject);
        xWrapper.SetRayParams(xRayOrigin, xRayDirection, pfDistance);
        s_xWaypointTree.TestRay(xWrapper);
    }
    // match: 0x01471340
    template <typename T>
    static void SearchWaypoints(const Asura_Bounding_Box &xBB, T &xObject)
    {
        OldFunctorWrapper<T> xWrapper(xObject);
        s_xWaypointTree.TestAABB(xBB, xWrapper);
    }
    static Asura_Navigation::NavigationFunctor::Status AsynchSearchWaypoints(Asura_Navigation::SearchFunctor &xSearchFunctor);
    static void AsynchStopSearchingWaypoints(Asura_Navigation::SearchFunctor &xSearchFunctor);
    static Asura_Navigation::NavigationFunctor::Status AsynchRefineRoute(Asura_Navigation::PathRefineFunctor &xRefineFunctor);
    static void AsynchStopRefiningRoute(Asura_Navigation::PathRefineFunctor &xRefineFunctor);
    // match: 0x00B3E6C0
    static const Asura_AI_NavVertex *GetWaypoints() { return s_pxWaypointStorage; }
    // match: 0x00B3CF60
    static Asura_AI_NavVertex *GetWaypoint(const unsigned int uWaypointID) {

        ASURA_ASSERTF(uWaypointID == ASURA_INVALID_WAYPOINT_ID || uWaypointID < s_usNumWaypoints, "Asura_AI_Navigation_System::GetWaypoint - waypoint ID (%d) out of range (max %d)", uWaypointID, s_usNumWaypoints);

        return (uWaypointID < s_usNumWaypoints) ? &s_pxWaypointStorage[uWaypointID] : NULL;
    }
    // match: 0x00B66890
    static float GetMaxWaypointRadius() { return s_fMaxWaypointRadius; }
    static void SetWaypointWeightFactor(float);
    // match: 0x00B5E0A0
    static float GetWaypointWeightFactor() { return s_fWaypointWeightFactor; }
    static void AddWaypointWeight(const unsigned int uWaypointIndex, const unsigned char ucWaypointWeight);
    static void RemoveWaypointWeight(const unsigned int uWaypointIndex, const unsigned char ucWaypointWeight);
    static unsigned char GetWaypointWeight(const unsigned int uWaypointIndex);
    static unsigned int GetWaypointID(const Asura_AI_NavVertex &);
    static void MarkConnectionAsBlocked(const Asura_AI_NavConnection_Index &xConnectionIndex, const bool bBlock);



    // match: 0x00B5CB20
    static unsigned int GetConnectionGeneration() { return s_uConnectionGeneration; }
    static unsigned int GetConnectionOffset(const Asura_AI_NavConnection *pxConnection);
    static void SetBlockCallback(void (__cdecl *pfnCallback)(unsigned int, unsigned int, const bool));
    static const Asura_AI_NavConnection *GetWaypointLink(const unsigned int uStartWaypointIndex, const unsigned int uEndWaypointIndex);
    Asura_Navigation::NavigationFunctor *CreateNavigationFunctor(const int iType);
    void DestroyNavigationFunctor(Asura_Navigation::NavigationFunctor *pxNavigationFunctor);
    virtual Asura_Navigation::NavigationFunctorParams *CreateNavigationFunctorParams(const int iType); // vtable +0x00
    void DestroyNavigationFunctorParams(Asura_Navigation::NavigationFunctorParams *pxNavigationFunctorParams);









    // match: 0x00C42E50
    static GS2WaypointData &GetGS2WaypointData() { return s_xGS2WaypointData; }

    // match: 0x00B41690
    virtual unsigned short GetAIConnectionFlagLastMask() const { return ASURA_AI_CONNECTION_FLAGS_GS2; } // vtable +0x04
    // match: 0x00B416D0
    virtual const char **GetAIConnectionFlagStrings() const { return s_aszAIConnectionFlagsStrings; } // vtable +0x08
    // vtable: 0x0191A64C
    struct UserDefinedWaypoint {
        /* 0x0004 */ Asura_Vector_3 m_xPosition;
        /* 0x0010 */ Asura_Quat m_xOrientQ;
        /* 0x0020 */ unsigned int m_uFlags;
        UserDefinedWaypoint();
        // match: 0x00B47ED0
        virtual ~UserDefinedWaypoint() {} // vtable +0x00
        virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
        virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08

        // match: 0x00C42E90
        void AquireID() { if (m_uID == 0) { m_uID = ++s_uCurrentID; } }
        unsigned int GetID() const;
        static const unsigned int uINVALID_ID;
    private:
        /* 0x0024 */ unsigned int m_uID;


        // match: 0x00B48090
        void UpdateCurrentID(const unsigned int uID) { s_uCurrentID = Asura_Maths::Max(uID, s_uCurrentID); }
        static unsigned int s_uCurrentID;
        static const unsigned int uCURRENT_CHUNK_VERSION = 0;
    };
    virtual Asura_AI_Navigation_System::UserDefinedWaypoint *CreateUserDefinedWaypoint(); // vtable +0x0C
    virtual void DestroyUserDefinedWaypoint(Asura_AI_Navigation_System::UserDefinedWaypoint *pxUDW); // vtable +0x10
    // vtable: 0x0191A6D0
    struct WaypointLanePoint {
        WaypointLanePoint();


        // match: 0x00B48590
        virtual ~WaypointLanePoint() {} // vtable +0x00
        virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
        virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
        unsigned int GetID() const;
        void AquireID();
        const Asura_Vector_3 &GetPosition() const;
        const Asura_Vector_3 &GetNormal() const;
        void SetPosition(const Asura_Vector_3 &);
        void SetNormal(const Asura_Vector_3 &xNormal);
        bool GetVisited() const;
        void SetVisited(bool);
        unsigned int GetStructureID() const;
        void SetStructureID(unsigned int);
    private:









        // match: 0x00B48740
        void AdjustID() { s_uMaxID = Asura_Maths::Max(s_uMaxID, m_uID + 1); }
        /* 0x0004 */ unsigned int m_uID;
        /* 0x0008 */ unsigned int m_uStructureID;
        /* 0x000C */ Asura_Vector_3 m_xPosition;
        /* 0x0018 */ Asura_Vector_3 m_xNormal;
        /* 0x0024 */ bool m_bVisited;
        static const unsigned int uCURRENT_CHUNK_VERSION = 0;
        static unsigned int s_uMaxID;
    };
    virtual Asura_AI_Navigation_System::WaypointLanePoint *CreateWaypointLanePoint(); // vtable +0x14
    virtual void DestroyWaypointLanePoint(Asura_AI_Navigation_System::WaypointLanePoint *pxWLP); // vtable +0x18
    // vtable: 0x0191A750
    struct WaypointLaneLink {
        WaypointLaneLink();




        // match: 0x00B48AD0
        virtual ~WaypointLaneLink() {} // vtable +0x00
        typedef Asura_Spline<Asura_Vector_3> Spline;
        virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
        virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
        unsigned int GetPointID1() const;
        unsigned int GetPointID2() const;
        void SetPointID(unsigned int uPointID1, unsigned int uPointID2);
        unsigned int GetID() const;
        void AquireID();
        Asura_Spline<Asura_Vector_3> &GetSpline();
        bool GetVisited() const;
        void SetVisited(bool);
        unsigned int GetStructureID() const;
        void SetStructureID(unsigned int);
    private:











        // match: 0x00B48DA0
        void AdjustID() { s_uMaxID = Asura_Maths::Max(s_uMaxID, m_uID + 1); }
        /* 0x0004 */ unsigned int m_uID;
        /* 0x0008 */ unsigned int m_uStructureID;
        /* 0x000C */ unsigned int m_uPointID1;
        /* 0x0010 */ unsigned int m_uPointID2;
        /* 0x0014 */ Asura_Spline<Asura_Vector_3> m_xSpline;
        /* 0x0050 */ bool m_bVisited;
        static const unsigned int uCURRENT_CHUNK_VERSION = 0;
        static unsigned int s_uMaxID;
    };
    virtual Asura_AI_Navigation_System::WaypointLaneLink *CreateWaypointLaneLink(); // vtable +0x1C
    virtual void DestroyWaypointLaneLink(Asura_AI_Navigation_System::WaypointLaneLink *pxWLL); // vtable +0x20
    // vtable: 0x0191A828
    class WaypointLaneStructure {
    public:
        WaypointLaneStructure();




        // match: 0x00B49160
        virtual ~WaypointLaneStructure() {} // vtable +0x00
        virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
        virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
        unsigned int GetID() const;
        void AquireID();
        bool GetUseUserDefinedWaypointMaxRadius() const;
        bool GetUseUserDefinedWaypointMinRadius() const;
        float GetUserDefinedWaypointMaxRadius() const;
        float GetUserDefinedWaypointMinRadius() const;
        bool MarkWaypointsAndLinksAsLane() const;
        bool GetVisited() const;
        void SetVisited(bool);
    private:















        // match: 0x00B493A0
        void AdjustID() { s_uMaxID = Asura_Maths::Max(s_uMaxID, m_uID + 1); }
        /* 0x0004 */ unsigned int m_uID;
        /* 0x0008 */ bool m_bUseUserDefinedWaypointMaxRadius;
        /* 0x0009 */ bool m_bUseUserDefinedWaypointMinRadius;
        /* 0x000C */ float m_fWaypointsMaxRadius;
        /* 0x0010 */ float m_fWaypointsMinRadius;
        /* 0x0014 */ bool m_bMarkWaypointsAndLinksAsLane;
        /* 0x0015 */ bool m_bVisited;
        static const unsigned int uCURRENT_CHUNK_VERSION = 1;
        static unsigned int s_uMaxID;
    };
    virtual Asura_AI_Navigation_System::WaypointLaneStructure *CreateWaypointLaneStructure(); // vtable +0x24
    virtual void DestroyWaypointLaneStructure(Asura_AI_Navigation_System::WaypointLaneStructure *pxWLS); // vtable +0x28




























































    // match: 0x00B5F410
    static Asura_AI_LOFData *GetLOFData() { return s_pxLOFData; }
    static const unsigned int CONNECTION_GENERATION_INVALID;
protected:
    Asura_AI_Navigation_System();

    // match: 0x00B417C0
    virtual ~Asura_AI_Navigation_System() {} // vtable +0x2C
    virtual void InitialiseThis(); // vtable +0x30
    virtual void ResetThis(); // vtable +0x34
    virtual void UpdateThis(); // vtable +0x38
    virtual void ShutdownThis(); // vtable +0x3C
    virtual void ReadUDWDataFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x40
    virtual void ReadWPLDataFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x44
    virtual void CreateWaypointTree(); // vtable +0x48
    virtual void TranslateWaypointData(const unsigned int auTranslationArray[]); // vtable +0x4C
    virtual void ThisRenderWaypoints(const unsigned int uColour, const unsigned int uNumSegments, const unsigned int uNumSlices); // vtable +0x50
    virtual void ThisRenderLinks(const unsigned int uColour); // vtable +0x54
    virtual void ThisRenderBlockedLinks(const unsigned int uColour); // vtable +0x58










    // match: 0x00B41710
    virtual unsigned int ThisGetPathPointColour(const Asura_Navigation::PathPoint &xPoint) { return 0xFFFFFFFF; } // vtable +0x5C
    virtual void ThisPrintAllocations(); // vtable +0x60
    virtual unsigned int DetermineLargestNavigationFunctorSize(); // vtable +0x64
    virtual Asura_Navigation::NavigationFunctor *CreateNavigationFunctorHere(const int iType, void *pMemory); // vtable +0x68
private:
    static Asura_AI_Navigation_System *Project_CreateSystem();
    struct AsynchSearch {









        // match: 0x00B44720
        AsynchSearch(Asura_Navigation::SearchFunctor &xSearchFunctor) : m_uNumAttempts(0), m_uNumIterations(0), m_fTotalExecutionTime(0.0f), m_pxSearchFunctor(&xSearchFunctor) {
        }

        // match: 0x00B4A860
        bool operator==(const Asura_AI_Navigation_System::AsynchSearch &xRHS) const { return m_pxSearchFunctor == xRHS.m_pxSearchFunctor; }
        // match: 0x00B447A0
        Asura_Navigation::SearchFunctor &GetFunctor() const { return *m_pxSearchFunctor; }
        // match: 0x00B4E200
        float GetIterationTimeAv() const
        {
            if (m_uNumIterations > 0 && m_fTotalExecutionTime > 0.0f) {

                return m_fTotalExecutionTime / m_uNumIterations;

            } else {

                return 0.0000001f;
            }
        }
        /* 0x0000 */ unsigned int m_uNumAttempts;
        /* 0x0004 */ unsigned int m_uNumIterations;
        /* 0x0008 */ float m_fTotalExecutionTime;
    private:
        /* 0x000C */ Asura_Navigation::SearchFunctor *m_pxSearchFunctor;
    };
    struct AsynchRefine {





        // match: 0x00B44AF0
        AsynchRefine(Asura_Navigation::PathRefineFunctor &xRefineFunctor) : m_uNumIterations(0), m_fTotalExecutionTime(0.0f), m_pxRefineFunctor(&xRefineFunctor) {
        }

        // match: 0x00B4ABE0
        bool operator==(const Asura_AI_Navigation_System::AsynchRefine &xRHS) const { return m_pxRefineFunctor == xRHS.m_pxRefineFunctor; }
        // match: 0x00B44B60
        Asura_Navigation::PathRefineFunctor &GetFunctor() const { return *m_pxRefineFunctor; }
        // match: 0x00B4E5C0
        float GetIterationTimeAv() const
        {
            if (m_uNumIterations > 0 && m_fTotalExecutionTime > 0.0f) {

                return m_fTotalExecutionTime / m_uNumIterations;

            } else {

                return 0.0000001f;
            }
        }
        /* 0x0000 */ unsigned int m_uNumIterations;
        /* 0x0004 */ float m_fTotalExecutionTime;
    private:
        /* 0x0008 */ Asura_Navigation::PathRefineFunctor *m_pxRefineFunctor;
    };
    static Asura_Navigation::NavigationFunctor::Status RestartFunctorIfNecessary(Asura_AI_Navigation_System::AsynchSearch &xSearch);
    static Asura_Navigation::NavigationFunctor::Status RestartFunctorIfNecessary(Asura_AI_Navigation_System::AsynchRefine &xRefine);
    static Asura_Navigation::NavigationFunctor::Status IterateFunctor(Asura_Navigation::SearchFunctor &xSearchFunctor, unsigned int uNumIterations);
    static Asura_Navigation::NavigationFunctor::Status IterateFunctor(Asura_Navigation::PathRefineFunctor &xRefineFunctor, unsigned int uNumIterations);
    void *AllocateNavigationFunctorMemory();
    void DeallocateNavigationFunctorMemory(void *pMemory);
    template <typename T> static void UpdateAsynchFunctors(Asura_LinkList<T> &xFunctorList);
protected:
    static Asura_AI_Navigation_System *s_pxThis;
    static bool s_bWaypointsValid;
    static unsigned short s_usNumWaypoints;
    static Asura_AI_NavVertex *s_pxWaypointStorage;
    static unsigned int s_uNumConnections;
    static Asura_AI_NavConnection *s_pxNavConnectionStorage;
    static Asura_StaticBVH s_xWaypointTree;
    static unsigned char *s_pucWaypointWeights;
    static float s_fWaypointWeightFactor;
    static Asura_Collection_LinkedList<unsigned int> s_xWaypointsChangedThisFrame;
    static const unsigned int CONNECTION_GENERATION_FIRST;
    static unsigned int s_uConnectionGeneration;
    static void (__cdecl *s_pfnBlockCallback)(unsigned int, unsigned int, const bool);
    static float s_fMaxWaypointRadius;
    static GS2WaypointData s_xGS2WaypointData;
    static Asura_AI_LOFData *s_pxLOFData;
private:
    static Asura_ResizingMempool *s_pxNavigationFunctorMempool;
    static Asura_LinkList<Asura_AI_Navigation_System::AsynchSearch> s_xAsynchSearches;
    static Asura_LinkList<Asura_AI_Navigation_System::AsynchRefine> s_xAsynchRefines;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
// guess: Asura_AI_LOFData: read by 7 modules; narrowest common header (222 readers)
// vtable: 0x019195A0
class Asura_AI_LOFData {
public:
    enum {
        NUM_LOF_SECTORS = 8,
    };
    enum {
        eCURRENT_CHUNK_VERSION = 1001,
    };
    struct WaypointLOFData {
        friend class Asura_AI_LOFData;
        void Reset();
        float GetMinLOFValue(const unsigned int uSector) const;
        float GetMaxLOFValue(const unsigned int uSector) const;
    private:
        /* 0x0000 */ unsigned char m_ucMinData[8];
        /* 0x0008 */ unsigned char m_ucMaxData[8];
    };
    Asura_AI_LOFData();
    virtual ~Asura_AI_LOFData(); // vtable +0x00
    virtual void Initialise(); // vtable +0x04
    void Shutdown();
    void Reset();
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool IsInitialised() const;
    bool HasCoverFrom(const unsigned int uBaseWPID, const unsigned int uThreatWPID) const;
    float GetMinLOFValue(const unsigned int uWaypointID, const Asura_Vector_3 &xDirection) const;
    float GetMinLOFValue(const unsigned int uWaypointID, const unsigned int uSector) const;
    float GetMaxLOFValue(const unsigned int uWaypointID, const Asura_Vector_3 &xDirection) const;
    float GetMaxLOFValue(const unsigned int uWaypointID, const unsigned int uSector) const;
    void GetMinLOFDirection(const unsigned int uWaypointID, Asura_Vector_3 &xDirection) const;
    void GetMaxLOFDirection(const unsigned int uWaypointID, Asura_Vector_3 &xDirection) const;
    static float GetMaxLOFTestDistance();
    static unsigned int GetNumSectors();
    static unsigned int GetSectorFromDirection(const Asura_Vector_3 &xDirection);
    static void CalcDirectionFromSector(const unsigned int uSector, Asura_Vector_3 &xDirection);
    void GetSectorLimits(const unsigned int uSector, Asura_Vector_3 &xLimitOne, Asura_Vector_3 &xLimitTwo) const;
    unsigned int GetOppositeSector(const unsigned int uSector) const;
    static Asura_Vector_3 GetLOFPosForWaypoint(const Asura_AI_NavVertex &xWP);
    void DestroyLOFData();
    void PrintAllocations();
private:
    /* 0x0004 */ bool m_bIsInitialised;
    /* 0x0008 */ unsigned int m_uNumEntries;
public:
private:
    /* 0x000C */ Asura_AI_LOFData::WaypointLOFData *m_pxWaypointLOFData;
};
