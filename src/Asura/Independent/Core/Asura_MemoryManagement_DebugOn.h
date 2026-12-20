#pragma once

// addr: 0x00CCB970
void *operator new(size_t, const char *, int, unsigned int);
void *operator new[](size_t, const char *, int, unsigned int);

// guess: debug allocation macro from the file, line and zero tag at each call.
#define ASURA_NEW new(__FILE__, __LINE__, 0)
