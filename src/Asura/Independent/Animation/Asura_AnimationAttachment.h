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
    void SetDeleteWhenFinished(bool bDelete);
    void SetStartOnFirstUpdate(bool bStart);
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
protected:
    virtual void Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, unsigned int uFlags);
    /* 0x0064 */ unsigned int m_uEffectGuid;
    /* 0x0068:0 */ unsigned int m_uDeleteWhenFinished : 1;
    /* 0x0068:1 */ unsigned int m_uStartOnFirstUpdate : 1;
};
