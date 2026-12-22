#pragma once

#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Maths/Asura_Interpolator.h"

class Asura_Animation;
class Asura_AnimationBlend;
class Asura_AnimationController_Group;
class Asura_ClientEntity_PhysicalObject;
class Asura_Message;
class Asura_MetaTag_Query;
class Asura_NetMsg;










































// pdbx: 0x31DD, 40 bytes
class Axon_Gamescene_AnimSequenceData {
public:
    Axon_Gamescene_AnimSequenceData();

    // match: 0x0155A2F0
    // stop: SHARED REFERENT module-local helper copy (tool gap)
    void SetInvalid() { m_fStartTimer = -LargeFloat; }
    /* 0x0000 */ float m_fStartTimer;
    /* 0x0004 */ unsigned int m_uAnimTemplateSequenceID;
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ Asura_Quat m_xOrientQ;
    union {
        /* 0x0024 */ unsigned int m_uFlags;
        struct {
            /* 0x0024:0 */ unsigned int m_bIsStartNotDestPosOri : 1;
            /* 0x0024:1 */ unsigned int m_bNeedsMvmntTranslation : 1;
            /* 0x0024:2 */ unsigned int m_bOwnerIsExtControl : 1;
        };
    };
    static void RegisterFields(Asura_NetMsg *pxNetMsg, int iByteOffset);
    // match: 0x00E12F80
    bool IsValid() const { return m_fStartTimer != -LargeFloat; }



    // match: 0x01545BE0
    static unsigned char GetNumFields()
    {
        return 5;
    }
};

