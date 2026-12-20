#include "UnitTest/Asura_SpeedTest.h"
#include "Core/Memory/Asura_Mem.h"

// data: 0x01BF22E0
static char g_acMemcpyOutput[1048640];
// data: 0x01CF2320
static char g_acMemcpyInput[1048640];

class speedTestInitialiserMemcpy {
public:
    speedTestInitialiserMemcpy();
};
// data: 0x01DF2360
speedTestInitialiserMemcpy speedTestInitialiserMemcpyInstance;

// match: 0x01225200
speedTestInitialiserMemcpy::speedTestInitialiserMemcpy()
{
}

static void MemcpyAligned1_Size0SpeedTestMarker();
// vtable: 0x019A4094
class MemcpyAligned1_Size0SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01225240
    MemcpyAligned1_Size0SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size0") {}
    // match: 0x012252D0
    virtual void Run() { MemcpyAligned1_Size0SpeedTestMarker(); }
    // match: 0x01225320
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size0SpeedTestMarker; }
};
// data: 0x01DF2364
MemcpyAligned1_Size0SpeedTest MemcpyAligned1_Size0SpeedTestInstance;
// match: 0x01225420
static void MemcpyAligned1_Size0SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 0u);
    }
}

static void MemcpyAligned1_Size1SpeedTestMarker();
// vtable: 0x019A40C4
class MemcpyAligned1_Size1SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x012254A0
    MemcpyAligned1_Size1SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size1") {}
    // match: 0x01225530
    virtual void Run() { MemcpyAligned1_Size1SpeedTestMarker(); }
    // match: 0x01225580
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size1SpeedTestMarker; }
};
// data: 0x01DF2378
MemcpyAligned1_Size1SpeedTest MemcpyAligned1_Size1SpeedTestInstance;
// match: 0x01225680
static void MemcpyAligned1_Size1SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 1u);
    }
}

static void MemcpyAligned1_Size2SpeedTestMarker();
// vtable: 0x019A40F4
class MemcpyAligned1_Size2SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01225700
    MemcpyAligned1_Size2SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size2") {}
    // match: 0x01225790
    virtual void Run() { MemcpyAligned1_Size2SpeedTestMarker(); }
    // match: 0x012257E0
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size2SpeedTestMarker; }
};
// data: 0x01DF238C
MemcpyAligned1_Size2SpeedTest MemcpyAligned1_Size2SpeedTestInstance;
// match: 0x012258E0
static void MemcpyAligned1_Size2SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 2u);
    }
}

static void MemcpyAligned1_Size4SpeedTestMarker();
// vtable: 0x019A4124
class MemcpyAligned1_Size4SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01225960
    MemcpyAligned1_Size4SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size4") {}
    // match: 0x012259F0
    virtual void Run() { MemcpyAligned1_Size4SpeedTestMarker(); }
    // match: 0x01225A40
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size4SpeedTestMarker; }
};
// data: 0x01DF23A0
MemcpyAligned1_Size4SpeedTest MemcpyAligned1_Size4SpeedTestInstance;
// match: 0x01225B40
static void MemcpyAligned1_Size4SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 4u);
    }
}

static void MemcpyAligned1_Size1024SpeedTestMarker();
// vtable: 0x019A4154
class MemcpyAligned1_Size1024SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01225BC0
    MemcpyAligned1_Size1024SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size1024") {}
    // match: 0x01225C50
    virtual void Run() { MemcpyAligned1_Size1024SpeedTestMarker(); }
    // match: 0x01225CA0
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size1024SpeedTestMarker; }
};
// data: 0x01DF23B4
MemcpyAligned1_Size1024SpeedTest MemcpyAligned1_Size1024SpeedTestInstance;
// match: 0x01225DA0
static void MemcpyAligned1_Size1024SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 1024u);
    }
}

static void MemcpyAligned1_Size2048SpeedTestMarker();
// vtable: 0x019A4188
class MemcpyAligned1_Size2048SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01225E20
    MemcpyAligned1_Size2048SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size2048") {}
    // match: 0x01225EB0
    virtual void Run() { MemcpyAligned1_Size2048SpeedTestMarker(); }
    // match: 0x01225F00
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size2048SpeedTestMarker; }
};
// data: 0x01DF23C8
MemcpyAligned1_Size2048SpeedTest MemcpyAligned1_Size2048SpeedTestInstance;
// match: 0x01226000
static void MemcpyAligned1_Size2048SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 2048u);
    }
}

static void MemcpyAligned1_Size4096SpeedTestMarker();
// vtable: 0x019A41BC
class MemcpyAligned1_Size4096SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01226080
    MemcpyAligned1_Size4096SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size4096") {}
    // match: 0x01226110
    virtual void Run() { MemcpyAligned1_Size4096SpeedTestMarker(); }
    // match: 0x01226160
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size4096SpeedTestMarker; }
};
// data: 0x01DF23DC
MemcpyAligned1_Size4096SpeedTest MemcpyAligned1_Size4096SpeedTestInstance;
// match: 0x01226260
static void MemcpyAligned1_Size4096SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 4096u);
    }
}

static void MemcpyAligned1_Size8192SpeedTestMarker();
// vtable: 0x019A41F0
class MemcpyAligned1_Size8192SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x012262E0
    MemcpyAligned1_Size8192SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size8192") {}
    // match: 0x01226370
    virtual void Run() { MemcpyAligned1_Size8192SpeedTestMarker(); }
    // match: 0x012263C0
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size8192SpeedTestMarker; }
};
// data: 0x01DF23F0
MemcpyAligned1_Size8192SpeedTest MemcpyAligned1_Size8192SpeedTestInstance;
// match: 0x012264C0
static void MemcpyAligned1_Size8192SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 8192u);
    }
}

static void MemcpyAligned1_Size16384SpeedTestMarker();
// vtable: 0x019A4224
class MemcpyAligned1_Size16384SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01226540
    MemcpyAligned1_Size16384SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size16384") {}
    // match: 0x012265D0
    virtual void Run() { MemcpyAligned1_Size16384SpeedTestMarker(); }
    // match: 0x01226620
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size16384SpeedTestMarker; }
};
// data: 0x01DF2404
MemcpyAligned1_Size16384SpeedTest MemcpyAligned1_Size16384SpeedTestInstance;
// match: 0x01226720
static void MemcpyAligned1_Size16384SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 16384u);
    }
}

static void MemcpyAligned1_Size32768SpeedTestMarker();
// vtable: 0x019A4258
class MemcpyAligned1_Size32768SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x012267A0
    MemcpyAligned1_Size32768SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size32768") {}
    // match: 0x01226830
    virtual void Run() { MemcpyAligned1_Size32768SpeedTestMarker(); }
    // match: 0x01226880
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size32768SpeedTestMarker; }
};
// data: 0x01DF2418
MemcpyAligned1_Size32768SpeedTest MemcpyAligned1_Size32768SpeedTestInstance;
// match: 0x01226980
static void MemcpyAligned1_Size32768SpeedTestMarker()
{
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 32768u);
    }
}

