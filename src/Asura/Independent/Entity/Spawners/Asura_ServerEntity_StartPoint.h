#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Vector_3;

// vtable: 0x01955EC0
// pdbx: 0x140DA, 88 bytes, vtable 0x01955EC0
class Asura_ServerEntity_StartPoint : public Asura_Entity_Server {
public:
    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
protected:
    Asura_ServerEntity_StartPoint(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_StartPoint();
    // match: 0x00E68520
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
public:
    Asura_Vector_3 &GetPosition();
    const Asura_Vector_3 &GetPosition() const;
    Asura_Matrix_3x3 &GetOrientation();
    const Asura_Matrix_3x3 &GetOrientation() const;
    static Asura_Entity *Create(unsigned int uGuid);
    static Asura_ServerEntity_StartPoint *FindEntity(unsigned int uGuid);
    // match: 0x0168AD80
    static const Asura_Hashed_List<Asura_ServerEntity_StartPoint> *GetList() { return &s_xList; }
protected:
    /* 0x0028 */ Asura_Vector_3 m_xPosition;
    /* 0x0034 */ Asura_Matrix_3x3 m_xOrientation;
public:
    typedef Asura_Entity_Server PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_StartPoint> s_xList;
};
// match: 0x00E67770
inline const Asura_Vector_3 &Asura_ServerEntity_StartPoint::GetPosition() const
{
    return m_xPosition;
}

// match: 0x00E677B0
inline const Asura_Matrix_3x3 &Asura_ServerEntity_StartPoint::GetOrientation() const
{
    return m_xOrientation;
}

// match: 0x00E677F0
inline Asura_ServerEntity_StartPoint *Asura_ServerEntity_StartPoint::FindEntity(unsigned int uGuid)
{
    return s_xList.FindEntity(uGuid, true);
}