// vtable: 0x01A11AA8
class Axon_GS2_AnimSequenceData_Handler {
public:
    struct FidgetControlVars {
        void Initialise();
        void Shutdown();
        /* 0x0000 */ const Axon_Gamescene_FidgetAnimTemplate *m_pxFidgetAnimTemplate;
        /* 0x0004 */ Axon_Gamescene_FidgetAnimTemplate::SelectionData m_xFidgetSelectionData;
        /* 0x000C */ const Axon_Gamescene_FidgetAnimTemplate_Entry *m_pxCurrentEntry;
        /* 0x0010 */ unsigned int m_uFidgetAnimHashID;
        /* 0x0014 */ unsigned int m_uFidgetAnimFlags;
        /* 0x0018 */ float m_fFidgetDelayTimer;
        /* 0x001C */ float m_fFidgetAnimTimer;
    };
    Axon_GS2_AnimSequenceData_Handler();
    virtual ~Axon_GS2_AnimSequenceData_Handler(); // vtable +0x00
    bool HandleMessage(const Asura_MetaTag_Query &xMetaTagContext, const Asura_Message *pxMessage);
    void HandleData(const Asura_MetaTag_Query &xMetaTagContext, const Axon_Gamescene_AnimSequenceData &xAnimSequenceData);
    void UpdateAnimSequence(const Asura_MetaTag_Query &xMetaTagContext);
    bool IsPlayingAnimSequence() const;
    virtual bool CanBeDestroyed() const; // vtable +0x04
    // match: 0x00E13000
    void SetParentAnimation(Asura_Animation *pxParentAnim) { m_pxParentAnim = pxParentAnim; }
    void SetGamesceneAnimGroupData(unsigned int uParentControllerGroup, unsigned int uPriority);
    Asura_AnimationController_Group *GetGamesceneAnimGroup(const bool bCreateIfNecessary);
    // match: 0x00E13050
    void SetOwnerPhyObj(Asura_ClientEntity_PhysicalObject *pxPhyObj) { m_pxOwnerPhyObj = pxPhyObj; }
    // match: 0x016F06A0
    void SetUseDestructiveTweeningIn(const bool bValue) { m_bUseDestructiveTweeningIn = bValue; }
    bool ShouldUseDestructiveTweeningIn() const;
    void SetDestroyAnimsWhenFinished(const bool bValue) { m_bDestroyAnimsWhenFinished = bValue; } // match: 0x01553780
    // match: 0x00E4B550
    bool ShouldDestroyAnimsWhenFinished() const { return m_bDestroyAnimsWhenFinished; }
    // match: 0x016F06F0
    void SetAllowAnimDestructionFromTweenOverGroup(const bool bValue) { m_bAllowAnimDestructionFromTweenOverGroup = bValue; }
    bool ShouldAllowAnimDestructionFromTweenOverGroup() const;
    void SetDestroyGroupWhenEmpty(const bool bValue) { m_bDestroyGroupWhenEmpty = bValue; } // match: 0x0156DE30
    // match: 0x017DBF30
    bool ShouldDestroyGroupWhenEmpty() const { return m_bDestroyGroupWhenEmpty; }
    // match: 0x016F0740
    void SetFidgetsHaveSamePriority(const bool bValue) { m_bFidgetsHaveSamePriority = bValue; }
    bool ShouldFidgetsHaveSamePriority() const;
    // match: 0x016F0790
    void SetShouldPlayInParentGroup(const bool bValue) { m_bPlayInParentGroup = bValue; }
    // match: 0x017DBF70
    bool ShouldPlayInParentGroup() const { return m_bPlayInParentGroup; }
    // match: 0x016F07E0
    void SetMainAnimPriority(unsigned int uMainAnimPriority) { m_uMainAnimPriority = uMainAnimPriority; }
    // match: 0x01467230
    unsigned int GetMainAnimPriority() const { return m_uMainAnimPriority; }
    // match: 0x016F0830
    void SetFidgetAnimPriority(unsigned int uFidgetAnimPriority) { m_uFidgetAnimPriority = uFidgetAnimPriority; }
    unsigned int GetFidgetAnimPriority() const;
    void RequestDestroyFidgets(const float fMainAnimTweenOutDuration);
    unsigned int GetMainAnimControllerHashID() const;
    // match: 0x01466C20
    const Axon_Gamescene_AnimTemplate *GetAnimTemplate() const { return m_pxAnimTemplate; }
    // match: 0x00E4B590
    bool IsNewAnimRequired() const { return m_bNewAnimRequired; }
protected:
    // match: 0x01466C60
    virtual void UpdateFromAnimFlags() { } // vtable +0x08
    // match: 0x017DB780
    virtual bool CanPlayExitAnim() { return true; } // vtable +0x0C
    // match: 0x017DB7C0
    virtual void PlayExitAnim(const Asura_MetaTag_Query &xMetaTagContext, const Axon_Gamescene_AnimTemplate_Entry &xExitEntry) { } // vtable +0x10
    // match: 0x01466570
    Asura_ClientEntity_PhysicalObject *GetOwnerPhyObj() { return m_pxOwnerPhyObj; }
    // match: 0x014664A0
    const Asura_ClientEntity_PhysicalObject *GetOwnerPhyObj() const { return m_pxOwnerPhyObj; }
    const Axon_Gamescene_AnimTemplate_Entry *GetAnimTemplateEntry() const;
    bool AnimChangedThisUpdate() const;
    unsigned int GetAnimHashID() const;
private:
    void InitialiseFidgetControlVars(const unsigned int uIndex, const Axon_Gamescene_AnimTemplate &xTemplate, const Asura_MetaTag_Query &xMetaTagContext);
    void UpdateFidgetControlVars(const unsigned int uIndex, const Asura_MetaTag_Query &xMetaTagContext);
    void ShutdownFidgetControlVars(const unsigned int uIndex);
    void UpdateAnimations();
    void UpdateMainAnim(bool &bPlayingAnimTemplateMove);
    void UpdateFidgetAnim(const unsigned int uIndex);
    void StopFidget(unsigned int uIndex);
    void ResetCurrentData();
    unsigned int PlayAnimation(const unsigned int uAnimFlags, const unsigned int uPriority, unsigned int uAnimHashID, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, float fParametricStartTime) const;
    float GetAnimTweenInTime() const;
    Axon_Gamescene_AnimTemplate_Entry::TweenType GetFidgetTweenType(const unsigned int uIndex) const;
    Asura_Interpolate::CURVE_TYPE GetFidgetTweenInCurve(const unsigned int uIndex) const;
    Asura_Interpolate::CURVE_TYPE GetFidgetTweenOutCurve(const unsigned int uIndex) const;
    float GetFidgetTweenInTime(const unsigned int uIndex) const;
    float GetFidgetTweenOutTime(const unsigned int uIndex) const;
    float GetFidgetBlendWeight(const unsigned int uIndex) const;
    /* 0x0004 */ bool m_bReceivedNewData;
    /* 0x0005 */ bool m_bAnimTemplateChangedThisUpdate;
    /* 0x0006 */ bool m_bAnimChangedThisUpdate;
    /* 0x0008 */ Asura_Collection_Vector<bool> m_xFidgetAnimChangedThisUpdate;
    /* 0x0018 */ Axon_Gamescene_AnimSequenceData m_xNewAnimSequenceData;
    /* 0x0040 */ Axon_Gamescene_AnimSequenceData m_xAnimSequenceData;
    /* 0x0068 */ const Axon_Gamescene_AnimTemplate *m_pxAnimTemplate;
    /* 0x006C */ const Axon_Gamescene_AnimTemplate_Entry *m_pxAnimTemplateEntry;
    /* 0x0070 */ unsigned int m_uAnimHashID;
    /* 0x0074 */ float m_fAnimPST;
    /* 0x0078 */ float m_fTemplateStartTime;
    /* 0x007C */ unsigned int m_uAnimFlags;
public:
private:
    /* 0x0080 */ Asura_Collection_Vector<Axon_GS2_AnimSequenceData_Handler::FidgetControlVars> m_xFidgetControlVars;
    /* 0x0090 */ Asura_Animation *m_pxParentAnim;
    /* 0x0094 */ unsigned int m_uAnimControllerHashID;
    /* 0x0098 */ Asura_Collection_Vector<unsigned int> m_xFidgetAnimControllerHashIDs;
    /* 0x00A8 */ unsigned int m_uParentGroupHashID;
    /* 0x00AC */ unsigned int m_uGroupHashID;
    /* 0x00B0 */ unsigned int m_uGroupPriority;
    /* 0x00B4 */ bool m_bUseDestructiveTweeningIn;
    /* 0x00B5 */ bool m_bDestroyAnimsWhenFinished;
    /* 0x00B6 */ bool m_bAllowAnimDestructionFromTweenOverGroup;
    /* 0x00B7 */ bool m_bDestroyGroupWhenEmpty;
    /* 0x00B8 */ bool m_bFidgetsHaveSamePriority;
    /* 0x00B9 */ bool m_bPlayInParentGroup;
    /* 0x00BC */ unsigned int m_uMainAnimPriority;
    /* 0x00C0 */ unsigned int m_uFidgetAnimPriority;
    /* 0x00C4 */ Asura_ClientEntity_PhysicalObject *m_pxOwnerPhyObj;
    /* 0x00C8 */ bool m_bNewAnimRequired;
};
