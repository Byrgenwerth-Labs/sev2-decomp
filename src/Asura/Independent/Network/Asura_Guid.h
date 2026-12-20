#pragma once

#define ASURA_GUID_UNREGISTERED 999

struct Asura_Guid_Wrapper {
    unsigned int m_uGuid;

    Asura_Guid_Wrapper(const unsigned int uGuid);
    Asura_Guid_Wrapper();
    bool IsSet() const;
    void Clear();
    operator unsigned int() const;
};
