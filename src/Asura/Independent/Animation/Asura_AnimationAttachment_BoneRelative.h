#pragma once

#include "Animation/Asura_AnimationAttachment.h"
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
