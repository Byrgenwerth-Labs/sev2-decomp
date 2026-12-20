#include "Input/Asura_ControlMapping_Combination.h"


































































// match: 0x00FFBA30
// stop: MATCH? constructor's ucIgnore unresolved in .bss despite identical relocation CRC (tool gap)
Asura_ControlMapping_Combination::Asura_ControlMapping_Combination(Asura_ControlMapping *pxControlMapping1, Asura_ControlMapping *pxControlMapping2, const float fScale, CombinationType eCombineType) :
    Asura_ControlMapping(fScale),
    m_pxControlMapping1(pxControlMapping1),
    m_pxControlMapping2(pxControlMapping2),
    m_eCombineType(eCombineType)
{
    ASURA_ASSERT(pxControlMapping1 && pxControlMapping2, "Error: NULL control mapping pointer passed into Asura_ControlMapping_Combination");
}














// match: 0x00FFBC10
Asura_ControlMapping_Combination::~Asura_ControlMapping_Combination()
{
    delete m_pxControlMapping1;
    delete m_pxControlMapping2;
}









// match: 0x00FFBD40
void Asura_ControlMapping_Combination::UpdateValue(const bool bActive, float &fValue)
{

    m_bActive = bActive;

    if (m_bActive || !GetPauseWhileInactive())
    {
        if (m_pxControlMapping1 && m_pxControlMapping2)
        {
            float afValues[2];

            m_pxControlMapping1->UpdateValue(bActive, afValues[0]);
            m_pxControlMapping2->UpdateValue(bActive, afValues[1]);
            afValues[0] *= m_pxControlMapping1->GetScale();
            afValues[1] *= m_pxControlMapping2->GetScale();

            if (m_eCombineType == COMBINE_ADD)
            {
                m_fValueToReport = Asura_Maths::ClampToRange(afValues[0] + afValues[1], -1.0f, 1.0f);
            }
            else {
                m_fValueToReport = afValues[0] * afValues[1];
            }
        }
        else {
            m_fValueToReport = 0.0f;
        }
    }

    fValue = m_fValueToReport;
}






// match: 0x00FFBF70
void Asura_ControlMapping_Combination::ResetValue()
{

    if (m_pxControlMapping1) { m_pxControlMapping1->ResetValue(); }
    if (m_pxControlMapping2) { m_pxControlMapping2->ResetValue(); }

    m_bActive = false;
    m_fValueToReport = 0.0f;
}


// match: 0x00FFC040
void Asura_ControlMapping_Combination::SetOwner(Asura_ControlMap *pxOwner)
{
    Asura_ControlMapping::SetOwner(pxOwner);
    if (m_pxControlMapping1) { m_pxControlMapping1->SetOwner(pxOwner); }
    if (m_pxControlMapping2) { m_pxControlMapping2->SetOwner(pxOwner); }
}
