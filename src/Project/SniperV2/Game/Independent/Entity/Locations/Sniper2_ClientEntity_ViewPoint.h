#pragma once
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Spawners/Asura_ClientEntity_StartPoint.h"
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Vector_3;
// vtable: 0x019EC198
// vtable: 0x019EC208
// pdbx: 0xB181, 92 bytes
class Sniper2_ClientEntity_ViewPoint : public Asura_Entity_Client {
protected:
    Sniper2_ClientEntity_ViewPoint(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ClientEntity_ViewPoint();
public:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x017947A0
    Asura_Vector_3 &GetPosition() { return m_xPosition; }
    // match: 0x01796CB0
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x017947E0
    Asura_Matrix_3x3 &GetOrientation() { return m_xOrientation; }
    // match: 0x01796CF0
    const Asura_Matrix_3x3 &GetOrientation() const { return m_xOrientation; }
    // match: 0x01794820
    bool CanTrackPasserBy() { return m_bCanTrackPasserBy; }
    static Asura_Entity *CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    // match: 0x01794860
    static Sniper2_ClientEntity_ViewPoint *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
    // match: 0x017948C0
    static const Asura_Hashed_List<Sniper2_ClientEntity_ViewPoint> *GetList() { return &s_xList; }
private:
    /* 0x000C */ Asura_Vector_3 m_xPosition;
    /* 0x0018 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x003C */ bool m_bCanTrackPasserBy;
    static Asura_Hashed_List<Sniper2_ClientEntity_ViewPoint> s_xList;
};
