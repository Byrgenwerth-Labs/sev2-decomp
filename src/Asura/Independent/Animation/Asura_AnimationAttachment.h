#pragma once

#include "Entity/Container/Asura_ContainerState.h"

class ApplyForceMsg_ImpulseData;
class Asura_Animation;
class Asura_AnimationAttachment_RenderCB;
class Asura_ClientContainerInstance;
class Asura_ClientContainerInstance_Attachment;
class Asura_Container_InputState;
class Asura_ContainerInterface_ClientInstance;
class Asura_Hierarchy_Bone_RestFrame;
class Asura_Hierarchy_Skin;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Physics_Ragdoll;
class Asura_Physics_Ragdoll_Constraint;
class Asura_Quat;
class Asura_Vector_3;
template <class T> class Asura_Physics_Constraint_ListNode;































// vtable: 0x0191EF98
// 0x5F60: 100 bytes, unique name VAsura_AnimationAttachment@@, property 0x0236
class Asura_AnimationAttachment {
    enum {
        INVALID_ID = -1,
        DEFAULT_ID = 0
    };
public:



    // match: 0x00B94650
    virtual ~Asura_AnimationAttachment() { }
    virtual bool LinkAttachment(Asura_Animation *, const char *, bool);
    virtual bool LinkAttachment(Asura_Animation *, unsigned int, bool);
    void UnlinkAttachment(bool);
    virtual void UnlinkAttachment();
    virtual bool MoveAttachment(Asura_Animation *, const char *, bool);
    virtual bool MoveAttachment(Asura_Animation *, unsigned int, bool);




    // match: 0x00B94220
    virtual bool LinkAttachment_BoneRelative(Asura_Animation *pxParentAnimation, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, int iBoneID, bool bDeleteWhenUnlinked)
    {
        return false;
    }


    // match: 0x00B94260
    virtual bool NeedsDeleting() const { return false; }

    // match: 0x00B942A0
    virtual void OnParentVisibilityChanged(bool bInvisible) { }

    // match: 0x00B942E0
    virtual void OnParentTeleport() { }

    void SetID(int);
    // match: 0x00B718A0
    int GetID() const { return m_iID; }
    // match: 0x00B9D790
    void SetCanBeTestedForLOS(const bool bCanBeTested) { m_uCanBeTestedForLOS = bCanBeTested; }

    // match: 0x00B78C20
    bool CanBeTestedForLOS() const { return m_uCanBeTestedForLOS != 0; }

    // match: 0x00B94320
    virtual bool LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const { return false; }
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *) = 0;
    void SetDeleteAttachedObjectWithParent(bool);

    // match: 0x00B94DE0
    void SetDeleteWhenUnlinked(bool bSet) { m_uDeleteWhenUnlinked = bSet; }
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















    // match: 0x00B94360
    virtual Asura_Animation *GetAttachedAnimation() const { return NULL; }
    Asura_AnimationAttachment *GetNextAttachment() { return m_pxNextAttachment; } // match: 0x00B71E40
    const Asura_AnimationAttachment *GetNextAttachment() const { return m_pxNextAttachment; } // match: 0x00B7B630
    Asura_Animation *GetParentAnimation() const { return m_pxParentAnimation; } // match: 0x00B978E0


    // match: 0x00B943A0
    virtual void Update(float fTime, bool bIgnoreTimerFrameStamp) { }
    void Render(unsigned int);
    void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool) const;

    // match: 0x00B943E0
    virtual void DebugRenderMarkerPoints() { }


    // match: 0x00B94420
    virtual void SetAlpha(float fAlpha, bool bSetAttachments) { }
    virtual void SetRGB(float fR, float fG, float fB, bool bPropogateToAttachments) { } // match: 0x00B94460
    // match: 0x00B718E0
    int GetMarkerPointIndex() const { return m_iMarkerPointIndex; }
    void SetMarkerPointIndex(int iIndex) { m_iMarkerPointIndex = iIndex; } // match: 0x00B71920
    unsigned int GetMarkerPointSkinIndex() const { return m_uMarkerPointSkinIndex; } // match: 0x00B71970
    void SetMarkerPointSkinIndex(unsigned int uIndex) { m_uMarkerPointSkinIndex = uIndex; } // match: 0x00B719B0
    virtual int GetBoneID() const;
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    void UpdateTightBoundingSphere(Asura_Vector_3 &, float &) const;
    void UpdateCoarseBoundingSphere(Asura_Vector_3 &, float &) const;









    // match: 0x00B95170
    bool IsLinked() const { return m_pxParentAnimation != NULL; }
    // match: 0x00E18600
    void SetRenderFlagsToAdd(const unsigned int uFlags) { m_uRenderFlagsToAdd = uFlags; }
    void SetRenderFlagsToRemove(const unsigned int);
    // match: 0x00E18650
    unsigned int GetRenderFlagsToAdd() const { return m_uRenderFlagsToAdd; }
    unsigned int GetRenderFlagsToRemove() const;
    void AddRenderFlags(const unsigned int);
    // match: 0x0174B050
    void RemoveRenderFlags(const unsigned int uFlags) { m_uRenderFlagsToRemove |= uFlags; }
    void InvalidateFrameStamp();
    virtual unsigned int GetClassHash() const = 0;






