#pragma once

#include "Blueprint/Asura_Blueprint.h"
#include "Collections/Asura_Collection_Map.h"
#include "Collections/Deprecated/Asura_HashTable.h"

class Asura_Animation;
class Asura_AnimationAttachment;
class Asura_ClientEntity_PhysicalObject;
class Asura_Message;
class Asura_Vector_3;






































// vtable: 0x01951E48
class Asura_PhysicalObject_AttachmentManager {
public:
    class Asura_PhysicalObject_Attachment;
    class Asura_PhysicalObject_Attachment_Container;
    class Asura_PhysicalObject_Attachment_Skin;
    class Asura_PhysicalObject_Attachment_SkinElement;
    class Asura_PhysicalObject_AttachmentGroup;

    // vtable: 0x01951A50
    class Asura_PhysicalObject_Attachment {
    public:
        Asura_PhysicalObject_Attachment(const unsigned int uID, const Asura_Blueprint *pxBlueprint, Asura_PhysicalObject_AttachmentManager &xManager);
        virtual ~Asura_PhysicalObject_Attachment(); // vtable +0x00
        bool operator==(const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment &xRight) const;
        // match: 0x00E1E470
        virtual void Update() {} // vtable +0x04
        virtual bool Link(unsigned int uAttachToLinkTo); // vtable +0x08
        virtual void Unlink(); // vtable +0x0C
        virtual void ChangeState(const unsigned int, const unsigned int) {} // match: 0x00E1E4B0 // vtable +0x10
        virtual unsigned int SpawnEntity(const Asura_Vector_3 &) const { return 0; } // match: 0x00E1E4F0 // vtable +0x14
        virtual bool IsLinked() const; // vtable +0x18
        virtual bool CanBeTestedForLOS() const; // vtable +0x1C
        unsigned int GetHashID() const;
        unsigned int GetMarkerID() const;
        const Asura_Blueprint *GetBlueprint() const;
        unsigned int GetBlueprintID() const;
        Asura_AnimationAttachment *GetAnimationAttachment() const;



        // match: 0x00E1E530
        virtual void SetPhysicsEnabled(bool) {} // vtable +0x20
        virtual void SetCanBeTestedForLOS(bool bEnable); // vtable +0x24
        virtual bool SetMarkerPoint(const unsigned int uMarkerID); // vtable +0x2C
        virtual bool SetMarkerPoint(const unsigned int uMarkerID, const unsigned int uAttachToLinkToID); // vtable +0x28
    protected:
        /* 0x0004 */ unsigned int m_uID;
        /* 0x0008 */ const Asura_Blueprint *m_pxBlueprint;
        /* 0x000C */ unsigned int m_uMarkerID;
        /* 0x0010 */ unsigned int m_uAttachmentToLinkToID;
        /* 0x0014 */ Asura_PhysicalObject_AttachmentManager &m_xManager;
        /* 0x0018 */ Asura_AnimationAttachment *m_pxAnimAttachment;
    };
    // vtable: 0x01951BFC
    class Asura_PhysicalObject_Attachment_Container : public Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment {
    public:
        typedef Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment PARENT;
        Asura_PhysicalObject_Attachment_Container(const unsigned int uID, const Asura_Blueprint *pxBlueprint, Asura_PhysicalObject_AttachmentManager &xManager);
        virtual void ChangeState(const unsigned int uStateID, const unsigned int uInputIndex);
        virtual unsigned int SpawnEntity(const Asura_Vector_3 &xImpulse) const;
        virtual void SetPhysicsEnabled(bool bEnable);
    };
    // vtable: 0x01951D40
    class Asura_PhysicalObject_Attachment_Skin : public Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment {
    public:
        typedef Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment PARENT;
        Asura_PhysicalObject_Attachment_Skin(const unsigned int uID, const Asura_Blueprint *pxBlueprint, Asura_PhysicalObject_AttachmentManager &xManager);
        virtual ~Asura_PhysicalObject_Attachment_Skin();
        virtual void ChangeState(const unsigned int uStateID, const unsigned int uInputIndex);
    protected:
        /* 0x001C */ Asura_Animation *m_pxAnimation;
    };
    // vtable: 0x01951E0C
    class Asura_PhysicalObject_Attachment_SkinElement : public Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment {
    public:
        typedef Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment PARENT;
        Asura_PhysicalObject_Attachment_SkinElement(const unsigned int uID, const Asura_Blueprint *pxBlueprint, Asura_PhysicalObject_AttachmentManager &xManager);
        virtual bool Link(unsigned int uAttachToLinkTo);
        virtual void Unlink();
        virtual bool IsLinked() const;
    protected:
        /* 0x001C */ int m_iElementID;
    };

































    class Asura_PhysicalObject_AttachmentGroup {
    public:
        Asura_PhysicalObject_AttachmentGroup(unsigned int uID);
        ~Asura_PhysicalObject_AttachmentGroup();
        bool operator==(const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup &xRight) const;

