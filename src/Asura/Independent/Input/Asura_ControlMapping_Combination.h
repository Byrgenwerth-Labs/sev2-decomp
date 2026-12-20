#pragma once

#include "Input/Asura_ControlMapping.h"

























// vtable: 0x019735EC
class Asura_ControlMapping_Combination : public Asura_ControlMapping {
public:
    enum CombinationType {
        COMBINE_MULTIPLY = 0,
        COMBINE_ADD = 1,
        MAX_COMBINATION_TYPES = 2
    };

private:
    Asura_ControlMapping_Combination(const Asura_ControlMapping_Combination &);
    Asura_ControlMapping_Combination();

public:
    Asura_ControlMapping_Combination(Asura_ControlMapping *pxControlMapping1, Asura_ControlMapping *pxControlMapping2,
                                     const float fScale, CombinationType eCombineType);
    virtual ~Asura_ControlMapping_Combination();

    virtual void ResetValue();
    virtual void UpdateValue(const bool bActive, float &fValue);





    // match: 0x00FFBB20
    virtual bool IsComboMapping() const { return true; }

    // match: 0x00FFBB60
    virtual ASURA_CONTROL_MAPPING_TYPES GetType() const { return ASURA_CONTROL_MAPPING_COMBO; }





    // match: 0x00FF8F30
    const Asura_ControlMapping *GetControlMapping(unsigned int uPart) const { return uPart == 0 ? m_pxControlMapping1 : m_pxControlMapping2; }

    virtual void SetOwner(Asura_ControlMap *pxOwner);

private:
    Asura_ControlMapping *m_pxControlMapping1;
    Asura_ControlMapping *m_pxControlMapping2;
    float m_fValueToReport;
    CombinationType m_eCombineType;

    Asura_ControlMapping_Combination &operator=(const Asura_ControlMapping_Combination &);
};
