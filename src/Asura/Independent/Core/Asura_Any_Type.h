#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Core/Asura_Mempool.h"
#include "Entity/Asura_Entity.h"
#include "Network/Asura_Guid.h"

class Asura_Any_Type;
class Asura_Blackboard_Fetcher;
struct Asura_Blackboard_Var_Ref;
class Asura_Chunk_Stream;
struct Asura_Blueprint_Param_Reference;
struct Asura_Blueprint_Reference;
struct Asura_Hash_ID_Wrapper;
class Asura_Quat;
class Asura_ResizingMempool;
class Asura_String;
class Asura_Vector_3;
// guess: Asura_Any_Types::Type: read by 705 modules; narrowest common header (705 readers)
namespace Asura_Any_Types {
// pdbx: 0x10A7, 4 bytes
enum Type {
    TYPE_NONE = 0,
    TYPE_UNKNOWN = 1,
    TYPE_INT = 2,
    TYPE_FLOAT = 3,
    TYPE_BOOLEAN = 4,
    TYPE_VECTOR_3 = 6,
    TYPE_BP_REF = 7,
    TYPE_BP_PARAM_REF = 8,
    TYPE_USHORT = 9,
    TYPE_UCHAR = 10,
    TYPE_GUID_WRAPPER = 11,
    TYPE_HASH_ID_WRAPPER = 12,
    TYPE_BLACKBOARD_VAR_REF = 13,
    TYPE_GUID_AND_TYPE = 14,
    TYPE_QUAT = 16,
    TYPE_ENUM_WRAPPER = 17,
    TYPE_ARRAY = 18,
    TYPE_BBD_FETCHER = 19,
    TYPE_BEGIN_PROJECT_TYPES = 1000,
};































// match: 0x01621250
template <typename T> inline int GetThisType() { return TYPE_UNKNOWN; }
// match: 0x00C04570
template <> inline int GetThisType<int>() { return TYPE_INT; }
// match: 0x00B6B4F0
template <> inline int GetThisType<float>() { return TYPE_FLOAT; }
// match: 0x00C046E0
template <> inline int GetThisType<bool>() { return TYPE_BOOLEAN; }
// match: 0x00B6B3B0
template <> inline int GetThisType<Asura_Vector_3>() { return TYPE_VECTOR_3; }
// match: 0x00C86250
template <> inline int GetThisType<Asura_Blueprint_Reference>() { return TYPE_BP_REF; }
// match: 0x00C82100
template <> inline int GetThisType<Asura_Blueprint_Param_Reference>() { return TYPE_BP_PARAM_REF; }
// match: 0x00C865B0
template <> inline int GetThisType<unsigned short>() { return TYPE_USHORT; }
// match: 0x00C868A0
template <> inline int GetThisType<unsigned char>() { return TYPE_UCHAR; }
// match: 0x00C86B90
template <> inline int GetThisType<Asura_Guid_Wrapper>() { return TYPE_GUID_WRAPPER; }
// match: 0x00C04860
template <> inline int GetThisType<Asura_Hash_ID_Wrapper>() { return TYPE_HASH_ID_WRAPPER; }
// match: 0x00C86E90
template <> inline int GetThisType<Asura_Blackboard_Var_Ref>() { return TYPE_BLACKBOARD_VAR_REF; }
// match: 0x00C82550
template <> inline int GetThisType<Asura_GuidAndUserData>() { return TYPE_GUID_AND_TYPE; }
// match: 0x00C87540
template <> inline int GetThisType<Asura_Quat>() { return TYPE_QUAT; }
// match: 0x00C878F0
template <> inline int GetThisType<Asura_Enum_Wrapper>() { return TYPE_ENUM_WRAPPER; }
// match: 0x00C87C60
template <> inline int GetThisType<Asura_Collection_Vector<Asura_Any_Type> >() { return TYPE_ARRAY; }
// match: 0x00D76250
template <> inline int GetThisType<Asura_Blackboard_Fetcher>() { return TYPE_BBD_FETCHER; }

template <typename T> inline const char *GetTypeDesc() { return "Unknown"; }
// match: 0x00C04F10
template <> inline const char *GetTypeDesc<int>() { return "Int"; }
// match: 0x00B6C030
template <> inline const char *GetTypeDesc<float>() { return "Float"; }
// match: 0x00C051B0
template <> inline const char *GetTypeDesc<bool>() { return "Bool"; }
// match: 0x00B6B910
template <> inline const char *GetTypeDesc<Asura_Vector_3>() { return "Vector"; }
// match: 0x00C862E0
template <> inline const char *GetTypeDesc<Asura_Blueprint_Reference>() { return "Blueprint"; }
// match: 0x00C82190
template <> inline const char *GetTypeDesc<Asura_Blueprint_Param_Reference>() { return "Blueprint Param"; }
// match: 0x00C86640
template <> inline const char *GetTypeDesc<unsigned short>() { return "U Short"; }
// match: 0x00C86930
template <> inline const char *GetTypeDesc<unsigned char>() { return "U Char"; }
// match: 0x00C86C20
template <> inline const char *GetTypeDesc<Asura_Guid_Wrapper>() { return "Guid"; }
// match: 0x00C05470
template <> inline const char *GetTypeDesc<Asura_Hash_ID_Wrapper>() { return "Hash ID"; }
// match: 0x00C86F20
template <> inline const char *GetTypeDesc<Asura_Blackboard_Var_Ref>() { return "Blackboard Var"; }
// match: 0x00C87250
template <> inline const char *GetTypeDesc<Asura_GuidAndUserData>() { return "Object"; }
// match: 0x00C875D0
template <> inline const char *GetTypeDesc<Asura_Quat>() { return "Orientation"; }
// match: 0x00C87980
template <> inline const char *GetTypeDesc<Asura_Enum_Wrapper>() { return "Enumeration"; }
// match: 0x00C87CF0
template <> inline const char *GetTypeDesc<Asura_Collection_Vector<Asura_Any_Type> >() { return "Set"; }
// match: 0x00E66360
template <> inline const char *GetTypeDesc<Asura_Blackboard_Fetcher>() { return "Blackboard Fetcher"; }
}






