static void MemcpyAligned1_Size1048576SpeedTestMarker();
// vtable: 0x019A428C
class MemcpyAligned1_Size1048576SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01226A00
    MemcpyAligned1_Size1048576SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned1_Size1048576") {}
    // match: 0x01226A90
    virtual void Run() { MemcpyAligned1_Size1048576SpeedTestMarker(); }
    // match: 0x01226AE0
    virtual const void *GetMarker() const { return &MemcpyAligned1_Size1048576SpeedTestMarker; }
};
// data: 0x01DF242C
MemcpyAligned1_Size1048576SpeedTest MemcpyAligned1_Size1048576SpeedTestInstance;
// match: 0x01226BE0
static void MemcpyAligned1_Size1048576SpeedTestMarker()
{
    for (unsigned int u = 0; u < 100u; ++u) {
        Asura_Mem::Copy(g_acMemcpyOutput, g_acMemcpyInput, 1048576u);
    }
}

static void MemcpyAligned2_Size0SpeedTestMarker();
// vtable: 0x019A42C4
class MemcpyAligned2_Size0SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01226C60
    MemcpyAligned2_Size0SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size0") {}
    // match: 0x01226CF0
    virtual void Run() { MemcpyAligned2_Size0SpeedTestMarker(); }
    // match: 0x01226D40
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size0SpeedTestMarker; }
};
// data: 0x01DF2440
MemcpyAligned2_Size0SpeedTest MemcpyAligned2_Size0SpeedTestInstance;
// match: 0x01226E40
static void MemcpyAligned2_Size0SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 0u);
    }
}

static void MemcpyAligned2_Size1SpeedTestMarker();
// vtable: 0x019A42F4
class MemcpyAligned2_Size1SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01226EF0
    MemcpyAligned2_Size1SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size1") {}
    // match: 0x01226F80
    virtual void Run() { MemcpyAligned2_Size1SpeedTestMarker(); }
    // match: 0x01226FD0
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size1SpeedTestMarker; }
};
// data: 0x01DF2454
MemcpyAligned2_Size1SpeedTest MemcpyAligned2_Size1SpeedTestInstance;
// match: 0x012270D0
static void MemcpyAligned2_Size1SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 1u);
    }
}

static void MemcpyAligned2_Size2SpeedTestMarker();
// vtable: 0x019A4324
class MemcpyAligned2_Size2SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01227180
    MemcpyAligned2_Size2SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size2") {}
    // match: 0x01227210
    virtual void Run() { MemcpyAligned2_Size2SpeedTestMarker(); }
    // match: 0x01227260
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size2SpeedTestMarker; }
};
// data: 0x01DF2468
MemcpyAligned2_Size2SpeedTest MemcpyAligned2_Size2SpeedTestInstance;
// match: 0x01227360
static void MemcpyAligned2_Size2SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 2u);
    }
}

static void MemcpyAligned2_Size4SpeedTestMarker();
// vtable: 0x019A4354
class MemcpyAligned2_Size4SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01227410
    MemcpyAligned2_Size4SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size4") {}
    // match: 0x012274A0
    virtual void Run() { MemcpyAligned2_Size4SpeedTestMarker(); }
    // match: 0x012274F0
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size4SpeedTestMarker; }
};
// data: 0x01DF247C
MemcpyAligned2_Size4SpeedTest MemcpyAligned2_Size4SpeedTestInstance;
// match: 0x012275F0
static void MemcpyAligned2_Size4SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 4u);
    }
}

static void MemcpyAligned2_Size1024SpeedTestMarker();
// vtable: 0x019A4384
class MemcpyAligned2_Size1024SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x012276A0
    MemcpyAligned2_Size1024SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size1024") {}
    // match: 0x01227730
    virtual void Run() { MemcpyAligned2_Size1024SpeedTestMarker(); }
    // match: 0x01227780
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size1024SpeedTestMarker; }
};
// data: 0x01DF2490
MemcpyAligned2_Size1024SpeedTest MemcpyAligned2_Size1024SpeedTestInstance;
// match: 0x01227880
static void MemcpyAligned2_Size1024SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 1024u);
    }
}

static void MemcpyAligned2_Size2048SpeedTestMarker();
// vtable: 0x019A43B8
class MemcpyAligned2_Size2048SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01227930
    MemcpyAligned2_Size2048SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size2048") {}
    // match: 0x012279C0
    virtual void Run() { MemcpyAligned2_Size2048SpeedTestMarker(); }
    // match: 0x01227A10
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size2048SpeedTestMarker; }
};
// data: 0x01DF24A4
MemcpyAligned2_Size2048SpeedTest MemcpyAligned2_Size2048SpeedTestInstance;
// match: 0x01227B10
static void MemcpyAligned2_Size2048SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 2048u);
    }
}

static void MemcpyAligned2_Size4096SpeedTestMarker();
// vtable: 0x019A43EC
class MemcpyAligned2_Size4096SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01227BC0
    MemcpyAligned2_Size4096SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size4096") {}
    // match: 0x01227C50
    virtual void Run() { MemcpyAligned2_Size4096SpeedTestMarker(); }
    // match: 0x01227CA0
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size4096SpeedTestMarker; }
};
// data: 0x01DF24B8
MemcpyAligned2_Size4096SpeedTest MemcpyAligned2_Size4096SpeedTestInstance;
// match: 0x01227DA0
static void MemcpyAligned2_Size4096SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 4096u);
    }
}

static void MemcpyAligned2_Size8192SpeedTestMarker();
// vtable: 0x019A4420
class MemcpyAligned2_Size8192SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01227E50
    MemcpyAligned2_Size8192SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size8192") {}
    // match: 0x01227EE0
    virtual void Run() { MemcpyAligned2_Size8192SpeedTestMarker(); }
    // match: 0x01227F30
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size8192SpeedTestMarker; }
};
// data: 0x01DF24CC
MemcpyAligned2_Size8192SpeedTest MemcpyAligned2_Size8192SpeedTestInstance;
// match: 0x01228030
static void MemcpyAligned2_Size8192SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 8192u);
    }
}

static void MemcpyAligned2_Size16384SpeedTestMarker();
// vtable: 0x019A4454
class MemcpyAligned2_Size16384SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x012280E0
    MemcpyAligned2_Size16384SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size16384") {}
    // match: 0x01228170
    virtual void Run() { MemcpyAligned2_Size16384SpeedTestMarker(); }
    // match: 0x012281C0
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size16384SpeedTestMarker; }
};
// data: 0x01DF24E0
MemcpyAligned2_Size16384SpeedTest MemcpyAligned2_Size16384SpeedTestInstance;
// match: 0x012282C0
static void MemcpyAligned2_Size16384SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 16384u);
    }
}

