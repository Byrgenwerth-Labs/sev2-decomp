#pragma once

#include "Input/Asura_ControlMapping.h"
#include "Input/Asura_ControlMapping_HoldKey.h"
#include "Input/Asura_ControlMapping_Combination.h"
#include "Input/Asura_ControlMapping_Axis.h"
#include "Interface/Asura_Cursor.h"
class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_ControlMapping_Combination;
class Asura_ControlMapping_DeviceShake;















































class Asura_ControlMappingSetup {
public:
    Asura_ControlMappingSetup();
    void Reset();

    // match: 0x00FF6700
    void SetKeyID(unsigned int uKeyID)
    {



        m_uKeyID = uKeyID;
    }
    // match: 0x00FFA030
    unsigned int GetKeyID() const
    {



        return m_uKeyID;

    }





    ASURA_CONTROL_MAPPING_TYPES m_eType;
    unsigned int m_uKeyID;
    unsigned int m_uNegativeID;
    float m_fScale;
    bool m_bUseRelatedAxis;
    bool m_bIgnoreDeadzone;
    float m_fResponseTime;
    float m_fDecayTime;
    float m_fRotateTime;
    float m_fExponent;
    Asura_ControlMapping::KeyHoldType m_eHoldType;
    Asura_ControlMapping_HoldKey::RampType m_eRampType;
    float m_fMinDuration;
    unsigned int m_uNumTaps;
    unsigned int m_uNumCursors;
    float m_fMaxPressDuration;
    float m_fMaxReleaseDuration;
    bool m_bPauseWhileInactive;
    float m_fMinActivateThreshold;
    float m_fMinThreshold;
    float m_fMaxThreshold;
    float m_fAccelerationThreshold;
    float m_fAccelerationDuration;
    unsigned int m_uAccelerationGraph;
    int m_iAllowableMovement;
};

class Asura_ControlMap {
    Asura_ControlMap(const Asura_ControlMap &);

public:
    Asura_ControlMap(const unsigned int);
    Asura_ControlMap();
    ~Asura_ControlMap();
    void CreateMappings(const unsigned int);
    void DeleteMappings();
    void SetupControlMap(const unsigned int, const unsigned int *);
    unsigned int GetMappingKey(const unsigned int, bool) const;
    void SetMappingKey(const unsigned int, unsigned int, bool);
    static unsigned int GetMappingKeyFromBlueprint(const Asura_Blueprint *, bool);
    bool IsAxis(const unsigned int) const;
    void AddNewMapping(const unsigned int, const Asura_ControlMappingSetup &);
    void AddNewMapping(const unsigned int, const Asura_Blueprint *);
    void AddKeyMapping(const unsigned int, const unsigned int, const Asura_ControlMapping::KeyHoldType);
    void AddAxisMapping(const unsigned int, const unsigned int, const unsigned int, const bool, const float);
    void AddHoldKeyMapping(const unsigned int, const unsigned int, const float);
    void AddTapKeyMapping(const unsigned int, const unsigned int, const float);
    void AddCursorPositionMapping(const unsigned int, const Asura_ControlMapping::KeyHoldType, const unsigned int, const unsigned int);
    void AddCombinationMapping(const unsigned int, Asura_ControlMapping_Combination *);
    void AddCombinationMapping(const unsigned int, const unsigned int, const unsigned int);
    void AddAxisMappingWithPointers(const unsigned int, const unsigned int, const unsigned int, const bool, const float, const float *const, const float *const, const float *const, const float *const, const bool);

protected:
    Asura_ControlMapping *CreateNewMapping(const Asura_Blueprint *) const;

public:
    Asura_ControlMapping *CreateNewMapping(const Asura_ControlMappingSetup &);
    void StoreMapping(const unsigned int, Asura_ControlMapping *);
    void DeleteMapping(const unsigned int);
    void Activate();
    void Update();
    void Deactivate();



















































    void SetScale(const unsigned int, const float);
    float GetValue(const unsigned int) const;
    // match: 0x0170F680
    // Asura_ControlMap::GetScale
    float GetScale(const unsigned int uMapping) const { return m_pfScales[uMapping]; }

    // match: 0x0100EA20
    bool IsActive() const { return m_bActive; }
    // match: 0x00C12990
    unsigned int GetNumMappings() const { return m_uNumberOfMappings; }
    unsigned int GetNumMappingsOfType(const unsigned int) const;
    const Asura_ControlMapping_DeviceShake *GetMappingAsDeviceShake(const unsigned int) const;
    void ResetValues();
    void ResetValue(const unsigned int);
    void SetControllerIndex(unsigned int);
    // match: 0x01509180
    const Asura_ControlMapping *GetMapping(const unsigned int uMapping) const { return m_ppxMappings[uMapping]; }














    // match: 0x00FFB250
    unsigned int GetControllerIndex() const { return m_uControllerIndex; }
    bool AddChildMap(Asura_ControlMap *);
    bool RemoveChildMap(Asura_ControlMap *);
    Asura_ControlMap *GetChildMap(bool);
    static const unsigned int uCURRENT_CHUNK_VERSION;
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &);

protected:
    Asura_ControlMapping *CreateKeyMapping(const Asura_Blueprint *) const;
    Asura_ControlMapping *CreateKeyTapMapping(const Asura_Blueprint *) const;
    Asura_ControlMapping *CreateKeyHoldMapping(const Asura_Blueprint *) const;
    Asura_ControlMapping *CreateAxisMapping(const Asura_Blueprint *) const;
    Asura_ControlMapping *CreateComboMapping(const Asura_Blueprint *) const;
    unsigned int GetMappingKey_Internal(const Asura_ControlMapping *, bool) const;
    void SetMappingKey_Internal(Asura_ControlMapping *, unsigned int, bool);
    Asura_ControlMapping *Platform_CreateNewMapping(const Asura_ControlMappingSetup &);

    unsigned int m_uControllerIndex;
    Asura_ControlMap *m_pxChild;

private:
    bool m_bActive;
    unsigned int m_uNumberOfMappings;
    Asura_ControlMapping **m_ppxMappings;
    float *m_pfScales;
    float *m_pfValues;

    Asura_ControlMap &operator=(const Asura_ControlMap &);
};
