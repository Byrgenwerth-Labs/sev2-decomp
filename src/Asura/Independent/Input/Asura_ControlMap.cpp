#include "Input/Asura_ControlMap.h"
#include "Input/Asura_ControlMapping_Key.h"
#include "Input/Asura_ControlMapping_TapKey.h"
#include "Input/Asura_ControlMapping_HoldKey.h"
#include "Input/Asura_ControlMapping_Axis.h"
#include "Input/Asura_ControlMapping_Combination.h"
#include "Input/Asura_ControlMapping_CursorPosition.h"
#include "Input/Asura_ControlMapping_DeviceShake.h"
#include "Input/Asura_Input.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Maths.h"
#include "Debugging/Asura_Assert.h"
































































































// match: 0x00FF5940
Asura_ControlMappingSetup::Asura_ControlMappingSetup()
    : m_eType(ASURA_CONTROL_MAPPING_NONE)
    , m_uKeyID(0)
    , m_uNegativeID(0)
{
    m_fScale = 1.0f;
    m_bUseRelatedAxis = false;
    m_bIgnoreDeadzone = false;
    m_fResponseTime = 0.0f;
    m_fDecayTime = -1.0f;
    m_fRotateTime = 0.0f;
    m_fExponent = 1.0f;
    m_eHoldType = Asura_ControlMapping::ON_PRESS;
    m_eRampType = Asura_ControlMapping_HoldKey::NO_RAMPING;
    m_fMinDuration = 0.0f;
    m_uNumTaps = 1;
    m_uNumCursors = 1;
    m_fMaxPressDuration = 0.0f;
    m_fMaxReleaseDuration = 0.0f;
    m_bPauseWhileInactive = false;
    m_fMinActivateThreshold = 0.0f;
    m_fMinThreshold = 0.0f;
    m_fMaxThreshold = 0.0f;
    m_fAccelerationThreshold = 0.0f;
    m_fAccelerationDuration = 0.0f;
    m_uAccelerationGraph = 0;
    m_iAllowableMovement = 10;
}

// match: 0x00FF5B10
void Asura_ControlMappingSetup::Reset()
{
    m_eType = ASURA_CONTROL_MAPPING_NONE;
    m_uKeyID = 0;
    m_uNegativeID = 0;
    m_fScale = 1.0f;
    m_bUseRelatedAxis = false;
    m_bIgnoreDeadzone = false;
    m_fResponseTime = 0.0f;
    m_fDecayTime = -1.0f;
    m_fRotateTime = 0.0f;
    m_fExponent = 1.0f;
    m_eHoldType = Asura_ControlMapping::ON_PRESS;
    m_eRampType = Asura_ControlMapping_HoldKey::NO_RAMPING;
    m_fMinDuration = 0.0f;
    m_uNumTaps = 1;
    m_uNumCursors = 1;
    m_fMaxPressDuration = 0.0f;
    m_fMaxReleaseDuration = 0.0f;
    m_bPauseWhileInactive = false;
    m_fMinActivateThreshold = 0.0f;
    m_fMinThreshold = 0.0f;
    m_fMaxThreshold = 0.0f;
    m_fAccelerationThreshold = 0.0f;
    m_fAccelerationDuration = 0.0f;
    m_uAccelerationGraph = 0;
    m_iAllowableMovement = 10;
}













// match: 0x00FF5CE0
void Asura_ControlMap::StoreMapping(const unsigned int uMapping, Asura_ControlMapping *pxMapping)
{
    for (unsigned int u = 0; u < m_uNumberOfMappings; ++u) {
        Asura_ControlMapping *pxMappingToTest = m_ppxMappings[u];
        while (pxMappingToTest != NULL) {




            ASURA_ASSERT(pxMappingToTest != pxMapping, "mapping added more than once, this will cause a crash");
            pxMappingToTest = pxMappingToTest->GetNextMapping();
        }
    }


    ASURA_ASSERT((uMapping < m_uNumberOfMappings), "Requested mapping is greater than the number of mappings available. Cannot store mapping.");
    if (uMapping < m_uNumberOfMappings) {
        Asura_ControlMapping *pxPreviousMapping = NULL;
        Asura_ControlMapping *pxCurrentMapping = m_ppxMappings[uMapping];
        while (pxCurrentMapping != NULL) {
            pxPreviousMapping = pxCurrentMapping;
            pxCurrentMapping = pxCurrentMapping->GetNextMapping();
        }
        pxMapping->SetOwner(this);
        if (pxPreviousMapping == NULL) {
            m_ppxMappings[uMapping] = pxMapping;
        } else {
            pxPreviousMapping->SetNextMapping(pxMapping);
        }
    }
}

