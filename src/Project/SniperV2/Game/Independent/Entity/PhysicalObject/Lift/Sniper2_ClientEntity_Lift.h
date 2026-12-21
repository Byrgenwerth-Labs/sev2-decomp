#pragma once

#include "Entity/PhysicalObject/Asura_ClientEntity_Lift.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
// vtable: 0x019E1710
// vtable: 0x019E17C8
// vtable: 0x019E1838
#pragma warning(push)
#pragma warning(disable : 4250)
class Sniper2_ClientEntity_Lift : public Sniper2_ClientEntity_PhysicalObject, virtual public Asura_ClientEntity_Lift {
public:
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    static Sniper2_ClientEntity_Lift *FindEntity(unsigned int);
    static const Asura_Hashed_List<Sniper2_ClientEntity_Lift> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);






















    // match: 0x01591870
    virtual void Update() { PARENT_ASURA::Update(); }
protected:
    Sniper2_ClientEntity_Lift(unsigned short usClassification);
    virtual ~Sniper2_ClientEntity_Lift();
public:
    typedef Sniper2_ClientEntity_PhysicalObject PARENT;
    typedef Asura_ClientEntity_Lift PARENT_ASURA;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_Lift> s_xList;
};
#pragma warning(pop)
