#pragma once

class Asura_Animation;
class Asura_AnimationAttachment_RenderCB;
class Asura_Hierarchy_Bone_RestFrame;
class Asura_Hierarchy_Skin;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Quat;
class Asura_Vector_3;

// 0x5F60: 100 bytes, unique name VAsura_AnimationAttachment@@, property 0x0236
class Asura_AnimationAttachment {
public:
    virtual ~Asura_AnimationAttachment();
    virtual bool LinkAttachment(Asura_Animation *, const char *, bool);
    virtual bool LinkAttachment(Asura_Animation *, unsigned int, bool);
    void UnlinkAttachment(bool);
    virtual void UnlinkAttachment();
    virtual bool MoveAttachment(Asura_Animation *, unsigned int, bool);
    virtual bool MoveAttachment(Asura_Animation *, const char *, bool);
    virtual bool LinkAttachment_BoneRelative(Asura_Animation *, const Asura_Vector_3 &, const Asura_Quat &, int, bool);
    virtual bool NeedsDeleting() const;
    virtual void OnParentVisibilityChanged(bool);
    virtual void OnParentTeleport();
    void SetID(int);
    int GetID() const;
    void SetCanBeTestedForLOS(const bool);
    bool CanBeTestedForLOS() const;
    virtual bool LOSTest(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *) = 0;
    void SetDeleteAttachedObjectWithParent(bool);
    void SetDeleteWhenUnlinked(bool);
    bool GetPosition(Asura_Vector_3 *, Asura_Matrix_3x3 *) const;
    bool GetParentRelativePosition(Asura_Vector_3 *, Asura_Matrix_3x3 *) const;
    bool GetWorldRelativePosition(Asura_Vector_3 *, Asura_Matrix_3x3 *) const;
    void SetWorldRelativeOrientation(const Asura_Quat &);
    void SetWorldRelativeOrientation(const Asura_Matrix_3x3 &);
    void SetWorldRelativePosition(const Asura_Vector_3 &);
    void ClearOrientationOverride();
    void ClearPositionOverride();
    void SetMarkerPointOffset(const Asura_Vector_3 &, const Asura_Quat &);
    void ClearMarkerPointOffset();
    virtual Asura_Animation *GetAttachedAnimation() const;
    const Asura_AnimationAttachment *GetNextAttachment() const;
    Asura_AnimationAttachment *GetNextAttachment();
    Asura_Animation *GetParentAnimation() const;
    virtual void Update(float, bool);
protected:
    virtual void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
public:
    void Render(unsigned int);
protected:
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool, const unsigned int) const;
public:
    void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool) const;
    virtual void DebugRenderMarkerPoints();
    virtual void SetAlpha(float, bool);
    virtual void SetRGB(float, float, float, bool);
    int GetMarkerPointIndex() const;
    void SetMarkerPointIndex(int);
    unsigned int GetMarkerPointSkinIndex() const;
    void SetMarkerPointSkinIndex(unsigned int);
    virtual int GetBoneID() const;
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    void UpdateTightBoundingSphere(Asura_Vector_3 &, float &) const;
    void UpdateCoarseBoundingSphere(Asura_Vector_3 &, float &) const;
    bool IsLinked() const;
    void SetRenderFlagsToAdd(const unsigned int);
    void SetRenderFlagsToRemove(const unsigned int);
    unsigned int GetRenderFlagsToAdd() const;
    unsigned int GetRenderFlagsToRemove() const;
    void AddRenderFlags(const unsigned int);
    void RemoveRenderFlags(const unsigned int);
    void InvalidateFrameStamp();
    virtual unsigned int GetClassHash() const = 0;
protected:
    Asura_AnimationAttachment(const Asura_AnimationAttachment *);
    Asura_AnimationAttachment();
    virtual bool GetTightBoundingSphere(Asura_Vector_3 &, float &) const;
    virtual bool GetCoarseBoundingSphere(Asura_Vector_3 &, float &) const;
    void SetCachedPositionAndOrient(const Asura_Vector_3 &, const Asura_Quat &, bool) const;
    bool ArePositionAndOrientCached() const;
    void ApplyAnimationMovementOffset(Asura_Animation *) const;
    virtual void OnParentDeletion();
    /* 0x0004 */ Asura_Animation *m_pxParentAnimation;
    /* 0x0008 */ Asura_AnimationAttachment *m_pxNextAttachment;
    /* 0x000C */ int m_iMarkerPointIndex;
    /* 0x0010 */ unsigned int m_uMarkerPointSkinIndex;
    /* 0x0014 */ Asura_Vector_3 m_xMarkerOffsetPos;
    /* 0x0020 */ Asura_Quat m_xMarkerOffsetOrient;
    /* 0x0030 */ int m_iID;