// match: 0x00FF5F70
Asura_ControlMap::Asura_ControlMap()
    : m_uControllerIndex(0)
    , m_pxChild(NULL)
    , m_bActive(true)
    , m_uNumberOfMappings(0)
    , m_ppxMappings(NULL)
    , m_pfScales(NULL)
    , m_pfValues(NULL)
{
}

// match: 0x00FF6000
Asura_ControlMap::Asura_ControlMap(const unsigned int uNumberOfMappings)
    : m_uControllerIndex(0)
    , m_pxChild(NULL)
    , m_bActive(true)
    , m_uNumberOfMappings(0)
    , m_ppxMappings(NULL)
    , m_pfScales(NULL)
    , m_pfValues(NULL)
{
    CreateMappings(uNumberOfMappings);
}

// match: 0x00FF60B0
Asura_ControlMap::~Asura_ControlMap()
{
    DeleteMappings();
    delete m_pxChild;
}






















































































// match: 0x00FF61C0
void Asura_ControlMap::CreateMappings(const unsigned int uNumberOfMappings)
{
    if (m_ppxMappings == NULL) {
        m_uNumberOfMappings = uNumberOfMappings;



        m_ppxMappings = new Asura_ControlMapping *[uNumberOfMappings];
        m_pfScales = new float[uNumberOfMappings];
        m_pfValues = new float[uNumberOfMappings];
        for (unsigned int u = 0; u < uNumberOfMappings; ++u) {
            m_ppxMappings[u] = NULL;
            m_pfScales[u] = 1.0f;
            m_pfValues[u] = 0.0f;
        }
    } else {





        ASURA_ASSERT(false, "We already have a control map allocated.");
    }
}

// match: 0x00FF63E0
void Asura_ControlMap::DeleteMappings()
{
    if (m_ppxMappings != NULL) {
        for (unsigned int u = 0; u < m_uNumberOfMappings; ++u) {
            delete m_ppxMappings[u];
        }
    }
    delete[] m_ppxMappings;
    delete[] m_pfScales;
    delete[] m_pfValues;
    m_uNumberOfMappings = 0;
    m_ppxMappings = NULL;
    m_pfScales = NULL;
    m_pfValues = NULL;
    delete m_pxChild;
    m_pxChild = NULL;
}

// match: 0x00FF65C0
void Asura_ControlMap::AddNewMapping(const unsigned int uMapping, const Asura_ControlMappingSetup &xMappingSetup)
{
    Asura_ControlMapping *pxMapping = CreateNewMapping(xMappingSetup);
    if (pxMapping != NULL) {
        StoreMapping(uMapping, pxMapping);
    }
}

// match: 0x00FF6640
void Asura_ControlMap::AddKeyMapping(const unsigned int uMapping, const unsigned int uKeyID, const Asura_ControlMapping::KeyHoldType eHoldType)
{
    Asura_ControlMappingSetup xSetup;
    xSetup.m_eType = ASURA_CONTROL_MAPPING_KEY;
    xSetup.SetKeyID(uKeyID);
    xSetup.m_eHoldType = eHoldType;
    AddNewMapping(uMapping, xSetup);
}

// match: 0x00FF6750
void Asura_ControlMap::AddAxisMapping(const unsigned int uMapping, const unsigned int uPositiveID, const unsigned int uNegativeID, const bool bUseRelated, const float fScale)
{
    Asura_ControlMappingSetup xSetup;
    xSetup.m_eType = ASURA_CONTROL_MAPPING_AXIS;
    xSetup.SetKeyID(uPositiveID);
    xSetup.m_uNegativeID = uNegativeID;
    xSetup.m_bUseRelatedAxis = bUseRelated;
    xSetup.m_fScale = fScale;
    AddNewMapping(uMapping, xSetup);
}

// match: 0x00FF6820
void Asura_ControlMap::AddHoldKeyMapping(const unsigned int uMapping, const unsigned int uKeyID, const float fMinDuration)
{
    Asura_ControlMappingSetup xSetup;
    xSetup.m_eType = ASURA_CONTROL_MAPPING_KEY_HOLD;
    xSetup.SetKeyID(uKeyID);
    xSetup.m_fMinDuration = fMinDuration;
    AddNewMapping(uMapping, xSetup);
}

