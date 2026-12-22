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
    Asura_Hierarchy_TweenStore_BoneData() {}

private:
    Asura_Hierarchy_TweenStore_BoneData(const Asura_Hierarchy_TweenStore_BoneData &);

public:
    Asura_Hierarchy_TweenStore_BoneData &operator=(const Asura_Hierarchy_TweenStore_BoneData &xOther);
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

























// match: 0x00BC8DE0
inline Asura_Hierarchy_TweenStore_BoneData &Asura_Hierarchy_TweenStore_BoneData::operator=(const Asura_Hierarchy_TweenStore_BoneData &xOther)
{
    m_xPosition = xOther.m_xPosition;
    m_xOrientation = xOther.m_xOrientation;
    return *this;
}
// match: 0x00BADE10
inline void Asura_Hierarchy_TweenStore_BoneData::AddBoneData(const Asura_Quat &xOrientation)
{
    m_xOrientation = m_xOrientation * xOrientation;
}
// match: 0x00BAE340
inline void Asura_Hierarchy_TweenStore_BoneData::AddBoneData(const Asura_Vector_3 &xPosition)
{
    Asura_Vector_3 xRotatedPosition = m_xOrientation.RotateVector(xPosition);

    m_xPosition += xRotatedPosition;
}
// match: 0x00BB6B80
inline void Asura_Hierarchy_TweenStore_BoneData::AddBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther)
{

    AddBoneData(xOther.m_xPosition);
    AddBoneData(xOther.m_xOrientation);
}
// match: 0x00BADEA0
inline void Asura_Hierarchy_TweenStore_BoneData::AddFromEmptyBoneData(const Asura_Quat &xOrientation)
{
    m_xOrientation = xOrientation;
}
// match: 0x00BAE400
inline void Asura_Hierarchy_TweenStore_BoneData::AddFromEmptyBoneData(const Asura_Vector_3 &xPosition)
{
    m_xPosition = xPosition;
}
// match: 0x00BB6BF0
inline void Asura_Hierarchy_TweenStore_BoneData::AddFromEmptyBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther)
{

    AddFromEmptyBoneData(xOther.m_xPosition);
    AddFromEmptyBoneData(xOther.m_xOrientation);
}
// match: 0x00BADF00
inline void Asura_Hierarchy_TweenStore_BoneData::AddBoneData(const Asura_Quat &xOrientation, const float fWeight)
{
    m_xOrientation = m_xOrientation * xOrientation.ScaleRotation(fWeight);
}
// match: 0x00BAE460
inline void Asura_Hierarchy_TweenStore_BoneData::AddBoneData(const Asura_Vector_3 &xPosition, const float fWeight)
{
    Asura_Vector_3 xRotatedPosition = m_xOrientation.RotateVector(xPosition);

    m_xPosition += xRotatedPosition * fWeight;
}
// match: 0x00BB6C60
inline void Asura_Hierarchy_TweenStore_BoneData::AddBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther, const float fWeight)
{

    AddBoneData(xOther.m_xPosition, fWeight);
    AddBoneData(xOther.m_xOrientation, fWeight);
}
// match: 0x00BADFA0
inline void Asura_Hierarchy_TweenStore_BoneData::AddFromEmptyBoneData(const Asura_Quat &xOrientation, const float fWeight)
{
    m_xOrientation = xOrientation.ScaleRotation(fWeight);
}
// match: 0x00BAE530
inline void Asura_Hierarchy_TweenStore_BoneData::AddFromEmptyBoneData(const Asura_Vector_3 &xPosition, const float fWeight)
{
    m_xPosition = xPosition * fWeight;
}
// match: 0x00BB6CE0
inline void Asura_Hierarchy_TweenStore_BoneData::AddFromEmptyBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther, const float fWeight)
{

    AddFromEmptyBoneData(xOther.m_xPosition, fWeight);
    AddFromEmptyBoneData(xOther.m_xOrientation, fWeight);
}
// match: 0x00BAE9E0
inline void Asura_Hierarchy_TweenStore_BoneData::BlendBoneData(const Asura_Quat &xOrientation)
{
    m_xOrientation = xOrientation;
}
// match: 0x00BAE740
inline void Asura_Hierarchy_TweenStore_BoneData::BlendBoneData(const Asura_Vector_3 &xPosition)
{
    m_xPosition = xPosition;
}
// match: 0x00BB7060
inline void Asura_Hierarchy_TweenStore_BoneData::BlendBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther)
{
    BlendBoneData(xOther.m_xPosition);
    BlendBoneData(xOther.m_xOrientation);
}
// match: 0x00BAEA40
inline void Asura_Hierarchy_TweenStore_BoneData::BlendBoneData(const Asura_Quat &xOrientation, const float fWeight)
{
    m_xOrientation.Slerp(xOrientation, fWeight);
}
// match: 0x00BAE7A0
inline void Asura_Hierarchy_TweenStore_BoneData::BlendBoneData(const Asura_Vector_3 &xPosition, const float fWeight)
{
    m_xPosition.Lerp(xPosition, fWeight);
}
// match: 0x00BB70D0
inline void Asura_Hierarchy_TweenStore_BoneData::BlendBoneData(const Asura_Hierarchy_TweenStore_BoneData &xOther, const float fWeight)
{
    BlendBoneData(xOther.m_xPosition, fWeight);
    BlendBoneData(xOther.m_xOrientation, fWeight);
}






