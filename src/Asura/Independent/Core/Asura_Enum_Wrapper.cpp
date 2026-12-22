#include "Core/Asura_Enum_Wrapper.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Knowledge/SenseTypes/Axon_Sense_Types.h"






























// match: 0x00C91BB0
bool Asura_Enum_Wrapper::TypeEnumerator::CmpStringValuePairs::operator()(const Asura_Pair<unsigned int, Asura_String> &xLHS, const Asura_Pair<unsigned int, Asura_String> &xRHS) const
{
    return xLHS.GetValue2().Compare(xRHS.GetValue2(), true) < 0;
}

// match: 0x00C91C30
void Asura_Enum_Wrapper::TypeEnumerator::Enumerate(const unsigned int uTypeHashID, const Asura_String &xString)
{
    Asura_Pair<unsigned int, Asura_String> xNewPair(uTypeHashID, xString);
    Asura_Collection_LinkedList<Asura_Pair<unsigned int, Asura_String> >::Iterator xIter = Asura_CollectionHelper_Algorithms::LowerBound(m_xList.GetBegin(), m_xList.GetEnd(), xNewPair, CmpStringValuePairs());
    m_xList.Insert(xIter, xNewPair);
}







// match: 0x00C91DC0
bool Asura_Enum_Wrapper::ValueEnumerator::CmpStringValuePairs::operator()(const Asura_Pair<int, Asura_String> &xLHS, const Asura_Pair<int, Asura_String> &xRHS) const
{
    return xLHS.GetValue2().Compare(xRHS.GetValue2(), true) < 0;
}
// match: 0x00C91E40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Enum_Wrapper::ValueEnumerator::Enumerate(const int iValue, const Asura_String &xString)
{
    Asura_Pair<int, Asura_String> xNewPair(iValue, xString);
    Asura_Collection_LinkedList<Asura_Pair<int, Asura_String> >::Iterator xIter = Asura_CollectionHelper_Algorithms::LowerBound(m_xList.GetBegin(), m_xList.GetEnd(), xNewPair, CmpStringValuePairs());
    m_xList.Insert(xIter, xNewPair);
}






// data: 0x01A453AC
const Asura_Enum_Wrapper Asura_Enum_Wrapper::s_xUnset;

// match: 0x00C91FD0
void Asura_Enum_Wrapper::GetValueString(Asura_String &xString)
{
    if (Project_GetValueString(xString)) {
        return;
    }

    if (GetTypeHashID() == 0x3A133CB4) {
        xString = Axon_Sense_Type_GetValueString(static_cast<Axon_Sense_Type>(GetValue()));
        return;
    }

    xString = "NOT FOUND";
}






// match: 0x00C920C0
void Asura_Enum_Wrapper::EnumerateStringTypePairs(Asura_Enum_Wrapper::TypeEnumerator &xEnumerator)
{
    Project_EnumerateStringTypePairs(xEnumerator);
    xEnumerator.Enumerate(0x3A133CB4, s_szAXON_SENSE_TYPE_DESCRIPTION);
}

// match: 0x00C92160
void Asura_Enum_Wrapper::EnumerateStringValuePairs(const unsigned int uTypeHashID, Asura_Enum_Wrapper::ValueEnumerator &xEnumerator)
{
    if (Project_EnumerateStringValuePairs(uTypeHashID, xEnumerator)) {
        return;
    }

    if (uTypeHashID == 0x3A133CB4) {
        Axon_Sense_Type_EnumerateStringValuePairs(xEnumerator);
    }
}