// match: 0x00FF68F0
void Asura_ControlMap::AddTapKeyMapping(const unsigned int uMapping, const unsigned int uKeyID, const float fMaxPressedDuration)
{
    Asura_ControlMappingSetup xSetup;
    xSetup.m_eType = ASURA_CONTROL_MAPPING_KEY_TAP;
    xSetup.m_eHoldType = Asura_ControlMapping::ON_DEBOUNCED_RELEASE;
    xSetup.SetKeyID(uKeyID);
    xSetup.m_fMaxPressDuration = fMaxPressedDuration;
    AddNewMapping(uMapping, xSetup);
}





























// match: 0x00FF69C0
void Asura_ControlMap::AddCursorPositionMapping(const unsigned int uMapping, const Asura_ControlMapping::KeyHoldType eHoldType, const unsigned int uMenuPageHashID, const unsigned int uMenuItemHashID)
{
    Asura_ControlMapping_CursorPosition *pxMapping = new Asura_ControlMapping_CursorPosition(uMenuPageHashID, uMenuItemHashID, eHoldType, false);
    if (pxMapping != NULL) {
        StoreMapping(uMapping, pxMapping);
    }
}



// match: 0x00FF6AA0
void Asura_ControlMap::AddCombinationMapping(const unsigned int uMapping, const unsigned int uKey1ID, const unsigned int uKey2ID)
{
    Asura_ControlMappingSetup xSetup1;
    xSetup1.m_eType = ASURA_CONTROL_MAPPING_KEY;
    xSetup1.SetKeyID(uKey1ID);
    xSetup1.m_eHoldType = Asura_ControlMapping::ON_PRESS;
    Asura_ControlMapping *pxMapping1 = new Asura_ControlMapping_Key(xSetup1);

    Asura_ControlMappingSetup xSetup2;
    xSetup2.m_eType = ASURA_CONTROL_MAPPING_KEY;
    xSetup2.SetKeyID(uKey2ID);
    xSetup2.m_eHoldType = Asura_ControlMapping::ON_PRESS;
    Asura_ControlMapping *pxMapping2 = new Asura_ControlMapping_Key(xSetup2);

    Asura_ControlMapping *pxMappingBoth = new Asura_ControlMapping_Combination(pxMapping1, pxMapping2, 1.0f, Asura_ControlMapping_Combination::COMBINE_MULTIPLY);
    if (pxMappingBoth != NULL) {
        StoreMapping(uMapping, pxMappingBoth);
    }
}














// match: 0x00FF6D20
void Asura_ControlMap::AddAxisMappingWithPointers(const unsigned int uMapping, const unsigned int uPositiveID, const unsigned int uNegativeID, const bool bUseRelated, const float fScale, const float *const pfResponseTime, const float *const pfDecayTime, const float *const pfRotateTime, const float *const pfExponent, const bool bIgnoreDeadZone)
{
    Asura_ControlMapping *pxMapping = new Asura_ControlMapping_Axis(uPositiveID, uNegativeID, fScale, pfResponseTime, pfDecayTime, pfRotateTime, bUseRelated, pfExponent);
    pxMapping->SetIgnoreDeadZone(bIgnoreDeadZone);
    StoreMapping(uMapping, pxMapping);
}

// match: 0x00FF6E80
// stop: CRC relocation symbol numbering in switch ($LN/ucIgnore scopes; bytes and referents identical)
Asura_ControlMapping *Asura_ControlMap::CreateNewMapping(const Asura_ControlMappingSetup &xMappingSetup)
{
    Asura_ControlMapping *pxMapping = Platform_CreateNewMapping(xMappingSetup);
    if (pxMapping != NULL) {
        return pxMapping;
    }
    switch (xMappingSetup.m_eType) {
    case ASURA_CONTROL_MAPPING_KEY:




        return new Asura_ControlMapping_Key(xMappingSetup);
    case ASURA_CONTROL_MAPPING_KEY_TAP:


        return new Asura_ControlMapping_TapKey(xMappingSetup);
    case ASURA_CONTROL_MAPPING_KEY_HOLD:


        return new Asura_ControlMapping_HoldKey(xMappingSetup);
    case ASURA_CONTROL_MAPPING_AXIS:


        return new Asura_ControlMapping_Axis(xMappingSetup);
    case ASURA_CONTROL_MAPPING_DEVICE_SHAKE:




























        return new Asura_ControlMapping_DeviceShake_DefaultImpl(xMappingSetup);
    default:


        ASURA_ASSERT(0, "unhandled mapping type");
        return NULL;
    }
}

// match: 0x00FF77B0
void Asura_ControlMap::AddCombinationMapping(const unsigned int uMapping, Asura_ControlMapping_Combination *pxCombinationMapping)
{
    StoreMapping(uMapping, pxCombinationMapping);
}