static void MemcpyAligned2_Size32768SpeedTestMarker();
// vtable: 0x019A4488
class MemcpyAligned2_Size32768SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01228370
    MemcpyAligned2_Size32768SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size32768") {}
    // match: 0x01228400
    virtual void Run() { MemcpyAligned2_Size32768SpeedTestMarker(); }
    // match: 0x01228450
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size32768SpeedTestMarker; }
};
// data: 0x01DF24F4
MemcpyAligned2_Size32768SpeedTest MemcpyAligned2_Size32768SpeedTestInstance;
// match: 0x01228550
static void MemcpyAligned2_Size32768SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 32768u);
    }
}

static void MemcpyAligned2_Size1048576SpeedTestMarker();
// vtable: 0x019A44BC
class MemcpyAligned2_Size1048576SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01228600
    MemcpyAligned2_Size1048576SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned2_Size1048576") {}
    // match: 0x01228690
    virtual void Run() { MemcpyAligned2_Size1048576SpeedTestMarker(); }
    // match: 0x012286E0
    virtual const void *GetMarker() const { return &MemcpyAligned2_Size1048576SpeedTestMarker; }
};
// data: 0x01DF2508
MemcpyAligned2_Size1048576SpeedTest MemcpyAligned2_Size1048576SpeedTestInstance;
// match: 0x012287E0
static void MemcpyAligned2_Size1048576SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Input = g_acMemcpyInput + (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 1);
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned2Output = g_acMemcpyOutput + (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 1);
    for (unsigned int u = 0; u < 100u; ++u) {
        Asura_Mem::Copy(pcAligned2Output, pcAligned2Input, 1048576u);
    }
}

static void MemcpyAligned4_Size0SpeedTestMarker();
// vtable: 0x019A44F4
class MemcpyAligned4_Size0SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01228890
    MemcpyAligned4_Size0SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size0") {}
    // match: 0x01228920
    virtual void Run() { MemcpyAligned4_Size0SpeedTestMarker(); }
    // match: 0x01228970
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size0SpeedTestMarker; }
};
// data: 0x01DF251C
MemcpyAligned4_Size0SpeedTest MemcpyAligned4_Size0SpeedTestInstance;
// match: 0x01228A70
static void MemcpyAligned4_Size0SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 0u);
    }
}

static void MemcpyAligned4_Size1SpeedTestMarker();
// vtable: 0x019A4524
class MemcpyAligned4_Size1SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01228B30
    MemcpyAligned4_Size1SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size1") {}
    // match: 0x01228BC0
    virtual void Run() { MemcpyAligned4_Size1SpeedTestMarker(); }
    // match: 0x01228C10
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size1SpeedTestMarker; }
};
// data: 0x01DF2530
MemcpyAligned4_Size1SpeedTest MemcpyAligned4_Size1SpeedTestInstance;
// match: 0x01228D10
static void MemcpyAligned4_Size1SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 1u);
    }
}

static void MemcpyAligned4_Size2SpeedTestMarker();
// vtable: 0x019A4554
class MemcpyAligned4_Size2SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01228DD0
    MemcpyAligned4_Size2SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size2") {}
    // match: 0x01228E60
    virtual void Run() { MemcpyAligned4_Size2SpeedTestMarker(); }
    // match: 0x01228EB0
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size2SpeedTestMarker; }
};
// data: 0x01DF2544
MemcpyAligned4_Size2SpeedTest MemcpyAligned4_Size2SpeedTestInstance;
// match: 0x01228FB0
static void MemcpyAligned4_Size2SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 2u);
    }
}

static void MemcpyAligned4_Size4SpeedTestMarker();
// vtable: 0x019A4584
class MemcpyAligned4_Size4SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01229070
    MemcpyAligned4_Size4SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size4") {}
    // match: 0x01229100
    virtual void Run() { MemcpyAligned4_Size4SpeedTestMarker(); }
    // match: 0x01229150
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size4SpeedTestMarker; }
};
// data: 0x01DF2558
MemcpyAligned4_Size4SpeedTest MemcpyAligned4_Size4SpeedTestInstance;
// match: 0x01229250
static void MemcpyAligned4_Size4SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 4u);
    }
}

static void MemcpyAligned4_Size1024SpeedTestMarker();
// vtable: 0x019A45B4
class MemcpyAligned4_Size1024SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01229310
    MemcpyAligned4_Size1024SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size1024") {}
    // match: 0x012293A0
    virtual void Run() { MemcpyAligned4_Size1024SpeedTestMarker(); }
    // match: 0x012293F0
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size1024SpeedTestMarker; }
};
// data: 0x01DF256C
MemcpyAligned4_Size1024SpeedTest MemcpyAligned4_Size1024SpeedTestInstance;
// match: 0x012294F0
static void MemcpyAligned4_Size1024SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 1024u);
    }
}

static void MemcpyAligned4_Size2048SpeedTestMarker();
// vtable: 0x019A45E8
class MemcpyAligned4_Size2048SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x012295B0
    MemcpyAligned4_Size2048SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size2048") {}
    // match: 0x01229640
    virtual void Run() { MemcpyAligned4_Size2048SpeedTestMarker(); }
    // match: 0x01229690
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size2048SpeedTestMarker; }
};
// data: 0x01DF2580
MemcpyAligned4_Size2048SpeedTest MemcpyAligned4_Size2048SpeedTestInstance;
// match: 0x01229790
static void MemcpyAligned4_Size2048SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 2048u);
    }
}

static void MemcpyAligned4_Size4096SpeedTestMarker();
// vtable: 0x019A461C
class MemcpyAligned4_Size4096SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01229850
    MemcpyAligned4_Size4096SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size4096") {}
    // match: 0x012298E0
    virtual void Run() { MemcpyAligned4_Size4096SpeedTestMarker(); }
    // match: 0x01229930
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size4096SpeedTestMarker; }
};
// data: 0x01DF2594
MemcpyAligned4_Size4096SpeedTest MemcpyAligned4_Size4096SpeedTestInstance;
// match: 0x01229A30
static void MemcpyAligned4_Size4096SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 4096u);
    }
}

static void MemcpyAligned4_Size8192SpeedTestMarker();
// vtable: 0x019A4650
class MemcpyAligned4_Size8192SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01229AF0
    MemcpyAligned4_Size8192SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size8192") {}
    // match: 0x01229B80
    virtual void Run() { MemcpyAligned4_Size8192SpeedTestMarker(); }
    // match: 0x01229BD0
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size8192SpeedTestMarker; }
};
// data: 0x01DF25A8
MemcpyAligned4_Size8192SpeedTest MemcpyAligned4_Size8192SpeedTestInstance;
// match: 0x01229CD0
static void MemcpyAligned4_Size8192SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 8192u);
    }
}