#include "Core/Asura_MemoryManagement_DebugOff.h"
class Asura_Any_Type {
public:
    class AnyBase;
    template <typename T> class Any;
    // match: 0x00B5EBE0
    Asura_Any_Type() : m_pxAnyBase(NULL) {
    }





    // match: 0x00C8A300
    Asura_Any_Type(const Asura_Any_Type &xRHS) : m_pxAnyBase((xRHS.m_pxAnyBase != NULL) ? xRHS.m_pxAnyBase->Clone() : NULL) {
    }
private:
    Asura_Any_Type(const unsigned int);
    Asura_Any_Type &operator=(const unsigned int);
public:
    // match: 0x00DDAE70
    template <typename T>
    Asura_Any_Type(const T &xValue) : m_pxAnyBase(Any<T>::Create(xValue)) {
        ASURA_ASSERT(GetType() != Asura_Any_Types::TYPE_UNKNOWN, "Asura_Any_Type::Asura_Any_Type - unknown type");
    }
    // match: 0x00B5EC30
    ~Asura_Any_Type()
    {
        if (m_pxAnyBase != NULL)
        {
            AnyBase::Destroy(m_pxAnyBase);
            m_pxAnyBase = NULL;
        }
    }
    // match: 0x00C7AE00
    Asura_Any_Type &operator=(const Asura_Any_Type &xRHS)
    {
        if (m_pxAnyBase != xRHS.m_pxAnyBase)
        {
            if (m_pxAnyBase != NULL)
            {
                AnyBase::Destroy(m_pxAnyBase);
            }
            if (xRHS.m_pxAnyBase != NULL)
            {
                m_pxAnyBase = xRHS.m_pxAnyBase->Clone();
            }
            else
            {
                m_pxAnyBase = NULL;
            }
        }
        return *this;
    }
    // match: 0x00B6B530
    template <typename T> Asura_Any_Type &operator=(const T &xValue) {
        if (m_pxAnyBase != NULL)
        {

            if (m_pxAnyBase->GetType() == Asura_Any_Types::GetThisType<T>())
            {
                Any<T> *pxAny = static_cast<Any<T> *>(m_pxAnyBase);
                pxAny->m_xValue = xValue;
                return *this;
            }
            else
            {
                AnyBase::Destroy(m_pxAnyBase);
            }
        }

        m_pxAnyBase = Any<T>::Create(xValue);
        ASURA_ASSERT(GetType() != Asura_Any_Types::TYPE_UNKNOWN, "Asura_Any_Type::operator= - unknown type");
        return *this;
    }
    // match: 0x00C7E6A0
    bool operator==(const Asura_Any_Type &xRHS) const
    {
        if (m_pxAnyBase != NULL && xRHS.m_pxAnyBase != NULL)
        {
            return m_pxAnyBase->Equals(*xRHS.m_pxAnyBase);
        }
        else
        {
            return m_pxAnyBase == xRHS.m_pxAnyBase;
        }
    }
    // match: 0x00B6B3F0
    int GetType() const { return (m_pxAnyBase != NULL) ? m_pxAnyBase->GetType() : Asura_Any_Types::TYPE_NONE; }







    // match: 0x00B6B340
    template <typename T> bool TypesMatch(const T &xValue) const { return Asura_Any_Types::GetThisType<T>() == GetType(); }