// match: 0x00FF7810
void Asura_ControlMap::DeleteMapping(const unsigned int uMapping)
{
    delete m_ppxMappings[uMapping];
    m_ppxMappings[uMapping] = NULL;
}

// match: 0x00FF78E0
void Asura_ControlMap::Activate()
{
    if (!m_bActive) {
        m_bActive = true;
    }
}

// match: 0x00FF7930
void Asura_ControlMap::Update()
{
    if (m_ppxMappings != NULL) {
        for (unsigned int u = 0; u < m_uNumberOfMappings; ++u) {
            Asura_ControlMap *pxMap = this;
            Asura_ControlMapping *pxMapping = m_ppxMappings[u];
            float fMax = 0.0f;
            float fMin = 0.0f;
            do {
                if (pxMapping != NULL) {
                    const float fScale = pxMapping->GetScale();
                    float fValue;
                    pxMapping->UpdateValue(m_bActive, fValue);
                    if (pxMapping->IsActive()) {
                        const float fTotal = fValue * fScale;
                        if (fTotal >= 0.0f) {
                            fMax = Asura_Maths::Max<float>(fMax, fTotal);
                        } else {
                            fMin = Asura_Maths::Min<float>(fMin, fTotal);
                        }
                    }
                    pxMapping = pxMapping->GetNextMapping();
                }
                while (pxMapping == NULL && pxMap->m_pxChild != NULL) {
                    pxMap = pxMap->m_pxChild;
                    if (pxMap->m_ppxMappings != NULL && u < pxMap->m_uNumberOfMappings) {
                        pxMapping = pxMap->m_ppxMappings[u];
                    }
                }
            } while (pxMapping != NULL);
            m_pfValues[u] = fMin + fMax;
            m_pfValues[u] *= m_pfScales[u];
        }
    }
}

// match: 0x00FF7C60
void Asura_ControlMap::Deactivate()
{
    if (m_bActive) {
        m_bActive = false;
    }
}












































































































































































































































































































































// match: 0x00FF7CB0
float Asura_ControlMap::GetValue(const unsigned int uMapping) const
{
    if (uMapping < m_uNumberOfMappings) {
        return m_pfValues[uMapping];
    } else {



        ASURA_ASSERT(false, "Control map index is out of range.");
        return 0.0f;
    }
}

// match: 0x00FF7D80
void Asura_ControlMap::ResetValues()
{
    if (m_ppxMappings != NULL) {
        for (unsigned int u = 0; u < m_uNumberOfMappings; ++u) {
            Asura_ControlMapping *pxMapping = m_ppxMappings[u];
            while (pxMapping != NULL) {
                pxMapping->ResetValue();
                pxMapping = pxMapping->GetNextMapping();
            }
            m_pfValues[u] = 0.0f;
        }
    }
}

// match: 0x00FF7E60
void Asura_ControlMap::ResetValue(const unsigned int uMapping)
{
    if (m_ppxMappings != NULL) {
        Asura_ControlMapping *pxMapping = m_ppxMappings[uMapping];
        while (pxMapping != NULL) {
            pxMapping->ResetValue();
            pxMapping = pxMapping->GetNextMapping();
        }
        m_pfValues[uMapping] = 0.0f;
    }
}
























































// match: 0x00FF7F20
unsigned int Asura_ControlMap::GetNumMappingsOfType(const unsigned int uMapping) const
{
    ASURA_ASSERT((uMapping < m_uNumberOfMappings), "Requested mapping is greater than the number of mappings available. Can't find number of mappings requested.");
    unsigned int uCount = 0;
    if (uMapping < m_uNumberOfMappings) {
        Asura_ControlMapping *pxCurrentMapping = m_ppxMappings[uMapping];
        while (pxCurrentMapping != NULL) {
            pxCurrentMapping = pxCurrentMapping->GetNextMapping();
            ++uCount;
        }
    }
    return uCount;
}

// match: 0x00FF8020
const Asura_ControlMapping_DeviceShake *Asura_ControlMap::GetMappingAsDeviceShake(const unsigned int uMapping) const
{
    if (m_ppxMappings[uMapping] != NULL && m_ppxMappings[uMapping]->GetType() == ASURA_CONTROL_MAPPING_DEVICE_SHAKE) {
        return static_cast<const Asura_ControlMapping_DeviceShake *>(m_ppxMappings[uMapping]);
    } else {
        return NULL;
    }
}

// match: 0x00FF80D0
Asura_ControlMapping::Asura_ControlMapping(const Asura_ControlMappingSetup &xMappingSetup)
{
    m_fScale = xMappingSetup.m_fScale;
    m_pxNextMapping = NULL;
    m_pxOwner = NULL;
    m_uFlags = 0;
    SetPauseWhileInactive(xMappingSetup.m_bPauseWhileInactive);
    SetIgnoreDeadZone(xMappingSetup.m_bIgnoreDeadzone);
}

