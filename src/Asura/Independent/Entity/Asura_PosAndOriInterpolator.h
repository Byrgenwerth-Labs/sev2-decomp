#pragma once

#include "Entity/Asura_Entity_Renderable.h"

class Asura_Collision_Object;
class Asura_Euler_3;
class Asura_Matrix_3x3;
class Asura_Quat;
class Asura_Vector_3;


class Asura_PosAndOriInterpolator {
public:
    struct Asura_PosAndOriArrayEntry {
        /* 0x0000 */ Asura_Vector_3 m_xPosition;
        /* 0x000C */ Asura_Quat m_xQuat;
        /* 0x001C */ float m_fServerTime;
    };
    Asura_PosAndOriInterpolator();
    ~Asura_PosAndOriInterpolator();
    static unsigned int s_uNumPosAndOriInterpolators;














    // match: 0x00D7A3A0
    void SetOwnerGuid(const unsigned int uOwnerGuid) { m_uOwnerGuid = uOwnerGuid; }
    void GetCurrentPosition(Asura_Vector_3 &xOutputPos, Asura_Vector_3 &xOutputVel) const;
    void GetCurrentOrientation(Asura_Matrix_3x3 &xOutputMat) const;
    const Asura_Quat &GetCurrentOrientation() const;
    void GetCurrentAngularVelocity(Asura_Euler_3 &xOutputEuler) const;
    void ProcessNewData(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, float fServerTimestamp, const Asura_Vector_3 *pxActualVel);
    bool IsMoving() const;
    void ForceOrientation(const Asura_Matrix_3x3 &xOrientation);
    void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    const Asura_Vector_3 &GetLastReportedPosition() const;
    const Asura_Quat &GetLastReportedOrientation() const;
    float GetLastReportedServerTime() const;
    void InitialiseMovingObject(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientQuat, const Asura_Vector_3 &xVelocity, float fServerTime);












    void SetTimeLagType(Asura_Entity_Renderable::TimeLagType eType) { m_eTimeLagType = eType; } // match: 0x00D7ADC0
    // match: 0x00EC9320
    void SetCollisionObject(const Asura_Collision_Object *pxCollObj, int iDynamicsHandleToIgnore)
    {
        m_pxCollisionObject = pxCollObj;
        m_iDynamicsHandleToIgnore = iDynamicsHandleToIgnore;
    }
    void SetUseCubicSplineInterpolation(bool bEnable);
    bool IsUsingCubicSplineInterpolation();
    // match: 0x01559370
    void SetProcessNewDataIncrement(const float fIncrement) { m_fProcessNewDataIncrement = fIncrement; }

    float GetProcessNewDataIncrement() const { return m_fProcessNewDataIncrement; } // match: 0x00ECCB40
    void SetTotalEntries(const unsigned int uNumEntries);
    unsigned int GetTotalEntries() const;




    void SetUseCentreOfMassOffset(bool bUseCentreOfMassOffset) { m_bUseCentreOfMassOffset = bUseCentreOfMassOffset; } // match: 0x00EC9370
    bool IsUsingCentreOfMassOffset() const { return m_bUseCentreOfMassOffset; } // match: 0x00DA39E0
private:
    /* 0x0000 */ Asura_PosAndOriArrayEntry *m_pxEntries;
    /* 0x0004 */ Asura_Vector_3 *m_pxVelocities;
    /* 0x0008 */ unsigned int m_uTotalEntries;
    /* 0x000C */ int m_iLatestEntry;
    /* 0x0010 */ bool m_bAllowWrapForHistory;
    /* 0x0011 */ bool m_bUseCentreOfMassOffset;
    /* 0x0014 */ float m_fProcessNewDataIncrement;
    /* 0x0018 */ mutable Asura_Vector_3 m_xCurrentPos;
    /* 0x0024 */ mutable Asura_Vector_3 m_xCurrentVel;
    /* 0x0030 */ mutable Asura_Quat m_xCurrentOri;
    /* 0x0040 */ mutable float m_fCurPosTime;
    /* 0x0044 */ mutable float m_fCurOriTime;
    /* 0x0048 */ Asura_Entity_Renderable::TimeLagType m_eTimeLagType;
    /* 0x004C */ const Asura_Collision_Object *m_pxCollisionObject;
    /* 0x0050 */ int m_iDynamicsHandleToIgnore;
    /* 0x0054 */ unsigned int m_uOwnerGuid;
    void GetPosAndVel(Asura_Vector_3 &xPosOutput, Asura_Vector_3 &xVelOutput, float fTime, float fMaxExtrapolation) const;
    void InvalidateCache();
    bool ShouldPrintInput() const;
    bool ShouldPrintOutput() const;
};
