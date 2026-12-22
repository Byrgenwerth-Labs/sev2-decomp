#pragma once
#include "Animation/Asura_Hierarchy.h"
class Asura_AMatrix4x4;
class Asura_Hierarchy_Bone_RestFrame;
class Asura_Hierarchy_Skin;
class Asura_Matrix_3x3;
class Asura_Quat;
class Asura_Vector_3;
#include "Animation/Asura_Animation_System.h"
// pdbx: 0x6AD2, 28 bytes
class Asura_Hierarchy_TweenStore_BoneData {
public:
    // match: 0x00BC8AB0
    // Asura_Hierarchy_TweenStore_BoneData::Asura_Hierarchy_TweenStore_BoneData
    Asura_Hierarchy_TweenStore_BoneData() {}
private:
    Asura_Hierarchy_TweenStore_BoneData(const Asura_Hierarchy_TweenStore_BoneData &);
public:
    // match: 0x00BC8DE0
    // Asura_Hierarchy_TweenStore_BoneData::operator=
    Asura_Hierarchy_TweenStore_BoneData &operator=(const Asura_Hierarchy_TweenStore_BoneData &xOther)
    {
        m_xPosition = xOther.m_xPosition;
        m_xOrientation = xOther.m_xOrientation;
        return *this;
    }
    void AddBoneData(const Asura_Quat &xOrientation);
    void AddBoneData(const Asura_Vector_3 &xPosition);
    void AddBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther);
    void AddBoneData(const Asura_Quat &xOrientation, const float fWeight);
    void AddBoneData(const Asura_Vector_3 &xPosition, const float fWeight);
    void AddBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther, const float fWeight);
    void AddFromEmptyBoneData(const Asura_Quat &xOrientation);
    void AddFromEmptyBoneData(const Asura_Vector_3 &xPosition);
    void AddFromEmptyBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther);
    void AddFromEmptyBoneData(const Asura_Quat &xOrientation, const float fWeight);
    void AddFromEmptyBoneData(const Asura_Vector_3 &xPosition, const float fWeight);
    void AddFromEmptyBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther, const float fWeight);
    void BlendBoneData(const Asura_Quat &xOrientation);
    void BlendBoneData(const Asura_Vector_3 &xPosition);
    void BlendBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther);
    void BlendBoneData(const Asura_Quat &xOrientation, const float fWeight);
    void BlendBoneData(const Asura_Vector_3 &xPosition, const float fWeight);
    void BlendBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther, const float fWeight);
    void Reset();
    void SetPosition(const Asura_Vector_3 &xPosition);
    void SetOrientation(const Asura_Quat &xOrientation);
    void SetOrientation(const Asura_Matrix_3x3 &xOrientation);
    void GetPosition(Asura_Vector_3 &xPosition) const;
    void GetOrientation(Asura_Quat &xOrientation) const;
    void GetOrientation(Asura_Matrix_3x3 &xOrientation) const;
    void GetTransform(Asura_AMatrix4x4 &xTransform) const;
    float GetPositionMagnitude() const;
private:
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Quat m_xOrientation;
};