// match: 0x00FF81F0
void Asura_ControlMapping::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1u;
    xStream << m_fScale;
    xStream << m_uFlags;
}

// match: 0x00FF8270
void Asura_ControlMapping::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    xStream >> m_fScale;
    xStream >> m_uFlags;
}

// match: 0x00FF8330
void Asura_ControlMap::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1u;
    xStream << m_uNumberOfMappings;
    xStream << m_uControllerIndex;
    for (unsigned int i = 0; i < m_uNumberOfMappings; ++i) {
        if (m_ppxMappings[i] != NULL) {
            m_ppxMappings[i]->WriteToChunkStream(xStream);
        }
    }
    if (m_pxChild != NULL) {
        xStream << true;
        m_pxChild->WriteToChunkStream(xStream);
    } else {
        xStream << false;
    }
}




























































































// match: 0x00FF8460
void Asura_ControlMap::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    xStream >> m_uNumberOfMappings;
    xStream >> m_uControllerIndex;
    for (unsigned int i = 0; i < m_uNumberOfMappings; ++i) {
        if (m_ppxMappings[i] != NULL) {
            m_ppxMappings[i]->ReadFromChunkStream(xStream);
        }
    }
    bool bHasChild = false;
    xStream >> bHasChild;
    if (bHasChild) {
        Asura_ControlMap *pxMap = GetChildMap(true);
        if (pxMap != NULL) {
            pxMap->ReadFromChunkStream(xStream);
        } else {













            ASURA_ASSERT(false, "Failed to get a child control map when ReadingFromChunkStream");
        }
    }
}

// match: 0x00FF8650
bool Asura_ControlMap::AddChildMap(Asura_ControlMap *pxChild)
{
    if (pxChild == NULL || pxChild->m_ppxMappings == NULL || pxChild->m_pxChild != NULL) {
        return false;
    }
    if (pxChild->m_uNumberOfMappings != m_uNumberOfMappings) {
        return false;
    }
    if (m_pxChild != NULL) {
        return m_pxChild->AddChildMap(pxChild);
    }
    m_pxChild = pxChild;
    return true;
}

// match: 0x00FF8700
bool Asura_ControlMap::RemoveChildMap(Asura_ControlMap *pxChild)
{
    if (m_pxChild == NULL) {
        return false;
    }
    if (m_pxChild == pxChild) {
        m_pxChild = pxChild->m_pxChild;
        pxChild->m_pxChild = NULL;
        return true;
    }
    return m_pxChild->RemoveChildMap(pxChild);
}















// match: 0x00FF87A0
Asura_ControlMap *Asura_ControlMap::GetChildMap(bool bCreateIfNone)
{
    if (bCreateIfNone && m_pxChild == NULL) {

        m_pxChild = new Asura_ControlMap(GetNumMappings());
    }
    return m_pxChild;
}



// match: 0x00FF8880
void Asura_ControlMap::SetupControlMap(const unsigned int uMapBlueprintHash, const unsigned int *puMappingHashList)
{
    const Asura_Blueprint *pxMapBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x25FE66DF, uMapBlueprintHash);
    if (pxMapBlueprint == NULL) {

        ASURA_ASSERTF(0, "Control Map blueprint %08x does not exist - controls will be missing!", uMapBlueprintHash);
        return;
    }
    for (unsigned int uMapping = 0; uMapping < m_uNumberOfMappings; ++uMapping) {
        unsigned int uMappingBPHash = pxMapBlueprint->GetParameterAsHash(puMappingHashList[uMapping], 0);
        const Asura_Blueprint *pxMappingBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xA0D660D1, uMappingBPHash);
        AddNewMapping(uMapping, pxMappingBlueprint);
        Asura_Collection_Vector<unsigned int> xMappingHashes;
        if (pxMapBlueprint->EnumerateParamsIntoCollection<unsigned int>(puMappingHashList[uMapping], 2, xMappingHashes) > 0) {
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIter = xMappingHashes.BeginIteration();
            while (!xIter.IsDone()) {
                uMappingBPHash = xIter.GetData();
                pxMappingBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xA0D660D1, uMappingBPHash);
                AddNewMapping(uMapping, pxMappingBlueprint);
                xIter.Next();
            }
        }
    }
}

