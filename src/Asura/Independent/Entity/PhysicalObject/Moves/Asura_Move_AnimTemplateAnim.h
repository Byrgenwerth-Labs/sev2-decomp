#pragma once

#include "Entity/PhysicalObject/Moves/Asura_MoveData_OrientationInterpolation.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_PositionInterpolation.h"
#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_Animation.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
class Asura_MoveData_Animation;
class Asura_Movement_System;
class Asura_Msg_Move;
// vtable: 0x019DE3F0
// vtable: 0x019E0728
// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Move_AnimTemplateAnim : public T {
public:
    Asura_Move_AnimTemplateAnim(Asura_Movement_System &xParentSystem);
    virtual ~Asura_Move_AnimTemplateAnim();
    // match: 0x01538FD0
    static unsigned int GetStaticHash() { return 0x591CE83D; } // match: 0x01577420
protected:
    // match: 0x01538010
    virtual bool ShouldStart() const { return false; } // match: 0x015744E0
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Abort();
    virtual void Finish();
    // match: 0x01538050
    virtual const char *GetName() const { return "Asura_Move_AnimTemplateAnim"; } // match: 0x01576710
private:
    /* 0x0080 */ Asura_MoveData_Animation *m_pxAnimTemplateAnimationData;
    /* 0x0090 */ Asura_MoveData_PositionInterpolation m_xPositionInterpolationData;
    /* 0x0120 */ Asura_MoveData_OrientationInterpolation m_xOrientationInterpolationData;
public:
    typedef T PARENT;
};





























// match: 0x01576670
template <typename T>
Asura_Move_AnimTemplateAnim<T>::Asura_Move_AnimTemplateAnim(Asura_Movement_System &xParentSystem) : T(xParentSystem, GetStaticHash()), m_pxAnimTemplateAnimationData(NULL)
{
}
// match: 0x01576750
template <typename T>
Asura_Move_AnimTemplateAnim<T>::~Asura_Move_AnimTemplateAnim()
{
    delete m_pxAnimTemplateAnimationData;
}
// match: 0x01576840
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <typename T>
bool Asura_Move_AnimTemplateAnim<T>::Start(const Asura_Msg_Move *pxStartMsg) {
    if (pxStartMsg == NULL) {

        return false;
    }


    const Asura_Msg_Move_Start_AnimTemplateAnim *pxATAStartMsg = static_cast<const Asura_Msg_Move_Start_AnimTemplateAnim *>(pxStartMsg);

    delete m_pxAnimTemplateAnimationData;
    Asura_MoveData_GS2AnimationTemplate *pxGS2MoveData = new Asura_MoveData_GS2AnimationTemplate(
        this->GetParentSystem().GetOwner(),
        pxATAStartMsg->GetAnimTemplateUniqueID(),
        pxATAStartMsg->GetAnimPriority(),
        pxATAStartMsg->GetControllerGroupHash());
    m_pxAnimTemplateAnimationData = pxGS2MoveData;
    if (m_pxAnimTemplateAnimationData == NULL) {

        return false;
    }

    pxGS2MoveData->SetLeaveAnimAtEnd(true);
    pxGS2MoveData->SetTemplateTime(pxATAStartMsg->GetTemplateStartTime());
    this->InitialiseAnimation(*m_pxAnimTemplateAnimationData, NULL);

    if (!pxATAStartMsg->GetOwnerIsExternalControl()) {


        this->SetPositionUsage(Asura_Move::POSITION_SET_FROM_VELOCITY);

    } else if (pxATAStartMsg->GetIsStartNotDestPosOri()) {


        this->SetPositionUsage(Asura_Move::POSITION_SET_DIRECTLY);
        this->SetOrientationUsage(Asura_Move::ORIENTATION_SET_DIRECTLY);

    } else {


        m_xOrientationInterpolationData.SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::STRETCH_MOVEMENT_OFFSET);
        m_xPositionInterpolationData.SetMovementOffsetOperation(Asura_MoveData_PositionInterpolation::STRETCH_MOVEMENT_OFFSET);

        const float fParametricDuration = 1.0f - pxATAStartMsg->GetTemplateStartTime();
        const float fDuration = Asura_Maths::Max<float>(0.2f, m_pxAnimTemplateAnimationData->GetAnimationDuration() * fParametricDuration);
        m_xOrientationInterpolationData.SetDuration(fDuration);
        m_xOrientationInterpolationData.SetFinal(pxATAStartMsg->GetOrientQ());
        m_xOrientationInterpolationData.SetSingularityHintAxis(Asura_AVector3(0.0f, 1.0f, 0.0f));
        m_xPositionInterpolationData.SetDuration(fDuration);
        m_xPositionInterpolationData.SetFinal(pxATAStartMsg->GetPosition());

        this->InitialiseOrientationInterpolation(m_xOrientationInterpolationData);
        this->InitialisePositionInterpolation(m_xPositionInterpolationData);
    }

    return PARENT::Start(pxStartMsg);
}
// match: 0x01576BF0
template <typename T>
void Asura_Move_AnimTemplateAnim<T>::Abort()
{
    PARENT::Abort();


    float fTweenOutDuration = 0.0f;

    const Asura_MoveData_GS2AnimationTemplate *pxGS2MoveData = static_cast<const Asura_MoveData_GS2AnimationTemplate *>(m_pxAnimTemplateAnimationData);
    if (pxGS2MoveData != NULL && pxGS2MoveData->GetCurrentEntry() != NULL) {

        fTweenOutDuration = pxGS2MoveData->GetCurrentEntry()->GetTweenOutTime();
    }

    Axon_GS2_AnimSequenceData_Handler *pxGS2AnimHandler = this->GetParentSystem().GetOwner().GetAnimSequenceHandler();
    if (pxGS2AnimHandler != NULL) {

        pxGS2AnimHandler->RequestDestroyFidgets(fTweenOutDuration);
    }
}
// match: 0x01576CD0
template <typename T>
void Asura_Move_AnimTemplateAnim<T>::Finish()
{
    PARENT::Finish();


    float fTweenOutDuration = 0.0f;

    const Asura_MoveData_GS2AnimationTemplate *pxGS2MoveData = static_cast<const Asura_MoveData_GS2AnimationTemplate *>(m_pxAnimTemplateAnimationData);
    if (pxGS2MoveData != NULL && pxGS2MoveData->GetCurrentEntry() != NULL) {

        fTweenOutDuration = pxGS2MoveData->GetCurrentEntry()->GetTweenOutTime();
    }

    Axon_GS2_AnimSequenceData_Handler *pxGS2AnimHandler = this->GetParentSystem().GetOwner().GetAnimSequenceHandler();
    if (pxGS2AnimHandler != NULL) {

        pxGS2AnimHandler->RequestDestroyFidgets(fTweenOutDuration);
    }
}
