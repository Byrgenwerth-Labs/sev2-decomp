#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;

class Sniper2_Message_DismountPassengers : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    enum Flags {
        FLAG_DISMOUNT_ALL_PASSSENGERS = 0,
        FLAG_DISMOUNT_PASSENGER_01 = 1,
        FLAG_DISMOUNT_PASSENGER_02 = 2,
        FLAG_DISMOUNT_PASSENGER_03 = 3,
        FLAG_DISMOUNT_PASSENGER_04 = 4,
        FLAG_DISMOUNT_PASSENGER_05 = 5,
        FLAG_DISMOUNT_PASSENGER_06 = 6,
        FLAG_DISMOUNT_PASSENGER_07 = 7,
        FLAG_DISMOUNT_PASSENGER_08 = 8,
        FLAG_END_ENUM = 9
    };

    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }

    bool GetDismountAllPassengers() const;
    bool GetDismountPassengers01() const;
    bool GetDismountPassengers02() const;
    bool GetDismountPassengers03() const;
    bool GetDismountPassengers04() const;
    bool GetDismountPassengers05() const;
    bool GetDismountPassengers06() const;
    bool GetDismountPassengers07() const;
    bool GetDismountPassengers08() const;
    bool GetDismountPassengerX(unsigned int uPassengerNum) const;

private:
    int m_iBitFlags;

    enum {
        CURRENT_VERSION = 0
    };
};



// match: 0x015DD780
inline bool Sniper2_Message_DismountPassengers::GetDismountAllPassengers() const { return (m_iBitFlags & 1) ? true : false; }







// match: 0x015DD7D0
inline bool Sniper2_Message_DismountPassengers::GetDismountPassengerX(unsigned int uPassengerNum) const { return (m_iBitFlags & (1 << uPassengerNum)) ? true : false; }