static void MemcpyAligned4_Size16384SpeedTestMarker();
// vtable: 0x019A4684
class MemcpyAligned4_Size16384SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01229D90
    MemcpyAligned4_Size16384SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size16384") {}
    // match: 0x01229E20
    virtual void Run() { MemcpyAligned4_Size16384SpeedTestMarker(); }
    // match: 0x01229E70
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size16384SpeedTestMarker; }
};
// data: 0x01DF25BC
MemcpyAligned4_Size16384SpeedTest MemcpyAligned4_Size16384SpeedTestInstance;
// match: 0x01229F70
static void MemcpyAligned4_Size16384SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 16384u);
    }
}

static void MemcpyAligned4_Size32768SpeedTestMarker();
// vtable: 0x019A46B8
class MemcpyAligned4_Size32768SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122A030
    MemcpyAligned4_Size32768SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size32768") {}
    // match: 0x0122A0C0
    virtual void Run() { MemcpyAligned4_Size32768SpeedTestMarker(); }
    // match: 0x0122A110
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size32768SpeedTestMarker; }
};
// data: 0x01DF25D0
MemcpyAligned4_Size32768SpeedTest MemcpyAligned4_Size32768SpeedTestInstance;
// match: 0x0122A210
static void MemcpyAligned4_Size32768SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 32768u);
    }
}

static void MemcpyAligned4_Size1048576SpeedTestMarker();
// vtable: 0x019A46EC
class MemcpyAligned4_Size1048576SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122A2D0
    MemcpyAligned4_Size1048576SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned4_Size1048576") {}
    // match: 0x0122A360
    virtual void Run() { MemcpyAligned4_Size1048576SpeedTestMarker(); }
    // match: 0x0122A3B0
    virtual const void *GetMarker() const { return &MemcpyAligned4_Size1048576SpeedTestMarker; }
};
// data: 0x01DF25E4
MemcpyAligned4_Size1048576SpeedTest MemcpyAligned4_Size1048576SpeedTestInstance;
// match: 0x0122A4B0
static void MemcpyAligned4_Size1048576SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Input = g_acMemcpyInput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 3));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned4Output = g_acMemcpyOutput + (4 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 3));
    for (unsigned int u = 0; u < 100u; ++u) {
        Asura_Mem::Copy(pcAligned4Output, pcAligned4Input, 1048576u);
    }
}

static void MemcpyAligned8_Size0SpeedTestMarker();
// vtable: 0x019A4724
class MemcpyAligned8_Size0SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122A570
    MemcpyAligned8_Size0SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size0") {}
    // match: 0x0122A600
    virtual void Run() { MemcpyAligned8_Size0SpeedTestMarker(); }
    // match: 0x0122A650
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size0SpeedTestMarker; }
};
// data: 0x01DF25F8
MemcpyAligned8_Size0SpeedTest MemcpyAligned8_Size0SpeedTestInstance;
// match: 0x0122A750
static void MemcpyAligned8_Size0SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 0u);
    }
}

static void MemcpyAligned8_Size1SpeedTestMarker();
// vtable: 0x019A4754
class MemcpyAligned8_Size1SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122A810
    MemcpyAligned8_Size1SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size1") {}
    // match: 0x0122A8A0
    virtual void Run() { MemcpyAligned8_Size1SpeedTestMarker(); }
    // match: 0x0122A8F0
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size1SpeedTestMarker; }
};
// data: 0x01DF260C
MemcpyAligned8_Size1SpeedTest MemcpyAligned8_Size1SpeedTestInstance;
// match: 0x0122A9F0
static void MemcpyAligned8_Size1SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 1u);
    }
}

static void MemcpyAligned8_Size2SpeedTestMarker();
// vtable: 0x019A4784
class MemcpyAligned8_Size2SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122AAB0
    MemcpyAligned8_Size2SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size2") {}
    // match: 0x0122AB40
    virtual void Run() { MemcpyAligned8_Size2SpeedTestMarker(); }
    // match: 0x0122AB90
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size2SpeedTestMarker; }
};
// data: 0x01DF2620
MemcpyAligned8_Size2SpeedTest MemcpyAligned8_Size2SpeedTestInstance;
// match: 0x0122AC90
static void MemcpyAligned8_Size2SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 2u);
    }
}

static void MemcpyAligned8_Size4SpeedTestMarker();
// vtable: 0x019A47B4
class MemcpyAligned8_Size4SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122AD50
    MemcpyAligned8_Size4SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size4") {}
    // match: 0x0122ADE0
    virtual void Run() { MemcpyAligned8_Size4SpeedTestMarker(); }
    // match: 0x0122AE30
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size4SpeedTestMarker; }
};
// data: 0x01DF2634
MemcpyAligned8_Size4SpeedTest MemcpyAligned8_Size4SpeedTestInstance;
// match: 0x0122AF30
static void MemcpyAligned8_Size4SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 4u);
    }
}

static void MemcpyAligned8_Size1024SpeedTestMarker();
// vtable: 0x019A47E4
class MemcpyAligned8_Size1024SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122AFF0
    MemcpyAligned8_Size1024SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size1024") {}
    // match: 0x0122B080
    virtual void Run() { MemcpyAligned8_Size1024SpeedTestMarker(); }
    // match: 0x0122B0D0
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size1024SpeedTestMarker; }
};
// data: 0x01DF2648
MemcpyAligned8_Size1024SpeedTest MemcpyAligned8_Size1024SpeedTestInstance;
// match: 0x0122B1D0
static void MemcpyAligned8_Size1024SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 1024u);
    }
}

static void MemcpyAligned8_Size2048SpeedTestMarker();
// vtable: 0x019A4818
class MemcpyAligned8_Size2048SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122B290
    MemcpyAligned8_Size2048SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size2048") {}
    // match: 0x0122B320
    virtual void Run() { MemcpyAligned8_Size2048SpeedTestMarker(); }
    // match: 0x0122B370
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size2048SpeedTestMarker; }
};
// data: 0x01DF265C
MemcpyAligned8_Size2048SpeedTest MemcpyAligned8_Size2048SpeedTestInstance;
// match: 0x0122B470
static void MemcpyAligned8_Size2048SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 2048u);
    }
}

