#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Vector_3;
// vtable: 0x01955C88
// vtable: 0x01955CF8
// pdbx: 0xB149, 88 bytes
class Asura_ClientEntity_StartPoint : public Asura_Entity_Client {
protected:
    Asura_ClientEntity_StartPoint(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ClientEntity_StartPoint();
public:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    Asura_Vector_3 &GetPosition();
    // match: 0x0168AAA0
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    Asura_Matrix_3x3 &GetOrientation();
    // match: 0x0168AC60
    const Asura_Matrix_3x3 &GetOrientation() const { return m_xOrientation; }
    static Asura_Entity *CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_ClientEntity_StartPoint *FindEntity(unsigned int);
    // match: 0x0168AD40
    static const Asura_Hashed_List<Asura_ClientEntity_StartPoint> *GetList() { return &s_xList; }
protected:
    /* 0x000C */ Asura_Vector_3 m_xPosition;
    /* 0x0018 */ Asura_Matrix_3x3 m_xOrientation;
private:
    static Asura_Hashed_List<Asura_ClientEntity_StartPoint> s_xList;
};