private:
    /* 0x0034 */ Asura_Vector_3 m_xCachedPos;
    /* 0x0040 */ Asura_Quat m_xCachedOrient;
    /* 0x0050 */ unsigned int m_uCachedFrameStamp;
protected:
    /* 0x0054 */ unsigned int m_uFrameNumberStamp;
    /* 0x0058:0 */ unsigned int m_uDeleteWhenUnlinked : 1;
    /* 0x0058:1 */ unsigned int m_uDeleteAttachedObjectWithParent : 1;
    /* 0x0058:2 */ unsigned int m_uCanBeTestedForLOS : 1;
    /* 0x0058:3 */ unsigned int m_uWorldOrientOverride : 1;
    /* 0x0058:4 */ unsigned int m_uWorldPosOverride : 1;
    /* 0x0058:5 */ unsigned int m_uUseMarkerOffset : 1;
    /* 0x0058:6 */ unsigned int m_uWorldRelative : 1;
    /* 0x005C */ unsigned int m_uRenderFlagsToAdd;
    /* 0x0060 */ unsigned int m_uRenderFlagsToRemove;
};

class ApplyForceMsg_ImpulseData;
class Asura_ClientContainerInstance;
class Asura_Container_InputState;
class Asura_ContainerInterface_ClientInstance;

// 0x5FEF: 112 bytes, unique name VAsura_AnimationAttachment_Animation@@, property 0x0236
class Asura_AnimationAttachment_Animation : public Asura_AnimationAttachment {
public:
    typedef Asura_AnimationAttachment PARENT;
    Asura_AnimationAttachment_Animation(const Asura_AnimationAttachment_Animation *);
    Asura_AnimationAttachment_Animation(Asura_Animation *, bool);
    virtual ~Asura_AnimationAttachment_Animation();
    virtual bool LinkAttachment(Asura_Animation *, unsigned int, bool);
    virtual bool LinkAttachment(Asura_Animation *, const char *, bool);
    virtual void UnlinkAttachment();
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool, const unsigned int) const;
    virtual void DebugRenderMarkerPoints();
    virtual bool LOSTest(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    virtual Asura_Animation *GetAttachedAnimation() const;
    virtual void Update(float, bool);
    virtual void SetAlpha(float, bool);
    virtual void SetRGB(float, float, float, bool);
    virtual void SetSkin(unsigned int);
    virtual void OnParentVisibilityChanged(bool);
    virtual void OnParentTeleport();
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    void SetDeleteAnimOnUnlink(bool);
    void SetUseMovementOffset(bool);
    void SetUpdateTimeOverride(float);
    unsigned int GetSkinHashID() const;
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
protected:
    virtual void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
    virtual bool GetTightBoundingSphere(Asura_Vector_3 &, float &) const;
    virtual bool GetCoarseBoundingSphere(Asura_Vector_3 &, float &) const;
    virtual void OnParentDeletion();
    /* 0x0064 */ Asura_Animation *m_pxAnimation;
    /* 0x0068 */ bool m_bShouldDeleteAnimation;
    /* 0x0069 */ bool m_bUseMovementOffset;
    /* 0x006C */ float m_fUpdateTimeOverride;
};
// pdbx: 0x6098, 108 bytes
class Asura_AnimationAttachment_PFX : public Asura_AnimationAttachment {
public:
    Asura_AnimationAttachment_PFX(const Asura_AnimationAttachment_PFX *pxOther);
    Asura_AnimationAttachment_PFX(unsigned int uPFXHash, unsigned short usFlags, unsigned int uOwnerGuid);
    Asura_AnimationAttachment_PFX(unsigned int uEffectGuid, bool bDeleteWhenFinished);
    virtual ~Asura_AnimationAttachment_PFX();
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *pxAnim);
    virtual void Update(float fTimeslice, bool bVisible);
    virtual bool NeedsDeleting() const;
    virtual void OnParentVisibilityChanged(bool bVisible);
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxRestFrame, const Asura_Hierarchy_Skin *pxSkin, bool bFlag) const;
    // match: 0x015BF210
    void SetDeleteWhenFinished(bool bSet) { m_uDeleteWhenFinished = bSet ? 1 : 0; }
    void SetStartOnFirstUpdate(bool bStart);
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
protected:
    virtual void Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, unsigned int uFlags);
    /* 0x0064 */ unsigned int m_uEffectGuid;
    /* 0x0068:0 */ unsigned int m_uDeleteWhenFinished : 1;
    /* 0x0068:1 */ unsigned int m_uStartOnFirstUpdate : 1;
};

#include "Entity/Container/Asura_ContainerState.h"