protected: friend class Asura_Animation;
    Asura_AnimationAttachment();
    Asura_AnimationAttachment(const Asura_AnimationAttachment *);

    // match: 0x00B944A0
    virtual void Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags) { }
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const { } // match: 0x00B944E0
    // match: 0x00B94520
    virtual bool GetTightBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const { return false; }
    virtual bool GetCoarseBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const { return false; } // match: 0x00B94560
    void SetCachedPositionAndOrient(const Asura_Vector_3 &, const Asura_Quat &, bool) const;
    bool ArePositionAndOrientCached() const;
    void ApplyAnimationMovementOffset(Asura_Animation *) const;





    // match: 0x00B945A0
    virtual void OnParentDeletion() { }
    /* 0x0004 */ Asura_Animation *m_pxParentAnimation;
    /* 0x0008 */ Asura_AnimationAttachment *m_pxNextAttachment;
    /* 0x000C */ int m_iMarkerPointIndex;
    /* 0x0010 */ unsigned int m_uMarkerPointSkinIndex;
    /* 0x0014 */ Asura_Vector_3 m_xMarkerOffsetPos;
    /* 0x0020 */ Asura_Quat m_xMarkerOffsetOrient;
    /* 0x0030 */ int m_iID;
private:
    /* 0x0034 */ mutable Asura_Vector_3 m_xCachedPos;
    /* 0x0040 */ mutable Asura_Quat m_xCachedOrient;
    /* 0x0050 */ mutable unsigned int m_uCachedFrameStamp;
protected:
    /* 0x0054 */ unsigned int m_uFrameNumberStamp;
    /* 0x0058:0 */ unsigned int m_uDeleteWhenUnlinked : 1;
    /* 0x0058:1 */ unsigned int m_uDeleteAttachedObjectWithParent : 1;
    /* 0x0058:2 */ unsigned int m_uCanBeTestedForLOS : 1;
    /* 0x0058:3 */ unsigned int m_uWorldOrientOverride : 1;
    /* 0x0058:4 */ unsigned int m_uWorldPosOverride : 1;
    /* 0x0058:5 */ unsigned int m_uUseMarkerOffset : 1;
    /* 0x0058:6 */ mutable unsigned int m_uWorldRelative : 1;
    /* 0x005C */ unsigned int m_uRenderFlagsToAdd;
    /* 0x0060 */ unsigned int m_uRenderFlagsToRemove;
};































// vtable: 0x0191F268
// 0x5FEF: 112 bytes, unique name VAsura_AnimationAttachment_Animation@@, property 0x0236
class Asura_AnimationAttachment_Animation : public Asura_AnimationAttachment {
    typedef Asura_AnimationAttachment PARENT;
public:

