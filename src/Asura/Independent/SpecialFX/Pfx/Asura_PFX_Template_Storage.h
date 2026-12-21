#pragma once

#include "Core/Resources/Asura_ResourceSetWithOverride.h"
#include "SpecialFX/Pfx/Asura_PFX_Volume.h"

class Asura_String;

// guess: Asura_PFX_Effect_SourceProperties: read by 3 modules; narrowest common header (16 readers)
// pdbx: 0x9569, 96 bytes
struct Asura_PFX_Effect_SourceProperties {
    /* 0x0000 */ unsigned int m_uTemplate;
    /* 0x0004 */ Asura_Vector_3 m_xOffset;
    /* 0x0010 */ Asura_Matrix_3x3 m_xOrient;
    /* 0x0034 */ float m_fTimeOffset;
    /* 0x0038 */ Asura_PFX_Volume m_xVolume;
    /* 0x0058 */ int m_iOrientationID;
    /* 0x005C */ char m_cTargetTrailSource;
    /* 0x005D */ bool m_bTrail;
    void SetToDefault();
};

// pdbx: class template (4 instances in PDB)
template <typename T1, int N1>
class Asura_PFX_TemplateStorage {
public:
    typedef Asura_ResourceSetWithOverride<T1, N1> ResourceSet;
    // match: 0x01206790
    static void Clear()
    {
        s_xResourceSet.Reset();
    }
    static bool AddTemplate(unsigned int, T1 *);
    // match: 0x00C48300
    static bool AddTemplate(unsigned int uNameHash, T1 *pxTemplate, Asura_String &xName)
    {
        if (pxTemplate != NULL) {
            pxTemplate->m_xName = xName;
            return s_xResourceSet.AddResource(uNameHash, *pxTemplate, true);
        }
        return false;
    }
    static bool CanTemplateBeAdded(unsigned int);
    static T1 *GetTemplateByHash(unsigned int, bool);
    // match: 0x00C48480
    static bool DoesHashExist(unsigned int uHashID)
    {
        return s_xResourceSet.GetResource(uHashID) != NULL;
    }
    // match: 0x00C4E2C0
    static Asura_ResourceSetWithOverride<T1, N1> &GetResourceSet() { return s_xResourceSet; }
    // match: 0x00C48380
    static bool AddExistingTemplateToCurrentBank(unsigned int uNameHash)
    {
        T1 *pxTemplate = s_xResourceSet.GetResourceWithoutOverride(uNameHash);
        if (pxTemplate != NULL) {
            s_xResourceSet.AddResource(uNameHash, *pxTemplate, false);
            return true;
        }
        return false;
    }
private:
    // match: 0x0120A010
    static T1 *GetTemplateByHash_Internal(unsigned int uHashID, bool bCheckForOverrides)
    {
        T1 *pxTemplate = bCheckForOverrides ? s_xResourceSet.GetResource(uHashID) : s_xResourceSet.GetResourceWithoutOverride(uHashID);
        return pxTemplate;
    }
    static Asura_ResourceSetWithOverride<T1, N1> s_xResourceSet;
};
