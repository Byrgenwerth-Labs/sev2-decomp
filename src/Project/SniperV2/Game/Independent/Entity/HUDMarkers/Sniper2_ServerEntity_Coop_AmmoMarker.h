#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Vector_3;

// vtable: 0x019F0468
// pdbx: 0x14A04, 52 bytes, vtable 0x019F0468
class Sniper2_ServerEntity_AmmoMarker : public Asura_Entity_Server {
public:
    virtual ~Sniper2_ServerEntity_AmmoMarker();
    static Sniper2_ServerEntity_AmmoMarker *FindEntity(const unsigned int);
    static void Create(unsigned int, Asura_Chunk_Stream &);
    // match: 0x0164C2A0
    virtual bool CanBeSavedToChunk() const { return true; }
    // match: 0x0164C2E0
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const; // vtable +0x7C
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void SetPosition(const Asura_Vector_3 &);
    Asura_Vector_3 GetPosition() const;
    static Asura_Entity *Create(const unsigned int uGuid) { return new Sniper2_ServerEntity_AmmoMarker(uGuid); } // match: 0x0150E8E0
    static Asura_Hashed_List<Sniper2_ServerEntity_AmmoMarker> *GetList();
protected:
    Sniper2_ServerEntity_AmmoMarker(const unsigned int uGuid);
    /* 0x0028 */ Asura_Vector_3 m_xPosition;
public:
    typedef Asura_Entity_Server PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION;
    static Asura_Hashed_List<Sniper2_ServerEntity_AmmoMarker> s_xList;
};