static void MemcpyAligned8_Size4096SpeedTestMarker();
// vtable: 0x019A484C
class MemcpyAligned8_Size4096SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122B530
    MemcpyAligned8_Size4096SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size4096") {}
    // match: 0x0122B5C0
    virtual void Run() { MemcpyAligned8_Size4096SpeedTestMarker(); }
    // match: 0x0122B610
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size4096SpeedTestMarker; }
};
// data: 0x01DF2670
MemcpyAligned8_Size4096SpeedTest MemcpyAligned8_Size4096SpeedTestInstance;
// match: 0x0122B710
static void MemcpyAligned8_Size4096SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 4096u);
    }
}

static void MemcpyAligned8_Size8192SpeedTestMarker();
// vtable: 0x019A4880
class MemcpyAligned8_Size8192SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122B7D0
    MemcpyAligned8_Size8192SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size8192") {}
    // match: 0x0122B860
    virtual void Run() { MemcpyAligned8_Size8192SpeedTestMarker(); }
    // match: 0x0122B8B0
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size8192SpeedTestMarker; }
};
// data: 0x01DF2684
MemcpyAligned8_Size8192SpeedTest MemcpyAligned8_Size8192SpeedTestInstance;
// match: 0x0122B9B0
static void MemcpyAligned8_Size8192SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 8192u);
    }
}

static void MemcpyAligned8_Size16384SpeedTestMarker();
// vtable: 0x019A48B4
class MemcpyAligned8_Size16384SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122BA70
    MemcpyAligned8_Size16384SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size16384") {}
    // match: 0x0122BB00
    virtual void Run() { MemcpyAligned8_Size16384SpeedTestMarker(); }
    // match: 0x0122BB50
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size16384SpeedTestMarker; }
};
// data: 0x01DF2698
MemcpyAligned8_Size16384SpeedTest MemcpyAligned8_Size16384SpeedTestInstance;
// match: 0x0122BC50
static void MemcpyAligned8_Size16384SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 16384u);
    }
}

static void MemcpyAligned8_Size32768SpeedTestMarker();
// vtable: 0x019A48E8
class MemcpyAligned8_Size32768SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122BD10
    MemcpyAligned8_Size32768SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size32768") {}
    // match: 0x0122BDA0
    virtual void Run() { MemcpyAligned8_Size32768SpeedTestMarker(); }
    // match: 0x0122BDF0
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size32768SpeedTestMarker; }
};
// data: 0x01DF26AC
MemcpyAligned8_Size32768SpeedTest MemcpyAligned8_Size32768SpeedTestInstance;
// match: 0x0122BEF0
static void MemcpyAligned8_Size32768SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 32768u);
    }
}

static void MemcpyAligned8_Size1048576SpeedTestMarker();
// vtable: 0x019A491C
class MemcpyAligned8_Size1048576SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122BFB0
    MemcpyAligned8_Size1048576SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned8_Size1048576") {}
    // match: 0x0122C040
    virtual void Run() { MemcpyAligned8_Size1048576SpeedTestMarker(); }
    // match: 0x0122C090
    virtual const void *GetMarker() const { return &MemcpyAligned8_Size1048576SpeedTestMarker; }
};
// data: 0x01DF26C0
MemcpyAligned8_Size1048576SpeedTest MemcpyAligned8_Size1048576SpeedTestInstance;
// match: 0x0122C190
static void MemcpyAligned8_Size1048576SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Input = g_acMemcpyInput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 7));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned8Output = g_acMemcpyOutput + (8 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 7));
    for (unsigned int u = 0; u < 100u; ++u) {
        Asura_Mem::Copy(pcAligned8Output, pcAligned8Input, 1048576u);
    }
}

static void MemcpyAligned16_Size0SpeedTestMarker();
// vtable: 0x019A4954
class MemcpyAligned16_Size0SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122C250
    MemcpyAligned16_Size0SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size0") {}
    // match: 0x0122C2E0
    virtual void Run() { MemcpyAligned16_Size0SpeedTestMarker(); }
    // match: 0x0122C330
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size0SpeedTestMarker; }
};
// data: 0x01DF26D4
MemcpyAligned16_Size0SpeedTest MemcpyAligned16_Size0SpeedTestInstance;
// match: 0x0122C430
static void MemcpyAligned16_Size0SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 0u);
    }
}

static void MemcpyAligned16_Size1SpeedTestMarker();
// vtable: 0x019A4984
class MemcpyAligned16_Size1SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122C4F0
    MemcpyAligned16_Size1SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size1") {}
    // match: 0x0122C580
    virtual void Run() { MemcpyAligned16_Size1SpeedTestMarker(); }
    // match: 0x0122C5D0
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size1SpeedTestMarker; }
};
// data: 0x01DF26E8
MemcpyAligned16_Size1SpeedTest MemcpyAligned16_Size1SpeedTestInstance;
// match: 0x0122C6D0
static void MemcpyAligned16_Size1SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 1u);
    }
}

static void MemcpyAligned16_Size2SpeedTestMarker();
// vtable: 0x019A49B4
class MemcpyAligned16_Size2SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122C790
    MemcpyAligned16_Size2SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size2") {}
    // match: 0x0122C820
    virtual void Run() { MemcpyAligned16_Size2SpeedTestMarker(); }
    // match: 0x0122C870
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size2SpeedTestMarker; }
};
// data: 0x01DF26FC
MemcpyAligned16_Size2SpeedTest MemcpyAligned16_Size2SpeedTestInstance;
// match: 0x0122C970
static void MemcpyAligned16_Size2SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 2u);
    }
}

static void MemcpyAligned16_Size4SpeedTestMarker();
// vtable: 0x019A49E4
class MemcpyAligned16_Size4SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122CA30
    MemcpyAligned16_Size4SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size4") {}
    // match: 0x0122CAC0
    virtual void Run() { MemcpyAligned16_Size4SpeedTestMarker(); }
    // match: 0x0122CB10
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size4SpeedTestMarker; }
};
// data: 0x01DF2710
MemcpyAligned16_Size4SpeedTest MemcpyAligned16_Size4SpeedTestInstance;
// match: 0x0122CC10
static void MemcpyAligned16_Size4SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 4u);
    }
}

static void MemcpyAligned16_Size1024SpeedTestMarker();
// vtable: 0x019A4A14
class MemcpyAligned16_Size1024SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122CCD0
    MemcpyAligned16_Size1024SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size1024") {}
    // match: 0x0122CD60
    virtual void Run() { MemcpyAligned16_Size1024SpeedTestMarker(); }
    // match: 0x0122CDB0
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size1024SpeedTestMarker; }
};
// data: 0x01DF2724
MemcpyAligned16_Size1024SpeedTest MemcpyAligned16_Size1024SpeedTestInstance;
// match: 0x0122CEB0
static void MemcpyAligned16_Size1024SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 1024u);
    }
}

