#pragma once

#include "Collections/Asura_Collection_Vector.h"

class Asura_Chunk_Stream;
class Asura_Hierarchy_Anim;
class Asura_Matrix_3x3;
class Asura_MetaTag_Query;
class Asura_PrimeSearch;
class Asura_Quat;
class Asura_Vector_3;
class Axon_Gamescene_AnimTemplate;
class Axon_Gamescene_AnimTemplate_Entry;
class Axon_Gamescene_FidgetAnimTemplate_Entry;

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