// match: 0x00BB73E0
inline void Asura_Hierarchy_TweenStore_BoneData::SetPosition(const Asura_Vector_3 &xPosition)
{
    m_xPosition = xPosition;
}
// match: 0x00B76610
inline void Asura_Hierarchy_TweenStore_BoneData::GetPosition(Asura_Vector_3 &xPosition) const
{
    xPosition = m_xPosition;
}
// match: 0x00BB7440
inline void Asura_Hierarchy_TweenStore_BoneData::SetOrientation(const Asura_Quat &xOrientation)
{
    m_xOrientation = xOrientation;
}
// match: 0x00B76670
inline void Asura_Hierarchy_TweenStore_BoneData::GetOrientation(Asura_Quat &xOrientation) const
{
    xOrientation = m_xOrientation;
}
// match: 0x01110070
inline void Asura_Hierarchy_TweenStore_BoneData::SetOrientation(const Asura_Matrix_3x3 &xOrientation)
{
    m_xOrientation.FromMatrix(xOrientation);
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




    // match: 0x00BB4470
    bool AreAllBonesUsingDeltas() const { return m_uNumDeltaBones == m_uNumValidBones; }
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
    unsigned int GetNumberOfBones() const;
    bool IsPositionDataValid() const;
    void SetPositionDataValid(const bool bSet);
    bool IsPositionDataInWorldspace() const;
    void SetPositionDataInWorldspace(const bool bSet);








    // match: 0x00BB5A20
    void SetBlendError(const bool bError) { m_bBlendError = bError; }
    // match: 0x00B746B0
    bool IsBlendError() const { return m_bBlendError; }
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













































// match: 0x00BB4300
inline Asura_Hierarchy_Tween::Asura_Hierarchy_Tween()
{
    m_uFlags = 0;

    m_xVelocity.Zero();
    m_xAngularVelocityAxis = Asura_Vector_3(0.0f, 0.0f, 1.0f);
    m_fAngularVelocityAngle = 0.0f;
    m_xMovementOffsetPosition.Zero();
    m_xMovementOffsetQuat.Identity();
    m_pxBoneData = NULL;





}
// match: 0x00BB4830
inline Asura_Hierarchy_Tween::~Asura_Hierarchy_Tween()
{
    DeleteTweenStore();
}
// match: 0x00BB78B0
inline void Asura_Hierarchy_Tween::Invalidate()
{

    for (unsigned int u = 0; u < NUM_BONE_POSITION_DATA_VALID_ENTRIES; u++) {

        m_auBoneDataValid[u] = 0;
        m_auBoneDataDelta[u] = 0xFFFFFFFF;
    }


    m_uNumValidBones = 0;
    m_uNumDeltaBones = 0;


    m_bHasVelocity = false;
    m_bHasAngularVelocity = false;
    m_bHasMovementOffset = false;

    m_bBlendError = false;
}
// match: 0x00BADBA0
inline void Asura_Hierarchy_Tween::PreFetchBoneData(const unsigned int uBone)
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        Asura_Mem::PreFetchData(&m_pxBoneData[uBone], sizeof(Asura_Hierarchy_TweenStore_BoneData));
    }
}
// match: 0x00BAE030
inline void Asura_Hierarchy_Tween::SetBoneDataValid(const unsigned int uBone, const bool bDelta)
{
    const unsigned int uArrayIndex = uBone >> 5;
    const unsigned int uBitShift = uBone & 31;
    const unsigned int uBitMask = 1 << uBitShift;


    if ((m_auBoneDataValid[uArrayIndex] & uBitMask) == 0) {


        m_auBoneDataValid[uArrayIndex] |= uBitMask;
        m_uNumValidBones++;

        if (bDelta) {

            m_uNumDeltaBones++;

        } else {

            m_auBoneDataDelta[uArrayIndex] &= ~uBitMask;
        }

    } else {









        if (!bDelta && (m_auBoneDataDelta[uArrayIndex] & uBitMask) != 0) {

            m_uNumDeltaBones--;
            m_auBoneDataDelta[uArrayIndex] &= ~uBitMask;
        }
    }
}
// match: 0x00B8A950
inline bool Asura_Hierarchy_Tween::IsBoneDataValid(const unsigned int uBone) const
{
    const unsigned int uArrayIndex = uBone >> 5;
    const unsigned int uBitShift = uBone & 31;
    const unsigned int uBitMask = 1 << uBitShift;

    return (m_auBoneDataValid[uArrayIndex] & uBitMask) != 0;
}
// match: 0x00BAB340
inline bool Asura_Hierarchy_Tween::IsBoneDataDelta(const unsigned int uBone) const
{
    const unsigned int uArrayIndex = uBone >> 5;
    const unsigned int uBitShift = uBone & 31;
    const unsigned int uBitMask = 1 << uBitShift;

    return (m_auBoneDataDelta[uArrayIndex] & uBitMask) != 0;
}
// match: 0x00BB72D0
inline void Asura_Hierarchy_Tween::SetBoneData(const unsigned int uBone, const Asura_Hierarchy_Bone_RestFrame &xRestFrameBone)
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        Asura_Hierarchy_TweenStore_BoneData &xMyBoneData = m_pxBoneData[uBone];

        xMyBoneData.SetPosition(xRestFrameBone.Position);
        xMyBoneData.SetOrientation(xRestFrameBone.Quat);
        SetBoneDataValid(uBone, false);
    }
}
// match: 0x00BADC90
inline void Asura_Hierarchy_Tween::AddBoneData(const unsigned int uBone, const Asura_Quat &xOrientation, const float fWeight)
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        Asura_Hierarchy_TweenStore_BoneData &xMyBoneData = m_pxBoneData[uBone];

        if (IsBoneDataValid(uBone)) {

            if (fWeight >= 1.0f) {

                xMyBoneData.AddBoneData(xOrientation);

            } else {

                xMyBoneData.AddBoneData(xOrientation, fWeight);
            }

        } else {

            if (fWeight >= 1.0f) {

                xMyBoneData.AddFromEmptyBoneData(xOrientation);

            } else {

                xMyBoneData.AddFromEmptyBoneData(xOrientation, fWeight);
            }
        }

        SetBoneDataValid(uBone, true);
    }
}
// match: 0x00BAE1D0
inline void Asura_Hierarchy_Tween::AddBoneData(const unsigned int uBone, const Asura_Vector_3 &xPosition, const float fWeight)
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        Asura_Hierarchy_TweenStore_BoneData &xMyBoneData = m_pxBoneData[uBone];

        if (IsBoneDataValid(uBone)) {

            if (fWeight >= 1.0f) {

                xMyBoneData.AddBoneData(xPosition);

            } else {

                xMyBoneData.AddBoneData(xPosition, fWeight);
            }

        } else {

            if (fWeight >= 1.0f) {

                xMyBoneData.AddFromEmptyBoneData(xPosition);

            } else {

                xMyBoneData.AddFromEmptyBoneData(xPosition, fWeight);
            }
        }
    }



}
// match: 0x00BB6A00
inline void Asura_Hierarchy_Tween::AddBoneData(const unsigned int uBone, const Asura_Hierarchy_TweenStore_BoneData &xBoneData, const float fWeight)
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        Asura_Hierarchy_TweenStore_BoneData &xMyBoneData = m_pxBoneData[uBone];

        if (IsBoneDataValid(uBone)) {

            if (fWeight >= 1.0f) {

                xMyBoneData.AddBoneData(xBoneData);

            } else {

                xMyBoneData.AddBoneData(xBoneData, fWeight);
            }

        } else {

            if (fWeight >= 1.0f) {

                xMyBoneData.AddFromEmptyBoneData(xBoneData);

            } else {

                xMyBoneData.AddFromEmptyBoneData(xBoneData, fWeight);
            }
        }

        SetBoneDataValid(uBone, true);
    }
}
// match: 0x00BAE5A0
inline void Asura_Hierarchy_Tween::BlendBoneData(const unsigned int uBone, const Asura_Vector_3 &xPosition, const bool bDelta, const float fWeight)
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        Asura_Hierarchy_TweenStore_BoneData &xMyBoneData = m_pxBoneData[uBone];

        if (fWeight >= 1.0f) {

            xMyBoneData.BlendBoneData(xPosition);




        } else {

            if (IsBoneDataValid(uBone)) {

                if (bDelta != IsBoneDataDelta(uBone)) {



                    m_bBlendError = true;




                } else {

                    xMyBoneData.BlendBoneData(xPosition, fWeight);
                }




            } else {

                if (bDelta) {

                    xMyBoneData.AddFromEmptyBoneData(xPosition, fWeight);




                } else {


                    m_bBlendError = true;
                }
            }
        }
    }



}
// match: 0x00BAE800
inline void Asura_Hierarchy_Tween::BlendBoneData(const unsigned int uBone, const Asura_Quat &xOrientation, const bool bDelta, const float fWeight)
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        Asura_Hierarchy_TweenStore_BoneData &xMyBoneData = m_pxBoneData[uBone];

        if (fWeight >= 1.0f) {

            xMyBoneData.BlendBoneData(xOrientation);
            SetBoneDataValid(uBone, bDelta);

        } else {

            if (IsBoneDataValid(uBone)) {

                if (bDelta != IsBoneDataDelta(uBone)) {



                    m_bBlendError = true;




                } else {

                    xMyBoneData.BlendBoneData(xOrientation, fWeight);
                    SetBoneDataValid(uBone, bDelta);
                }

            } else {

                if (bDelta) {

                    xMyBoneData.AddFromEmptyBoneData(xOrientation, fWeight);
                    SetBoneDataValid(uBone, true);

                } else {


                    m_bBlendError = true;
                }
            }
        }
    }



}
// match: 0x00BB6E80
inline void Asura_Hierarchy_Tween::BlendBoneData(const unsigned int uBone, const Asura_Hierarchy_TweenStore_BoneData &xBoneData, const bool bDelta, const float fWeight)
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        Asura_Hierarchy_TweenStore_BoneData &xMyBoneData = m_pxBoneData[uBone];

        if (fWeight >= 1.0f) {

            xMyBoneData.BlendBoneData(xBoneData);
            SetBoneDataValid(uBone, bDelta);

        } else {

            if (IsBoneDataValid(uBone)) {

                if (bDelta != IsBoneDataDelta(uBone)) {



                    m_bBlendError = true;




                } else {

                    xMyBoneData.BlendBoneData(xBoneData, fWeight);
                    SetBoneDataValid(uBone, bDelta);
                }

            } else {

                if (bDelta) {

                    xMyBoneData.AddFromEmptyBoneData(xBoneData, fWeight);
                    SetBoneDataValid(uBone, true);

                } else {


                    m_bBlendError = true;
                }
            }
        }
    }



}
// match: 0x00BB68B0
inline void Asura_Hierarchy_Tween::AddBoneDataIntoTweenStore(const Asura_Hierarchy_Skin &xSkin, const unsigned int uBone, const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        if (IsBoneDataValid(uBone)) {

            if (xIntoTweenStore.IsBoneDataValid(uBone)) {

                xIntoTweenStore.AddBoneData(uBone, m_pxBoneData[uBone], fWeight);

            } else {

                xIntoTweenStore.AddBoneData(uBone, m_pxBoneData[uBone], fWeight);
            }
        }
    }
}
// match: 0x00BB6D60
inline void Asura_Hierarchy_Tween::BlendBoneDataIntoTweenStore(const Asura_Hierarchy_Skin &xSkin, const unsigned int uBone, const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const
{
    ASURA_ASSERT(uBone < m_uNumberOfBones, "Bone index out of range.");
    if (uBone < m_uNumberOfBones) {

        if (IsBoneDataValid(uBone)) {

            const bool bDelta = IsBoneDataDelta(uBone);

            xIntoTweenStore.BlendBoneData(uBone, m_pxBoneData[uBone], bDelta, fWeight);
        }
    }
}
// match: 0x00BB7150
inline void Asura_Hierarchy_Tween::FillInvalidBoneDataWithRestPose(const Asura_Hierarchy_Skin &xSkin, const unsigned int uFirstBone, const unsigned int uLastBone)
{
    ASURA_ASSERT(uLastBone < m_uNumberOfBones && uFirstBone < m_uNumberOfBones, "Bone index out of range.");
    if (uLastBone < m_uNumberOfBones && uFirstBone < m_uNumberOfBones) {

        const Asura_Hierarchy_Bone_RestFrame *pxFromRestFrame = &xSkin.BoneRestPose[uFirstBone];
        Asura_Hierarchy_TweenStore_BoneData *pxToBoneData = &m_pxBoneData[uFirstBone];


        for (unsigned int uBone = uFirstBone; uBone <= uLastBone; uBone++, pxFromRestFrame++, pxToBoneData++) {

            if (!IsBoneDataValid(uBone)) {

                SetBoneData(uBone, *pxFromRestFrame);
            }
        }
    }
}
// match: 0x00BAB3C0
inline void Asura_Hierarchy_Tween::AddVelocity(const Asura_Vector_3 &xVelocity, const float fWeight)
{
    if (m_bHasVelocity) {

        if (fWeight >= 1.0f) {

            m_xVelocity += xVelocity;

        } else {

            m_xVelocity += xVelocity * fWeight;
        }

    } else {

        m_xVelocity = xVelocity * fWeight;
        m_bHasVelocity = true;
    }
}
// match: 0x00BB5A80
inline void Asura_Hierarchy_Tween::AddVelocityIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const
{
    if (m_bHasVelocity) {

        xIntoTweenStore.AddVelocity(m_xVelocity, fWeight);
    }
}
// match: 0x00BAB4B0
inline bool Asura_Hierarchy_Tween::BlendEmptyVelocity(const float fWeight)
{
    if (m_bHasVelocity) {

        if (fWeight >= 1.0f) {

            m_xVelocity = Asura_Maths::ZeroVector3;
            return true;

        } else {

            m_xVelocity.Lerp(Asura_Maths::ZeroVector3, fWeight);
            return true;
        }

    } else {

        m_xVelocity = Asura_Maths::ZeroVector3;
        m_bHasVelocity = true;
        return true;
    }
}
// match: 0x00BAB670
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
inline void Asura_Hierarchy_Tween::BlendVelocity(const Asura_Vector_3 &xVelocity, const bool bDelta, const float fWeight, const bool bSlerp) {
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
// match: 0x00BACB40
inline void Asura_Hierarchy_Tween::RotateVelocity(const Asura_Quat &xRot)
{
    m_xVelocity = xRot.RotateVector(m_xVelocity);
}
// match: 0x00BB5B00
inline void Asura_Hierarchy_Tween::BlendVelocityIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore, const bool bSlerp) const
{
    if (m_bHasVelocity) {

        const bool bDelta = IsBoneDataDelta(0);

        xIntoTweenStore.BlendVelocity(m_xVelocity, bDelta, fWeight, bSlerp);
    }
}
// match: 0x00BACBC0
inline void Asura_Hierarchy_Tween::AddAngularVelocity(const Asura_Vector_3 &xAxis, const float fAngle, const float fWeight)
{
    if (m_bHasAngularVelocity) {

        if (fWeight >= 1.0f) {

            m_xAngularVelocityAxis *= m_fAngularVelocityAngle;
            m_xAngularVelocityAxis += xAxis * fAngle;
            m_fAngularVelocityAngle = m_xAngularVelocityAxis.Normalise();

        } else {

            m_xAngularVelocityAxis *= m_fAngularVelocityAngle;
            m_xAngularVelocityAxis += xAxis * fAngle * fWeight;
            m_fAngularVelocityAngle = m_xAngularVelocityAxis.Normalise();
        }

    } else {

        m_xAngularVelocityAxis = xAxis;
        m_fAngularVelocityAngle = fAngle * fWeight;
        m_bHasAngularVelocity = true;
    }
}
// match: 0x00BB5D30
inline void Asura_Hierarchy_Tween::AddAngularVelocityIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const
{
    if (m_bHasAngularVelocity) {

        xIntoTweenStore.AddAngularVelocity(m_xAngularVelocityAxis, m_fAngularVelocityAngle, fWeight);
    }
}
// match: 0x00BACD40
inline bool Asura_Hierarchy_Tween::BlendEmptyAngularVelocity(const float fWeight)
{
    if (m_bHasAngularVelocity) {

        if (fWeight >= 1.0f) {

            m_fAngularVelocityAngle = 0.0f;
            return true;

        } else {

            m_fAngularVelocityAngle *= 1.0f - fWeight;
            return true;
        }

    } else {

        m_fAngularVelocityAngle = 0.0f;
        m_bHasAngularVelocity = true;
        return true;
    }
}
// match: 0x00BACE10
inline void Asura_Hierarchy_Tween::BlendAngularVelocity(const Asura_Vector_3 &xAxis, const float fAngle, const bool bDelta, const float fWeight)
{
    if (fWeight >= 1.0f) {

        m_xAngularVelocityAxis = xAxis;
        m_fAngularVelocityAngle = fAngle;
        m_bHasAngularVelocity = true;

    } else {

        if (m_bHasAngularVelocity) {

            if (!bDelta && IsBoneDataDelta(0)) {

                m_bBlendError = true;




            } else {

                m_xAngularVelocityAxis *= m_fAngularVelocityAngle;
                m_xAngularVelocityAxis.Lerp(xAxis * fAngle, fWeight);
                m_bHasAngularVelocity = true;

                m_fAngularVelocityAngle = m_xAngularVelocityAxis.Normalise();
            }

        } else {

            m_xAngularVelocityAxis = xAxis;
            m_fAngularVelocityAngle = fAngle * fWeight;
            m_bHasAngularVelocity = true;
        }
    }
}
// match: 0x00BB5E50
inline void Asura_Hierarchy_Tween::BlendAngularVelocityIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const
{
    if (m_bHasAngularVelocity) {

        const bool bDelta = IsBoneDataDelta(0);

        xIntoTweenStore.BlendAngularVelocity(m_xAngularVelocityAxis, m_fAngularVelocityAngle, bDelta, fWeight);
    }
}
// match: 0x00BACFB0
inline void Asura_Hierarchy_Tween::AddMovementOffset(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const float fWeight)
{
    if (m_bHasMovementOffset) {

        if (fWeight >= 1.0f) {

            m_xMovementOffsetPosition += xPosition;
            m_xMovementOffsetQuat = m_xMovementOffsetQuat * xOrientation;

        } else {

            m_xMovementOffsetPosition += xPosition * fWeight;
            m_xMovementOffsetQuat = m_xMovementOffsetQuat * xOrientation.ScaleRotation(fWeight);
        }

    } else {

        m_xMovementOffsetPosition = xPosition * fWeight;
        m_xMovementOffsetQuat = xOrientation.ScaleRotation(fWeight);
        m_bHasMovementOffset = true;
    }
}
// match: 0x00BB5EF0
inline void Asura_Hierarchy_Tween::AddMovementOffsetIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const
{
    if (m_bHasMovementOffset) {

        xIntoTweenStore.AddMovementOffset(m_xMovementOffsetPosition, m_xMovementOffsetQuat, fWeight);
    }
}
// match: 0x00BAD180
inline bool Asura_Hierarchy_Tween::BlendEmptyMovementOffset(const float fWeight)
{
    if (m_bHasMovementOffset) {

        if (fWeight >= 1.0f) {

            m_xMovementOffsetPosition = Asura_Maths::ZeroVector3;
            m_xMovementOffsetQuat = Asura_Maths::IdentityQuat;
            return true;

        } else {

            m_xMovementOffsetPosition.Lerp(Asura_Maths::ZeroVector3, fWeight);
            m_xMovementOffsetQuat.Slerp(Asura_Maths::IdentityQuat, fWeight);
            return true;
        }

    } else {

        m_xMovementOffsetPosition = Asura_Maths::ZeroVector3;
        m_xMovementOffsetQuat = Asura_Maths::IdentityQuat;
        m_bHasMovementOffset = true;
        return true;
    }
}
// match: 0x00BAD3A0
inline void Asura_Hierarchy_Tween::BlendMovementOffset(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const bool bDelta, const float fWeight)
{
    if (fWeight >= 1.0f) {

        m_xMovementOffsetPosition = xPosition;
        m_xMovementOffsetQuat = xOrientation;
        m_bHasMovementOffset = true;

    } else {

        if (m_bHasMovementOffset) {

            if (!bDelta && IsBoneDataDelta(0)) {

                m_bBlendError = true;




            } else {

                m_xMovementOffsetPosition.Lerp(xPosition, fWeight);
                m_xMovementOffsetQuat.Slerp(xOrientation, fWeight);
                m_bHasMovementOffset = true;
            }

        } else {

            m_xMovementOffsetPosition = xPosition * fWeight;
            m_xMovementOffsetQuat = xOrientation.ScaleRotation(fWeight);
            m_bHasMovementOffset = true;
        }
    }
}
// match: 0x00BB5F70
inline void Asura_Hierarchy_Tween::BlendMovementOffsetIntoTweenStore(const float fWeight, Asura_Hierarchy_Tween &xIntoTweenStore) const
{
    if (m_bHasMovementOffset) {

        const bool bDelta = IsBoneDataDelta(0);

        xIntoTweenStore.BlendMovementOffset(m_xMovementOffsetPosition, m_xMovementOffsetQuat, bDelta, fWeight);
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
// match: 0x00BCFB80
inline Asura_Hierarchy_TweenStore_BoneData &Asura_Hierarchy_Tween::GetBoneData(const unsigned int uIndex)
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
// match: 0x00BB80E0
inline bool Asura_Hierarchy_Tween::GetVelocity(Asura_Vector_3 &xVelocity) const
{
    if (m_bHasVelocity) {

        xVelocity = m_xVelocity;
        return true;

    } else {

        return false;
    }
}





// match: 0x00BB7EE0
inline bool Asura_Hierarchy_Tween::GetAngularVelocity(Asura_Vector_3 &xAxis, float &fAngle) const
{
    if (m_bHasAngularVelocity) {

        xAxis = m_xAngularVelocityAxis;
        fAngle = m_fAngularVelocityAngle;
        return true;

    } else {

        return false;
    }
}






// match: 0x00BB7FD0
inline bool Asura_Hierarchy_Tween::GetMovementOffset(Asura_Vector_3 *pxPosition, Asura_Quat *pxOrientation) const
{
    if (m_bHasMovementOffset) {

        if (pxPosition) {

            *pxPosition = m_xMovementOffsetPosition;
        }
        if (pxOrientation) {

            *pxOrientation = m_xMovementOffsetQuat;
        }
        return true;

    } else {

        return false;
    }
}












// match: 0x00B885A0
inline unsigned int Asura_Hierarchy_Tween::GetNumberOfBones() const
{
    return m_uNumberOfBones;
}
// match: 0x00B767B0
inline bool Asura_Hierarchy_Tween::IsPositionDataValid() const
{
    return m_bPositionDataValid;
}
// match: 0x00BB74A0
inline void Asura_Hierarchy_Tween::SetPositionDataValid(const bool bSet)
{
    m_bPositionDataValid = bSet;
}
// match: 0x00B76800
inline bool Asura_Hierarchy_Tween::IsPositionDataInWorldspace() const
{
    return m_bPositionDataInWorldspace;
}
// match: 0x00BB7500
inline void Asura_Hierarchy_Tween::SetPositionDataInWorldspace(const bool bSet)
{
    m_bPositionDataInWorldspace = bSet;
}