// match: 0x00FF8AF0
unsigned int Asura_ControlMap::GetMappingKey(const unsigned int uMapping, bool bAltPart) const
{
    if (m_ppxMappings != NULL) {
        Asura_ControlMapping *pxMapping = m_ppxMappings[uMapping];
        if (pxMapping != NULL) {
            return GetMappingKey_Internal(pxMapping, bAltPart);
        }
    }
    return Asura_Input::GetNumKeys(m_uControllerIndex);
}

// match: 0x00FF8B90
void Asura_ControlMap::SetMappingKey(const unsigned int uMapping, unsigned int uKey, bool bAltPart)
{
    if (m_ppxMappings != NULL) {
        Asura_ControlMapping *pxMapping = m_ppxMappings[uMapping];
        if (pxMapping != NULL) {
            SetMappingKey_Internal(pxMapping, uKey, bAltPart);
        }
    }
}

// match: 0x00FF8C20
unsigned int Asura_ControlMap::GetMappingKeyFromBlueprint(const Asura_Blueprint *pxMappingBlueprint, bool bAlt)
{
    if (pxMappingBlueprint == NULL) {
        return 0;
    }
    switch (pxMappingBlueprint->GetParameterAsUInt(0xB9AD9108, 0)) {
    case ASURA_CONTROL_MAPPING_KEY:
    case ASURA_CONTROL_MAPPING_KEY_TAP:
    case ASURA_CONTROL_MAPPING_KEY_HOLD:
        return pxMappingBlueprint->GetParameterAsUInt(0xAFED57, 0);
    case ASURA_CONTROL_MAPPING_AXIS:
        if (!bAlt) {
            return pxMappingBlueprint->GetParameterAsUInt(0xBA0BCAF9, 0);
        }
        return pxMappingBlueprint->GetParameterAsUInt(0xD3255F3D, 0);
    default:
        return 0;
    }
}

// match: 0x00FF8D00
bool Asura_ControlMap::IsAxis(const unsigned int uMapping) const
{
    if (m_ppxMappings != NULL) {
        Asura_ControlMapping *pxMapping = m_ppxMappings[uMapping];
        if (pxMapping != NULL) {
            return pxMapping->GetType() == ASURA_CONTROL_MAPPING_AXIS;
        }
    }
    return false;
}

// match: 0x00FF8DA0
unsigned int Asura_ControlMap::GetMappingKey_Internal(const Asura_ControlMapping *pxMapping, bool bAltPart) const
{
    if (pxMapping == NULL) {
        return Asura_Input::GetNumKeys(m_uControllerIndex);
    }
    if (pxMapping->GetType() == ASURA_CONTROL_MAPPING_AXIS) {
        unsigned int uPositiveID;
        unsigned int uNegativeID;
        const Asura_ControlMapping_Axis *pxAxis = static_cast<const Asura_ControlMapping_Axis *>(pxMapping);
        pxAxis->GetKeyIds(uPositiveID, uNegativeID);
        if (bAltPart) {
            return uNegativeID;
        } else {
            return uPositiveID;
        }
    }
    if (pxMapping->GetType() == ASURA_CONTROL_MAPPING_COMBO) {
        const Asura_ControlMapping_Combination *pxCombo = static_cast<const Asura_ControlMapping_Combination *>(pxMapping);
        return GetMappingKey_Internal(pxCombo->GetControlMapping(bAltPart ? 1 : 0), false);
    }
    return pxMapping->GetControlID();
}

// match: 0x00FF8FA0
void Asura_ControlMap::SetMappingKey_Internal(Asura_ControlMapping *pxMapping, unsigned int uKey, bool bAltPart)
{
    if (pxMapping != NULL) {
        if (pxMapping->GetType() == ASURA_CONTROL_MAPPING_AXIS) {
            Asura_ControlMapping_Axis *pxAxis = static_cast<Asura_ControlMapping_Axis *>(pxMapping);
            pxAxis->SetKeyId(uKey, bAltPart);
            return;
        }
        Asura_ControlMapping_Key *pxKey = static_cast<Asura_ControlMapping_Key *>(pxMapping);
        pxKey->SetControlID(uKey);
    }
}

// match: 0x00FF9060
void Asura_ControlMap::AddNewMapping(const unsigned int uMapping, const Asura_Blueprint *pxMappingBlueprint)
{
    if (pxMappingBlueprint == NULL) {
        return;
    }
    Asura_ControlMapping *pxNewMapping = CreateNewMapping(pxMappingBlueprint);
    if (pxNewMapping != NULL) {
        StoreMapping(uMapping, pxNewMapping);
    }
}































