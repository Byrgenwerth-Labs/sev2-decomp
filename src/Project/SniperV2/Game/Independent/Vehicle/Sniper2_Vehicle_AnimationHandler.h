#pragma once

#include "Animation/Asura_Animation_BoneDataModifier.h"
#include "Collections/Asura_Collection_LinkedList.h"

class Asura_Animation;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_ClientEntity_Vehicle;
class Sniper2_Vehicle_BoneDataModifier_Tracks;

// pdbx: 0xD0F8, 20 bytes, vtable 0x01A10DFC
class Sniper2_Vehicle_AnimationHandler {
public:
    Sniper2_Vehicle_AnimationHandler(Sniper2_ClientEntity_Vehicle &xOwner);
    virtual ~Sniper2_Vehicle_AnimationHandler(); // vtable +0x00
    virtual void Initialise(); // vtable +0x04
    virtual void Shutdown(); // vtable +0x08
    virtual void UpdateSkin(); // vtable +0x0C
    virtual void Reset(); // vtable +0x10
    virtual void Update(); // vtable +0x14
    virtual void Render() const; // vtable +0x18
    virtual void HandleMessage(const Asura_Message *pxMessage); // vtable +0x1C
    Asura_Animation *GetAnimation();
    virtual void DestroyBoneDataModifiers(); // vtable +0x20
    Sniper2_ClientEntity_Vehicle &GetOwnerVehicle();
    virtual void RenderDebugInfo(); // vtable +0x24
protected:
    /* 0x0004 */ Sniper2_ClientEntity_Vehicle &m_xOwnerVehicle;
    /* 0x0008 */ Asura_Animation *m_pxAnimation;
    /* 0x000C */ unsigned int m_uOwnerGuid;
    /* 0x0010 */ unsigned int m_uSkinHash;
};

// pdbx: 0xD13D, 32 bytes, vtable 0x01A10F64
class Sniper2_Vehicle_BoneDataModifier : public Asura_Animation_BoneDataModifier {
public:
    Sniper2_Vehicle_BoneDataModifier(const Sniper2_ClientEntity_Vehicle &xOwnerVehicle, Asura_Animation *pxAnimation);
    bool DoBoneLOSTest(int iSourceBone, float &fYChange) const;
    bool DoMarkerLOSTest(unsigned int uSourceMarker, float &fYChange) const;
    float GetCompressionLimit() const;
    float GetExtensionLimit() const;
    float GetResultOffset() const;
    void SetCompressionLimit(float fLimit);
    void SetExtensionLimit(float fLimit);
    void SetResultOffset(float fOffset);
    const Sniper2_ClientEntity_Vehicle &GetOwnerVehicle() const;
protected:
    /* 0x0010 */ const Sniper2_ClientEntity_Vehicle &m_xOwnerVehicle;
    /* 0x0014 */ float m_fCompressionLimit;
    /* 0x0018 */ float m_fExtensionLimit;
    /* 0x001C */ float m_fResultOffset;
private:
    bool DoLOSTest(const Asura_Vector_3 &xWSOrigin, float &fYChange) const;
public:
    typedef Asura_Animation_BoneDataModifier PARENT;
};

// pdbx: 0xD154, 12 bytes, vtable 0x01A10FA4
class Sniper2_Vehicle_BoneDataModifier_TracksElement {
public:
    Sniper2_Vehicle_BoneDataModifier_TracksElement(const Sniper2_Vehicle_BoneDataModifier_Tracks &xOwner, Asura_Animation *pxAnimation);
    virtual ~Sniper2_Vehicle_BoneDataModifier_TracksElement(); // vtable +0x00
    virtual void UpdateGroundPosition(bool) = 0; // vtable +0x04
    virtual void UpdateWheelPositions(const Sniper2_Vehicle_BoneDataModifier_TracksElement *, const Sniper2_Vehicle_BoneDataModifier_TracksElement *) = 0; // vtable +0x08
    virtual float GetFrontRawTargetYOffset() const = 0; // vtable +0x0C
    virtual float GetBackRawTargetYOffset() const = 0; // vtable +0x10
    virtual void ModifyBones(int, int) = 0; // vtable +0x14
protected:
    /* 0x0004 */ const Sniper2_Vehicle_BoneDataModifier_Tracks &m_xOwner;
    /* 0x0008 */ Asura_Animation *m_pxAnimation;
};

