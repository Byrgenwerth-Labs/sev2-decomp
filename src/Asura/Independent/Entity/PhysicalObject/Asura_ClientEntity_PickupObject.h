#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Container/Asura_ContainerWrapper.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"

class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Memory_Stream;
class Asura_Container_InputState;
template <typename T> class Asura_DynamicBVH;
class Asura_Message;
class Asura_UpdateMsgData_PickupObject;
// vtable: 0x01951898
// vtable: 0x01951950
// vtable: 0x019519C0






class Asura_ClientEntity_PickupObject : virtual public Asura_ClientEntity_PhysicalObject {
    // vbase Asura_ClientEntity_PhysicalObject at 4 (vbptr offset; virtual base index in vtoff)
    // ivbase Asura_Entity at 4 (vbptr offset; virtual base index in vtoff)
    /* 0x0000 */ // vfptr (<vtshape 5> *)
public:
    static const Asura_DynamicBVH<Asura_ClientEntity_PickupObject> &GetPickupObjectBVH();
    static Asura_ClientEntity_PickupObject *FindEntity(unsigned int);
    // match: 0x00E1B670
    // Asura_ClientEntity_PickupObject::GetList
    static const Asura_Hashed_List<Asura_ClientEntity_PickupObject> *GetList() { return &s_xList; }
    void ProcessClientUpdate(const Asura_UpdateMsgData_PickupObject *pxData);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime); // vtable +0x00
    static void Reset();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void Update();
    virtual void RenderShadow();
    bool IsHidden() const;
    bool IsDropped() const;
protected:
    Asura_ClientEntity_PickupObject(unsigned short usClassification);
    virtual ~Asura_ClientEntity_PickupObject();
    void SetPickupFlags(unsigned int);
    void InitContainer();
    unsigned int CreatePFXEffect(unsigned int uTemplateHash);
    virtual void PostCreateInitialise();
    virtual void ChangeToShownState(); // vtable +0x04
    virtual void ChangeToHiddenState(); // vtable +0x08
    virtual void GetShownState(Asura_Container_InputState &xState); // vtable +0x0C




    // match: 0x00E1A7C0
    // Asura_ClientEntity_PickupObject::ShouldUseAttachment
    virtual bool ShouldUseAttachment(unsigned int uIndex) const { return true; } // vtable +0x10
    /* 0x0008 */ Asura_ContainerWrapper_ClientInstance m_xContainer;
    /* 0x0018 */ unsigned int m_uContainerHash;
    /* 0x001C */ unsigned int m_uActivePFXHandle;
    /* 0x0020 */ unsigned int m_uPickupFlags;
private:
    static Asura_Hashed_List<Asura_ClientEntity_PickupObject> s_xList;
    static Asura_DynamicBVH<Asura_ClientEntity_PickupObject> s_xBVHTree;
    static bool s_bListHasChanged;
public:
    typedef Asura_ClientEntity_PhysicalObject PARENT;
};

// guess: PickupClientEntityBVH_BBRetrievalWrapper: out-of-line functions in Asura_ClientEntity_PickupObject.cpp (1)
// pdbx: 0x1F89D, 1 bytes
class PickupClientEntityBVH_BBRetrievalWrapper {
public:
    static void GetAABB(Asura_ClientEntity_PickupObject &xEntity, Asura_Bounding_Box &xAABB);
};

// guess: PickupClientEntityBVH_Iterator: out-of-line functions in Asura_ClientEntity_PickupObject.cpp (2)
// pdbx: 0x1F884, 16 bytes
class PickupClientEntityBVH_Iterator : public Asura_Hashed_List_It<Asura_ClientEntity_PickupObject> {
public:
    PickupClientEntityBVH_Iterator(const Asura_Hashed_List<Asura_ClientEntity_PickupObject> *pxList);
    void Next();
};