static void MemcpyAligned16_Size2048SpeedTestMarker();
// vtable: 0x019A4A48
class MemcpyAligned16_Size2048SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122CF70
    MemcpyAligned16_Size2048SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size2048") {}
    // match: 0x0122D000
    virtual void Run() { MemcpyAligned16_Size2048SpeedTestMarker(); }
    // match: 0x0122D050
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size2048SpeedTestMarker; }
};
// data: 0x01DF2738
MemcpyAligned16_Size2048SpeedTest MemcpyAligned16_Size2048SpeedTestInstance;
// match: 0x0122D150
static void MemcpyAligned16_Size2048SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 2048u);
    }
}

static void MemcpyAligned16_Size4096SpeedTestMarker();
// vtable: 0x019A4A7C
class MemcpyAligned16_Size4096SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122D210
    MemcpyAligned16_Size4096SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size4096") {}
    // match: 0x0122D2A0
    virtual void Run() { MemcpyAligned16_Size4096SpeedTestMarker(); }
    // match: 0x0122D2F0
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size4096SpeedTestMarker; }
};
// data: 0x01DF274C
MemcpyAligned16_Size4096SpeedTest MemcpyAligned16_Size4096SpeedTestInstance;
// match: 0x0122D3F0
static void MemcpyAligned16_Size4096SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 4096u);
    }
}

static void MemcpyAligned16_Size8192SpeedTestMarker();
// vtable: 0x019A4AB0
class MemcpyAligned16_Size8192SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122D4B0
    MemcpyAligned16_Size8192SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size8192") {}
    // match: 0x0122D540
    virtual void Run() { MemcpyAligned16_Size8192SpeedTestMarker(); }
    // match: 0x0122D590
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size8192SpeedTestMarker; }
};
// data: 0x01DF2760
MemcpyAligned16_Size8192SpeedTest MemcpyAligned16_Size8192SpeedTestInstance;
// match: 0x0122D690
static void MemcpyAligned16_Size8192SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 8192u);
    }
}

static void MemcpyAligned16_Size16384SpeedTestMarker();
// vtable: 0x019A4AE4
class MemcpyAligned16_Size16384SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122D750
    MemcpyAligned16_Size16384SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size16384") {}
    // match: 0x0122D7E0
    virtual void Run() { MemcpyAligned16_Size16384SpeedTestMarker(); }
    // match: 0x0122D830
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size16384SpeedTestMarker; }
};
// data: 0x01DF2774
MemcpyAligned16_Size16384SpeedTest MemcpyAligned16_Size16384SpeedTestInstance;
// match: 0x0122D930
static void MemcpyAligned16_Size16384SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 16384u);
    }
}

static void MemcpyAligned16_Size32768SpeedTestMarker();
// vtable: 0x019A4B1C
class MemcpyAligned16_Size32768SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122D9F0
    MemcpyAligned16_Size32768SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size32768") {}
    // match: 0x0122DA80
    virtual void Run() { MemcpyAligned16_Size32768SpeedTestMarker(); }
    // match: 0x0122DAD0
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size32768SpeedTestMarker; }
};
// data: 0x01DF2788
MemcpyAligned16_Size32768SpeedTest MemcpyAligned16_Size32768SpeedTestInstance;
// match: 0x0122DBD0
static void MemcpyAligned16_Size32768SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 32768u);
    }
}

static void MemcpyAligned16_Size1048576SpeedTestMarker();
// vtable: 0x019A4B54
class MemcpyAligned16_Size1048576SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122DC90
    MemcpyAligned16_Size1048576SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned16_Size1048576") {}
    // match: 0x0122DD20
    virtual void Run() { MemcpyAligned16_Size1048576SpeedTestMarker(); }
    // match: 0x0122DD70
    virtual const void *GetMarker() const { return &MemcpyAligned16_Size1048576SpeedTestMarker; }
};
// data: 0x01DF279C
MemcpyAligned16_Size1048576SpeedTest MemcpyAligned16_Size1048576SpeedTestInstance;
// match: 0x0122DE70
static void MemcpyAligned16_Size1048576SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Input = g_acMemcpyInput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 15));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned16Output = g_acMemcpyOutput + (16 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 15));
    for (unsigned int u = 0; u < 100u; ++u) {
        Asura_Mem::Copy(pcAligned16Output, pcAligned16Input, 1048576u);
    }
}

static void MemcpyAligned32_Size0SpeedTestMarker();
// vtable: 0x019A4B8C
class MemcpyAligned32_Size0SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122DF30
    MemcpyAligned32_Size0SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size0") {}
    // match: 0x0122DFC0
    virtual void Run() { MemcpyAligned32_Size0SpeedTestMarker(); }
    // match: 0x0122E010
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size0SpeedTestMarker; }
};
// data: 0x01DF27B0
MemcpyAligned32_Size0SpeedTest MemcpyAligned32_Size0SpeedTestInstance;
// match: 0x0122E110
static void MemcpyAligned32_Size0SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 0u);
    }
}

static void MemcpyAligned32_Size1SpeedTestMarker();
// vtable: 0x019A4BBC
class MemcpyAligned32_Size1SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122E1D0
    MemcpyAligned32_Size1SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size1") {}
    // match: 0x0122E260
    virtual void Run() { MemcpyAligned32_Size1SpeedTestMarker(); }
    // match: 0x0122E2B0
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size1SpeedTestMarker; }
};
// data: 0x01DF27C4
MemcpyAligned32_Size1SpeedTest MemcpyAligned32_Size1SpeedTestInstance;
// match: 0x0122E3B0
static void MemcpyAligned32_Size1SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 1u);
    }
}

static void MemcpyAligned32_Size2SpeedTestMarker();
// vtable: 0x019A4BEC
class MemcpyAligned32_Size2SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122E470
    MemcpyAligned32_Size2SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size2") {}
    // match: 0x0122E500
    virtual void Run() { MemcpyAligned32_Size2SpeedTestMarker(); }
    // match: 0x0122E550
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size2SpeedTestMarker; }
};
// data: 0x01DF27D8
MemcpyAligned32_Size2SpeedTest MemcpyAligned32_Size2SpeedTestInstance;
// match: 0x0122E650
static void MemcpyAligned32_Size2SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 2u);
    }
}

static void MemcpyAligned32_Size4SpeedTestMarker();
// vtable: 0x019A4C1C
class MemcpyAligned32_Size4SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122E710
    MemcpyAligned32_Size4SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size4") {}
    // match: 0x0122E7A0
    virtual void Run() { MemcpyAligned32_Size4SpeedTestMarker(); }
    // match: 0x0122E7F0
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size4SpeedTestMarker; }
};
// data: 0x01DF27EC
MemcpyAligned32_Size4SpeedTest MemcpyAligned32_Size4SpeedTestInstance;
// match: 0x0122E8F0
static void MemcpyAligned32_Size4SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 4u);
    }
}

