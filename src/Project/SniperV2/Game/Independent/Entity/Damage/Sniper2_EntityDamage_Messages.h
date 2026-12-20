#pragma once

class Asura_BitPacker;
class Asura_BitUnpacker;
class Sniper2_EntityDamage;
class Sniper2_EntityDamage_ApplyDirectional;
class Sniper2_EntityDamage_Request;
class Sniper2_EntityDamage_RequestSpatial;
class Sniper2_EntityDamage_RequestVictim;
class Sniper2_EntityDamage_Trail;

// guess: Sniper2_EntityDamage_Messages: out-of-line functions in Sniper2_EntityDamage_Messages.cpp (10)
// pdbx: 0x15B6F, 1 bytes
class Sniper2_EntityDamage_Messages {
public:
    static void Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage &xData);
    static void Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage_ApplyDirectional &xData);
    static void Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage_Request &xData);
    static void Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage_RequestSpatial &xData);
    static void Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage_RequestVictim &xData);
    static void Pack(Asura_BitPacker &, const Sniper2_EntityDamage_Trail &);
    static void Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage &xData);
    static void Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage_ApplyDirectional &xData);
    static void Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage_Request &xData);
    static void Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage_RequestSpatial &xData);
    static void Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage_RequestVictim &xData);
    static void Unpack(Asura_BitUnpacker &, Sniper2_EntityDamage_Trail &);
};
