#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Maths/Asura_Interpolator.h"

class Asura_Chunk_Stream;
class Asura_Hierarchy_Anim;
class Asura_Matrix_3x3;
class Asura_MetaTag_Query;
class Asura_PrimeSearch;
class Asura_Quat;
class Asura_Vector_3;
class Axon_Gamescene_AnimTemplate;

class Axon_Gamescene_AnimTemplate_Entry {
public:
    Axon_Gamescene_AnimTemplate_Entry();
    virtual ~Axon_Gamescene_AnimTemplate_Entry(); // vtable +0x00
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &, Axon_Gamescene_AnimTemplate &, const unsigned int); // vtable +0x04
    float GetAnimationDuration(const Asura_MetaTag_Query &) const;
    float GetDuration(const bool, const Axon_Gamescene_AnimTemplate_Entry *, const Asura_MetaTag_Query &, const Asura_Hierarchy_Anim *) const;
    unsigned int CalcAnimHashIDToPlay(const Asura_MetaTag_Query &, const unsigned int) const;
    enum TweenType {
        TT_NONE = 0,
        TT_STANDARD = 1,
        TT_ANIMATED = 2,
        TT_SECONDARY = 3,
        TT_NUM_TWEEN_TYPES = 4,
    };
    bool ShouldLoop() const;
    bool ShouldLoopForever() const;
    bool IsTimedNotCountedLoop() const;
    float GetLoopTime() const;
    unsigned int GetLoopCount() const;
    TweenType GetTweenType() const;
    float GetTweenInTime() const;
    Asura_Interpolate::CURVE_TYPE GetTweenInCurve() const;
    float GetTweenOutTime() const;
    Asura_Interpolate::CURVE_TYPE GetTweenOutCurve() const;
    float GetMinBlendWeight() const;
    float GetMaxBlendWeight() const;
    bool ShouldPlayBackwards() const;
    bool ShouldPlayMirrored() const;
    bool ShouldCalculateMovement() const;
    const Asura_Collection_Vector<unsigned int> &GetMetaTagList() const;
    bool ContainsAnim() const;
    unsigned int GetAnimHashID() const;
    unsigned int GetAnimFilenameHashID() const;
    void ConvertFromOldEntryType(Asura_Chunk_Stream &, const unsigned int, Axon_Gamescene_AnimTemplate &, const unsigned int);
protected:
    void SetHasMovement(bool);
private:
    union {
        struct {
            /* 0x0004:0 */ unsigned int m_bLoop : 1;
            /* 0x0004:1 */ unsigned int m_bTween_Deprecated : 1;
            /* 0x0004:2 */ unsigned int m_bBackwards : 1;
            /* 0x0004:3 */ unsigned int m_bLoopTimeInSeconds : 1;
            /* 0x0004:4 */ unsigned int m_bUNUSED_1 : 1;
            /* 0x0004:5 */ unsigned int m_bMirror : 1;
            /* 0x0004:6 */ unsigned int m_bContainsAnim : 1;
            /* 0x0004:7 */ unsigned int m_bHasMovement : 1;
        };
        /* 0x0004 */ unsigned int m_uAnimTemplateFlags;
    };
    union {
        /* 0x0008 */ float m_fLoopTime;
        /* 0x0008 */ unsigned int m_uLoopCount;
    } m_xLoopTimeCount;
    /* 0x000C */ unsigned int m_uTweenType;
    /* 0x0010 */ float m_fTweenInTime;
    /* 0x0014 */ unsigned int m_uTweenInCurve;
    /* 0x0018 */ float m_fTweenOutTime;
    /* 0x001C */ unsigned int m_uTweenOutCurve;
    /* 0x0020 */ float m_fMinBlendWeight;
    /* 0x0024 */ float m_fMaxBlendWeight;
    /* 0x0028 */ unsigned int m_uAnimHashID;
    /* 0x002C */ unsigned int m_uAnimFilenameHashID;
    /* 0x0030 */ Asura_Collection_Vector<unsigned int> m_xMetaTagList;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

class Axon_Gamescene_FidgetAnimTemplate_Entry : public Axon_Gamescene_AnimTemplate_Entry {
public:
    Axon_Gamescene_FidgetAnimTemplate_Entry();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &, Axon_Gamescene_AnimTemplate &, const unsigned int);
    float GetFidgetWeight() const;
private:
    /* 0x0040 */ float m_fFidgetWeight;
    static const unsigned int uCURRENT_CHUNK_VERSION;
    typedef Axon_Gamescene_AnimTemplate_Entry PARENT;
};

class Axon_Gamescene_AnimTemplate {
public:
    enum TemplateType {
        TT_STANDARD = 0,
        TT_FIDGET = 1,
        TT_NUM_TEMPLATE_TYPES = 2,
    };

    static const unsigned int uINVALID_ID;
    Axon_Gamescene_AnimTemplate(const TemplateType eType);
    virtual ~Axon_Gamescene_AnimTemplate(); // vtable +0x00
    TemplateType GetType() const;
    unsigned int GetUniqueID() const;
    unsigned int GetHashID() const;
    const Asura_Collection_Vector<unsigned int> &GetMetaTagReferenceList() const;
    void Clear();