// pdbx: 0x6107, 108 bytes
class Asura_AnimationAttachment_ContainerData {
public:
    Asura_AnimationAttachment_ContainerData(const Asura_AnimationAttachment_ContainerData &);
    Asura_AnimationAttachment_ContainerData(unsigned int, const Asura_Container_InputState &, unsigned int);
    ~Asura_AnimationAttachment_ContainerData();
    bool IsOff() const;
    const Asura_Container_InputState &GetInputState() const;
    unsigned int GetContainerHash() const;
    unsigned int GetOwnerGuid() const;
    void OnParentVisibilityChanged(bool, Asura_AnimationAttachment *);
    void ChangeState(const Asura_Container_InputState &, Asura_AnimationAttachment *);
    bool LOSTest(const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
    void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool, const unsigned int) const;
    void RegisterShadow(bool, bool);
    bool GetTightBoundingSphere(Asura_Vector_3 &, float &) const;
    bool GetCoarseBoundingSphere(Asura_Vector_3 &, float &) const;
    void CreateInstance(Asura_AnimationAttachment *);
    void DestroyInstance(bool, Asura_AnimationAttachment *);
    void PreStateChange();
    void PostStateChange();
    void SetModifyDontRenderFlag(bool, bool);
    void SetDisabled(bool, Asura_AnimationAttachment *);
    void SetIgnorePhysics(bool, Asura_AnimationAttachment *);
    bool GetIgnorePhysics() const;
    void OnPositionChange(const Asura_Vector_3 &, const Asura_Matrix_3x3 &) const;
protected:
    void RegisterForExternalMovement();
    void UnregisterForExternalMovement();
public:
    /* 0x0000 */ Asura_ContainerInterface_ClientInstance *m_pxInterface;
    /* 0x0004 */ Asura_ClientContainerInstance *m_pxClientInstance;
    /* 0x0008 */ unsigned int m_uContainerHash;
    /* 0x000C */ Asura_Container_InputState m_xInputState;
    /* 0x0030 */ unsigned int m_uOwnerGuid;
    union {
        /* 0x0034 */ unsigned int m_uFlags;
        struct {
            /* 0x0034:0 */ unsigned int m_bShouldCallRenderShadow : 1;
            /* 0x0034:1 */ unsigned int m_bParentInvisible : 1;
            /* 0x0034:2 */ unsigned int m_bEnableLOSTest : 1;
            /* 0x0034:3 */ unsigned int m_bApplyDontRender : 1;
            /* 0x0034:4 */ unsigned int m_bRemoveDontRender : 1;
            /* 0x0034:5 */ unsigned int m_bDisabled : 1;
            /* 0x0034:6 */ unsigned int m_bIgnorePhysics : 1;
        };
    };
protected:
    /* 0x0038 */ Asura_Vector_3 m_xLastRenderPosition;
    /* 0x0044 */ Asura_Matrix_3x3 m_xLastRenderOrient;
    /* 0x0068 */ int m_iNumExternalMovement;
};

// pdbx: 0x6134, 208 bytes
class Asura_AnimationAttachment_ClientContainerInstance : public Asura_AnimationAttachment {
    typedef Asura_AnimationAttachment PARENT;
    Asura_AnimationAttachment_ClientContainerInstance(const Asura_AnimationAttachment_ClientContainerInstance &);
public:
    Asura_AnimationAttachment_ClientContainerInstance(const Asura_AnimationAttachment_ClientContainerInstance *);
    Asura_AnimationAttachment_ClientContainerInstance(unsigned int, const Asura_Container_InputState &, unsigned int);
    virtual ~Asura_AnimationAttachment_ClientContainerInstance();
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    virtual void OnParentVisibilityChanged(bool);
    virtual bool LinkAttachment(Asura_Animation *, const char *, bool);
    virtual bool LinkAttachment(Asura_Animation *, unsigned int, bool);
    // match: 0x015BFF80
    void UnlinkAttachment(bool bAndDelete) { PARENT::UnlinkAttachment(bAndDelete); }
    virtual void UnlinkAttachment();
    virtual bool MoveAttachment(Asura_Animation *, unsigned int, bool);
    virtual bool MoveAttachment(Asura_Animation *, const char *, bool);
    virtual void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool, const unsigned int) const;
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    virtual void DebugRenderMarkerPoints();
    void ChangeState(const Asura_Container_InputState &);
    void SetIgnorePhysics(bool);
    bool IsOff() const;
    const Asura_Container_InputState &GetInputState() const;
    unsigned int GetContainerHash() const;
    unsigned int GetOwnerGuid() const;
    virtual Asura_Animation *GetAttachedAnimation() const;
    const Asura_AnimationAttachment_ContainerData &GetCommonData() const;
    Asura_AnimationAttachment_ContainerData &GetCommonData();
    const Asura_ClientContainerInstance *GetClientContainerInstance() const;
    Asura_ClientContainerInstance *GetClientContainerInstance();
    virtual bool LOSTest(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    void ApplyLinearImpulseFromMsg(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const ApplyForceMsg_ImpulseData &, int);
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
protected:
    virtual bool GetTightBoundingSphere(Asura_Vector_3 &, float &) const;
    virtual bool GetCoarseBoundingSphere(Asura_Vector_3 &, float &) const;
private:
    Asura_AnimationAttachment_ClientContainerInstance &operator=(const Asura_AnimationAttachment_ClientContainerInstance &);
protected:
    /* 0x0064 */ Asura_AnimationAttachment_ContainerData m_xData;
};