    Asura_AnimationAttachment_Animation(Asura_Animation *, bool);
    Asura_AnimationAttachment_Animation(const Asura_AnimationAttachment_Animation *);
    virtual ~Asura_AnimationAttachment_Animation();
    virtual bool LinkAttachment(Asura_Animation *, unsigned int, bool);
    virtual bool LinkAttachment(Asura_Animation *, const char *, bool);
    virtual void UnlinkAttachment();
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool, const unsigned int) const;
    virtual void DebugRenderMarkerPoints();
    virtual bool LOSTest(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);

    // match: 0x00B96D70
    virtual Asura_Animation *GetAttachedAnimation() const { return m_pxAnimation; }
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








    // match: 0x00B96E00
    static unsigned int GetStaticClassHash() { return 0xEC3D815F; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_Animation::GetStaticClassHash(); } // match: 0x00B96DB0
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










// vtable: 0x0191F318
// 0x6009: 104 bytes, unique name VAsura_AnimationAttachment_Corona@@, property 0x0236
class Asura_AnimationAttachment_Corona : public Asura_AnimationAttachment {
    typedef Asura_AnimationAttachment PARENT;
public:
    Asura_AnimationAttachment_Corona(int, bool);
    Asura_AnimationAttachment_Corona(const Asura_AnimationAttachment_Corona *);
    int GetCoronaHandle() const;


    // match: 0x00D377C0
    int &GetCoronaHandle() { return m_iCoronaHandle; }
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;


    // match: 0x00B981F0
    static unsigned int GetStaticClassHash() { return 0x4CA55721; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_Corona::GetStaticClassHash(); } // match: 0x00B981A0
protected:
    virtual void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
    virtual void OnParentDeletion();
    /* 0x0064 */ int m_iCoronaHandle;
};




















// vtable: 0x0191F390
// 0x602B: 132 bytes, unique name VAsura_AnimationAttachment_Ragdoll@@, property 0x0236
class Asura_AnimationAttachment_Ragdoll : public Asura_AnimationAttachment {
    typedef Asura_AnimationAttachment PARENT;
public:
    Asura_AnimationAttachment_Ragdoll(const int, const unsigned int, const bool);
    virtual ~Asura_AnimationAttachment_Ragdoll();
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    virtual void Update(float, bool);
    virtual bool LinkAttachment(Asura_Animation *, const char *, bool);
    virtual bool LinkAttachment(Asura_Animation *, unsigned int, bool);
    virtual void UnlinkAttachment();
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    const Asura_Physics_Ragdoll_Constraint *GetPhysicsConstraint() const;
    Asura_Physics_Ragdoll_Constraint *GetPhysicsConstraint();
    const Asura_Physics_Ragdoll *GetRagdoll() const;
    Asura_Physics_Ragdoll *GetRagdoll();


    // match: 0x00B98970
    static unsigned int GetStaticClassHash() { return 0x48FF2FFE; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_Ragdoll::GetStaticClassHash(); } // match: 0x00B98920
    typedef Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> ConstraintNodeType;
private:
    virtual void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool, const unsigned int) const;
    void CreateConstraint();
    void DestroyConstraint();
    /* 0x0064 */ Asura_Vector_3 m_xPreviousPosition;
    /* 0x0070 */ Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> *m_pxConstraint;
    /* 0x0074 */ int m_iRagdollHandle;
    /* 0x0078 */ unsigned int m_uRagdollCollisionObjectIndex;
    /* 0x007C */ unsigned int m_uRagdollMarkerHash;
    /* 0x0080 */ bool m_bRenderRagdoll;
};
















// vtable: 0x0191F508
// 0x6046: 132 bytes, unique name VAsura_AnimationAttachment_BoneRelative@@, property 0x0226
class Asura_AnimationAttachment_BoneRelative : public Asura_AnimationAttachment {
public:


