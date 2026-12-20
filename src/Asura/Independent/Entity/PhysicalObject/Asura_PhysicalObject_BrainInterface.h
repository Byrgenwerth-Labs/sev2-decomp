#pragma once

#include "Core/Axon_Brain_OwnerInterface.h"

struct Asura_Blueprint_Reference;
class Asura_Bounding_Box;
class Asura_ClientEntity_PhysicalObject;
class Asura_Matrix_3x3;
class Asura_MetaTag_Query;
class Asura_Quat;
class Asura_ServerEntity_PhysicalObject;
class Asura_String;
class Asura_Vector_3;
class Axon_PhysicsObjectData;

// vtable: 0x01952010
class Asura_PhysicalObject_BrainInterface : public Axon_Brain_OwnerInterface {
public:
    Asura_PhysicalObject_BrainInterface(Asura_ServerEntity_PhysicalObject &xPhyObj);
    virtual void GetGuid(unsigned int &uGuid) const;
    virtual void CanUpdateBehaviours(bool &bCanUpdate) const;
    virtual void GetBlueprintRef(Asura_Blueprint_Reference &xBPRef) const;
    virtual void GetPosition(Asura_Vector_3 &xPosition, const unsigned int uMarkerHashID) const;
    virtual bool SetPosition(const Asura_Vector_3 &xPosition, bool bShouldIgnoreCollisions);
    virtual void GetLookDirection(Asura_Vector_3 &xDirection) const;
    virtual void SetLookDirection(const Asura_Vector_3 &xDirection);
    virtual void SetLookPosition(const Asura_Vector_3 &xPosition);
    virtual void GetVelocity(Asura_Vector_3 &xLinVelocity) const;
    virtual void SetVelocity(const Asura_Vector_3 &xLinVelocity, const Asura_Vector_3 &xAngVelocity);
    virtual void GetOrientation(Asura_Matrix_3x3 &xOrientation) const;
    virtual void SetOrientation(const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients);
    virtual void FetchCurrentMetaTagContext(Asura_MetaTag_Query &xMetaTagContext) const;
    virtual bool GetAnimLinearVelocity(Asura_Vector_3 &xVelocity) const;
    virtual bool GetAnimAngularVelocity(Asura_Vector_3 &xAxis, float &fAngle) const;
    virtual bool GetAnimMovementOffset(Asura_Vector_3 &xPosition, Asura_Quat &xOrientQ) const;
    bool GetMarkerLocationFromHash(const unsigned int uMarkerHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientMat, bool bUseWorldSpace, int iAttachmentID) const;
    virtual bool ShouldReactToEnvironmentCollisions() const;
    virtual void SetShouldReactToEnvironmentCollisions(bool bIgnore);
    virtual bool ShouldReactToObjectCollisions() const;
    virtual void SetShouldReactToObjectCollisions(bool bIgnore);
    virtual void GetPhysicsObjectType(int &iType) const;
    virtual void SetPhysicsObjectType(const int iType);
    virtual void EnablePhysicsCollisions(const bool bEnable);
    virtual bool GetBoundingBox(Asura_Bounding_Box &xBB) const;
    virtual bool GetPhysicsObjectData(Axon_PhysicsObjectData &xData) const;
    virtual void PlayDialogueEvent(const unsigned int uEventHashID);
    virtual bool IsPlayingDialogueEvent(const unsigned int uEventHashID);
    virtual void PlaySoundEvent(const unsigned int uEventHashID);
    virtual bool IsPlayingSoundEvent(const unsigned int uEventHashID);
    virtual void GetName(Asura_String &xName) const;
protected:
    virtual void UpdateClient() const; // vtable +0x80
    Asura_ServerEntity_PhysicalObject &GetServer();
    // match: 0x00E2A830
    const Asura_ServerEntity_PhysicalObject &GetServer() const { return m_xPhyObj; }
    // match: 0x00E29550
    Asura_ClientEntity_PhysicalObject *GetClient() const { UpdateClient(); return m_pxClient; }
    /* 0x0008 */ mutable Asura_ClientEntity_PhysicalObject *m_pxClient;
    /* 0x000C */ mutable unsigned int m_uClientUpdateFrameStamp;
private:
    /* 0x0010 */ Asura_ServerEntity_PhysicalObject &m_xPhyObj;
};
