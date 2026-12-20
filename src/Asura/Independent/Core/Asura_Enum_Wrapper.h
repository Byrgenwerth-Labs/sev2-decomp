#pragma once

#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Pair.h"
#include "Core/Asura_String.h"

struct Asura_Enum_Wrapper {
    int m_iValue;
    unsigned int m_uTypeHashID;

    // match: 0x00C82990
    // Asura_Enum_Wrapper::Asura_Enum_Wrapper
    Asura_Enum_Wrapper() : m_iValue(0), m_uTypeHashID(0) {}

    // match: 0x00C829E0
    // Asura_Enum_Wrapper::Asura_Enum_Wrapper
    Asura_Enum_Wrapper(const int iValue, const unsigned int uTypeHashID) : m_iValue(iValue), m_uTypeHashID(uTypeHashID) {}

    // match: 0x00C87B10
    // Asura_Enum_Wrapper::operator==
    bool operator==(const Asura_Enum_Wrapper &xRHS) const
    {
        return m_iValue == xRHS.m_iValue && m_uTypeHashID == xRHS.m_uTypeHashID;
    }

    // match: 0x0145B1A0
    // Asura_Enum_Wrapper::operator!=
    bool operator!=(const Asura_Enum_Wrapper &xRHS) const
    {
        return m_iValue != xRHS.m_iValue || m_uTypeHashID != xRHS.m_uTypeHashID;
    }

    // match: 0x00C92080
    // Asura_Enum_Wrapper::GetValue
    int GetValue() const { return m_iValue; }

    // match: 0x016401A0
    // Asura_Enum_Wrapper::operator int
    operator int() const { return m_iValue; }

    // match: 0x00C82A30
    // Asura_Enum_Wrapper::GetTypeHashID
    unsigned int GetTypeHashID() const { return m_uTypeHashID; }

    static const Asura_Enum_Wrapper s_xUnset;

    class TypeEnumerator {
    public:
        TypeEnumerator();
        virtual ~TypeEnumerator();
        virtual void BeginEnumeration();
        virtual void Enumerate(const unsigned int uTypeHashID, const Asura_String &xName);
        virtual void EndEnumeration();
        const Asura_Collection_LinkedList<Asura_Pair<unsigned int, Asura_String> > &GetList() const;

    private:
        Asura_Collection_LinkedList<Asura_Pair<unsigned int, Asura_String> > m_xList;

        class CmpStringValuePairs {
        public:
            bool operator()(const Asura_Pair<unsigned int, Asura_String> &xLHS, const Asura_Pair<unsigned int, Asura_String> &xRHS) const;
        };
    };

    class ValueEnumerator {
    public:
        ValueEnumerator();
        virtual ~ValueEnumerator();
        virtual void BeginEnumeration();
        virtual void Enumerate(const int iValue, const Asura_String &xName);
        virtual void EndEnumeration();
        const Asura_Collection_LinkedList<Asura_Pair<int, Asura_String> > &GetList() const;

    private:
        Asura_Collection_LinkedList<Asura_Pair<int, Asura_String> > m_xList;

        class CmpStringValuePairs {
        public:
            bool operator()(const Asura_Pair<int, Asura_String> &xLHS, const Asura_Pair<int, Asura_String> &xRHS) const;
        };
    };

    void GetValueString(Asura_String &xOut);
    static void EnumerateStringTypePairs(Asura_Enum_Wrapper::TypeEnumerator &xEnumerator);
    static void EnumerateStringValuePairs(const unsigned int uTypeHashID, Asura_Enum_Wrapper::ValueEnumerator &xEnumerator);

private:
    bool Project_GetValueString(Asura_String &xOut);
    static void Project_EnumerateStringTypePairs(Asura_Enum_Wrapper::TypeEnumerator &xEnumerator);
    static bool Project_EnumerateStringValuePairs(const unsigned int uTypeHashID, Asura_Enum_Wrapper::ValueEnumerator &xEnumerator);
};