    // match: 0x00B9A470
    Asura_AnimationAttachment_BoneRelative() { }
    Asura_AnimationAttachment_BoneRelative(const Asura_AnimationAttachment_BoneRelative *);
    virtual bool LinkAttachment_BoneRelative(Asura_Animation *, const Asura_Vector_3 &, const Asura_Quat &, int, bool);

    // match: 0x00B99CC0
    virtual const Asura_Vector_3 &GetBoneRelativePosition() const { return m_xBoneRelativePosition; }
    virtual const Asura_Quat &GetBoneRelativeOrientation() const { return m_xBoneRelativeOrientation; } // match: 0x00B99D00
    virtual int GetBoneID() const { return m_iBoneID; } // match: 0x00B99D40
    virtual void SetBoneRelativePosition(const Asura_Vector_3 &xBoneRelativePosition) { m_xBoneRelativePosition = xBoneRelativePosition; } // match: 0x00B99D80
    virtual void SetBoneRelativeOrientation(const Asura_Quat &xBoneRelativeOrientation) { m_xBoneRelativeOrientation = xBoneRelativeOrientation; } // match: 0x00B99DE0
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;




    // match: 0x00B99E90
    static unsigned int GetStaticClassHash() { return 0x1A2839D5; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_BoneRelative::GetStaticClassHash(); } // match: 0x00B99E40
protected:
    /* 0x0064 */ int m_iBoneID;
    /* 0x0068 */ Asura_Vector_3 m_xBoneRelativePosition;
    /* 0x0074 */ Asura_Quat m_xBoneRelativeOrientation;
};

















// vtable: 0x0191F600
// 0x6065: 140 bytes, unique name VAsura_AnimationAttachment_BoneRelativeAnimation@@, property 0x0226
class Asura_AnimationAttachment_BoneRelativeAnimation : public Asura_AnimationAttachment_BoneRelative {
public:
    Asura_AnimationAttachment_BoneRelativeAnimation(Asura_Animation *, bool, bool);
    Asura_AnimationAttachment_BoneRelativeAnimation(const Asura_AnimationAttachment_BoneRelativeAnimation *);
    virtual ~Asura_AnimationAttachment_BoneRelativeAnimation();
    virtual bool LinkAttachment_BoneRelative(Asura_Animation *, const Asura_Vector_3 &, const Asura_Quat &, int, bool);
    virtual void UnlinkAttachment();
    virtual bool LOSTest(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    virtual void SetAlpha(float, bool);
    virtual void SetRGB(float, float, float, bool);
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;


    // match: 0x00B9A540
    static unsigned int GetStaticClassHash() { return 0xB0CE214F; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_BoneRelativeAnimation::GetStaticClassHash(); } // match: 0x00B9A4F0
protected:
    virtual void Update(float, bool);
    virtual void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool, const unsigned int) const;
    virtual bool GetTightBoundingSphere(Asura_Vector_3 &, float &) const;
    virtual bool GetCoarseBoundingSphere(Asura_Vector_3 &, float &) const;
    virtual void OnParentDeletion();



    // match: 0x00B9A580
    virtual Asura_Animation *GetAttachedAnimation() const { return m_pxAnimation; }
    /* 0x0084 */ Asura_Animation *m_pxAnimation;
    /* 0x0088 */ bool m_bShouldDeleteAnimation;
};















// vtable: 0x0191F6D8
// 0x607C: 104 bytes, unique name VAsura_AnimationAttachment_Projector@@, property 0x0226
class Asura_AnimationAttachment_Projector : public Asura_AnimationAttachment {
public:
    Asura_AnimationAttachment_Projector(int, bool);
    Asura_AnimationAttachment_Projector(const Asura_AnimationAttachment_Projector *);
    virtual ~Asura_AnimationAttachment_Projector();
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    virtual void Update(float, bool);
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;


    // match: 0x00B9B220
    static unsigned int GetStaticClassHash() { return 0x743C5C97; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_Projector::GetStaticClassHash(); } // match: 0x00B9B1D0
private:
    /* 0x0064 */ int m_iProjectorHandle;
};



















