#pragma once

#include "AI/Asura_Nav_Types.h"
#include "Behaviour/Axon_Behaviour.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Deprecated/Asura_LinkList.h"

class Asura_Chunk_Stream;
class Asura_Matrix_3x3;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Brain;
class Axon_LinkTraverser;

// vtable: 0x01A13880
class Axon_Behaviour_Movement : public Axon_Behaviour {
public:
    enum PathTraversalState {
        IDLE = 0,
        FINDING_ROUTE = 1,
        REFINING_ROUTE = 2,
        TRAVERSING_ROUTE = 3,
        NUM_STATES = 4,
    };
    typedef Axon_Behaviour PARENT;
    Axon_Behaviour_Movement(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual void PerFrameUpdate(const float fTimeslice);
    // match: 0x0146A760
    virtual const char *GetName() const { return "Movement"; }
    virtual bool FindPathTo(const Asura_Vector_3 &xDestPos); // vtable +0x74
    virtual bool FindPathToWithOri(const Asura_Vector_3 &xDestPos, const Asura_Matrix_3x3 &xDestOri); // vtable +0x78
    virtual bool FindPathAwayFrom(const Asura_Vector_3 &xAvoidPos, const float fAvoidDistance); // vtable +0x7C
    virtual bool FindPath(Asura_Navigation::AStarFunctor &xAStarFunctor, Asura_Navigation::PathRefineFunctor *pxRefineFunctor); // vtable +0x80
    typedef Asura_Navigation::NavigationFunctor::Status NavFuncStatus;
    virtual Asura_Navigation::NavigationFunctor::Status AsynchFindPathTo(const Asura_Vector_3 &xDestPos); // vtable +0x84
    virtual Asura_Navigation::NavigationFunctor::Status AsynchFindPathToWithOri(const Asura_Vector_3 &xDestPos, const Asura_Matrix_3x3 &xDestOri); // vtable +0x88
    virtual Asura_Navigation::NavigationFunctor::Status AsynchFindPathAwayFrom(const Asura_Vector_3 &xAvoidPos, const float fAvoidDistance); // vtable +0x8C
    virtual Asura_Navigation::NavigationFunctor::Status AsynchFindPath(Asura_Navigation::AStarFunctor &xAStarFunctor, Asura_Navigation::PathRefineFunctor *pxRefineFunctor); // vtable +0x90
    virtual void AsynchStopWork(); // vtable +0x94
    // match: 0x0146A7A0
    virtual Asura_Navigation::NavigationFunctor::Status GetSearchStatus() const { return m_eSearchStatus; } // vtable +0x98
    virtual bool StartPathTraversal(); // vtable +0x9C
    virtual bool StopPathTraversal(); // vtable +0xA0
    // match: 0x0146A7E0
    virtual void SetSpeed(const float) {} // vtable +0xA4
    // match: 0x0146A820
    virtual void SetArrivalRange(const float fRange) { m_fArrivalRange = fRange; } // vtable +0xA8
    const Asura_LinkList<Asura_Navigation::PathPoint> &GetPath() const;
    // match: 0x0146B520
    Asura_LinkList<Asura_Navigation::PathPoint> &GetPath() { return m_xPath; }
    // match: 0x0144F600
    const Asura_ListElt<Asura_Navigation::PathPoint> *GetCurrentPathPoint() const { return m_pxCurrPathPointElt; }
    void SetCurrentPathPoint(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPointElt);
    void IncrementCurrentPathPoint();
    float GetPathRemainingLength() const;
    float GetPathLength() const;
    // match: 0x0146ECD0
    const Axon_LinkTraverser *GetCurrentTraverser() const { return m_pxCurrTraverser; }
    void SetDontForceIdleAtEnd();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Deactivate();
    // match: 0x0146C2B0
    virtual void OnPathChanged() {} // vtable +0xAC
    virtual void SwitchToState(int iNextState); // vtable +0xB0
    virtual void CalculateIsAtFinalDestination(); // vtable +0xB4
    virtual bool CanTerminate() const;
    // match: 0x0180F6A0
    bool GetIsAtFinalDestination() const { return m_bAtFinalDestination; }
    // match: 0x0146FC70
    void SetIsAtFinalDestination() { m_bAtFinalDestination = 1; }
    void RegisterTraverser(Axon_LinkTraverser *pxTraverser);
    void RegisterTraverserBefore(const Axon_LinkTraverser *pxTraverser, Axon_LinkTraverser *pxTraverserToRegister);
    void RegisterTraverserAfter(const Axon_LinkTraverser *pxTraverser, Axon_LinkTraverser *pxTraverserToRegister);
    void UnregisterTraverser(Axon_LinkTraverser *pxTraverser);
    void StartTraversingRoute();
    int GetState() const;
    float GetArrivalRange() const;
    bool PathIsBlocked() const;
    static const char *GetStateString(int);
    void UpdateTraversingRoute(const float fTimeslice);
    Axon_LinkTraverser *FindNextTraverser();
    /* 0x0024 */ int m_iState;
    /* 0x0028 */ Asura_LinkList<Asura_Navigation::PathPoint> m_xOriginalPath;
    /* 0x0034 */ Asura_LinkList<Asura_Navigation::PathPoint> m_xPath;
    /* 0x0040 */ const Asura_ListElt<Asura_Navigation::PathPoint> *m_pxCurrPathPointElt;
    /* 0x0044 */ Asura_Collection_LinkedList<Axon_LinkTraverser *> m_xTraversers;
    /* 0x0064 */ Axon_LinkTraverser *m_pxCurrTraverser;
    /* 0x0068 */ Asura_Navigation::AStarFunctor *m_pxAStarFunctor;
    /* 0x006C */ Asura_Navigation::PathRefineFunctor *m_pxRefineFunctor;
    /* 0x0070 */ Asura_Navigation::NavigationFunctor::Status m_eSearchStatus;
    /* 0x0074 */ float m_fArrivalRange;
    /* 0x0078 */ unsigned int m_uConnectionGeneration;
    union {
        /* 0x007C */ unsigned int m_uFlags;
        struct {
            /* 0x007C:0 */ unsigned int m_bAtFinalDestination : 1;
            /* 0x007C:1 */ unsigned int m_bWeOwnFunctors : 1;
            /* 0x007C:2 */ unsigned int m_bCurrPathPointChanged : 1;
            /* 0x007C:3 */ unsigned int m_bDontForceIdleAtEnd : 1;
        };
    };
    static const char *s_pszStateStrings[4];
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 4;
};






























// match: 0x0146FCC0
inline float Axon_Behaviour_Movement::GetArrivalRange() const { return m_fArrivalRange; }
