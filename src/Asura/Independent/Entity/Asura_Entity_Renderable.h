#pragma once

#include "Core/Asura_Classified_List.h"
#include "Entity/Asura_Entity.h"
class Asura_Bounding_Box;
template <typename T> class Asura_DynamicBVH;
class Asura_Euler_3;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_PosAndOriInterpolator;
class Asura_Quat;
class Asura_Vector_3;

// vtable: 0x01946668
// vtable: 0x019466D8
class Asura_Entity_Renderable : public Asura_Entity_Client {
public:
    enum TimeLagType {
        TimeLag_LocalPlayer = 0,
        TimeLag_NetworkEntity = 1,
        TimeLag_Projectile = 2,
        NumTimeLagTypes = 3,
    };
    typedef Asura_Entity_Client PARENT;
    Asura_Entity_Renderable(unsigned short usClassification);
    virtual ~Asura_Entity_Renderable();
    virtual const Asura_Vector_3 &GetCurrentPosition() const; // vtable +0x04
    virtual const Asura_Matrix_3x3 &GetCurrentOrientation() const; // vtable +0x08
    virtual void GetCurrentVelocity(Asura_Vector_3 &xVelocity) const; // vtable +0x0C
    void GetCurrentAngularVelocity(Asura_Euler_3 &xEuler) const;
    void SetTimeLagType(Asura_Entity_Renderable::TimeLagType eType);
    virtual bool GetPositionForDialogue(Asura_Vector_3 &xPosition) const;
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation); // vtable +0x10























    // match: 0x00CEBA20
    bool IsInvisible() const { return m_ucInvisibleFlags != 0; }
    void SetInvisibleFlag(bool bInvisible);
    bool GetInvisibleFlag() const { return m_bInvisibleGeneral; }
    void SetInvisibleByPhysicalFlag(bool bInvisible);
    bool GetInvisibleByPhysicalFlag() const { return m_bInvisibleByPhysicalFlag; }
    void SetInvisibleByCutscene(bool bInvisible);
    bool GetInvisibleByCutscene() const { return m_bInvisibleByCutscene; }
    void SetInvisibleByDeactivation(bool bInvisible);
    bool GetInvisibleByDeactivation() const { return m_bInvisibleByDeactivation; }








    // match: 0x00D7A130
    virtual bool WasRenderedThisFrame() const { return false; } // vtable +0x14
    static void DoRenderDebugInfo();
    virtual void RenderDebugInfo();


    // match: 0x00D7A170
    virtual void OnVisibilityChanged() {} // vtable +0x18
    void AddToRenderableList();
    void RemoveFromRenderableList();
    virtual void Render() = 0; // vtable +0x1C


    // match: 0x00D7A1B0
    virtual void RenderShadow() {} // vtable +0x20




    // match: 0x00D7A1F0
    virtual bool HasShadow() { return false; } // vtable +0x24
    // match: 0x00D7A230
    virtual void SetTexturePriority() {} // vtable +0x28
    // match: 0x01547E00
    void SetEntityAlwaysMoves(const bool bAlwaysMoves) { m_bEntityAlwaysMoves = bAlwaysMoves; }
    virtual void GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const; // vtable +0x2C




    // match: 0x00D7A270
    virtual bool LOSTest(const Asura_LOS_InputData *, Asura_LOS_OutputData *) // vtable +0x30
    {
        return false;
    }


    // match: 0x00D7A2B0
    virtual void GetRenderAABB(Asura_Bounding_Box &xAABB) const { GetLineOfSightAABB(xAABB); } // vtable +0x34





    // match: 0x00D7A320
    virtual bool IsVisibleToCurrentCamera() const { return true; } // vtable +0x38
    static void Reset();
protected:
    void AddToLineOfSightList();
    void RemoveFromLineOfSightList() const;
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
private:
    void SetInvisibleInternal(bool bInvisible, bool bWasInvisible);
public:
    void ProcessNewPositionAndOrientationData(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, float fServerTimestamp);
protected:
    void InitialiseMovingObject(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientQuat, const Asura_Vector_3 &xVelocity, float fServerTime);
    const Asura_Vector_3 &GetLastReportedPosition() const;
    const Asura_Quat &GetLastReportedOrientation() const;
    void GetLastReportedOrientationMatrix(Asura_Matrix_3x3 &xMat) const;


















    // match: 0x00D7A360
    virtual void SetEntityCurrentlyMoving(bool bMoving) {} // vtable +0x3C
    /* 0x000C */ Asura_PosAndOriInterpolator *m_pxPosAndOriInterpolator;
    /* 0x0010 */ mutable unsigned int m_uCurrentPositionFrameStamp;
    /* 0x0014 */ mutable unsigned int m_uCurrentOrientationFrameStamp;
    /* 0x0018 */ mutable Asura_Vector_3 m_xCurrentPosition;
    /* 0x0024 */ mutable Asura_Matrix_3x3 m_xCurrentOrientation;
    /* 0x0048 */ mutable Asura_Vector_3 m_xCurrentVelocity;
    /* 0x0054:0 */ unsigned char m_bIgnoreVisibilityChecks : 1;
    /* 0x0054:1 */ unsigned char m_bIsEntityCurrentlyMoving : 1;
    /* 0x0054:2 */ unsigned char m_bEntityAlwaysMoves : 1;
    /* 0x0054:3 */ unsigned char m_bRemoveFromRenderableListIfInvisible : 1;
    /* 0x0054:4 */ unsigned char m_bIsInRenderableList : 1;
    /* 0x0054:5 */ mutable unsigned char m_bIsInLOSList : 1;
private:
    union {
        /* 0x0055 */ unsigned char m_ucInvisibleFlags;
        struct {
            /* 0x0055:0 */ unsigned char m_bInvisibleGeneral : 1;
            /* 0x0055:1 */ unsigned char m_bInvisibleByPhysicalFlag : 1;
            /* 0x0055:2 */ unsigned char m_bInvisibleByCutscene : 1;
            /* 0x0055:3 */ unsigned char m_bInvisibleByDeactivation : 1;
        };
    };
public:




















    // match: 0x00E60A20
    static Asura_Entity_Renderable *FindEntity(unsigned int uGuid) { return s_xList.FindObject(uGuid, true); }
    // match: 0x00D84390
    static const Asura_Classified_List<Asura_Entity_Renderable> *GetList() { return &s_xList; }

    // match: 0x00D7B980
    static const Asura_Classified_List<Asura_Entity_Renderable> *GetRenderableList() { return &s_xRenderableList; }
    static void UpdateRenderableBVH();
    static const Asura_DynamicBVH<Asura_Entity_Renderable> &GetRenderableBVH();
    static void FinishedWithRenderableBVH();
    static bool IsRenderableBVHInUse();
    static const Asura_DynamicBVH<Asura_Entity_Renderable> &GetLineOfSightBVH();
    static unsigned int GetNumRenderable();
private:
    static Asura_Classified_List<Asura_Entity_Renderable> s_xList;
    static Asura_Classified_List<Asura_Entity_Renderable> s_xRenderableList;
    static bool s_bRenderableListChanged;
    static Asura_DynamicBVH<Asura_Entity_Renderable> s_xRenderableBVH;
    void AddToList();
    void RemoveFromList();
};
