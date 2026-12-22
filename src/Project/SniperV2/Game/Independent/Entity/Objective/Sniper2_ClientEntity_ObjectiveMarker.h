#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Objective/Asura_ClientEntity_ObjectiveMarker.h"
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
// vtable: 0x019F0508
// vtable: 0x019F0578
// pdbx: 0x24BFE, 136 bytes
class Sniper2_ClientEntity_ObjectiveMarker : public Asura_ClientEntity_ObjectiveMarker {
public:
    enum MARKER_TYPE {
        MARKER_DEFAULT = 0,
        MARKER_A = 1,
        MARKER_B = 2,
        MARKER_C = 3,
        MARKER_D = 4,
        MARKER_E = 5,
        MARKER_F = 6,
        MARKER_G = 7,
        MARKER_H = 8,
        MARKER_I = 9,
        MARKER_J = 10,
        MARKER_K = 11,
    };
    typedef Asura_ClientEntity_ObjectiveMarker PARENT;
protected:
    Sniper2_ClientEntity_ObjectiveMarker(unsigned short usClassification);
public:
    virtual ~Sniper2_ClientEntity_ObjectiveMarker();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    // match: 0x01702490
    Sniper2_ClientEntity_ObjectiveMarker::MARKER_TYPE GetMarkerType() const { return m_eMarkerType; }
    typedef void __cdecl Sniper2_MarkerPositionUpdateCallback(Sniper2_ClientEntity_ObjectiveMarker &);
    // match: 0x016F3A20
    static void SetPositionUpdateCallback(void (__cdecl *pfnPositionUpdateFunction)(Sniper2_ClientEntity_ObjectiveMarker &)) { s_pfnPositionUpdateCallback = pfnPositionUpdateFunction; }
    // match: 0x016FD420
    static Sniper2_ClientEntity_ObjectiveMarker *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    static Asura_Hashed_List<Sniper2_ClientEntity_ObjectiveMarker> *GetList();
private:
    /* 0x0068 */ Sniper2_ClientEntity_ObjectiveMarker::MARKER_TYPE m_eMarkerType;
    static Asura_Hashed_List<Sniper2_ClientEntity_ObjectiveMarker> s_xList;
    static void (__cdecl *s_pfnPositionUpdateCallback)(Sniper2_ClientEntity_ObjectiveMarker &);
};
