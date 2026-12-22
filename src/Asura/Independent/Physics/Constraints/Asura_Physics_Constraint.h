#pragma once
#include "Collections/Asura_Collection_HashTable.h"
class Asura_AMatrix3x3;
class Asura_AVector3;
class Asura_Chunk_Stream;
template <typename T1, typename T2, typename T3> class Asura_ConstIterator_HashTable;
template <typename T1, typename T2, typename T3> class Asura_Iterator_HashTable;
class Asura_Physics_Constraint;
template <typename T> class Asura_Physics_Constraint_Collection;
class Asura_Physics_RigidBodyInstance;
class Asura_Physics_Solver_Body;
class Asura_Physics_Solver_ConeTwistConstraint;
class Asura_Physics_Solver_Data;
class Asura_Physics_Solver_SingleBodyConstraint;
class Asura_Quat;
// pdbx: 0x5B37, 80 bytes
class Asura_Physics_Constraint_RigidBodyData {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    Asura_Physics_Constraint_RigidBodyData();
    Asura_Physics_Constraint_RigidBodyData &operator=(const Asura_Physics_Constraint_RigidBodyData &xOther);
    void Initialise(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iPhysicsHandle);
    bool IsAsleep() const;
    // match: 0x0113CBD0
    bool IsValid() const { return m_iHandle != -1; }
    // match: 0x0113BA40
    int GetHandle() const { return m_iHandle; }
    // match: 0x00F1D310
    const Asura_AVector3 &GetRelativePosition() const { return m_xRelativePosition; }
    // match: 0x00F1D410
    const Asura_AMatrix3x3 &GetRelativeJointSpace() const { return m_xRelativeJointSpace; }
    // match: 0x0113FF80
    void SetHandle(const int iPhysicsHandle) { m_iHandle = iPhysicsHandle; }
    // match: 0x00EBAFB0
    void SetRelativePosition(const Asura_AVector3 &xRelativePosition) { m_xRelativePosition = xRelativePosition; }
    // match: 0x01115670
    void SetRelativeJointSpace(const Asura_AMatrix3x3 &xRelativeJointSpace) { m_xRelativeJointSpace = xRelativeJointSpace; }
    // match: 0x00EBB010
    void SetRelativeJointSpace(const Asura_Quat &xQuatRelativeJointSpace) { xQuatRelativeJointSpace.ToMatrix(m_xRelativeJointSpace); }
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    Asura_Physics_RigidBodyInstance *FindRigidBodyInstance() const;
    void AddConstraint(Asura_Physics_Constraint *const pxConstraint);
    void RemoveConstraint(const Asura_Physics_Constraint *const pxConstraint);
private:
    /* 0x0000 */ Asura_AMatrix3x3 m_xRelativeJointSpace;
    /* 0x0030 */ Asura_AVector3 m_xRelativePosition;
    /* 0x0040 */ int m_iHandle;
public:
};
// pdbx: 0x5B49, 36 bytes
class Asura_Physics_Constraint {
public:
    enum ASURA_CONSTRAINT_FLAGS {
        ASURA_CONSTRAINT_FLAG_IS_DESTRUCTIBLE = 1,
        ASURA_CONSTRAINT_FLAG_USE_SWING_LIMIT_X = 2,
        ASURA_CONSTRAINT_FLAG_USE_SWING_LIMIT_Y = 4,
        ASURA_CONSTRAINT_FLAG_USE_TWIST_LIMIT_Z = 8,
        ASURA_CONSTRAINT_FLAG_USE_COMBINED_SWING = 16,
        ASURA_CONSTRAINT_FLAG_USE_DAMAGE_HEALTH = 32,
        ASURA_CONSTRAINT_FLAG_USE_DAMAGE_IMPULSE = 64,
    };
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    // match: 0x0113C2A0
    bool IsAsleep() const { return m_bAsleep; }
    // match: 0x00EBA090
    bool IsDestroyed() const { return m_bDestroyed; }
    bool IsDestructible() const;
    // match: 0x01140EF0
    bool IsIgnore() const { return IsDestroyed(); }
    // match: 0x00DCC160
    bool IsValid() const { return m_bIsValid; }
    // match: 0x00EBAC90
    void WakeUp() { m_bAsleep = false; }
    // match: 0x00EBA0D0
    float GetHealth() const { return m_fHealth; }
    // match: 0x0113C2F0
    float GetImpulseThreshold() const { return m_fImpulseThreshold; }
    // match: 0x0113C330
    float GetLOSSphereRadius() const { return m_fLOSSphereRadius; }
    // match: 0x0113C370
    float GetSeparationLimit() const { return m_fSeparationLimit; }
    // match: 0x0113C3B0
    float GetSwingLimitX() const { return m_fSwingLimitX; }
    // match: 0x0113C3F0
    float GetSwingLimitY() const { return m_fSwingLimitY; }
    // match: 0x0113C430
    float GetTwistLimit() const { return m_fTwistLimitZ; }
    bool GetUseSwingLimitX() const;
    bool GetUseSwingLimitY() const;
    bool GetUseTwistLimitZ() const;
    bool GetUseCombinedSwing() const;
    void SetSeparationLimit(const float);
    // match: 0x01564B50
    void SetSwingLimitX(const float fValue) { m_fSwingLimitX = fValue; }
    // match: 0x01564BA0
    void SetSwingLimitY(const float fValue) { m_fSwingLimitY = fValue; }
    // match: 0x01564BF0
    void SetTwistLimitZ(const float fValue) { m_fTwistLimitZ = fValue; }
    // match: 0x01564C40
    void SetUseSwingLimitX(const bool bValue) { m_bUseSwingLimitX = bValue; }
    // match: 0x01564CA0
    void SetUseSwingLimitY(const bool bValue) { m_bUseSwingLimitY = bValue; }
    // match: 0x01564D00
    void SetUseTwistLimitZ(const bool bValue) { m_bUseTwistLimitZ = bValue; }
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
protected:
    Asura_Physics_Constraint();
    // match: 0x0113C930
    ~Asura_Physics_Constraint() {}
    Asura_Physics_Constraint &operator=(const Asura_Physics_Constraint &xOther);
    /* 0x0000 */ float m_fHealth;
    /* 0x0004 */ float m_fImpulseThreshold;
    /* 0x0008 */ float m_fLOSSphereRadius;
    /* 0x000C */ float m_fSeparationLimit;
    /* 0x0010 */ float m_fSwingLimitX;
    /* 0x0014 */ float m_fSwingLimitY;
    /* 0x0018 */ float m_fTwistLimitZ;
public:
protected:
    union {
        struct {
            /* 0x001C:0 */ unsigned int m_bIsDestructible : 1;
            /* 0x001C:1 */ unsigned int m_bUseSwingLimitX : 1;
            /* 0x001C:2 */ unsigned int m_bUseSwingLimitY : 1;
            /* 0x001C:3 */ unsigned int m_bUseTwistLimitZ : 1;
            /* 0x001C:4 */ unsigned int m_bUseCombinedSwing : 1;
            /* 0x001C:5 */ unsigned int m_bUseDamageHealth : 1;
            /* 0x001C:6 */ unsigned int m_bUseDamageImpulse : 1;
        };
        /* 0x001C */ unsigned int m_uFlags;
    };
    /* 0x0020:0 */ unsigned int m_bDestroyed : 1;
    /* 0x0020:1 */ unsigned int m_bIsValid : 1;
    /* 0x0020:2 */ unsigned int m_bAsleep : 1;
    friend class Asura_Container_Constraint_Param;
};
// pdbx: 0x5B6D, 192 bytes
class Asura_Physics_Constraint_OneBody : public Asura_Physics_Constraint {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Asura_Physics_Constraint PARENT;
    Asura_Physics_Constraint_OneBody();
    Asura_Physics_Constraint_OneBody(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iHandle);
    ~Asura_Physics_Constraint_OneBody();
    Asura_Physics_Constraint_OneBody &operator=(const Asura_Physics_Constraint_OneBody &xOther);
    void Initialise(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iPhysicsHandle);
    void Update();
    void DebugRender() const;
    void AssignSameIsland();
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x0113CC90
    int GetHandle() const { return m_xBody.GetHandle(); }
    // match: 0x0113CD80
    Asura_AVector3 GetPosition() const { return m_xWorldPosition; }
    // match: 0x0113CDF0
    Asura_AMatrix3x3 GetOrientation() const { return m_xWorldOrientation; }
    void SetWorldSpacePosAndOri(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation);
    void SetHandle(const int iHandle);
    void Reposition(const Asura_AVector3 &xPosition, const Asura_AMatrix3x3 &xOrientation);
    const Asura_AVector3 &GetPositionRelativeToBody() const;
    const Asura_AMatrix3x3 &GetJointSpaceRelativeToA() const;
    // match: 0x011332F0
    Asura_Physics_RigidBodyInstance *FindRigidBodyInstance() const { return m_xBody.FindRigidBodyInstance(); }
    void SetupConeTwist(Asura_Physics_Solver_SingleBodyConstraint &xConstraint, Asura_Physics_Solver_Body *pxBody);
    static Asura_Physics_Constraint_OneBody Create(Asura_Chunk_Stream &xStream);
protected:
    // match: 0x011155B0
    void SetRelativePosition(const Asura_AVector3 &xRelativePosition) { m_xBody.SetRelativePosition(xRelativePosition); }
    // match: 0x01115610
    void SetRelativeJointSpace(const Asura_AMatrix3x3 &xRelativeJointSpace) { m_xBody.SetRelativeJointSpace(xRelativeJointSpace); }
private:
    void ResetConeTwistConstraint(Asura_Physics_Solver_SingleBodyConstraint &xConstraint);
    void CheckSleepiness();
    /* 0x0030 */ Asura_Physics_Constraint_RigidBodyData m_xBody;
    /* 0x0080 */ Asura_AVector3 m_xWorldPosition;
    /* 0x0090 */ Asura_AMatrix3x3 m_xWorldOrientation;
public:
};
// pdbx: 0x5B8D, 208 bytes
class Asura_Physics_Constraint_TwoBody : public Asura_Physics_Constraint {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Asura_Physics_Constraint PARENT;
    Asura_Physics_Constraint_TwoBody();
    Asura_Physics_Constraint_TwoBody(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iHandleA, const int iHandleB);
    ~Asura_Physics_Constraint_TwoBody();
    Asura_Physics_Constraint_TwoBody &operator=(const Asura_Physics_Constraint_TwoBody &xOther);
    void Initialise(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation, const int iHandleA, const int iHandleB);
    void DebugRender() const;
    void Update();
    void AssignSameIsland();
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    Asura_AVector3 GetPosition() const;
    Asura_AMatrix3x3 GetOrientation() const;
    // match: 0x0113F220
    int GetHandleA() const { return m_xBodyA.GetHandle(); }
    // match: 0x0113F280
    int GetHandleB() const { return m_xBodyB.GetHandle(); }
    // match: 0x00F1D2B0
    const Asura_AVector3 &GetPositionRelativeToA() const { return m_xBodyA.GetRelativePosition(); }
    // match: 0x00F1D350
    const Asura_AVector3 &GetPositionRelativeToB() const { return m_xBodyB.GetRelativePosition(); }
    // match: 0x00F1D3B0
    const Asura_AMatrix3x3 &GetJointSpaceRelativeToA() const { return m_xBodyA.GetRelativeJointSpace(); }
    // match: 0x00F1D450
    const Asura_AMatrix3x3 &GetJointSpaceRelativeToB() const { return m_xBodyB.GetRelativeJointSpace(); }
    void SetHandleA(int iHandle);
    void SetHandleB(int iHandle);
    void SetWorldSpacePosAndOri(const Asura_AVector3 &xConstraintWorldPosition, const Asura_AMatrix3x3 &xConstraintWorldOrientation);
    // match: 0x01133350
    Asura_Physics_RigidBodyInstance *FindRigidBodyInstanceA() const { return m_xBodyA.FindRigidBodyInstance(); }
    // match: 0x011333B0
    Asura_Physics_RigidBodyInstance *FindRigidBodyInstanceB() const { return m_xBodyB.FindRigidBodyInstance(); }
    bool SetupConeTwist(Asura_Physics_Solver_ConeTwistConstraint &xConstraint, Asura_Physics_Solver_Data *const pxSolver);
    static Asura_Physics_Constraint_TwoBody Create(Asura_Chunk_Stream &xStream);
private: friend class Asura_ClientContainerInstance_TwoBodyConstraint; // guess: the friend; its CopyDataFromServerInstance reaches the private bodies with no accessor call
    void CheckSleepiness();
    /* 0x0030 */ Asura_Physics_Constraint_RigidBodyData m_xBodyA;
    /* 0x0080 */ Asura_Physics_Constraint_RigidBodyData m_xBodyB;
public:
};
// pdbx: 0x5BA1, 1 bytes
class Asura_Physics_Constraint_System {
public:
    typedef Asura_Physics_Constraint_Collection<Asura_Physics_Constraint_OneBody> OneBodyCollectionType;
    typedef Asura_Physics_Constraint_Collection<Asura_Physics_Constraint_TwoBody> TwoBodyCollectionType;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<int,Asura_Physics_Constraint_OneBody,Asura_Default_Hash<int> >,Asura_Physics_Constraint_OneBody,Asura_CollectionNode_HashTable<int,Asura_Physics_Constraint_OneBody> > OneBodyConstIterator;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<int,Asura_Physics_Constraint_OneBody,Asura_Default_Hash<int> >,Asura_Physics_Constraint_OneBody,Asura_CollectionNode_HashTable<int,Asura_Physics_Constraint_OneBody> > OneBodyIterator;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<int,Asura_Physics_Constraint_TwoBody,Asura_Default_Hash<int> >,Asura_Physics_Constraint_TwoBody,Asura_CollectionNode_HashTable<int,Asura_Physics_Constraint_TwoBody> > TwoBodyConstIterator;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<int,Asura_Physics_Constraint_TwoBody,Asura_Default_Hash<int> >,Asura_Physics_Constraint_TwoBody,Asura_CollectionNode_HashTable<int,Asura_Physics_Constraint_TwoBody> > TwoBodyIterator;
    static void Initialise();
    static void Update();
    static void Shutdown();
    static void Reset();
    static void DebugRender();
    static int Insert(const Asura_Physics_Constraint_OneBody &xConstraint);
    static int Insert(const Asura_Physics_Constraint_TwoBody &xConstraint);
    static bool Erase(int uHandle);
    static Asura_Physics_Constraint_OneBody *FindOneBodyConstraint(const int uHandle);
    static Asura_Physics_Constraint_TwoBody *FindTwoBodyConstraint(const int uHandle);
    static void CountOneBody(unsigned int &uTotal, unsigned int &uActive, unsigned int &uAwake);
    static void CountTwoBody(unsigned int &uTotal, unsigned int &uActive, unsigned int &uAwake);
private:
    static Asura_Physics_Constraint_Collection<Asura_Physics_Constraint_OneBody> s_xOneBodyCollection;
    static Asura_Physics_Constraint_Collection<Asura_Physics_Constraint_TwoBody> s_xTwoBodyCollection;
    static int m_uNextFreeHandle;
};
// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Physics_Constraint_Collection {
public:
    typedef T ConstraintType;
    typedef Asura_Collection_HashTable<int, T, Asura_Default_Hash<int> > CollectionType;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<int, T, Asura_Default_Hash<int> >, T, Asura_CollectionNode_HashTable<int, T> > ConstIterator;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<int, T, Asura_Default_Hash<int> >, T, Asura_CollectionNode_HashTable<int, T> > Iterator;
    // match: 0x01143540
    Asura_Physics_Constraint_Collection() : m_xCollection(32, NULL) {}
    int Insert(const int, const T &);
    bool Erase(const int);
    // match: 0x01142890
    ConstIterator GetBegin() const { return m_xCollection.GetBegin(); }
    // match: 0x01140880
    Iterator GetBegin() { return m_xCollection.GetBegin(); }
    ConstIterator GetEnd() const;
    Iterator GetEnd();
    T *Find(int);
    // match: 0x01140CF0
    void EraseDestroyedEntries()
    {
        Iterator xItr = GetBegin();
        while (xItr.IsIterating())
        {
            if (xItr.GetData().IsDestroyed())
            {
                m_xCollection.Erase(xItr);
            }
            else
            {
                xItr.Next();
            }
        }
    }
    // match: 0x01140DD0
    void Count(unsigned int &uTotal, unsigned int &uActive, unsigned int &uAwake) const
    {
        for (ConstIterator xItr = GetBegin(); xItr.IsIterating(); xItr.Next())
        {
            uTotal++;
            if (!xItr.GetData().IsIgnore())
            {
                uActive++;
                if (!xItr.GetData().IsAsleep())
                {
                    uAwake++;
                }
            }
        }
    }
    // match: 0x011408E0
    void Clear() { m_xCollection.Clear(); }
