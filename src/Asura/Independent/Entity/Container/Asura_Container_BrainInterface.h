#pragma once

#include "Core/Axon_Brain_OwnerInterface.h"

struct Asura_Blueprint_Reference;
class Asura_Bounding_Box;
class Asura_Matrix_3x3;
class Asura_MetaTag_Query;
class Asura_Quat;
class Asura_ServerEntity_Container;
class Asura_String;
class Asura_Vector_3;
class Axon_PhysicsObjectData;




















// vtable: 0x0195E720
class Asura_Container_BrainInterface : public Axon_Brain_OwnerInterface {
public:
    Asura_Container_BrainInterface(Asura_ServerEntity_Container &xContainer);

    virtual void GetGuid(unsigned int &uGuid) const;
    virtual void CanUpdateBehaviours(bool &bCanUpdate) const;
    virtual void GetBlueprintRef(Asura_Blueprint_Reference &xBPRef) const;








    virtual void GetPosition(Asura_Vector_3 &xPosition, const unsigned int uMarkerHashID) const;
    virtual bool SetPosition(const Asura_Vector_3 &xPosition, bool bShouldIgnoreCollisions);

    virtual void GetLookDirection(Asura_Vector_3 &xDirection) const;
    // match: 0x00EE7D80
    virtual void SetLookDirection(const Asura_Vector_3 &xDirection) {}
    virtual void SetLookPosition(const Asura_Vector_3 &xPosition) {} // match: 0x00EE7DC0

    virtual void GetVelocity(Asura_Vector_3 &xLinVelocity) const;
    virtual void SetVelocity(const Asura_Vector_3 &xLinVelocity, const Asura_Vector_3 &xAngVelocity);

    virtual void GetOrientation(Asura_Matrix_3x3 &xOrientation) const;
    virtual void SetOrientation(const Asura_Matrix_3x3 &xOrientation);

    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients);

    virtual void FetchCurrentMetaTagContext(Asura_MetaTag_Query &xMetaTagContext) const;

    virtual bool GetAnimLinearVelocity(Asura_Vector_3 &xVelocity) const;
    virtual bool GetAnimAngularVelocity(Asura_Vector_3 &xAxis, float &fAngle) const;
    virtual bool GetAnimMovementOffset(Asura_Vector_3 &xPosition, Asura_Quat &xOrientQ) const;


    virtual void GetPhysicsObjectType(int &iType) const;
    virtual void SetPhysicsObjectType(const int iType);
    // match: 0x00EE7E00
    virtual void EnablePhysicsCollisions(const bool bEnable) {}

    virtual bool GetBoundingBox(Asura_Bounding_Box &xBB) const;

    virtual bool GetPhysicsObjectData(Axon_PhysicsObjectData &xData) const;

    // match: 0x00EE7E40
    virtual void PlayDialogueEvent(const unsigned int uEventHashID) {}
    virtual bool IsPlayingDialogueEvent(const unsigned int uEventHashID) { return false; } // match: 0x00EE7E80
    virtual void PlaySoundEvent(const unsigned int uEventHashID) {} // match: 0x00EE7EC0
    virtual bool IsPlayingSoundEvent(const unsigned int uEventHashID) { return false; } // match: 0x00EE7F00

    virtual void GetName(Asura_String &xName) const;

private:
    /* 0x0008 */ Asura_ServerEntity_Container &m_xContainer;
};
