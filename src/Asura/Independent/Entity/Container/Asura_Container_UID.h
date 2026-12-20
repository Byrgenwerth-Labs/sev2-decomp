#pragma once

namespace Asura_Container_UID_Helper {
    unsigned int GetParentUniqueID(const unsigned int uUniqueID);
    unsigned int GetChildNumberFromUniqueID(const unsigned int uUniqueID);
    unsigned int GetUniqueIDForChild(const unsigned int uUniqueID, unsigned int uChildIndex);
    unsigned int GetDepthFromUniqueID(const unsigned int uUniqueID);
}

class Asura_Container_UID_Relative {
public:
    Asura_Container_UID_Relative();
    Asura_Container_UID_Relative(const unsigned int uUniqueID);
    Asura_Container_UID_Relative(const Asura_Container_UID_Relative &xOther);
    Asura_Container_UID_Relative &operator=(const Asura_Container_UID_Relative &);

    bool IsInvalid() const;
    bool IsThisNode() const;
    unsigned int GetNextChildIndex() const;
    void MoveToNextNode();

private:
    unsigned int m_uRelativeUID;
};
