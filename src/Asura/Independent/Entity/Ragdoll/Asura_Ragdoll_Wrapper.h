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

// 0x10EC6: 48 bytes, unique name VAsura_Ragdoll_Wrapper@@, property 0x0226
class Asura_Ragdoll_Wrapper {
public:
    void SetShouldDestroyClientEntity(bool);
    void SetShouldDestroyServerEntity(bool);
    static bool RemoveMostObsoleteRagdoll(const bool, const bool, unsigned int);
    void SetFadeDelay(float);
    void SetFadeDuration(float);
    void SetAsFadingOut();
    bool IsFadingOut() const;
    float GetFadeParametric() const;
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    Asura_Physics_Ragdoll *GetPhysicsRagdollPointer() const;
    int GetPhysicsRagdollHandle() const;
    int GetWrapperID() const;
    unsigned int GetOwnerGuid() const;
    bool IsActive() const;
    void Deactivate();
    void Activate();
    const Asura_Bounding_Box &GetBB() const;
    void Update(Asura_Animation *);
    bool IsVisibleFromCurrentCamera();
    static int Create(unsigned int, unsigned int, int, const Asura_Physics_Ragdoll_Description &, Asura_Animation *, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, float);
    static void Destroy(int, bool);
    static Asura_Ragdoll_Wrapper *GetRagdollWrapper(int);
protected:
    Asura_Ragdoll_Wrapper(unsigned int, int, const Asura_Physics_Ragdoll_Description &, Asura_Animation *, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, float);
    virtual ~Asura_Ragdoll_Wrapper();
public:
    void SetShouldFadeOut(bool bFadeOut) { m_bFadeOut = bFadeOut; } // match: 0x01626730
protected:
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