        // match: 0x00E23020
        bool IsEmpty() const { return m_xAttachments.IsEmpty(); }
        unsigned int GetHashID() const { return m_uID; } // match: 0x00E20E80
        Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *FindAttachment(unsigned int uAttachID);
        const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *FindAttachment(unsigned int uAttachID) const;
        Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> &GetAttachments() { return m_xAttachments; } // match: 0x00E21670
        const Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> &GetAttachments() const;
        bool AddToGroup(Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment);
        void RemoveFromGroup(Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment);
        void DestroyAttachments();
        void DetachAttachments(const Asura_Vector_3 &xImpulse);
        void MoveAttachments(Asura_ClientEntity_PhysicalObject *pxOther, const bool bUnhideOnMove);
        void MoveAttachments(unsigned int uAttachID);
        void HideAttachments();
        void UnhideAttachments();
        void ChangeAttachmentsState(const unsigned int uStateID, const unsigned int uInputIndex);
    protected:
        /* 0x0000 */ unsigned int m_uID;
        /* 0x0004 */ Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> m_xAttachments;
    };
    Asura_PhysicalObject_AttachmentManager(Asura_ClientEntity_PhysicalObject &xOwner);
    virtual ~Asura_PhysicalObject_AttachmentManager(); // vtable +0x00
    void Update();
    bool HandleMessage(const Asura_Message *pxMessage);
    unsigned int GetOwnerGuid() const;
    Asura_Animation *GetOwnerAnimation() const;
    virtual Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *CreateAttachment(const Asura_Blueprint *pxBlueprint, unsigned int uAttachID); // vtable +0x04
    virtual unsigned int AddAttachment(const Asura_Blueprint *pxBlueprint, unsigned int uAttachID, unsigned int uMarkerID, unsigned int uAttachToLinkToID); // vtable +0x08
    void DestroyAttachment(const unsigned int uAttachID);
    unsigned int DetachAttachment(const unsigned int uAttachID, const Asura_Vector_3 &xImpulse);
    void HideAttachment(const unsigned int uAttachID);
    void UnhideAttachment(const unsigned int uAttachID);
    void ChangeAttachmentState(const unsigned int uAttachID, const unsigned int uStateID, const unsigned int uInputIndex);
    bool MoveAttachment(const unsigned int uAttachID, const unsigned int uMarkerID, const unsigned int uAttachToLinkToID);
    bool DoesAttachmentExist(const unsigned int uAttachID) const;
    bool IsAttachmentLinked(const unsigned int uAttachID) const;
    void RegisterSpawnedEntity(const unsigned int uAttachID, const unsigned int uEntityGuid);
    unsigned int GetGuidOfSpawnedEntity(const unsigned int uAttachID) const;
    unsigned int GetAttachmentMarkerID(unsigned int uAttachmentHash) const;
    const Asura_Blueprint *GetAttachmentBP(const unsigned int uAttachID) const;
    Asura_AnimationAttachment *GetAnimationAttachment(const unsigned int uAttachID) const;
    void DestroyAllAttachments();
    void DetachAllAttachments(const Asura_Vector_3 &xImpulse);
    void HideAllAttachments();
    void UnhideAllAttachments();
    void DestroyAttachmentsInGroup(const unsigned int uGroupID);
    void DetachAttachmentsInGroup(const unsigned int uGroupID, const Asura_Vector_3 &xImpulse);
    void MoveAttachmentsInGroup(const unsigned int uGroupID, Asura_ClientEntity_PhysicalObject *pxOther, const bool bUnhideOnMove);
    void MoveAttachmentsInGroup(const unsigned int uGroupID, unsigned int uAttachID);
    void HideAttachmentsInGroup(const unsigned int uGroupID);
    void UnhideAttachmentsInGroup(const unsigned int uGroupID);
    void ChangeAttachmentsStateInGroup(const unsigned int uGroupID, const unsigned int uStateID, const unsigned int uInputIndex);
    void AddAttachmentToGroup(const unsigned int uAttachID, const unsigned int uGroupID);
    void RemoveAttachmentFromGroup(const unsigned int uAttachID, const unsigned int uGroupID);
    typedef Asura_Collection_Map<unsigned int,unsigned int> SpawnedEntityCollection;
protected:
    void RemoveAttachmentFromAllGroups(Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment);
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *GetAttachment(const unsigned int uAttachID);
    const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *GetAttachment(const unsigned int uAttachID) const;
    /* 0x0004 */ Asura_ClientEntity_PhysicalObject &m_xOwner;
    /* 0x0008 */ Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup m_xAllAttachments;
    /* 0x001C */ Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup> m_xGroups;
    /* 0x002C */ Asura_Collection_Map<unsigned int,unsigned int> m_xSpawnedEntityGuids;
};