// match: 0x00FF90E0
// stop: CRC relocation symbol numbering in switch ($LN/ucIgnore scopes; bytes and referents identical)
Asura_ControlMapping *Asura_ControlMap::CreateNewMapping(const Asura_Blueprint *pxMappingBlueprint) const
{
    if (pxMappingBlueprint == NULL) {
        return NULL;
    }
    switch (pxMappingBlueprint->GetParameterAsUInt(0xB9AD9108, 0)) {
    case ASURA_CONTROL_MAPPING_KEY:
        return CreateKeyMapping(pxMappingBlueprint);
    case ASURA_CONTROL_MAPPING_KEY_TAP:
        return CreateKeyTapMapping(pxMappingBlueprint);
    case ASURA_CONTROL_MAPPING_KEY_HOLD:
        return CreateKeyHoldMapping(pxMappingBlueprint);
    case ASURA_CONTROL_MAPPING_AXIS:
        return CreateAxisMapping(pxMappingBlueprint);
    case ASURA_CONTROL_MAPPING_COMBO:
        return CreateComboMapping(pxMappingBlueprint);
    default:






















        ASURA_ASSERTF(0, "Failed to create mapping for blueprint with ID 0x%x.", pxMappingBlueprint->GetHashID());
        return NULL;
    }
}

// match: 0x00FF9290
Asura_ControlMapping *Asura_ControlMap::CreateKeyMapping(const Asura_Blueprint *pxMappingBlueprint) const
{
    if (pxMappingBlueprint == NULL) {
        return NULL;
    }
    Asura_ControlMappingSetup xSetup;
    xSetup.SetKeyID(pxMappingBlueprint->GetParameterAsUInt(0xAFED57, 0));
    xSetup.m_eHoldType = static_cast<Asura_ControlMapping::KeyHoldType>(pxMappingBlueprint->GetParameterAsUInt(0xE1510C79, 0));
    xSetup.m_fScale = pxMappingBlueprint->GetParameterAsFloat(0x683094A, 1.0f);
    xSetup.m_bIgnoreDeadzone = pxMappingBlueprint->GetParameterAsBool(0xDDED59E2, false);
    xSetup.m_bPauseWhileInactive = pxMappingBlueprint->GetParameterAsBool(0xC2402066, false);
    xSetup.m_fMinActivateThreshold = pxMappingBlueprint->GetParameterAsFloat(0xEFD478C6, 0.0f);
    xSetup.m_fMinThreshold = pxMappingBlueprint->GetParameterAsFloat(0xF3E13A59, 0.0f);
    xSetup.m_fMaxThreshold = pxMappingBlueprint->GetParameterAsFloat(0xD79A0F87, 0.0f);




    return new Asura_ControlMapping_Key(xSetup);
}


// match: 0x00FF9460
Asura_ControlMapping *Asura_ControlMap::CreateKeyTapMapping(const Asura_Blueprint *pxMappingBlueprint) const
{
    if (pxMappingBlueprint == NULL) {
        return NULL;
    }
    Asura_ControlMappingSetup xSetup;
    xSetup.SetKeyID(pxMappingBlueprint->GetParameterAsUInt(0xAFED57, 0));
    xSetup.m_eHoldType = static_cast<Asura_ControlMapping::KeyHoldType>(pxMappingBlueprint->GetParameterAsUInt(0xE1510C79, 0));
    xSetup.m_fScale = pxMappingBlueprint->GetParameterAsFloat(0x683094A, 1.0f);
    xSetup.m_bIgnoreDeadzone = pxMappingBlueprint->GetParameterAsBool(0xDDED59E2, false);
    xSetup.m_uNumTaps = pxMappingBlueprint->GetParameterAsUInt(0xF108CDAF, 1);
    xSetup.m_fMaxPressDuration = pxMappingBlueprint->GetParameterAsFloat(0xDA82041A, 0.25f);
    xSetup.m_fMaxReleaseDuration = pxMappingBlueprint->GetParameterAsFloat(0x9B293F1E, 1.0f);
    xSetup.m_bPauseWhileInactive = pxMappingBlueprint->GetParameterAsBool(0xC2402066, false);




    return new Asura_ControlMapping_TapKey(xSetup);
}


