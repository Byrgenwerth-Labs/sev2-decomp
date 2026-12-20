#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Vector_3;

// pdbx: 0xB181, 92 bytes
class Sniper2_ClientEntity_ViewPoint : public Asura_Entity_Client {
protected:
    Sniper2_ClientEntity_ViewPoint(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ClientEntity_ViewPoint();
public:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    Asura_Vector_3 &GetPosition();
    const Asura_Vector_3 &GetPosition() const;
    Asura_Matrix_3x3 &GetOrientation();
    const Asura_Matrix_3x3 &GetOrientation() const;
    bool CanTrackPasserBy();
    static Asura_Entity *CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Sniper2_ClientEntity_ViewPoint *FindEntity(unsigned int uGuid);
    static const Asura_Hashed_List<Sniper2_ClientEntity_ViewPoint> *GetList();
private:
    /* 0x000C */ Asura_Vector_3 m_xPosition;
    /* 0x0018 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x003C */ bool m_bCanTrackPasserBy;
    static Asura_Hashed_List<Sniper2_ClientEntity_ViewPoint> s_xList;
};
