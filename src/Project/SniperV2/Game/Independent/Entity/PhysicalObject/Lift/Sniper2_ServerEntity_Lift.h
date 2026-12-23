#pragma once
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_Lift.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
// vtable: 0x019E1A5C
// vtable: 0x019E1A60
// pdbx: 0x24DA0, 308 bytes
#pragma warning(push)
#pragma warning(disable : 4250)
class Sniper2_ServerEntity_Lift : public Sniper2_ServerEntity_PhysicalObject, virtual public Asura_ServerEntity_Lift {
public:
    struct ChunkData {
        enum {
            CURRENT_VERSION = 0,
        };
    };
















    // match: 0x0150EC50
    static Asura_Entity *Create(unsigned int uGUID) { return new Sniper2_ServerEntity_Lift(AsuraEntityClass_Lift, uGUID); }
    static Sniper2_ServerEntity_Lift *FindEntity(unsigned int);
    static const Asura_Hashed_List<Sniper2_ServerEntity_Lift> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool GetHasCreateMessage() const;
protected:
    Sniper2_ServerEntity_Lift(unsigned short usClassification, unsigned int uGUID);
    virtual ~Sniper2_ServerEntity_Lift();
    virtual void MakeClientUpdateMessage();
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_Lift> s_xList;
public:
    typedef Sniper2_ServerEntity_PhysicalObject PARENT;
    typedef Asura_ServerEntity_Lift PARENT_ASURA;
};
#pragma warning(pop)







// match: 0x01592830
inline bool Sniper2_ServerEntity_Lift::GetHasCreateMessage() const { return false; }
