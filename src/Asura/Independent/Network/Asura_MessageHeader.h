#pragma once

class Asura_BitPacker;
class Asura_BitUnpacker;
class Asura_Message;
class Asura_MessageHeader;

class Asura_MessagePacking {
public:
    static unsigned int PackMessageToBuffer(unsigned char *, unsigned int, const Asura_Message &);
    static const void *UnpackBufferToMessageHeader(const void *, bool, Asura_MessageHeader &, unsigned int &);
    static unsigned int GetBytesRequiredForMessage(unsigned int, unsigned int, unsigned int, float, unsigned int);
    static unsigned int GetBytesRequiredForMessage(const Asura_MessageHeader &);
    static void PackMsgID(unsigned short, Asura_BitPacker *);
    static unsigned short UnpackMsgID(Asura_BitUnpacker *);
    static unsigned int GetBitsRequiredForMsgID(unsigned short);
    static void PackEntityClassification(unsigned short, Asura_BitPacker *);
    static unsigned short UnpackEntityClassification(Asura_BitUnpacker *);
    static unsigned int GetBitsRequiredForEntityClassification(unsigned short);
    static void PackGuid(unsigned int, Asura_BitPacker *);
    static unsigned int UnpackGuid(Asura_BitUnpacker *);
    static unsigned int GetBitsRequiredForGuid(unsigned int);
private:
    static unsigned int GetGuidRange(unsigned int);
};