// vtable: 0x0191F810
// 0x6098: 108 bytes, unique name VAsura_AnimationAttachment_PFX@@, property 0x0226
class Asura_AnimationAttachment_PFX : public Asura_AnimationAttachment {
public:
    Asura_AnimationAttachment_PFX(unsigned int, bool);
    Asura_AnimationAttachment_PFX(unsigned int, unsigned short, unsigned int);
    Asura_AnimationAttachment_PFX(const Asura_AnimationAttachment_PFX *);
    virtual ~Asura_AnimationAttachment_PFX();
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    virtual void Update(float, bool);
    virtual bool NeedsDeleting() const;
    virtual void OnParentVisibilityChanged(bool);
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;


    // match: 0x015BF210
    void SetDeleteWhenFinished(bool bSet) { m_uDeleteWhenFinished = bSet ? 1 : 0; }
    void SetStartOnFirstUpdate(bool);



    // match: 0x00B9BA50
    static unsigned int GetStaticClassHash() { return 0xC960575D; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_PFX::GetStaticClassHash(); } // match: 0x00B9BA00
protected:
    virtual void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
    /* 0x0064 */ unsigned int m_uEffectGuid;
    /* 0x0068:0 */ unsigned int m_uDeleteWhenFinished : 1;
    /* 0x0068:1 */ unsigned int m_uStartOnFirstUpdate : 1;
};






















// vtable: 0x0191F888
// 0x60B2: 140 bytes, unique name VAsura_AnimationAttachment_BoneRelativePFX@@, property 0x0226
class Asura_AnimationAttachment_BoneRelativePFX : public Asura_AnimationAttachment_BoneRelative {
public:
    Asura_AnimationAttachment_BoneRelativePFX(unsigned int, bool);
    Asura_AnimationAttachment_BoneRelativePFX(unsigned int, unsigned short, unsigned int);
    Asura_AnimationAttachment_BoneRelativePFX(const Asura_AnimationAttachment_BoneRelativePFX *);
    virtual ~Asura_AnimationAttachment_BoneRelativePFX();
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    virtual void Update(float, bool);
    virtual bool NeedsDeleting() const;
    virtual void OnParentVisibilityChanged(bool);
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    void SetDeleteWhenFinished(bool);
    void SetStartOnFirstUpdate(bool);


    // match: 0x00B9C390
    static unsigned int GetStaticClassHash() { return 0xEF23AB4D; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_BoneRelativePFX::GetStaticClassHash(); } // match: 0x00B9C340
protected:
    /* 0x0084 */ unsigned int m_uEffectGuid;
    /* 0x0088:0 */ unsigned int m_uDeleteWhenFinished : 1;
    /* 0x0088:1 */ unsigned int m_uStartOnFirstUpdate : 1;
};










// vtable: 0x0191F918
// 0x60CA: 144 bytes, unique name VAsura_AnimationAttachment_Sticky@@, property 0x0236
class Asura_AnimationAttachment_Sticky : public Asura_AnimationAttachment_Animation {
    typedef Asura_AnimationAttachment_Animation PARENT;
public:
    Asura_AnimationAttachment_Sticky(Asura_Animation *, const bool, const unsigned int, const Asura_Vector_3 &);
private:
    Asura_AnimationAttachment_Sticky();
    Asura_AnimationAttachment_Sticky(const Asura_AnimationAttachment_Sticky &);
public:

    // match: 0x01752AE0
    unsigned int GetStickyBoneID() const { return m_uStickyBoneID; }
    bool GetRotation(Asura_Quat &) const;
    bool GetBoneOffset(Asura_Vector_3 &) const;
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;


