// pdbx: 0x6AB7, 96 bytes
class Asura_Hierarchy_Tween {
public:
    enum {
        BONE_POSITION_DATA_VALID_BITS_PER_ENTRY = 32,
        NUM_BONE_POSITION_DATA_VALID_ENTRIES = 4,
    };
    Asura_Hierarchy_Tween();
    ~Asura_Hierarchy_Tween();
    void SetNumberOfBones(const unsigned int uNumberOfBones);
    void DeleteTweenStore();
    void Copy(const Asura_Hierarchy_Tween *pxTween);
    void Invalidate();
    void PreFetchBoneData(const unsigned int uBone);
    bool IsBoneDataValid(const unsigned int uBone) const;
    bool IsBoneDataDelta(const unsigned int uBone) const;
    void SetBoneData(const unsigned int uBone, const Asura_Hierarchy_Bone_RestFrame &xRestFrameBone);
    void AddBoneData(const unsigned int uBone, const Asura_Quat &xOrientation, const float fWeight);
    void AddBoneData(const unsigned int uBone, const Asura_Vector_3 &xPosition, const float fWeight);
    void AddBoneData(const unsigned int uBone, const Asura_Hierarchy_TweenStore_BoneData &xBoneData, const float fWeight);
    void BlendBoneData(const unsigned int uBone, const Asura_Vector_3 &xPosition, const bool bDelta, const float fWeight);
    void BlendBoneData(const unsigned int uBone, const Asura_Quat &xOrientation, const bool bDelta, const float fWeight);
    void BlendBoneData(const unsigned int uBone, const Asura_Hierarchy_TweenStore_BoneData &xBoneData, const bool bDelta, const float fWeight);
    void AddVelocity(const Asura_Vector_3 &xVelocity, const float fWeight);
    bool BlendEmptyVelocity(const float fWeight);
    void BlendVelocity(const Asura_Vector_3 &xVelocity, const bool bDelta, const float fWeight, const bool bSlerp);
    void RotateVelocity(const Asura_Quat &xRot);
    void AddAngularVelocity(const Asura_Vector_3 &xAxis, const float fAngle, const float fWeight);
    bool BlendEmptyAngularVelocity(const float fWeight);
    void BlendAngularVelocity(const Asura_Vector_3 &xAxis, const float fAngle, const bool bDelta, const float fWeight);
    void AddMovementOffset(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const float fWeight);
    bool BlendEmptyMovementOffset(const float fWeight);
    void BlendMovementOffset(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const bool bDelta, const float fWeight);
    void AddBoneDataIntoTweenStore(const Asura_Hierarchy_Skin &xSkin, const unsigned int uBone, const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const;
    void BlendBoneDataIntoTweenStore(const Asura_Hierarchy_Skin &xSkin, const unsigned int uBone, const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const;
    void AddBoundingBoxIntoTweenStore(const Asura_Hierarchy_Skin &, const float, Asura_Hierarchy_Tween &) const;
    void BlendBoundingBoxIntoTweenStore(const Asura_Hierarchy_Skin &, const float, Asura_Hierarchy_Tween &) const;
    void AddVelocityIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const;
    void BlendVelocityIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore, const bool bSlerp) const;
    void AddAngularVelocityIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const;
    void BlendAngularVelocityIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const;
    void AddMovementOffsetIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const;
    void BlendMovementOffsetIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const;
    void FillInvalidBoneDataWithRestPose(const Asura_Hierarchy_Skin &xSkin, const unsigned int uFirstBone, const unsigned int uLastBone);
    bool AreAllBonesUsingDeltas() const;
    bool AreAnyBonesUsingDeltas() const;
    bool AreAllBonesValid() const;
    const Asura_Hierarchy_TweenStore_BoneData &GetBoneData(const unsigned int uIndex) const;
    Asura_Hierarchy_TweenStore_BoneData &GetBoneData(const unsigned int uIndex);
    bool GetVelocity(Asura_Vector_3 &xVelocity) const;
    bool GetAngularVelocity(Asura_Vector_3 &xAxis, float &fAngle) const;
    bool GetMovementOffset(Asura_Vector_3 *pxPosition, Asura_Quat *pxOrientation) const;
    void GetCachedVelocity(Asura_Vector_3 &) const;
    void GetCachedAngularVelocity(Asura_Vector_3 &, float &) const;
    void GetCachedMovementOffset(Asura_Vector_3 *, Asura_Quat *) const;
    bool HasBoneData() const;
    // match: 0x00B885A0
    unsigned int GetNumberOfBones() const { return m_uNumberOfBones; }
    bool IsPositionDataValid() const;
    void SetPositionDataValid(const bool bSet);
    bool IsPositionDataInWorldspace() const;
    void SetPositionDataInWorldspace(const bool bSet);
    void SetBlendError(const bool bError);
    bool IsBlendError() const;
protected: friend class Asura_Physics_Ragdoll;
    void SetBoneDataValid(const unsigned int uBone, const bool bDelta);
public:
private:
    union {
        /* 0x0000 */ unsigned int m_uFlags;
        struct {
            /* 0x0000:0 */ unsigned int m_uNumberOfBones : 8;
            /* 0x0000:8 */ unsigned int m_uNumValidBones : 8;
            /* 0x0000:16 */ unsigned int m_uNumDeltaBones : 8;
            /* 0x0000:24 */ unsigned int m_bPositionDataValid : 1;
            /* 0x0000:25 */ unsigned int m_bPositionDataInWorldspace : 1;
            /* 0x0000:26 */ unsigned int m_bTweenStartDataValid : 1;
            /* 0x0000:27 */ unsigned int m_bHasVelocity : 1;
            /* 0x0000:28 */ unsigned int m_bHasAngularVelocity : 1;
            /* 0x0000:29 */ unsigned int m_bHasMovementOffset : 1;
            /* 0x0000:30 */ unsigned int m_bBlendError : 1;
        };
    };
    /* 0x0004 */ unsigned int m_auBoneDataValid[4];
    /* 0x0014 */ unsigned int m_auBoneDataDelta[4];
    /* 0x0024 */ Asura_Vector_3 m_xVelocity;
    /* 0x0030 */ Asura_Vector_3 m_xAngularVelocityAxis;
    /* 0x003C */ float m_fAngularVelocityAngle;
    /* 0x0040 */ Asura_Vector_3 m_xMovementOffsetPosition;
    /* 0x004C */ Asura_Quat m_xMovementOffsetQuat;
    /* 0x005C */ Asura_Hierarchy_TweenStore_BoneData *m_pxBoneData;
};




























































































// match: 0x00B76610
inline void Asura_Hierarchy_TweenStore_BoneData::GetPosition(Asura_Vector_3 &xPosition) const
{
    xPosition = m_xPosition;
}





// match: 0x00B76670
inline void Asura_Hierarchy_TweenStore_BoneData::GetOrientation(Asura_Quat &xOrientation) const
{
    xOrientation = m_xOrientation;
}





// match: 0x00B77B50
inline void Asura_Hierarchy_TweenStore_BoneData::GetOrientation(Asura_Matrix_3x3 &xOrientation) const
{
    m_xOrientation.ToMatrix(xOrientation);
}


// match: 0x00B8A5A0
inline void Asura_Hierarchy_TweenStore_BoneData::GetTransform(Asura_AMatrix4x4 &xTransform) const
{
    Asura_AMatrix4x4 xTemp(m_xOrientation, m_xPosition);

    xTransform = xTemp;
}









































































































// match: 0x00B746B0
inline bool Asura_Hierarchy_Tween::IsBlendError() const { return m_bBlendError; }





































































































































































// match: 0x00B8A950
inline bool Asura_Hierarchy_Tween::IsBoneDataValid(const unsigned int uBone) const
{
    const unsigned int uArrayIndex = uBone >> 5;
    const unsigned int uBitShift = uBone & 31;
    const unsigned int uBitMask = 1 << uBitShift;
    return (m_auBoneDataValid[uArrayIndex] & uBitMask) != 0;
}



































































































































































































































































































































































































// match: 0x00BAB670
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
inline void Asura_Hierarchy_Tween::BlendVelocity(const Asura_Vector_3 &xVelocity, const bool bDelta, const float fWeight, const bool bSlerp)
{
    if (fWeight >= 1.0f) {

        m_xVelocity = xVelocity;
        m_bHasVelocity = true;

    } else {

        if (m_bHasVelocity) {

            if (!bDelta && IsBoneDataDelta(0)) {

                m_bBlendError = true;




            } else {

                if (bSlerp) {


                    Asura_AVector3 xOutVec;
                    Asura_AVector3 xNormFrom(m_xVelocity);
                    Asura_AVector3 xNormTo(xVelocity);
                    const float fFromMag = xNormFrom.NormaliseReturningMagnitude();
                    float fToMag = xNormTo.NormaliseReturningMagnitude();
                    fToMag = Asura_Maths::Lerp(fFromMag, fToMag, fWeight);
                    if (fFromMag == 0.0f) {

                        xOutVec = xNormTo;

                    } else if (fToMag == 0.0f) {

                        xOutVec = xNormFrom;

                    } else {

                        Asura_Quat xRot;
                        Asura_AVector3 xAxis;
                        xRot.RotationFromAToB(xNormFrom, xNormTo);
                        float fAngle = xRot.ToRotation(xAxis);
                        fAngle *= fWeight;
                        xRot.FromRotation(fAngle, xAxis);
                        xOutVec = xRot.RotateVector(xNormFrom);
                    }
                    xOutVec *= fToMag;
                    m_xVelocity = Asura_Vector_3(xOutVec);

                } else {

                    m_xVelocity.Lerp(xVelocity, fWeight);
                }
            }

        } else {

            m_xVelocity = xVelocity * fWeight;
            m_bHasVelocity = true;
        }
    }
}




























































































































































































































// match: 0x00B77BB0
inline bool Asura_Hierarchy_Tween::HasBoneData() const
{
    return m_pxBoneData != NULL;
}
// match: 0x00B766D0
inline const Asura_Hierarchy_TweenStore_BoneData &Asura_Hierarchy_Tween::GetBoneData(const unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_uNumberOfBones, "Bone index out of range. Returning data for bone 0");
    if (uIndex < m_uNumberOfBones) {

        return m_pxBoneData[uIndex];
    }
    else
    {
        return m_pxBoneData[0];
    }
}
























































































// match: 0x00B767B0
inline bool Asura_Hierarchy_Tween::IsPositionDataValid() const
{
    return m_bPositionDataValid;
}





// match: 0x00B76800
inline bool Asura_Hierarchy_Tween::IsPositionDataInWorldspace() const
{
    return m_bPositionDataInWorldspace;
}