    // match: 0x00B6AD60
    template <typename T>
    bool CopyTo(T &xValue) const
    {
        if (!TypesMatch(xValue))
        {
            return false;
        }

        xValue = static_cast<const Any<T> *>(m_pxAnyBase)->m_xValue;
        return true;
    }
    // match: 0x00C818F0
    template <typename T> T *ToPtr()
    {

        return (GetType() == Asura_Any_Types::GetThisType<T>()) ? &static_cast<Any<T> *>(m_pxAnyBase)->m_xValue : NULL;
    }
    // match: 0x00C89BD0
    template <typename T> const T *ToPtr() const
    {

        return (GetType() == Asura_Any_Types::GetThisType<T>()) ? &static_cast<const Any<T> *>(m_pxAnyBase)->m_xValue : NULL;
    }


    void InitialiseToType(Asura_Any_Types::Type eType);
    const char *GetTypeDesc() const;
    void Clear();
    void ResetValue();
    bool IsEmpty() const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void OldReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void AppendToString(Asura_String &xString) const;
    static const Asura_Any_Type s_xEmpty;







    // vtable: 0x0191CCCC
    class AnyBase {
    public:



        // match: 0x00B6BBD0
        virtual ~AnyBase() {} // vtable +0x00
        virtual int GetType() const = 0; // vtable +0x04
        virtual const char *GetTypeDesc() const = 0; // vtable +0x08
        virtual unsigned int GetSize() const = 0; // vtable +0x0C
        virtual Asura_Any_Type::AnyBase *Clone() const = 0; // vtable +0x10
        virtual bool Equals(const Asura_Any_Type::AnyBase &) const = 0; // vtable +0x14

        // match: 0x00B5ECA0
        static void Destroy(Asura_Any_Type::AnyBase *pxAnyBase)
        {
            const unsigned int uSize = pxAnyBase->GetSize();
            pxAnyBase->~AnyBase();
            if (uSize <= 8u)
            {
                s_x8ByteMempool.Deallocate(pxAnyBase);
            }
            else if (uSize <= 16u)
            {
                s_x16ByteMempool.Deallocate(pxAnyBase);
            }
            else if (uSize <= 32u)
            {
                s_x32ByteMempool.Deallocate(pxAnyBase);
            }
            else
            {
                ASURA_ASSERT(false, "AnyBase::Destroy - attempting to deallocate memory that can't fit in any of our mempools.");
            }
        }
    };
    // vtable: 0x0191CCA8, 0x0191CCE8, 0x01924BE0, 0x01924C00, 0x01924C24, 0x01931018, 0x01931284, 0x019312AC
    // vtable: 0x019312D4, 0x019312F8, 0x0193131C, 0x0193134C, 0x01931370, 0x0193139C, 0x019313C8, 0x01955AE0, 0x019ED47C
    template <typename T> class Any : public AnyBase { public:
        // match: 0x00B6B7F0
        Any(const T &xValue) : m_xValue(xValue) {}
        // match: 0x00B6B870
        virtual int GetType() const { return Asura_Any_Types::GetThisType<T>(); }
        // match: 0x00B6B8C0
        virtual const char *GetTypeDesc() const { return Asura_Any_Types::GetTypeDesc<T>(); }
        // match: 0x00B6B950
        virtual unsigned int GetSize() const { return sizeof(Any<T>); }
        // match: 0x00B6B990
        virtual AnyBase *Clone() const { return Create(m_xValue); }
        // match: 0x00B6B9F0
        virtual bool Equals(const AnyBase &xRHS) const {
            if (xRHS.GetType() == GetType()) {
                const Any<T> *pxAny = static_cast<const Any<T> *>(&xRHS);
                return m_xValue == pxAny->m_xValue;
            } else {
                return false;
            }
        }
        // match: 0x00B6B670
        static AnyBase *Create(const T &xValue) {
            void *pMemory;
            const unsigned int uSize = sizeof(Any<T>);
            if (uSize <= 8u)
            {
                pMemory = s_x8ByteMempool.Allocate();
            }
            else if (uSize <= 16u)
            {
                pMemory = s_x16ByteMempool.Allocate();
            }
            else if (uSize <= 32u)
            {
                pMemory = s_x32ByteMempool.Allocate();
            }
            else
            {
                ASURA_ASSERT(false, "Any< T >::Create - need to add a larger mempool to support types of this size");
                pMemory = NULL;
            }
            return (pMemory != NULL) ? new (pMemory) Any<T>(xValue) : NULL;
        }
        T m_xValue;
    };
private:
    /* 0x0000 */ Asura_Any_Type::AnyBase *m_pxAnyBase;
    static Asura_ResizingMempool s_x8ByteMempool;
    static Asura_ResizingMempool s_x16ByteMempool;
    static Asura_ResizingMempool s_x32ByteMempool;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1u;
};
#include "Core/Asura_MemoryManagement_DebugOn.h"

Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Any_Type &xValue);
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_Any_Type &xValue);
