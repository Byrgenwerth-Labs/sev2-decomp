#pragma once

class Asura_BitPacker;
class Asura_BitUnpacker;

class Asura_Container_Compression {
public:
    static unsigned int GetMaxNumBitsForUniqueID();
    static void PackUniqueID(const unsigned int, Asura_BitPacker &);
    static unsigned int UnpackUniqueID(Asura_BitUnpacker &);
};
