#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Vector_3;

// vtable: 0x019EC3E8
// pdbx: 0x15645, 92 bytes, vtable 0x019EC3E8
class Sniper2_ServerEntity_ViewPoint : public Asura_Entity_Server {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
protected:
    Sniper2_ServerEntity_ViewPoint(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_ViewPoint();
    // match: 0x01615AF0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
public:
    Asura_Vector_3 &GetPosition();
    const Asura_Vector_3 &GetPosition() const;
    Asura_Matrix_3x3 &GetOrientation();
    const Asura_Matrix_3x3 &GetOrientation() const;
    bool CanTrackPasserBy();
    void SetCanTrackPasserBy(bool);
    static Asura_Entity *Create(unsigned int uGuid);
    static Sniper2_ServerEntity_ViewPoint *FindEntity(unsigned int);
    static const Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint> *GetList();
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint> s_xList;
public:
private:
    /* 0x0028 */ Asura_Vector_3 m_xPosition;
    /* 0x0034 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x0058 */ bool m_bCanTrackPasserBy;
};