    // match: 0x00B9CC60
    static unsigned int GetStaticClassHash() { return 0x683511EE; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_Sticky::GetStaticClassHash(); } // match: 0x00B9CC10
protected:
    virtual void Update(float, bool);
    union {
        /* 0x0070 */ unsigned int m_uFlags;
        struct {
            /* 0x0070:0 */ unsigned int m_uStickyBoneID : 16;
            /* 0x0070:16 */ unsigned int m_bHasRotation : 1;
            /* 0x0070:17 */ unsigned int m_bHasBoneOffset : 1;
        };
    };
    /* 0x0074 */ Asura_Vector_3 m_xBoneOffset;
    /* 0x0080 */ Asura_Quat m_xRotation;
private:
    Asura_AnimationAttachment_Sticky &operator=(const Asura_AnimationAttachment_Sticky &);
};





























// vtable: 0x0191F998
// 0x60E4: 152 bytes, unique name VAsura_AnimationAttachment_ContainerInstance_Internal@@, property 0x0236
class Asura_AnimationAttachment_ContainerInstance_Internal : public Asura_AnimationAttachment {
    typedef Asura_AnimationAttachment PARENT; friend class Asura_ClientContainerInstance_Attachment; friend class Asura_ClientContainerInstance_Mesh; // guess: the last friend
private:
    Asura_AnimationAttachment_ContainerInstance_Internal(Asura_ClientContainerInstance_Attachment *);
private:
    Asura_AnimationAttachment_ContainerInstance_Internal(const Asura_AnimationAttachment_ContainerInstance_Internal &);
public:
    // match: 0x00B9D8F0
    virtual ~Asura_AnimationAttachment_ContainerInstance_Internal() { }
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);


    // match: 0x00B9D840
    static unsigned int GetStaticClassHash() { return 0xEE278C4B; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_ContainerInstance_Internal::GetStaticClassHash(); } // match: 0x00B9D7F0
protected:
    virtual void Render(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, unsigned int);
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &, bool, const unsigned int) const;
    virtual bool GetTightBoundingSphere(Asura_Vector_3 &, float &) const;
    virtual bool GetCoarseBoundingSphere(Asura_Vector_3 &, float &) const;
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    void OnPositionChange(const Asura_Vector_3 &, const Asura_Matrix_3x3 &) const;
private:
    Asura_AnimationAttachment_ContainerInstance_Internal &operator=(const Asura_AnimationAttachment_ContainerInstance_Internal &);
    /* 0x0064 */ Asura_ClientContainerInstance_Attachment *m_pxContainerInstance;
    /* 0x0068 */ mutable Asura_Vector_3 m_xLastRenderPosition;
    /* 0x0074 */ mutable Asura_Matrix_3x3 m_xLastRenderOrient;
};































// 0x6107: 108 bytes, unique name VAsura_AnimationAttachment_ContainerData@@, property 0x0226
class Asura_AnimationAttachment_ContainerData {
public:
    Asura_AnimationAttachment_ContainerData(unsigned int, const Asura_Container_InputState &, unsigned int);
    Asura_AnimationAttachment_ContainerData(const Asura_AnimationAttachment_ContainerData &);
    ~Asura_AnimationAttachment_ContainerData();
    bool IsOff() const;

    // match: 0x00E1F7D0
    const Asura_Container_InputState &GetInputState() const { return m_xInputState; }
    unsigned int GetContainerHash() const { return m_uContainerHash; } // match: 0x00E1F870
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; } // match: 0x00B9FD40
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










    // match: 0x00F143D0
    void SetModifyDontRenderFlag(bool bApplyFlag, bool bRemoveFlag)
    {
        m_bApplyDontRender = bApplyFlag;
        m_bRemoveDontRender = bRemoveFlag;
    }
    void SetDisabled(bool, Asura_AnimationAttachment *);
    void SetIgnorePhysics(bool, Asura_AnimationAttachment *);

    // match: 0x00B9ED40
    bool GetIgnorePhysics() const { return m_bIgnorePhysics; }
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
    /* 0x0038 */ mutable Asura_Vector_3 m_xLastRenderPosition;
    /* 0x0044 */ mutable Asura_Matrix_3x3 m_xLastRenderOrient;
    /* 0x0068 */ int m_iNumExternalMovement;
};