private:
    /* 0x0000 */ Asura_Collection_HashTable<int, T, Asura_Default_Hash<int> > m_xCollection;
};



























































// match: 0x00DCD390
template <typename T>
T *Asura_Physics_Constraint_Collection<T>::Find(int uHandle)
{
    return m_xCollection.Find(uHandle);
}



















// match: 0x00DCE380
template <typename T>
int Asura_Physics_Constraint_Collection<T>::Insert(const int uHandle, const T &xConstraint)
{

    if (m_xCollection.Insert(uHandle, xConstraint))
    {

        return uHandle;
    }
    else
    {

        return -1;
    }
}

// match: 0x00DCE3F0
template <typename T>
bool Asura_Physics_Constraint_Collection<T>::Erase(int uHandle)
{
    return m_xCollection.Erase(uHandle);
}



















































































// match: 0x00DCC410
inline int Asura_Physics_Constraint_System::Insert(const Asura_Physics_Constraint_OneBody &xConstraint)
{
    const int uHandle = s_xOneBodyCollection.Insert(m_uNextFreeHandle, xConstraint);

    if (uHandle != -1)
    {
        m_uNextFreeHandle++;
    }

    return uHandle;
}


// match: 0x00DCD010
inline int Asura_Physics_Constraint_System::Insert(const Asura_Physics_Constraint_TwoBody &xConstraint)
{
    const int uHandle = s_xTwoBodyCollection.Insert(m_uNextFreeHandle, xConstraint);

    if (uHandle != -1)
    {
        m_uNextFreeHandle++;
    }

    return uHandle;
}


// match: 0x00DCB9B0
inline bool Asura_Physics_Constraint_System::Erase(int uHandle)
{
    bool bSuccess = false;

    bSuccess = s_xOneBodyCollection.Erase(uHandle);

    if (!bSuccess)
    {
        bSuccess = s_xTwoBodyCollection.Erase(uHandle);
    }

    return bSuccess;
}


// match: 0x00DCBFC0
inline Asura_Physics_Constraint_OneBody *Asura_Physics_Constraint_System::FindOneBodyConstraint(const int uHandle)
{
    return s_xOneBodyCollection.Find(uHandle);
}


// match: 0x00DCCBB0
inline Asura_Physics_Constraint_TwoBody *Asura_Physics_Constraint_System::FindTwoBodyConstraint(const int uHandle)
{
    return s_xTwoBodyCollection.Find(uHandle);
}
