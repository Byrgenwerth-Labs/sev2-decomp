#pragma once

namespace Asura_Container_UID_Helper {
    unsigned int GetParentUniqueID(const unsigned int uUniqueID);
    unsigned int GetChildNumberFromUniqueID(const unsigned int uUniqueID);
    unsigned int GetUniqueIDForChild(const unsigned int uUniqueID, unsigned int uChildIndex);
    unsigned int GetDepthFromUniqueID(const unsigned int uUniqueID);
}


















































































// match: 0x00E9ED50
inline unsigned int Asura_Container_UID_Helper::GetParentUniqueID(const unsigned int uUniqueID)
{

    if (uUniqueID == 0xFFFFFFFF) {

        return 0xFFFFFFFF;
    }
    return uUniqueID >> 8;
}


// match: 0x00E9E780
inline unsigned int Asura_Container_UID_Helper::GetChildNumberFromUniqueID(const unsigned int uUniqueID)
{
    return (uUniqueID == 0xFFFFFFFF) ? 0xFFFFFFFF : (uUniqueID & 255) - 1;
}

// match: 0x00EA7A50
inline unsigned int Asura_Container_UID_Helper::GetUniqueIDForChild(const unsigned int uUniqueID, unsigned int uChildIndex)
{
    if ((uUniqueID & 0xFF000000) != 0u || uChildIndex >= 255u) {

        return 0xFFFFFFFF;
    }
    return (uUniqueID << 8) + uChildIndex + 1;
}

// match: 0x00F15640
inline unsigned int Asura_Container_UID_Helper::GetDepthFromUniqueID(const unsigned int uUniqueID)
{
    if (uUniqueID == 0xFFFFFFFF) {

        ASURA_ASSERT(0, "Trying to determine depth of invalid Unique ID");
        return 0u;
    }

    unsigned int uDepth = 0u;
    for (unsigned int uTemp = uUniqueID; uTemp != 0u; uTemp >>= 8) {

        uDepth++;
    }
    return uDepth;
}










class Asura_Container_UID_Relative {
public:
    Asura_Container_UID_Relative();

    // match: 0x00E9EA30
    Asura_Container_UID_Relative(const unsigned int uUniqueID) : m_uRelativeUID(uUniqueID)
    {
        if (m_uRelativeUID != 0u) {

            while ((m_uRelativeUID & 0xFF000000) == 0u) {

                m_uRelativeUID <<= 8;
            }
        }
    }



    // match: 0x00EA9E60
    Asura_Container_UID_Relative(const Asura_Container_UID_Relative &xOther) : m_uRelativeUID(xOther.m_uRelativeUID) { }
    Asura_Container_UID_Relative &operator=(const Asura_Container_UID_Relative &);



    // match: 0x00EA9EB0
    bool IsInvalid() const { return m_uRelativeUID == 0xFFFFFFFF; }

    // match: 0x00E9CBE0
    bool IsThisNode() const { return m_uRelativeUID == 0u; }

    // match: 0x00EA9F00
    unsigned int GetNextChildIndex() const
    {
        const unsigned int uChild = ((m_uRelativeUID & 0xFF000000) >> 24) - 1;
        ASURA_ASSERT(uChild < 0xff && !IsInvalid(), "Invalid container child ID.");
        return uChild;
    }

    // match: 0x00EA9FD0
    void MoveToNextNode()
    {
        ASURA_ASSERT(!IsInvalid(), "Invalid relative container UID");
        m_uRelativeUID <<= 8;
    }

private:
    unsigned int m_uRelativeUID;
};
