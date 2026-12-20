#include "SpecialFX/PFX/Asura_PFX_Group.h"
#include "SpecialFX/PFX/Asura_PFX_System.h"
#include "SpecialFX/PFX/Asura_PFX_Template_Storage.h"
#include "SpecialFX/PFX/Asura_PFX_Templates.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Maths.h"
#include "Debugging/Asura_Assert.h"









// data: 0x01BEE6EC
Asura_Collection_Vector<Asura_PFX_Group *> Asura_PFX_Group::s_xPFXGroups;

// match: 0x011F8410
Asura_PFX_Group::Asura_PFX_Group(const unsigned int uLowThreshold, const unsigned int uMaxMembers)
    : m_xEffectTemplates()
    , m_uLowThreshold(uLowThreshold)
    , m_uMaxMembers(uMaxMembers)
    , m_uCurrentEntries(0)
{
    if (m_uLowThreshold > m_uMaxMembers) {
        m_uLowThreshold = m_uMaxMembers;
    }

    m_axPFXInGroup = new Asura_PFX_Group_Entry[m_uMaxMembers];
}

// match: 0x011F85C0
Asura_PFX_Group::~Asura_PFX_Group()
{ delete[] m_axPFXInGroup; }

// match: 0x011F8640
void Asura_PFX_Group::Initialise()
{
    Reset();
    if (!Asura_Blueprint_System::TypeExists(0xC3D21196)) {
        return;
    }
    const Asura_Blueprint *pxBaseBP = Asura_Blueprint_System::GetRootBlueprint(0xC3D21196, 0);
    if (pxBaseBP != NULL) {
        const unsigned int uNumPFXGroups = Asura_Blueprint_System::GetNumChildBlueprints(0xC3D21196, pxBaseBP->GetHashID(), true);
        s_xPFXGroups.Reserve(uNumPFXGroups);
        for (unsigned int u = 0; u < uNumPFXGroups; ++u) {
            const Asura_Blueprint *pxPFXGroupBP = Asura_Blueprint_System::GetChildBlueprint(0xC3D21196, pxBaseBP->GetHashID(), true, u);
            if (pxPFXGroupBP != NULL) {
                unsigned int uMaxPFXInGroup = pxPFXGroupBP->GetParameterAsUInt(0xC1B443D0, 0);
                unsigned int uLowThreshold = pxPFXGroupBP->GetParameterAsUInt(0x20BF97, 0);



























                ASURA_ASSERT(uMaxPFXInGroup > 0, "PFX Group has a max limit of 0, and so no PFX will ever start. Is the parameter named correctly, 'MaxActiveInGroup'");
                ASURA_ASSERT(uLowThreshold > 0, "PFX Group has a low threshold of 0, PFX will be stopped almost as soon as they start. Check parameter, 'LowThreshold'");
                ASURA_ASSERT(uMaxPFXInGroup >= uLowThreshold, "Maximum number in PFX Group should be at least as big as the low threshold.");

                Asura_PFX_Group *pxPFXGroup = CreateGroup(uLowThreshold, uMaxPFXInGroup);
                Asura_Collection_Vector<unsigned int> xEffectTemplates;
                unsigned int uNumEffectTemplates = pxPFXGroupBP->EnumerateParamsIntoCollection<unsigned int>("EffectTemplate", 2, xEffectTemplates);
                pxPFXGroup->m_xEffectTemplates.Reserve(uNumEffectTemplates);

                Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xItr = xEffectTemplates.BeginIteration();
                while (xItr.IsIterating()) {
                    unsigned int uEffectTemplateHash = xItr.GetData();
                    Asura_PFX_Effect_Template *pxEffectTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template, 9>::GetTemplateByHash(uEffectTemplateHash, false);
                    if (pxEffectTemplate != NULL) {
                        pxPFXGroup->m_xEffectTemplates.Insert(uEffectTemplateHash);
                        pxEffectTemplate->SetPFXGroup(pxPFXGroup);
                    }
                    xItr.Next();
                }
            }
        }
    }
}



