static void MemcpyAligned32_Size1024SpeedTestMarker();
// vtable: 0x019A4C4C
class MemcpyAligned32_Size1024SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122E9B0
    MemcpyAligned32_Size1024SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size1024") {}
    // match: 0x0122EA40
    virtual void Run() { MemcpyAligned32_Size1024SpeedTestMarker(); }
    // match: 0x0122EA90
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size1024SpeedTestMarker; }
};
// data: 0x01DF2800
MemcpyAligned32_Size1024SpeedTest MemcpyAligned32_Size1024SpeedTestInstance;
// match: 0x0122EB90
static void MemcpyAligned32_Size1024SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 1024u);
    }
}

static void MemcpyAligned32_Size2048SpeedTestMarker();
// vtable: 0x019A4C80
class MemcpyAligned32_Size2048SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122EC50
    MemcpyAligned32_Size2048SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size2048") {}
    // match: 0x0122ECE0
    virtual void Run() { MemcpyAligned32_Size2048SpeedTestMarker(); }
    // match: 0x0122ED30
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size2048SpeedTestMarker; }
};
// data: 0x01DF2814
MemcpyAligned32_Size2048SpeedTest MemcpyAligned32_Size2048SpeedTestInstance;
// match: 0x0122EE30
static void MemcpyAligned32_Size2048SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 2048u);
    }
}

static void MemcpyAligned32_Size4096SpeedTestMarker();
// vtable: 0x019A4CB4
class MemcpyAligned32_Size4096SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122EEF0
    MemcpyAligned32_Size4096SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size4096") {}
    // match: 0x0122EF80
    virtual void Run() { MemcpyAligned32_Size4096SpeedTestMarker(); }
    // match: 0x0122EFD0
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size4096SpeedTestMarker; }
};
// data: 0x01DF2828
MemcpyAligned32_Size4096SpeedTest MemcpyAligned32_Size4096SpeedTestInstance;
// match: 0x0122F0D0
static void MemcpyAligned32_Size4096SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 4096u);
    }
}

static void MemcpyAligned32_Size8192SpeedTestMarker();
// vtable: 0x019A4CE8
class MemcpyAligned32_Size8192SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122F190
    MemcpyAligned32_Size8192SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size8192") {}
    // match: 0x0122F220
    virtual void Run() { MemcpyAligned32_Size8192SpeedTestMarker(); }
    // match: 0x0122F270
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size8192SpeedTestMarker; }
};
// data: 0x01DF283C
MemcpyAligned32_Size8192SpeedTest MemcpyAligned32_Size8192SpeedTestInstance;
// match: 0x0122F370
static void MemcpyAligned32_Size8192SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 8192u);
    }
}

static void MemcpyAligned32_Size16384SpeedTestMarker();
// vtable: 0x019A4D1C
class MemcpyAligned32_Size16384SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122F430
    MemcpyAligned32_Size16384SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size16384") {}
    // match: 0x0122F4C0
    virtual void Run() { MemcpyAligned32_Size16384SpeedTestMarker(); }
    // match: 0x0122F510
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size16384SpeedTestMarker; }
};
// data: 0x01DF2850
MemcpyAligned32_Size16384SpeedTest MemcpyAligned32_Size16384SpeedTestInstance;
// match: 0x0122F610
static void MemcpyAligned32_Size16384SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 16384u);
    }
}

static void MemcpyAligned32_Size32768SpeedTestMarker();
// vtable: 0x019A4D54
class MemcpyAligned32_Size32768SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122F6D0
    MemcpyAligned32_Size32768SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size32768") {}
    // match: 0x0122F760
    virtual void Run() { MemcpyAligned32_Size32768SpeedTestMarker(); }
    // match: 0x0122F7B0
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size32768SpeedTestMarker; }
};
// data: 0x01DF2864
MemcpyAligned32_Size32768SpeedTest MemcpyAligned32_Size32768SpeedTestInstance;
// match: 0x0122F8B0
static void MemcpyAligned32_Size32768SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 32768u);
    }
}

static void MemcpyAligned32_Size1048576SpeedTestMarker();
// vtable: 0x019A4D8C
class MemcpyAligned32_Size1048576SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122F970
    MemcpyAligned32_Size1048576SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned32_Size1048576") {}
    // match: 0x0122FA00
    virtual void Run() { MemcpyAligned32_Size1048576SpeedTestMarker(); }
    // match: 0x0122FA50
    virtual const void *GetMarker() const { return &MemcpyAligned32_Size1048576SpeedTestMarker; }
};
// data: 0x01DF2878
MemcpyAligned32_Size1048576SpeedTest MemcpyAligned32_Size1048576SpeedTestInstance;
// match: 0x0122FB50
static void MemcpyAligned32_Size1048576SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Input = g_acMemcpyInput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 31));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned32Output = g_acMemcpyOutput + (32 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 31));
    for (unsigned int u = 0; u < 100u; ++u) {
        Asura_Mem::Copy(pcAligned32Output, pcAligned32Input, 1048576u);
    }
}

static void MemcpyAligned64_Size0SpeedTestMarker();
// vtable: 0x019A4DC4
class MemcpyAligned64_Size0SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122FC10
    MemcpyAligned64_Size0SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size0") {}
    // match: 0x0122FCA0
    virtual void Run() { MemcpyAligned64_Size0SpeedTestMarker(); }
    // match: 0x0122FCF0
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size0SpeedTestMarker; }
};
// data: 0x01DF288C
MemcpyAligned64_Size0SpeedTest MemcpyAligned64_Size0SpeedTestInstance;
// match: 0x0122FDF0
static void MemcpyAligned64_Size0SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 0u);
    }
}

static void MemcpyAligned64_Size1SpeedTestMarker();
// vtable: 0x019A4DF4
class MemcpyAligned64_Size1SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x0122FEB0
    MemcpyAligned64_Size1SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size1") {}
    // match: 0x0122FF40
    virtual void Run() { MemcpyAligned64_Size1SpeedTestMarker(); }
    // match: 0x0122FF90
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size1SpeedTestMarker; }
};
// data: 0x01DF28A0
MemcpyAligned64_Size1SpeedTest MemcpyAligned64_Size1SpeedTestInstance;
// match: 0x01230090
static void MemcpyAligned64_Size1SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 1u);
    }
}

static void MemcpyAligned64_Size2SpeedTestMarker();
// vtable: 0x019A4E24
class MemcpyAligned64_Size2SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01230150
    MemcpyAligned64_Size2SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size2") {}
    // match: 0x012301E0
    virtual void Run() { MemcpyAligned64_Size2SpeedTestMarker(); }
    // match: 0x01230230
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size2SpeedTestMarker; }
};
// data: 0x01DF28B4
MemcpyAligned64_Size2SpeedTest MemcpyAligned64_Size2SpeedTestInstance;
// match: 0x01230330
static void MemcpyAligned64_Size2SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 2u);
    }
}