// vtable: 0x0191FC28
// 0x6134: 208 bytes, unique name VAsura_AnimationAttachment_ClientContainerInstance@@, property 0x0236
class Asura_AnimationAttachment_ClientContainerInstance : public Asura_AnimationAttachment {
    typedef Asura_AnimationAttachment PARENT;
public:
    Asura_AnimationAttachment_ClientContainerInstance(unsigned int, const Asura_Container_InputState &, unsigned int);
    Asura_AnimationAttachment_ClientContainerInstance(const Asura_AnimationAttachment_ClientContainerInstance *);
private:
    Asura_AnimationAttachment_ClientContainerInstance(const Asura_AnimationAttachment_ClientContainerInstance &);
public:
    virtual ~Asura_AnimationAttachment_ClientContainerInstance();
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);


    // match: 0x00BA07A0
    virtual void OnParentVisibilityChanged(bool bInvisible) { m_xData.OnParentVisibilityChanged(bInvisible, this); }
    // match: 0x00BA0800
    virtual bool LinkAttachment(Asura_Animation *pxParentAnimation, const char *pszMarkerName, bool bDeleteWhenUnlinked) { return PARENT::LinkAttachment(pxParentAnimation, pszMarkerName, bDeleteWhenUnlinked); }
    virtual bool LinkAttachment(Asura_Animation *, unsigned int, bool);
    virtual void UnlinkAttachment();
    void UnlinkAttachment(bool bAndDelete) { PARENT::UnlinkAttachment(bAndDelete); } // match: 0x015BFF80
    virtual bool MoveAttachment(Asura_Animation *, const char *, bool);
    virtual bool MoveAttachment(Asura_Animation *, unsigned int, bool);
    // match: 0x00BA0870
    virtual void Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags) { m_xData.Render(xPos, xOrient, uRenderFlags); }
    // match: 0x00BA08E0
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const { m_xData.RenderWithCallback(xCB, bShadow, uRenderFlags); }
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;
    virtual void DebugRenderMarkerPoints();





    // match: 0x00E1FD10
    void ChangeState(const Asura_Container_InputState &xInputState) { m_xData.ChangeState(xInputState, this); }
    void SetIgnorePhysics(bool bIgnore) { m_xData.SetIgnorePhysics(bIgnore, this); } // match: 0x00E1FAE0
    bool IsOff() const;
    // match: 0x00E1F770
    const Asura_Container_InputState &GetInputState() const { return m_xData.GetInputState(); }
    unsigned int GetContainerHash() const { return m_xData.GetContainerHash(); } // match: 0x00E1F810
    unsigned int GetOwnerGuid() const;
    virtual Asura_Animation *GetAttachedAnimation() const;

    // match: 0x00F141A0
    Asura_AnimationAttachment_ContainerData &GetCommonData() { return m_xData; }
    const Asura_AnimationAttachment_ContainerData &GetCommonData() const;

    // match: 0x00BA10F0
    Asura_ClientContainerInstance *GetClientContainerInstance() { return m_xData.m_pxClientInstance; }
    const Asura_ClientContainerInstance *GetClientContainerInstance() const { return m_xData.m_pxClientInstance; } // match: 0x00BA15A0


    // match: 0x00BA0950
    virtual bool LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
    {
        return m_xData.LOSTest(pxInput, pxOutput);
    }
    void ApplyLinearImpulseFromMsg(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const ApplyForceMsg_ImpulseData &, int);






    // match: 0x00BA0A00
    static unsigned int GetStaticClassHash() { return 0x61391646; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_ClientContainerInstance::GetStaticClassHash(); } // match: 0x00BA09B0
protected:
    // match: 0x00BA0A40
    virtual bool GetTightBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const { return m_xData.GetTightBoundingSphere(xCentre, fRadius); }
    virtual bool GetCoarseBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const { return m_xData.GetCoarseBoundingSphere(xCentre, fRadius); } // match: 0x00BA0AA0