// match: 0x00FF9630
Asura_ControlMapping *Asura_ControlMap::CreateKeyHoldMapping(const Asura_Blueprint *pxMappingBlueprint) const
{
    if (pxMappingBlueprint == NULL) {
        return NULL;
    }
    Asura_ControlMappingSetup xSetup;
    xSetup.SetKeyID(pxMappingBlueprint->GetParameterAsUInt(0xAFED57, 0));
    xSetup.m_eHoldType = static_cast<Asura_ControlMapping::KeyHoldType>(pxMappingBlueprint->GetParameterAsUInt(0xE1510C79, 0));
    xSetup.m_fScale = pxMappingBlueprint->GetParameterAsFloat(0x683094A, 1.0f);
    xSetup.m_bIgnoreDeadzone = pxMappingBlueprint->GetParameterAsBool(0xDDED59E2, false);
    xSetup.m_fMinDuration = pxMappingBlueprint->GetParameterAsFloat(0xF510CE73, 0.0f);
    xSetup.m_eRampType = static_cast<Asura_ControlMapping_HoldKey::RampType>(pxMappingBlueprint->GetParameterAsUInt(0x74E348DF, 0));
    xSetup.m_bPauseWhileInactive = pxMappingBlueprint->GetParameterAsBool(0xC2402066, false);




    return new Asura_ControlMapping_HoldKey(xSetup);
}


// match: 0x00FF97E0
Asura_ControlMapping *Asura_ControlMap::CreateAxisMapping(const Asura_Blueprint *pxMappingBlueprint) const
{
    if (pxMappingBlueprint == NULL) {
        return NULL;
    }
    Asura_ControlMappingSetup xSetup;
    xSetup.SetKeyID(pxMappingBlueprint->GetParameterAsUInt(0xBA0BCAF9, 0));
    xSetup.m_uNegativeID = pxMappingBlueprint->GetParameterAsUInt(0xD3255F3D, 0);
    xSetup.m_fScale = pxMappingBlueprint->GetParameterAsFloat(0x683094A, 1.0f);
    xSetup.m_bIgnoreDeadzone = pxMappingBlueprint->GetParameterAsBool(0xDDED59E2, false);
    xSetup.m_bUseRelatedAxis = pxMappingBlueprint->GetParameterAsBool(0x72E1B931, false);
    xSetup.m_fResponseTime = pxMappingBlueprint->GetParameterAsFloat(0xCFBFCFBB, 0.0f);
    xSetup.m_fDecayTime = pxMappingBlueprint->GetParameterAsFloat(0x5A40637A, 0.0f);
    xSetup.m_fRotateTime = pxMappingBlueprint->GetParameterAsFloat(0xF119E315, 0.0f);
    xSetup.m_fExponent = pxMappingBlueprint->GetParameterAsFloat(0xFB330A5C, 1.0f);
    xSetup.m_bPauseWhileInactive = pxMappingBlueprint->GetParameterAsBool(0xC2402066, false);
    xSetup.m_fMinActivateThreshold = pxMappingBlueprint->GetParameterAsFloat(0xEFD478C6, 0.0f);
    xSetup.m_fMinThreshold = pxMappingBlueprint->GetParameterAsFloat(0xF3E13A59, 0.0f);
    xSetup.m_fAccelerationThreshold = pxMappingBlueprint->GetParameterAsFloat(0xFBB7315E, 0.0f);
    xSetup.m_fAccelerationDuration = pxMappingBlueprint->GetParameterAsFloat(0xC5E81641, 0.0f);
    xSetup.m_uAccelerationGraph = pxMappingBlueprint->GetParameterAsHash(0x41707FC1, 0);




    return new Asura_ControlMapping_Axis(xSetup);
}
// match: 0x00FF9A70
Asura_ControlMapping *Asura_ControlMap::CreateComboMapping(const Asura_Blueprint *pxMappingBlueprint) const
{
    if (pxMappingBlueprint == NULL) {
        return NULL;
    }
    unsigned int uComboType = pxMappingBlueprint->GetParameterAsUInt(0xFD3E5F9A, 0);
    Asura_ControlMapping_Combination::CombinationType eComboType = static_cast<Asura_ControlMapping_Combination::CombinationType>(uComboType);
    unsigned int uComponentHash1 = pxMappingBlueprint->GetParameterAsHash(0xAA4A563E, 0);
    Asura_Blueprint *pxComponentBP1 = Asura_Blueprint_System::GetBlueprintByHashID(0xA0D660D1, uComponentHash1);
    Asura_ControlMapping *pxComponent1 = CreateNewMapping(pxComponentBP1);
    unsigned int uComponentHash2 = pxMappingBlueprint->GetParameterAsHash(0xAA4A563F, 0);
    Asura_Blueprint *pxComponentBP2 = Asura_Blueprint_System::GetBlueprintByHashID(0xA0D660D1, uComponentHash2);
    Asura_ControlMapping *pxComponent2 = CreateNewMapping(pxComponentBP2);






    return new Asura_ControlMapping_Combination(pxComponent1, pxComponent2, 1.0f, eComboType);
}