static void MemcpyAligned64_Size4SpeedTestMarker();
// vtable: 0x019A4E54
class MemcpyAligned64_Size4SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x012303F0
    MemcpyAligned64_Size4SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size4") {}
    // match: 0x01230480
    virtual void Run() { MemcpyAligned64_Size4SpeedTestMarker(); }
    // match: 0x012304D0
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size4SpeedTestMarker; }
};
// data: 0x01DF28C8
MemcpyAligned64_Size4SpeedTest MemcpyAligned64_Size4SpeedTestInstance;
// match: 0x012305D0
static void MemcpyAligned64_Size4SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 4u);
    }
}

static void MemcpyAligned64_Size1024SpeedTestMarker();
// vtable: 0x019A4E84
class MemcpyAligned64_Size1024SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01230690
    MemcpyAligned64_Size1024SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size1024") {}
    // match: 0x01230720
    virtual void Run() { MemcpyAligned64_Size1024SpeedTestMarker(); }
    // match: 0x01230770
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size1024SpeedTestMarker; }
};
// data: 0x01DF28DC
MemcpyAligned64_Size1024SpeedTest MemcpyAligned64_Size1024SpeedTestInstance;
// match: 0x01230870
static void MemcpyAligned64_Size1024SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 1024u);
    }
}

static void MemcpyAligned64_Size2048SpeedTestMarker();
// vtable: 0x019A4EB8
class MemcpyAligned64_Size2048SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01230930
    MemcpyAligned64_Size2048SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size2048") {}
    // match: 0x012309C0
    virtual void Run() { MemcpyAligned64_Size2048SpeedTestMarker(); }
    // match: 0x01230A10
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size2048SpeedTestMarker; }
};
// data: 0x01DF28F0
MemcpyAligned64_Size2048SpeedTest MemcpyAligned64_Size2048SpeedTestInstance;
// match: 0x01230B10
static void MemcpyAligned64_Size2048SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 2048u);
    }
}

static void MemcpyAligned64_Size4096SpeedTestMarker();
// vtable: 0x019A4EEC
class MemcpyAligned64_Size4096SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01230BD0
    MemcpyAligned64_Size4096SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size4096") {}
    // match: 0x01230C60
    virtual void Run() { MemcpyAligned64_Size4096SpeedTestMarker(); }
    // match: 0x01230CB0
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size4096SpeedTestMarker; }
};
// data: 0x01DF2904
MemcpyAligned64_Size4096SpeedTest MemcpyAligned64_Size4096SpeedTestInstance;
// match: 0x01230DB0
static void MemcpyAligned64_Size4096SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 4096u);
    }
}

static void MemcpyAligned64_Size8192SpeedTestMarker();
// vtable: 0x019A4F20
class MemcpyAligned64_Size8192SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01230E70
    MemcpyAligned64_Size8192SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size8192") {}
    // match: 0x01230F00
    virtual void Run() { MemcpyAligned64_Size8192SpeedTestMarker(); }
    // match: 0x01230F50
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size8192SpeedTestMarker; }
};
// data: 0x01DF2918
MemcpyAligned64_Size8192SpeedTest MemcpyAligned64_Size8192SpeedTestInstance;
// match: 0x01231050
static void MemcpyAligned64_Size8192SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 8192u);
    }
}

static void MemcpyAligned64_Size16384SpeedTestMarker();
// vtable: 0x019A4F54
class MemcpyAligned64_Size16384SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01231110
    MemcpyAligned64_Size16384SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size16384") {}
    // match: 0x012311A0
    virtual void Run() { MemcpyAligned64_Size16384SpeedTestMarker(); }
    // match: 0x012311F0
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size16384SpeedTestMarker; }
};
// data: 0x01DF292C
MemcpyAligned64_Size16384SpeedTest MemcpyAligned64_Size16384SpeedTestInstance;
// match: 0x012312F0
static void MemcpyAligned64_Size16384SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 16384u);
    }
}

static void MemcpyAligned64_Size32768SpeedTestMarker();
// vtable: 0x019A4F8C
class MemcpyAligned64_Size32768SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x012313B0
    MemcpyAligned64_Size32768SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size32768") {}
    // match: 0x01231440
    virtual void Run() { MemcpyAligned64_Size32768SpeedTestMarker(); }
    // match: 0x01231490
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size32768SpeedTestMarker; }
};
// data: 0x01DF2940
MemcpyAligned64_Size32768SpeedTest MemcpyAligned64_Size32768SpeedTestInstance;
// match: 0x01231590
static void MemcpyAligned64_Size32768SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 1000u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 32768u);
    }
}

static void MemcpyAligned64_Size1048576SpeedTestMarker();
// vtable: 0x019A4FC4
class MemcpyAligned64_Size1048576SpeedTest : public Asura_SpeedTest_Test {
public:
    // match: 0x01231650
    MemcpyAligned64_Size1048576SpeedTest() : Asura_SpeedTest_Test("Memcpy: Aligned64_Size1048576") {}
    // match: 0x012316E0
    virtual void Run() { MemcpyAligned64_Size1048576SpeedTestMarker(); }
    // match: 0x01231730
    virtual const void *GetMarker() const { return &MemcpyAligned64_Size1048576SpeedTestMarker; }
};
// data: 0x01DF2954
MemcpyAligned64_Size1048576SpeedTest MemcpyAligned64_Size1048576SpeedTestInstance;
// match: 0x01231830
static void MemcpyAligned64_Size1048576SpeedTestMarker()
{
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Input = g_acMemcpyInput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyInput) & 63));
    // RULE-EXCEPTION: R4, pointer-to-integer alignment mask in original speed test
    char *pcAligned64Output = g_acMemcpyOutput + (64 - (reinterpret_cast<unsigned int>(g_acMemcpyOutput) & 63));
    for (unsigned int u = 0; u < 100u; ++u) {
        Asura_Mem::Copy(pcAligned64Output, pcAligned64Input, 1048576u);
    }
}

static void MemcpySpeedTestMarker();
// vtable: 0x019A4FFC
class MemcpySpeedTestDummy : public Asura_SpeedTest_Test {
public:
    // match: 0x012318F0
    MemcpySpeedTestDummy() : Asura_SpeedTest_Test("dummy") {}
    // match: 0x01231980
    virtual void Run() {}
    // match: 0x012319C0
    virtual bool IsDummy() const { return true; }
    // match: 0x01231A00
    virtual const void *GetMarker() const { return &MemcpySpeedTestMarker; }
};
// data: 0x01DF2968
MemcpySpeedTestDummy MemcpySpeedTestDummyInstance;
// match: 0x01231B00
static void MemcpySpeedTestMarker() {}

