#pragma once

struct Asura_Blueprint_Reference;
class Asura_Bounding_Box;
class Asura_Entity;
class Asura_Matrix_3x3;
class Asura_MetaTag_Query;
class Asura_Quat;
class Asura_String;
class Asura_Vector_3;
class Axon_PhysicsObjectData;

// pdbx: 0x48C9, 8 bytes, vtable 0x019520B0
class Axon_Brain_OwnerInterface {
public:
    virtual ~Axon_Brain_OwnerInterface(); // vtable +0x00
    virtual void GetGuid(unsigned int &) const = 0; // vtable +0x04
    virtual void CanUpdateBehaviours(bool &) const = 0; // vtable +0x08
    virtual void GetBlueprintRef(Asura_Blueprint_Reference &) const = 0; // vtable +0x0C
    virtual void GetPosition(Asura_Vector_3 &, const unsigned int) const = 0; // vtable +0x10
    virtual bool SetPosition(const Asura_Vector_3 &, bool) = 0; // vtable +0x14
    virtual void GetLookDirection(Asura_Vector_3 &) const = 0; // vtable +0x18
    virtual void SetLookDirection(const Asura_Vector_3 &) = 0; // vtable +0x1C
    virtual void SetLookPosition(const Asura_Vector_3 &) = 0; // vtable +0x20
    virtual void GetVelocity(Asura_Vector_3 &) const = 0; // vtable +0x24
    virtual void SetVelocity(const Asura_Vector_3 &, const Asura_Vector_3 &) = 0; // vtable +0x28
    virtual void GetOrientation(Asura_Matrix_3x3 &) const = 0; // vtable +0x2C
    virtual void SetOrientation(const Asura_Matrix_3x3 &) = 0; // vtable +0x30
    virtual void TeleportTo(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const bool) = 0; // vtable +0x34
    virtual void FetchCurrentMetaTagContext(Asura_MetaTag_Query &) const = 0; // vtable +0x38
    virtual bool GetAnimLinearVelocity(Asura_Vector_3 &) const = 0; // vtable +0x3C
    virtual bool GetAnimAngularVelocity(Asura_Vector_3 &, float &) const = 0; // vtable +0x40
    virtual bool GetAnimMovementOffset(Asura_Vector_3 &, Asura_Quat &) const = 0; // vtable +0x44
    virtual bool ShouldReactToEnvironmentCollisions() const; // vtable +0x48
    virtual void SetShouldReactToEnvironmentCollisions(bool bIgnore); // vtable +0x4C
    virtual bool ShouldReactToObjectCollisions() const; // vtable +0x50
    virtual void SetShouldReactToObjectCollisions(bool bIgnore); // vtable +0x54
    virtual void GetPhysicsObjectType(int &) const = 0; // vtable +0x58
    virtual void SetPhysicsObjectType(const int) = 0; // vtable +0x5C
    virtual void EnablePhysicsCollisions(const bool) = 0; // vtable +0x60
    virtual bool GetBoundingBox(Asura_Bounding_Box &) const = 0; // vtable +0x64
    virtual bool GetPhysicsObjectData(Axon_PhysicsObjectData &) const = 0; // vtable +0x68
    virtual void PlayDialogueEvent(const unsigned int) = 0; // vtable +0x6C
    virtual bool IsPlayingDialogueEvent(const unsigned int) = 0; // vtable +0x70
    virtual void PlaySoundEvent(const unsigned int) = 0; // vtable +0x74
    virtual bool IsPlayingSoundEvent(const unsigned int) = 0; // vtable +0x78
    virtual void GetName(Asura_String &) const = 0; // vtable +0x7C
protected:
    /* 0x0004 */ const Asura_Entity *m_pxOwnerEntity;
};
