#pragma once

class Asura_BitPacker;
class Asura_BitUnpacker;























class Asura_Container_Compression {
public:



    // match: 0x01059F80
    static unsigned int GetMaxNumBitsForUniqueID() { return 34; }
    static void PackUniqueID(const unsigned int, Asura_BitPacker &);
    static unsigned int UnpackUniqueID(Asura_BitUnpacker &);
};
