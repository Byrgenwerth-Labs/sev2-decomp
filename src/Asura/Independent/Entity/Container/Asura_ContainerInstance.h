#pragma once

#include "Entity/Container/ASURA_CONTAINER_CLASSIFICATION.h"
#define uASURA_CONTAINER_UNIQUE_ID_INVALID 0xFFFFFFFFu // guess: named by the uUniqueID assert in Sniper2_ServerEntity_Container::TakeDamageExtended; not a PDB global
#define uASURA_CONTAINER_UNIQUE_ID_ROOT 0u // guess: named by the root collection asserts in Asura_ClientContainerInstance_Collection; not a PDB global
class Asura_Container;
class Asura_Vector_2;
// pdbx: 0xE4DB, 12 bytes
class Asura_ContainerTraversalFlags {
public:
    enum TraversalFlag {
        EVENTS = 1,
        RENDER = 2,
        UPDATE = 4,
    };
    // match: 0x00BA1240
    Asura_ContainerTraversalFlags() { Reset(); }
    Asura_ContainerTraversalFlags(const unsigned int uFlags) { Reset(uFlags); } // match: 0x00B9DB40
    Asura_ContainerTraversalFlags(const ASURA_CONTAINER_CLASSIFICATION);
    Asura_ContainerTraversalFlags(const ASURA_CONTAINER_CLASSIFICATION, const unsigned int);
    Asura_ContainerTraversalFlags(const Asura_ContainerTraversalFlags &xOther) : m_uFlags(xOther.m_uFlags), m_uClassificationBits(xOther.m_uClassificationBits), m_uValidityFlags(xOther.m_uValidityFlags) { } // match: 0x00EAB190
    Asura_ContainerTraversalFlags &operator=(const Asura_ContainerTraversalFlags &);
    void Reset() { m_uValidityFlags = 0u; m_uFlags = 0u; m_uClassificationBits = 0u; } // match: 0x00B9FF40
    void Reset(const unsigned int uFlags) { m_uValidityFlags = 0u; SetFlags(uFlags); m_uClassificationBits = 0u; } // match: 0x00B9DBA0
    void Reset(ASURA_CONTAINER_CLASSIFICATION eClassification) { m_uValidityFlags = 0u; m_uFlags = 0u; SetClassificationBits(1 << eClassification); } // match: 0x00E9F210
    void Reset(ASURA_CONTAINER_CLASSIFICATION eClassification, const unsigned int uFlags) { m_uValidityFlags = 0u; SetFlags(uFlags); SetClassificationBits(1 << eClassification); } // match: 0x00E9C670
    bool CanTraverse(const Asura_ContainerTraversalFlags &xOther) const;
    void Merge(const Asura_ContainerTraversalFlags &xOther) { m_uFlags |= xOther.m_uFlags; m_uClassificationBits |= xOther.m_uClassificationBits; m_uValidityFlags |= xOther.m_uValidityFlags; } // match: 0x00EAB2A0
    void AddFlags(const unsigned int uFlags) { m_uValidityFlags |= 1; m_uFlags |= uFlags; } // match: 0x00E9DA90
    void RemoveFlags(const unsigned int uFlags) { m_uValidityFlags |= 1; m_uFlags = ~uFlags & m_uFlags; } // match: 0x00E9DB50
    void SetFlags(const unsigned int uFlags) { m_uValidityFlags |= 1; m_uFlags = uFlags; } // match: 0x00B9DC10
    void ResetFlags();
    unsigned int GetFlags() const { if (m_bFlagsValid) { return m_uFlags; } else { return 0xFFFFFFFF; } } // match: 0x00E9BCF0
    bool GetFlags(unsigned int &) const;
    void AddClassification(ASURA_CONTAINER_CLASSIFICATION eClassification) { m_uValidityFlags |= 2; m_uClassificationBits = 1 << eClassification | m_uClassificationBits; } // match: 0x00ECEFC0
    void RemoveClassification(const ASURA_CONTAINER_CLASSIFICATION);
    void SetClassificationBits(const unsigned int uClassificationBits) { m_uValidityFlags |= 2; m_uClassificationBits = uClassificationBits; } // match: 0x00E9C6F0
    void ResetClassification();
    // match: 0x00E9BD50
    unsigned int GetClassificationBits() const { if (m_bClassificationBitsValid) { return m_uClassificationBits; } else { return 0xFFFFFFFF; } }
    bool GetClassificationBits(unsigned int &) const;
private:
    /* 0x0000 */ unsigned int m_uFlags;
    /* 0x0004 */ unsigned int m_uClassificationBits;
    union {
        /* 0x0008 */ unsigned int m_uValidityFlags;
        struct {
            /* 0x0008:0 */ unsigned int m_bFlagsValid : 1;
            /* 0x0008:1 */ unsigned int m_bClassificationBitsValid : 1;
        };
    };
};
// vtable: 0x0191FC1C
class Asura_Container_Functor {
public:
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const { xFlags.Reset(); } // match: 0x00B9FEE0 // vtable +0x00
    void SetDone() { m_bIsDone = true; } // match: 0x00BA1800
    bool IsDone() const { return m_bIsDone; } // match: 0x00EAC170
protected:
    /* 0x0004 */ bool m_bIsDone;
    Asura_Container_Functor() : m_bIsDone(false) { } // match: 0x00BA0000
private:
    Asura_Container_Functor(const Asura_Container_Functor &);
protected:
    virtual ~Asura_Container_Functor() { } // match: 0x00BA00C0 // vtable +0x04
private:
    Asura_Container_Functor &operator=(const Asura_Container_Functor &);
};
// pdbx: 0xE502, 4 bytes
class Asura_Container_Handle {
    static const unsigned int uInvalidValue;
public:
    // match: 0x00EBBCD0
    Asura_Container_Handle() : m_uValue(0xFFFFFFFF) { }
    Asura_Container_Handle(const unsigned int);
    Asura_Container_Handle(const Asura_Container_Handle &xOther) : m_uValue(xOther.m_uValue) { } // match: 0x00BA0220
    Asura_Container_Handle &operator=(const Asura_Container_Handle &xOther) { m_uValue = xOther.m_uValue; return *this; } // match: 0x00EBBD20
    bool operator<(const Asura_Container_Handle &xOther) const { return m_uValue < xOther.m_uValue; } // match: 0x00EF7390
    bool operator<=(const Asura_Container_Handle &) const;
    bool operator==(const Asura_Container_Handle &xOther) const { return m_uValue == xOther.m_uValue; } // match: 0x00EEE1F0
    bool operator!=(const Asura_Container_Handle &) const;
    bool operator>(const Asura_Container_Handle &) const;
    bool operator>=(const Asura_Container_Handle &) const;
    Asura_Container_Handle &operator++();
    Asura_Container_Handle &operator++(int) { Increment(1u); return *this; } // match: 0x00EEDE40
    bool IsInvalid() const;
    bool IsValid() const { return m_uValue != 0xFFFFFFFF; } // match: 0x00E9BFC0
    // match: 0x00EBCFD0
    unsigned int GetValue() const { return m_uValue; }
private:
    /* 0x0000 */ unsigned int m_uValue;
    void Increment(const unsigned int uAmount) { m_uValue += uAmount; while (m_uValue == 0xFFFFFFFF) { m_uValue += uAmount; } } // match: 0x00EEDEA0
};
// vtable: 0x0195A9A0
class Asura_ContainerInstance {
public:
    bool CanTraverse(const Asura_ContainerTraversalFlags &xFlags) const { return m_xTraversalFlags.CanTraverse(xFlags); } // match: 0x00B9EEF0
    virtual void DebugRender(const unsigned int, Asura_Vector_2 &) const = 0; // vtable +0x00
    void DebugRender_DefaultBase(Asura_Vector_2 &xTextPosition, const char *szElementName, bool bOff) const;
    // match: 0x00EA7AB0
    void SetUniqueID(const unsigned int uUniqueID) { m_uUniqueID = uUniqueID; }
    // match: 0x00BA0420
    unsigned int GetUniqueID() const { return m_uUniqueID; }
    // match: 0x00E9D4D0
    bool GetFlag(const unsigned int uFlag) const { return (m_uInstanceFlags & uFlag) != 0; }
    // match: 0x00E9CA30
    void SetFlag(const unsigned int uFlag) { m_uInstanceFlags |= uFlag; }
    // match: 0x00E9D0B0
    void ResetFlag(const unsigned int uFlag) { m_uInstanceFlags = ~uFlag & m_uInstanceFlags; }
    // match: 0x00EB61B0
    void ToggleFlag(const unsigned int uFlag) { m_uInstanceFlags ^= uFlag; }
    // match: 0x00EAB200
    const Asura_ContainerTraversalFlags &GetTraversalFlags() const { return m_xTraversalFlags; }
protected:
    /* 0x0004 */ const Asura_Container &m_xContainer;
    /* 0x0008 */ unsigned int m_uInstanceFlags;
    /* 0x000C */ unsigned int m_uUniqueID;
    /* 0x0010 */ Asura_ContainerTraversalFlags m_xTraversalFlags;
    // match: 0x00E9C4C0
    Asura_ContainerInstance(const Asura_Container &xContainer, const unsigned int uInstanceFlags) : m_xContainer(xContainer), m_uInstanceFlags(uInstanceFlags), m_uUniqueID(0xFFFFFFFF) { ResetTraversalFlags(static_cast<ASURA_CONTAINER_CLASSIFICATION>(xContainer.GetClassification()), 0u); }
private:
    Asura_ContainerInstance();
    Asura_ContainerInstance(const Asura_ContainerInstance &);
protected:
    // match: 0x00E9C5D0
    virtual ~Asura_ContainerInstance() { } // vtable +0x04
    // match: 0x00E9C610
    void ResetTraversalFlags(ASURA_CONTAINER_CLASSIFICATION eClassification, const unsigned int uFlags) { m_xTraversalFlags.Reset(eClassification, uFlags); }
    // match: 0x00EAB240
    void MergeTraversalFlags(const Asura_ContainerTraversalFlags &xFlags) { m_xTraversalFlags.Merge(xFlags); }
private:
    Asura_ContainerInstance &operator=(const Asura_ContainerInstance &);
};
// match: 0x00B9EF50
inline bool Asura_ContainerTraversalFlags::CanTraverse(const Asura_ContainerTraversalFlags &xOther) const
{
    if (!(m_bFlagsValid && xOther.m_bFlagsValid) || (m_uFlags & xOther.m_uFlags)) {

        if (!(m_bClassificationBitsValid && xOther.m_bClassificationBitsValid) || (m_uClassificationBits & xOther.m_uClassificationBits)) {


            return true;

        } else {


            return false;
        }

    } else {


        return false;
    }
}
// guess: ASURA_CONTAINER_INSTANCE_FLAGS: named after the class of this header that holds m_uInstanceFlags
// pdbx: 0x12581, 4 bytes
enum ASURA_CONTAINER_INSTANCE_FLAGS {
    ASURA_CONTAINER_INSTANCE_FLAG_MASK_BASE = 65535,
    ASURA_CONTAINER_INSTANCE_FLAG_MASK_DERIVED = -65536,
    ASURA_CONTAINER_INSTANCE_FLAG_ATTACHED_TO_MARKER = 1,
    ASURA_CONTAINER_INSTANCE_FLAG_DYNAMIC_PHYSICS = 2,
    ASURA_CONTAINER_INSTANCE_FLAG_STROBE_ON = 4,
    ASURA_CONTAINER_INSTANCE_FLAG_USING_GRAPH = 8,
    ASURA_CONTAINER_INSTANCE_FLAG_SHARED_PHYSICS = 16,
    ASURA_CONTAINER_INSTANCE_FLAG_DISABLED = 32,
    ASURA_CONTAINER_INSTANCE_FLAG_PIVOT_POINT = 64,
    ASURA_CONTAINER_INSTANCE_FLAG_FORCED_OFF = 128,
    ASURA_CONTAINER_INSTANCE_FLAG_INITIALISED = 256,
    ASURA_CONTAINER_INSTANCE_FLAG_TELEPORTANDINITIALISED = 512,
    ASURA_CONTAINER_INSTANCE_MESH_FLAG_INITIALISEDPOSORI = 65536,
    ASURA_CONTAINER_INSTANCE_MESH_FLAG_IGNOREPHYSICS = 131072,
    ASURA_CONTAINER_INSTANCE_MESH_FLAG_DETACHING = 262144,
    ASURA_CONTAINER_INSTANCE_MESH_FLAG_WAITING_FOR_ANIM = 524288,
    ASURA_CONTAINER_INSTANCE_COLLECTION_FLAG_ENABLEDSTROBE = 65536,
    ASURA_CONTAINER_INSTANCE_COLLECTION_FLAG_SHAREDPOSVALID = 131072,
    ASURA_CONTAINER_INSTANCE_COLLECTION_FLAG_SHAREDPOS_USED = 262144,
    ASURA_CONTAINER_INSTANCE_COLLECTION_FLAG_HAS_ANIM_EVENT = 524288,
    ASURA_CONTAINER_INSTANCE_ATTACHMENT_FLAG_CACHEDPOSVALID = 65536,
    ASURA_CONTAINER_INSTANCE_CONSTRAINT_FLAG_INITIALISED = 65536,
};
