/* The x86 test fixture (tests/CMakeLists.txt): compiled without headers or a CRT and linked into an image that is
 * never run. It gives the COFF reader COMDAT sections, a long section name, DIR32 and REL32 relocations, and the PE
 * reader imports by name and by ordinal, base relocations and a CodeView record with its PDB. */
__declspec(dllimport) int fixture_import(int value);
__declspec(dllimport) int fixture_ordinal(int value);

int g_counter = 5;
const char *g_names[2] = {"alpha", "beta"};

#pragma section(".rdata$fixture_long_name", read)
__declspec(allocate(".rdata$fixture_long_name")) const int g_long = 7;

static int helper(int x) { return x * 3 + g_counter; }

int fixture_entry(void) { return helper(fixture_import(g_long)) + fixture_ordinal(2) + g_names[1][0]; }
