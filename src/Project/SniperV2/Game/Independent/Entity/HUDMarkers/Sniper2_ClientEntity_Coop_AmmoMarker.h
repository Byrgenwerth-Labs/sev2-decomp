#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity_Renderable.h"
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;
// vtable: 0x019F0208
// vtable: 0x019F0278
// pdbx: 0x1225A, 128 bytes
class Sniper2_ClientEntity_AmmoMarker : public Asura_Entity_Renderable {
public:
    virtual ~Sniper2_ClientEntity_AmmoMarker();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime); // vtable +0x40
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void OnCreate(); // vtable +0x44
    // match: 0x016FAA80
    Asura_Vector_3 GetPosition() const { return m_xPosition; }
    static Sniper2_ClientEntity_AmmoMarker *FindEntity(const unsigned int);
    // match: 0x016FAAE0
    static Asura_Hashed_List<Sniper2_ClientEntity_AmmoMarker> *GetList() { return &s_xList; }
protected:
    Sniper2_ClientEntity_AmmoMarker(unsigned short usClassification);
    /* 0x0058 */ Asura_Vector_3 m_xPosition;
public:
    typedef Asura_Entity_Renderable PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_AmmoMarker> s_xList;
public:

    // match: 0x0164B170
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (20/21 functions MATCH, target Sniper2_ClientEntity_Coop_AmmoMarker.obj has no .rtc contributions)
    virtual void Render() {
        ASURA_ASSERT(0, "Sniper2_ClientEntity_AmmoMarker::Render must be overriden if added to render list");
    }
};