// pdbx: 0xD174, 28 bytes, vtable 0x01A10FC0
class Sniper2_Vehicle_BoneDataModifier_TracksSingleWheel : public Sniper2_Vehicle_BoneDataModifier_TracksElement {
public:
    Sniper2_Vehicle_BoneDataModifier_TracksSingleWheel(const Sniper2_Vehicle_BoneDataModifier_Tracks &xOwner, Asura_Animation *pxAnimation, int iWheelBone);
    virtual void UpdateGroundPosition(bool bLOSPermitted);
    virtual void UpdateWheelPositions(const Sniper2_Vehicle_BoneDataModifier_TracksElement *pxForwardElement, const Sniper2_Vehicle_BoneDataModifier_TracksElement *pxBackwardElement);
    virtual float GetFrontRawTargetYOffset() const;
    virtual float GetBackRawTargetYOffset() const;
    virtual void ModifyBones(int iFirstBone, int iLastBone);
protected:
    /* 0x000C */ int m_iWheelBone;
    /* 0x0010 */ float m_fTargetYOffset;
    /* 0x0014 */ float m_fCurrentYOffset;
    /* 0x0018 */ float m_fWorldspaceYPos;
public:
    typedef Sniper2_Vehicle_BoneDataModifier_TracksElement PARENT;
};

// pdbx: 0xD186, 56 bytes, vtable 0x01A10FDC
class Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel : public Sniper2_Vehicle_BoneDataModifier_TracksElement {
public:
    Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel(const Sniper2_Vehicle_BoneDataModifier_Tracks &xOwner, Asura_Animation *pxAnimation, int iLinkBone, int iFrontWheelBone, int iBackWheelBone, bool bRightSideTrack);
    virtual void UpdateGroundPosition(bool bLOSPermitted);
    virtual void UpdateWheelPositions(const Sniper2_Vehicle_BoneDataModifier_TracksElement *pxForwardElement, const Sniper2_Vehicle_BoneDataModifier_TracksElement *pxBackwardElement);
    virtual float GetFrontRawTargetYOffset() const;
    virtual float GetBackRawTargetYOffset() const;
    virtual void ModifyBones(int iFirstBone, int iLastBone);
protected:
    /* 0x000C */ int m_iLinkBone;
    /* 0x0010 */ int m_iFrontWheelBone;
    /* 0x0014 */ int m_iBackWheelBone;
    /* 0x0018 */ float m_fFrontWheelTargetYOffset;
    /* 0x001C */ float m_fBackWheelTargetYOffset;
    /* 0x0020 */ float m_fFrontWheelCurrentYOffset;
    /* 0x0024 */ float m_fBackWheelCurrentYOffset;
    /* 0x0028 */ float m_fLastExtremeTargetYOffset;
    /* 0x002C */ float m_fTrailingWheelChangeDelay;
    /* 0x0030 */ float m_fLinkBoneWorldspaceYPos;
    /* 0x0034 */ bool m_bWasTravellingForwards;
    /* 0x0035 */ bool m_bRightSideTrack;
private:
    float GetVelocity() const;
public:
    typedef Sniper2_Vehicle_BoneDataModifier_TracksElement PARENT;
};

// guess: Sniper2_Vehicle_BoneDataModifier_Tracks: out-of-line functions in Sniper2_Vehicle_AnimationHandler.cpp (5)
// pdbx: 0xD162, 72 bytes, vtable 0x01A10F78
class Sniper2_Vehicle_BoneDataModifier_Tracks : public Sniper2_Vehicle_BoneDataModifier {
public:
    Sniper2_Vehicle_BoneDataModifier_Tracks(const Sniper2_ClientEntity_Vehicle &xOwnerVehicle, Asura_Animation *pxAnimation);
    virtual ~Sniper2_Vehicle_BoneDataModifier_Tracks();
    void AddSingleWheel(int iWheelBone);
    void AddPairedWheel(int iLinkBone, int iFrontWheelBone, int iBackWheelBone, bool bRightSideTrack);
    virtual void UpdateBoneData(const int iFirstBone, const int iLastBone);
private:
    /* 0x0020 */ Asura_Collection_LinkedList<Sniper2_Vehicle_BoneDataModifier_TracksElement *> m_xElementList;
    /* 0x0040 */ int m_iLeastBoneIndex;
    /* 0x0044 */ int m_iGreatestBoneIndex;
public:
    typedef Sniper2_Vehicle_BoneDataModifier PARENT;
};