// match: 0x011F8A50
void Asura_PFX_Group::Reset()
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Group *> > xItr = s_xPFXGroups.BeginIteration();
    while (xItr.IsIterating()) {
        Asura_PFX_Group *pxGroup = xItr.GetData();
        if (pxGroup != NULL) {
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xTemplateItr = pxGroup->m_xEffectTemplates.BeginIteration();
            while (xTemplateItr.IsIterating()) {
                unsigned int uEffectTemplateHash = xTemplateItr.GetData();
                Asura_PFX_Effect_Template *pxEffectTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template, 9>::GetTemplateByHash(uEffectTemplateHash, false);
                if (pxEffectTemplate != NULL) {
                    pxEffectTemplate->SetPFXGroup(NULL);
                }
                xTemplateItr.Next();
            }
            delete pxGroup;
        }
        xItr.Next();
    }
    s_xPFXGroups.Clear();
}











// match: 0x011F8C70
void Asura_PFX_Group::Shutdown()
{
    Reset();
}

// match: 0x011F8CC0
void Asura_PFX_Group::Add(const unsigned int uEffectID)
{
    if (m_uCurrentEntries >= m_uLowThreshold) {
        RemoveLowestPriorityEffect(m_uCurrentEntries >= m_uMaxMembers);
    }
    if (m_uCurrentEntries > m_uMaxMembers) {






        ASURA_ASSERT(false, "PFX group is full, for some reason PFX have not been removed from the group.");
        return;
    }
    Asura_PFX_Group_Entry &xTemp = m_axPFXInGroup[m_uCurrentEntries];
    ++m_uCurrentEntries;
    xTemp.SetEffectID(uEffectID);
    xTemp.SetTimeAdded(Asura_Timers::GetLocalUnscaledTime());
    xTemp.SetStopped(false);
}

// match: 0x011F8F00
void Asura_PFX_Group::Remove(const unsigned int uEffectID)
{
    for (unsigned int u = 0; u < m_uCurrentEntries; ++u) {
        if (m_axPFXInGroup[u].GetEffectID() == uEffectID) {
            --m_uCurrentEntries;
            m_axPFXInGroup[u] = m_axPFXInGroup[m_uCurrentEntries];
            return;
        }
    }
}



// match: 0x011F9080
void Asura_PFX_Group::RemoveLowestPriorityEffect(const bool bStopImmediate)
{
    unsigned int uIndexToStop = 0;
    unsigned int uEffectToStop = 0;
    float fOldestTime = Asura_Maths::LargeFloat;
    for (unsigned int u = 0; u < m_uCurrentEntries; ++u) {
        unsigned int uEffectID = m_axPFXInGroup[u].GetEffectID();
        if (!Asura_PFX_System::DoesEffectExist(uEffectID)) {
            Remove(uEffectID);
            return;
        }
        if (!m_axPFXInGroup[u].IsStopped() || bStopImmediate) {
            const float fTimeAdded = m_axPFXInGroup[u].GetTimeAdded();
            if (fOldestTime > fTimeAdded) {
                fOldestTime = fTimeAdded;
                uEffectToStop = uEffectID;
                uIndexToStop = u;
            }
        }
    }


















    ASURA_ASSERT(uEffectToStop != 0, "Didnt find a PFX to stop");
    Asura_PFX_System::StopEffect(uEffectToStop, bStopImmediate);
    if (bStopImmediate) {
        Remove(uEffectToStop);
        return;
    }
    m_axPFXInGroup[uIndexToStop].SetStopped(true);
}












// match: 0x011F92F0
Asura_PFX_Group *Asura_PFX_Group::CreateGroup(const unsigned int uLowThreshold, const unsigned int uMaxMembers)
{
    Asura_PFX_Group *pxPFXGroup = new Asura_PFX_Group(uLowThreshold, uMaxMembers);
    s_xPFXGroups.Insert(pxPFXGroup);
    return pxPFXGroup;
}
