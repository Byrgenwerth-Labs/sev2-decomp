#pragma once

#include "Blackboard/Asura_Blackboard_System.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Entity/Asura_Entity.h"
#include "Network/Asura_Guid.h"

class Asura_Chunk_Stream;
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
}

// pdbx: 0x1225, 4 bytes
class Asura_Any_Type {
public:
    class AnyBase {
    public:
        virtual ~AnyBase(); // vtable +0x00
        virtual int GetType() const = 0; // vtable +0x04
        virtual const char *GetTypeDesc() const = 0; // vtable +0x08
        virtual unsigned int GetSize() const = 0; // vtable +0x0C
        virtual Asura_Any_Type::AnyBase *Clone() const = 0; // vtable +0x10
        virtual bool Equals(const Asura_Any_Type::AnyBase &) const = 0; // vtable +0x14
        static void Destroy(Asura_Any_Type::AnyBase *pxAnyBase);
    };
    template <typename T>
    class Any : public AnyBase {
    public:
        Any(const T &xValue);
        virtual int GetType() const;
        virtual const char *GetTypeDesc() const;
        virtual unsigned int GetSize() const;
        virtual AnyBase *Clone() const;
        virtual bool Equals(const AnyBase &) const;
        static AnyBase *Create(const T &xValue);
        T m_xValue;
    };
    Asura_Any_Type();
    Asura_Any_Type(const Asura_Any_Type &xRHS);
    template <typename T>
    Asura_Any_Type(const T &xValue);
private:
    Asura_Any_Type(const unsigned int);
public:
    ~Asura_Any_Type();
    Asura_Any_Type &operator=(const Asura_Any_Type &xRHS);
    template <typename T>
    Asura_Any_Type &operator=(const T &xValue);
private:
    Asura_Any_Type &operator=(const unsigned int);
public:
    bool operator==(const Asura_Any_Type &xRHS) const;
    template <typename T>
    bool CopyTo(T &xValue) const;
    template <typename T>
    T *ToPtr();
    int GetType() const;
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
private:
    /* 0x0000 */ Asura_Any_Type::AnyBase *m_pxAnyBase;
    static Asura_ResizingMempool s_x8ByteMempool;
    static Asura_ResizingMempool s_x16ByteMempool;
    static Asura_ResizingMempool s_x32ByteMempool;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};


































































































// match: 0x00DDAE70
template <typename T>
inline Asura_Any_Type::Asura_Any_Type(const T &xValue)
{
    m_pxAnyBase = Any<T>::Create(xValue);
    ASURA_ASSERT(GetType() != Asura_Any_Types::TYPE_UNKNOWN, "Asura_Any_Type::Asura_Any_Type - unknown type");
}
