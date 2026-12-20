#pragma once

#include "Entity/PhysicalObject/Moves/Asura_MoveData_OrientationInterpolation.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_PositionInterpolation.h"

class Asura_MoveData_Animation;
class Asura_Movement_System;
class Asura_Msg_Move;

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Move_AnimTemplateAnim : public T {
public:
    Asura_Move_AnimTemplateAnim(Asura_Movement_System &);
    virtual ~Asura_Move_AnimTemplateAnim();
    static unsigned int GetStaticHash();
protected:
    virtual bool ShouldStart() const;
    virtual bool Start(const Asura_Msg_Move *);
    virtual void Abort();
    virtual void Finish();
    virtual const char *GetName() const;
private:
    /* 0x0080 */ Asura_MoveData_Animation *m_pxAnimTemplateAnimationData;
    /* 0x0090 */ Asura_MoveData_PositionInterpolation m_xPositionInterpolationData;
    /* 0x0120 */ Asura_MoveData_OrientationInterpolation m_xOrientationInterpolationData;
public:
    typedef T PARENT;
};
