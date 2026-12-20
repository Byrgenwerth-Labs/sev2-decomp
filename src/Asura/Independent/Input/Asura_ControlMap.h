#pragma once

#include "Input/Asura_ControlMapping.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_ControlMappingSetup;
class Asura_ControlMapping_Combination;
class Asura_ControlMapping_DeviceShake;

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
    float GetScale(const unsigned int) const;
    void SetScale(const unsigned int, const float);
    bool IsActive() const;
    float GetValue(const unsigned int) const;
    unsigned int GetNumMappings() const;
    unsigned int GetNumMappingsOfType(const unsigned int) const;
    const Asura_ControlMapping *GetMapping(const unsigned int) const;
    const Asura_ControlMapping_DeviceShake *GetMappingAsDeviceShake(const unsigned int) const;
    void ResetValues();
    void ResetValue(const unsigned int);
    void SetControllerIndex(unsigned int);
    unsigned int GetControllerIndex() const;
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
