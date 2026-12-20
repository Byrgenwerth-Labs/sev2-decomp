#include "Animation/Asura_Animation_MarkerPointData.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"






























// match: 0x00B877A0
Asura_Animation_MarkerPointData::Asura_Animation_MarkerPointData() : m_xData(8, NULL)
{
}
// match: 0x00B87800
void Asura_Animation_MarkerPointData::Clear()
{
    m_xData.Clear();
}
// match: 0x00B87850
void Asura_Animation_MarkerPointData::UpdateMarkerPoint(const Asura_Animation *pxAnim, unsigned int uMarkerHash)
{
    if (pxAnim == NULL) {
        return;
    }

    pxAnim->m_xControllerData.UpdateBones(pxAnim, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_NORMAL_LOD);

    MarkerPointData *pxMarkerData = m_xData.Find(uMarkerHash);
    if (pxMarkerData != NULL) {
        if (pxMarkerData->m_uUpdateStamp != pxAnim->GetCachedControllerData().GetBonesUpdateStamp()) {
            if (Get(pxAnim, uMarkerHash, *pxMarkerData)) {
                pxMarkerData->m_uUpdateStamp = pxAnim->GetCachedControllerData().GetBonesUpdateStamp();
            } else {






                ASURA_ASSERTF(0, "Cached marker point %08x no longer exists!\n", uMarkerHash);
                m_xData.Erase(uMarkerHash);
            }
        }
    } else {
        MarkerPointData xNewData;
        if (Get(pxAnim, uMarkerHash, xNewData)) {
            xNewData.m_uUpdateStamp = pxAnim->GetCachedControllerData().GetBonesUpdateStamp();
            m_xData.Insert(uMarkerHash, xNewData);
        }
    }
}



// match: 0x00B87B00
bool Asura_Animation_MarkerPointData::GetMarkerLocation(unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, const Asura_Animation *pxAnim, bool bWorldSpace) const
{
    ASURA_ASSERT((!bWorldSpace || pxAnim), "Unable to get worldspace marker point without parent anim!\n");
    if (bWorldSpace == true && pxAnim == NULL) {
        return false;
    }

    MarkerPointData *pxMarkerData = m_xData.Find(uMarkerHash);
    if (pxMarkerData == NULL) {
        MarkerPointData xNewData;
        if (Get(pxAnim, uMarkerHash, xNewData)) {
            xNewData.m_uUpdateStamp = pxAnim->GetCachedControllerData().GetBonesUpdateStamp();
            if (m_xData.Insert(uMarkerHash, xNewData)) {
                pxMarkerData = &xNewData;
            }
        }
    } else {
        if (pxMarkerData->m_uUpdateStamp < pxAnim->GetCachedControllerData().GetBonesUpdateStamp()) {
            if (!Get(pxAnim, uMarkerHash, *pxMarkerData)) {









                ASURA_ASSERTF(0, "Cached marker point %08x no longer exists!\n", uMarkerHash);
                m_xData.Erase(uMarkerHash);
                pxMarkerData = NULL;
            }
        }
    }

    if (pxMarkerData != NULL) {
        Asura_Vector_3 xPosition(pxMarkerData->m_xPosition);
        Asura_Quat xOrientation;
        xOrientation = pxMarkerData->m_xOrientation;

        if (bWorldSpace && !pxMarkerData->m_bWorldspace) {
            xPosition = pxAnim->GetOrientQuat().RotateVector(xPosition);
            xPosition += pxAnim->GetPosition();
            xOrientation = pxAnim->GetOrientQuat() * xOrientation;
        }

        if (pxOutputPosition != NULL) {
            *pxOutputPosition = xPosition;
        }

        if (pxOutputMatrix != NULL) {
            xOrientation.ToMatrix(*pxOutputMatrix);
        }

        return true;
    }

    return false;
}








// match: 0x00B87EC0
// stop: relocation CRC 0x098C9CDE vs 0xD8E21B0F (data CRC 0x7C7856EE and all instructions/referents identical; ucIgnore scope / $LN numbering)
bool Asura_Animation_MarkerPointData::Get(const Asura_Animation *pxAnim, unsigned int uMarkerHash, MarkerPointData &xData) const
{
    if (pxAnim->m_apxSkins[0] == NULL)
        return false;


    int iMarkerIndex = -1;
    for (int iSkinIndex = 0; iSkinIndex < 3; ++iSkinIndex) {
        if (pxAnim->m_apxSkins[iSkinIndex] != NULL)
            if (pxAnim->m_apxSkins[iSkinIndex]->GetMarkerPointIndex(uMarkerHash, iMarkerIndex)) {
                ASURA_ASSERT(iMarkerIndex >= 0 && iMarkerIndex < pxAnim->m_apxSkins[iSkinIndex]->NumberOfMarkerPoints, "");
                Asura_Hierarchy_Marker_Point *pxMarker = &pxAnim->m_apxSkins[iSkinIndex]->MarkerPoint[iMarkerIndex];
                const Asura_Hierarchy_Tween *pxTweenStorage = pxAnim->GetTweenStore();
                Asura_Vector_3 xPosition(pxMarker->Position);
                Asura_Quat xQuat(pxMarker->Matrix);
                int iBoneIndex = pxMarker->BoneIndex;






                ASURA_ASSERTF(iBoneIndex < static_cast<int>(pxTweenStorage->GetNumberOfBones()), "Bad bone index for marker point '%s' on skin '%s'.", pxMarker->GetName().GetString(), pxAnim->m_apxSkins[iSkinIndex]->GetName());

                if (iBoneIndex != -1) {
                    if (iBoneIndex < static_cast<int>(pxTweenStorage->GetNumberOfBones())) {
                    if (pxTweenStorage->IsPositionDataInWorldspace()) {
                        const Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTweenStorage->GetBoneData(iBoneIndex);
                        Asura_Vector_3 xBonePos;
                        Asura_Quat xBoneOri;
                        xBoneData.GetPosition(xBonePos);
                        xBoneData.GetOrientation(xBoneOri);
                        xPosition = xBoneOri.RotateVector(xPosition);
                        xPosition += xBonePos;
                        xQuat = xBoneOri * xQuat;
                    } else {
                        while (iBoneIndex >= 0) {
                            const Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTweenStorage->GetBoneData(iBoneIndex);
                            Asura_Vector_3 xBonePos;
                            Asura_Quat xBoneOri;
                            xBoneData.GetPosition(xBonePos);
                            xBoneData.GetOrientation(xBoneOri);
                            xPosition = xBoneOri.RotateVector(xPosition);
                            xPosition += xBonePos;
                            xQuat = xBoneOri * xQuat;

                            if (iBoneIndex == 0) {
                                break;
                            }
                            iBoneIndex = pxAnim->m_apxSkins[iSkinIndex]->ParentBone[iBoneIndex];
                        }
                    }
                }
                }

                if (pxTweenStorage->IsPositionDataInWorldspace() && iBoneIndex != -1) {
                    xData.m_bWorldspace = true;
                } else {
                    xData.m_bWorldspace = false;
                }

                xData.m_xOrientation = xQuat;
                xData.m_xPosition = xPosition;

                return true;
            }
    }

    return false;
}