private:
    Asura_AnimationAttachment_ClientContainerInstance &operator=(const Asura_AnimationAttachment_ClientContainerInstance &);
protected:
    /* 0x0064 */ Asura_AnimationAttachment_ContainerData m_xData;
};






















// vtable: 0x0191FCF0
// 0x615C: 240 bytes, unique name VAsura_AnimationAttachment_BoneRelativeClientContainerInstance@@, property 0x0236
class Asura_AnimationAttachment_BoneRelativeClientContainerInstance : public Asura_AnimationAttachment_BoneRelative {
    typedef Asura_AnimationAttachment_BoneRelative PARENT;
public:
    Asura_AnimationAttachment_BoneRelativeClientContainerInstance(unsigned int, const Asura_Container_InputState &, unsigned int);
    Asura_AnimationAttachment_BoneRelativeClientContainerInstance(const Asura_AnimationAttachment_BoneRelativeClientContainerInstance *);
private:
    Asura_AnimationAttachment_BoneRelativeClientContainerInstance(const Asura_AnimationAttachment_BoneRelativeClientContainerInstance &);
public:
    virtual ~Asura_AnimationAttachment_BoneRelativeClientContainerInstance();
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);


    // match: 0x00BA19A0
    virtual void OnParentVisibilityChanged(bool bInvisible) { m_xData.OnParentVisibilityChanged(bInvisible, this); }
    // match: 0x00BA1A10
    virtual bool LinkAttachment(Asura_Animation *pxParentAnimation, const char *pszMarkerName, bool bDeleteWhenUnlinked) { return Asura_AnimationAttachment::LinkAttachment(pxParentAnimation, pszMarkerName, bDeleteWhenUnlinked); }
    virtual bool LinkAttachment(Asura_Animation *, unsigned int, bool);
    virtual void UnlinkAttachment();
    void UnlinkAttachment(bool);
    void ChangeState(const Asura_Container_InputState &);
    void SetIgnorePhysics(bool);
    bool IsOff() const;
    const Asura_Container_InputState &GetInputState() const;
    unsigned int GetContainerHash() const;
    unsigned int GetOwnerGuid() const;




    // match: 0x00F141E0
    Asura_AnimationAttachment_ContainerData &GetCommonData() { return m_xData; }
    const Asura_AnimationAttachment_ContainerData &GetCommonData() const;

    // match: 0x00F14660
    Asura_ClientContainerInstance *GetClientContainerInstance() { return m_xData.m_pxClientInstance; }
    const Asura_ClientContainerInstance *GetClientContainerInstance() const;


    // match: 0x00BA1A80
    virtual bool LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
    {
        return m_xData.LOSTest(pxInput, pxOutput);
    }
    virtual bool UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *, const Asura_Hierarchy_Skin *, bool) const;



    // match: 0x00BA1B40
    static unsigned int GetStaticClassHash() { return 0x6E7B1236; }
    virtual unsigned int GetClassHash() const { return Asura_AnimationAttachment_BoneRelativeClientContainerInstance::GetStaticClassHash(); } // match: 0x00BA1AF0
protected:
    // match: 0x00BA1B80
    virtual void Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags) { m_xData.Render(xPos, xOrient, uRenderFlags); }
    // match: 0x00BA1BF0
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const {
        m_xData.RenderWithCallback(xCB, bShadow, uRenderFlags);
    }
    // match: 0x00BA1C60
    virtual bool GetTightBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const { return m_xData.GetTightBoundingSphere(xCentre, fRadius); }
    virtual bool GetCoarseBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const { return m_xData.GetCoarseBoundingSphere(xCentre, fRadius); } // match: 0x00BA1CD0
private:
    Asura_AnimationAttachment_BoneRelativeClientContainerInstance &operator=(const Asura_AnimationAttachment_BoneRelativeClientContainerInstance &);
protected:
    /* 0x0084 */ Asura_AnimationAttachment_ContainerData m_xData;
};