// pdbx: 0x6046, 132 bytes
class Asura_AnimationAttachment_BoneRelative : public Asura_AnimationAttachment {
public:
    Asura_AnimationAttachment_BoneRelative(const Asura_AnimationAttachment_BoneRelative *);
    Asura_AnimationAttachment_BoneRelative();
    virtual bool LinkAttachment_BoneRelative(Asura_Animation *, const Asura_Vector_3 &, const Asura_Quat &, int, bool);
    virtual const Asura_Vector_3 &GetBoneRelativePosition() const;
    virtual const Asura_Quat &GetBoneRelativeOrientation() const;
    virtual int GetBoneID() const;
    virtual void SetBoneRelativePosition(const Asura_Vector_3 &);
    virtual void SetBoneRelativeOrientation(const Asura_Quat &);
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
protected:
    /* 0x0064 */ int m_iBoneID;
    /* 0x0068 */ Asura_Vector_3 m_xBoneRelativePosition;
    /* 0x0074 */ Asura_Quat m_xBoneRelativeOrientation;
};

// pdbx: 0x615C, 240 bytes
class Asura_AnimationAttachment_BoneRelativeClientContainerInstance : public Asura_AnimationAttachment_BoneRelative {
    typedef Asura_AnimationAttachment_BoneRelative PARENT;
    Asura_AnimationAttachment_BoneRelativeClientContainerInstance(const Asura_AnimationAttachment_BoneRelativeClientContainerInstance &);
public:
    Asura_AnimationAttachment_BoneRelativeClientContainerInstance(const Asura_AnimationAttachment_BoneRelativeClientContainerInstance *);
    Asura_AnimationAttachment_BoneRelativeClientContainerInstance(unsigned int, const Asura_Container_InputState &, unsigned int);
    virtual ~Asura_AnimationAttachment_BoneRelativeClientContainerInstance();
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    virtual void OnParentVisibilityChanged(bool);
    virtual bool LinkAttachment(Asura_Animation *, unsigned int, bool);
    virtual bool LinkAttachment(Asura_Animation *, const char *, bool);
    void UnlinkAttachment(bool);
    virtual void UnlinkAttachment();
    void ChangeState(const Asura_Container_InputState &);
    void SetIgnorePhysics(bool);
    bool IsOff() const;
    const Asura_Container_InputState &GetInputState() const;
    unsigned int GetContainerHash() const;
    unsigned int GetOwnerGuid() const;
    const Asura_AnimationAttachment_ContainerData &GetCommonData() const;
    Asura_AnimationAttachment_ContainerData &GetCommonData();
    const Asura_ClientContainerInstance *GetClientContainerInstance() const;
    Asura_ClientContainerInstance *GetClientContainerInstance();
    virtual bool LOSTest(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
protected:
    virtual void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool, const unsigned int) const;
    virtual bool GetTightBoundingSphere(Asura_Vector_3 &, float &) const;
    virtual bool GetCoarseBoundingSphere(Asura_Vector_3 &, float &) const;
private:
    Asura_AnimationAttachment_BoneRelativeClientContainerInstance &operator=(const Asura_AnimationAttachment_BoneRelativeClientContainerInstance &);
protected:
    /* 0x0084 */ Asura_AnimationAttachment_ContainerData m_xData;
};












































































































































































































































































































































































































































































// match: 0x00E1F7D0
inline const Asura_Container_InputState &Asura_AnimationAttachment_ContainerData::GetInputState() const { return m_xInputState; }
inline unsigned int Asura_AnimationAttachment_ContainerData::GetContainerHash() const { return m_uContainerHash; }













































































































// match: 0x00E1FD10
inline void Asura_AnimationAttachment_ClientContainerInstance::ChangeState(const Asura_Container_InputState &xInputState) { m_xData.ChangeState(xInputState, this); }
inline void Asura_AnimationAttachment_ClientContainerInstance::SetIgnorePhysics(bool bIgnore) { m_xData.SetIgnorePhysics(bIgnore, this); }

// match: 0x00E1F770
inline const Asura_Container_InputState &Asura_AnimationAttachment_ClientContainerInstance::GetInputState() const { return m_xData.GetInputState(); }
inline unsigned int Asura_AnimationAttachment_ClientContainerInstance::GetContainerHash() const { return m_xData.GetContainerHash(); }
