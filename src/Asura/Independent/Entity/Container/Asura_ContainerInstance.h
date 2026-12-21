#pragma once

#include "Entity/Container/ASURA_CONTAINER_CLASSIFICATION.h"
#define uASURA_CONTAINER_UNIQUE_ID_INVALID 0xFFFFFFFFu // guess: named by the uUniqueID assert in Sniper2_ServerEntity_Container::TakeDamageExtended; not a PDB global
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
    Asura_ContainerTraversalFlags();
    Asura_ContainerTraversalFlags(const unsigned int uFlags);
    Asura_ContainerTraversalFlags(const ASURA_CONTAINER_CLASSIFICATION);
    Asura_ContainerTraversalFlags(const ASURA_CONTAINER_CLASSIFICATION, const unsigned int);
    Asura_ContainerTraversalFlags(const Asura_ContainerTraversalFlags &xOther);
    Asura_ContainerTraversalFlags &operator=(const Asura_ContainerTraversalFlags &);
    void Reset();
    void Reset(const unsigned int uFlags);
    void Reset(ASURA_CONTAINER_CLASSIFICATION eClassification);
    void Reset(ASURA_CONTAINER_CLASSIFICATION eClassification, const unsigned int uFlags);
    bool CanTraverse(const Asura_ContainerTraversalFlags &xOther) const;
    void Merge(const Asura_ContainerTraversalFlags &xOther);
    void AddFlags(const unsigned int uFlags);
    void RemoveFlags(const unsigned int uFlags);
    void SetFlags(const unsigned int uFlags);
    void ResetFlags();
    unsigned int GetFlags() const;
    bool GetFlags(unsigned int &) const;
    void AddClassification(ASURA_CONTAINER_CLASSIFICATION eClassification);
    void RemoveClassification(const ASURA_CONTAINER_CLASSIFICATION);
    void SetClassificationBits(const unsigned int uClassificationBits);
    void ResetClassification();
    unsigned int GetClassificationBits() const;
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

// pdbx: 0xE4ED, 8 bytes, vtable 0x0191FC1C
class Asura_Container_Functor {
public:
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const; // vtable +0x00
    void SetDone();
    bool IsDone() const;
protected:
    /* 0x0004 */ bool m_bIsDone;
    Asura_Container_Functor();
private:
    Asura_Container_Functor(const Asura_Container_Functor &);
protected:
    virtual ~Asura_Container_Functor(); // vtable +0x04
private:
    Asura_Container_Functor &operator=(const Asura_Container_Functor &);
};

// pdbx: 0xE502, 4 bytes
class Asura_Container_Handle {
    static const unsigned int uInvalidValue;
public:
    Asura_Container_Handle();
    Asura_Container_Handle(const unsigned int);
    Asura_Container_Handle(const Asura_Container_Handle &xOther);
    Asura_Container_Handle &operator=(const Asura_Container_Handle &xOther);
    bool operator<(const Asura_Container_Handle &xOther) const;
    bool operator<=(const Asura_Container_Handle &) const;
    bool operator==(const Asura_Container_Handle &xOther) const;
    bool operator!=(const Asura_Container_Handle &) const;
    bool operator>(const Asura_Container_Handle &) const;
    bool operator>=(const Asura_Container_Handle &) const;
    Asura_Container_Handle &operator++();
    Asura_Container_Handle &operator++(int);
    bool IsInvalid() const;
    bool IsValid() const;
    unsigned int GetValue() const;
private:
    /* 0x0000 */ unsigned int m_uValue;
    void Increment(const unsigned int uAmount);
};

// pdbx: 0xE51E, 28 bytes, vtable 0x0195A9A0
class Asura_ContainerInstance {
public:
    bool CanTraverse(const Asura_ContainerTraversalFlags &xFlags) const;
    virtual void DebugRender(const unsigned int, Asura_Vector_2 &) const = 0; // vtable +0x00
    void DebugRender_DefaultBase(Asura_Vector_2 &xTextPosition, const char *szElementName, bool bOff) const;
    void SetUniqueID(const unsigned int uUniqueID);
    unsigned int GetUniqueID() const;
    bool GetFlag(const unsigned int uFlag) const;
    void SetFlag(const unsigned int uFlag);
    void ResetFlag(const unsigned int uFlag);
    void ToggleFlag(const unsigned int uFlag);
    const Asura_ContainerTraversalFlags &GetTraversalFlags() const;
protected:
    /* 0x0004 */ const Asura_Container &m_xContainer;
    /* 0x0008 */ unsigned int m_uInstanceFlags;
    /* 0x000C */ unsigned int m_uUniqueID;
    /* 0x0010 */ Asura_ContainerTraversalFlags m_xTraversalFlags;
    Asura_ContainerInstance(const Asura_Container &xContainer, const unsigned int uInstanceFlags);
private:
    Asura_ContainerInstance();
    Asura_ContainerInstance(const Asura_ContainerInstance &);
protected:
    virtual ~Asura_ContainerInstance(); // vtable +0x04
    void ResetTraversalFlags(ASURA_CONTAINER_CLASSIFICATION eClassification, const unsigned int uFlags);
    void MergeTraversalFlags(const Asura_ContainerTraversalFlags &xFlags);
private:
    Asura_ContainerInstance &operator=(const Asura_ContainerInstance &);
};
