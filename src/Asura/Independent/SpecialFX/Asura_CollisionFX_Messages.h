#pragma once

#include "SpecialFX/Asura_CFX_Effect.h"
#include "Network/Asura_Guid.h"
































class Asura_Message_CFX_ClientUpdate_Entry {
public:
    // match: 0x011D6EF0
    Asura_Message_CFX_ClientUpdate_Entry() { Reset(); }
    // match: 0x011D6F60
    void Reset()
    {
        m_uGuid1 = ASURA_GUID_UNREGISTERED;
        m_uGuid2 = 0;
        m_iType = 0;
        m_uStateFlags = 0;

        m_uSEHash = 0;
        m_fVolumeScale = 1.0f;

        m_uPFXHash = 0;
        m_uPFXFlags = 0;

        m_xPosition.Zero();
        m_xNormal = Asura_Vector_3(0.0f, -1.0f, 0.0f);
    }
    // match: 0x011D7AE0
    bool GetCreatedSE() const { return (m_uStateFlags & 0x04000000) != 0; }
    // match: 0x011D7B30
    bool GetCreatedPFX() const { return (m_uStateFlags & 0x08000000) != 0; }
    // match: 0x011D7B80
    bool GetUpdatedPosition() const { return (m_uStateFlags & 0x10000000) != 0; }
    // match: 0x011D7BD0
    bool GetUpdatedNormal() const { return (m_uStateFlags & 0x20000000) != 0; }
    // match: 0x011D7C20
    bool GetUpdatedVolume() const { return (m_uStateFlags & 0x40000000) != 0; }

    void Pack(Asura_BitPacker &) const;
    void Unpack(Asura_BitUnpacker &);
    /* 0x0000 */ unsigned int m_uGuid1;
    /* 0x0004 */ unsigned int m_uGuid2;
    /* 0x0008 */ int m_iType;
    /* 0x000C */ unsigned int m_uStateFlags;
    /* 0x0010 */ unsigned int m_uSEHash;
    /* 0x0014 */ float m_fVolumeScale;
    /* 0x0018 */ unsigned int m_uPFXHash;
    /* 0x001C */ unsigned int m_uPFXFlags;
    /* 0x0020 */ Asura_Vector_3 m_xPosition;
    /* 0x002C */ Asura_Vector_3 m_xNormal;
};














class Asura_Message_CFX_ClientUpdate {
public:
    // match: 0x011D6E80
    Asura_Message_CFX_ClientUpdate() : m_uNumEntries(0) {}

    void Pack(Asura_BitPacker &) const;
    void Unpack(Asura_BitUnpacker &);

    unsigned int m_uNumEntries;
    Asura_Message_CFX_ClientUpdate_Entry m_axEntry[32];
};












class Asura_Message_CFX_ClientCreateDecal {
public:
    Asura_Message_CFX_ClientCreateDecal(const Asura_CFX_Decal_Handle &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 *);
    Asura_Message_CFX_ClientCreateDecal();
    void Reset();
    void Pack(Asura_BitPacker &) const;
    void Unpack(Asura_BitUnpacker &);



    // match: 0x011D84A0
    const Asura_CFX_Decal_Handle &GetHandle() const { return m_xHandle; }
    // match: 0x011D84E0
    void GetPosition(Asura_Vector_3 &xPosition) const { xPosition = m_xPosition; }
    // match: 0x011D8540
    void GetNormal(Asura_Vector_3 &xNormal) const { xNormal = m_xNormal; }
    bool GetTopDirection(Asura_Vector_3 &) const;
private:
    Asura_CFX_Decal_Handle m_xHandle;
    Asura_Vector_3 m_xPosition;
    Asura_Vector_3 m_xNormal;
    bool m_bAlignWithVelocity;
    Asura_Vector_3 m_xTopDirection;
};