    typedef Asura_Collection_Vector<Axon_Gamescene_AnimTemplate_Entry *> EntryCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Axon_Gamescene_AnimTemplate_Entry *> > EntryIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Axon_Gamescene_AnimTemplate_Entry *> > EntryConstIterator;

    unsigned int GetNumEntries() const;
    const Asura_Collection_Vector<Axon_Gamescene_AnimTemplate_Entry *> &GetEntries() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Axon_Gamescene_AnimTemplate_Entry *> > GetEntryIterator() const;
    const Axon_Gamescene_AnimTemplate_Entry *GetCurrentEntry(float fTime, const Asura_MetaTag_Query &xQuery, float &fEntryTime) const;
    const Axon_Gamescene_AnimTemplate_Entry *GetFirstEntry() const;
    const Axon_Gamescene_AnimTemplate_Entry *GetExitEntry() const;
    float GetDuration(const Asura_MetaTag_Query &xQuery) const;
    bool GetMovementOffset(float fTime, const Asura_MetaTag_Query &xQuery, Asura_Vector_3 &xOffset, Asura_Quat &xRot) const;
    bool GetMovementOffset(float fTime, const Asura_MetaTag_Query &xQuery, Asura_Vector_3 &xOffset, Asura_Matrix_3x3 &xRot) const;
    bool GetMovementVelocity(float fTime, const Asura_MetaTag_Query &xQuery, Asura_Vector_3 &xVel) const;
    bool GetAverageVelocity(const Asura_MetaTag_Query &xQuery, Asura_Vector_3 &xVel) const;
    bool GetAngularVelocity(float fTime, const Asura_MetaTag_Query &xQuery, Asura_Vector_3 &xAxis, float &fAngle) const;

    struct FidgetEntry {
        FidgetEntry();
        Asura_Collection_Vector<unsigned int> m_xMetaTagList;
        unsigned int m_uFidgetTemplateID;
        bool m_bContainsTemplateID;
    };

    typedef Asura_Collection_Vector<FidgetEntry> FidgetEntryCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<FidgetEntry> > FidgetEntryIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<FidgetEntry> > FidgetEntryConstIterator;

    unsigned int GetNumFidgetTemplates() const;
    unsigned int GetFidgetTemplateID(const unsigned int uIndex, const Asura_MetaTag_Query &xQuery, const unsigned int uSeed) const;
    const Asura_Collection_Vector<FidgetEntry> &GetFidgetEntries() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<FidgetEntry> > GetFidgetEntryIterator() const;
    unsigned int GetAttachmentBlueprintHash() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const unsigned int uVersion); // vtable +0x04

private:
    virtual Axon_Gamescene_AnimTemplate_Entry *CreateNewEntry() const; // vtable +0x08
    TemplateType m_eTemplateType;
    unsigned int m_uUniqueID;
    Asura_Collection_Vector<unsigned int> m_xMetaTagList;
    Asura_Collection_Vector<Axon_Gamescene_AnimTemplate_Entry *> m_xEntries;
    Asura_Collection_Vector<FidgetEntry> m_xFidgetEntries;
    Axon_Gamescene_AnimTemplate_Entry *m_pxExitAnimEntry;
    unsigned int m_uAttachmentBPHash;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// vtable: 0x01A12338
class Axon_Gamescene_FidgetAnimTemplate : public Axon_Gamescene_AnimTemplate {
public:
    Axon_Gamescene_FidgetAnimTemplate();
    struct SelectionData {
        const Axon_Gamescene_FidgetAnimTemplate_Entry *m_pxPrevFidget;
        Asura_PrimeSearch *m_pxCDRandomSearch;
        void Initialise();
    };
    void InitialiseSelectionData(SelectionData &xData) const;
    void ShutdownSelectionData(SelectionData &xData) const;
    const Axon_Gamescene_FidgetAnimTemplate_Entry *ChooseFidget(SelectionData &xData) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const unsigned int uVersion);
    float GetMinFidgetDelay() const;
    float GetMaxFidgetDelay() const;
    bool IsLODEnabled() const;
    float GetNearLODFOVScaledDistance() const;
    float GetFarLODFOVScaledDistance() const;

private:
    void CalculateTotalWeighting();
    virtual Axon_Gamescene_AnimTemplate_Entry *CreateNewEntry() const;
    float m_fMaxFidgetDelay;
    float m_fMinFidgetDelay;
    float m_fTotalWeighting;
    float m_fNearLODFOVScaledDistance;
    float m_fFarLODFOVScaledDistance;
    unsigned int m_uFidgetSelectionMethod;
    bool m_bUseLOD;
    enum FidgetSelectionMethod {
        FSM_WEIGHTED_RANDOM = 0,
        FSM_CD_RANDOM = 1,
        FSM_SEQUENTIAL = 2,
        FSM_NUM_METHODS = 3,
    };
    static const unsigned int uCURRENT_CHUNK_VERSION;
    typedef Axon_Gamescene_AnimTemplate PARENT;
};
