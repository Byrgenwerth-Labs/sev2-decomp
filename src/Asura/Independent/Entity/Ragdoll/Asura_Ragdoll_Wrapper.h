#pragma once

#include "Core/Asura_Handle.h"
#include "Visibility/Asura_Visibility_System.h"

class Asura_Animation;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Entity_Renderable;
class Asura_Matrix_3x3;
class Asura_Physics_Ragdoll;
class Asura_Physics_Ragdoll_Description;
class Asura_Vector_3;





















// vtable: 0x019552C8
// 0x10EC6: 48 bytes, unique name VAsura_Ragdoll_Wrapper@@, property 0x0226
class Asura_Ragdoll_Wrapper {

public:
    void SetShouldDestroyClientEntity(bool);

    // match: 0x0174AC60
    void SetShouldDestroyServerEntity(bool bDestroy) { m_bDestroyServerEntity = bDestroy; }
    // match: 0x01626730
    void SetShouldFadeOut(bool bFadeOut) { m_bFadeOut = bFadeOut; }

    void SetFadeDelay(float);
    void SetFadeDuration(float);
    void SetAsFadingOut();
    bool IsFadingOut() const;




    // match: 0x01751C10
    float GetFadeParametric() const { return IsFadingOut() ? m_fFadeOutTimer / m_fFadeOutDuration : 1.0f; }
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    Asura_Physics_Ragdoll *GetPhysicsRagdollPointer() const;

    // match: 0x01564D60
    // Asura_Ragdoll_Wrapper::GetPhysicsRagdollHandle
    int GetPhysicsRagdollHandle() const { return m_iPhysicsRagdollHandle; }






    // match: 0x00E60100
    // Asura_Ragdoll_Wrapper::GetWrapperID
    int GetWrapperID() const { return m_iHandlerID; }


    // match: 0x00E60140
    // Asura_Ragdoll_Wrapper::GetOwnerGuid
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; }
    bool IsActive() const;
    void Deactivate();
    void Activate();
    const Asura_Bounding_Box &GetBB() const;
    void Update(Asura_Animation *);









    // match: 0x00E60180
    // Asura_Ragdoll_Wrapper::IsVisibleFromCurrentCamera
    bool IsVisibleFromCurrentCamera() { return m_xVisibilityQuery.IsAABBVisibleFromCurrentCamera(GetBB()); }
    static int Create(unsigned int, unsigned int, int, const Asura_Physics_Ragdoll_Description &, Asura_Animation *, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, float);
    static void Destroy(int, bool);
    static Asura_Ragdoll_Wrapper *GetRagdollWrapper(int);
    static bool RemoveMostObsoleteRagdoll(const bool, const bool, unsigned int);
protected:
    Asura_Ragdoll_Wrapper(unsigned int, int, const Asura_Physics_Ragdoll_Description &, Asura_Animation *, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, float);
    virtual ~Asura_Ragdoll_Wrapper();
    void SetServerEntityAsDestroyed() const;
    void SetClientEntityAsDestroyed() const;
    bool IsClientEntityDestroyed() const;
    bool IsBetterToRemoveThan(const Asura_Ragdoll_Wrapper *, bool);
    static unsigned int GetNumberOfFadingRagdolls();
    Asura_Entity_Renderable *GetClientEntity() const;
    /* 0x0004 */ int m_iPhysicsRagdollHandle;
    /* 0x0008 */ int m_iHandlerID;
    /* 0x000C */ int m_iHandlerHandle;
    /* 0x0010 */ int m_iPriority;
    /* 0x0014 */ unsigned int m_uOwnerGuid;
    /* 0x0018 */ float m_fFadeOutDuration;
    /* 0x001C */ float m_fFadeOutTimer;
    /* 0x0020 */ float m_fFadeOutDelay;
    /* 0x0024 */ float m_fFadeOutDelayTimer;
    /* 0x0028 */ Asura_Visibility_Query m_xVisibilityQuery;
    union {
        /* 0x002C */ unsigned int m_uFlags;
        struct {
            /* 0x002C:0 */ unsigned int m_bIsLinkedInToVisibleModule : 1;
            /* 0x002C:1 */ unsigned int m_bIsLinkedInAndInFrustum : 1;
            /* 0x002C:2 */ unsigned int m_bWasRenderedThisFrame : 1;
            /* 0x002C:3 */ unsigned int m_bDestroyServerEntity : 1;
            /* 0x002C:4 */ unsigned int m_bDestroyClientEntity : 1;
            /* 0x002C:5 */ unsigned int m_bFadeOut : 1;
        };
    };
    static Asura_Tracking_Handle_List s_xHandlerHandleList;
    static Asura_Ragdoll_Wrapper *s_apxHandlers[];
    static int s_aiHandlerIDs[];
    static int s_iNextHandlerID;
};
