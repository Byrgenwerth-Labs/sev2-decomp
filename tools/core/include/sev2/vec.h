/* Growable arrays. VEC(T) is an anonymous struct type { T *data; size_t len, cap; }: name each one with a typedef
 * (`typedef VEC(u32) U32Vec;`). A zeroed VEC is empty and valid; vec_free returns it to that state. Pointers into
 * data are invalidated by any push or reserve. */
#pragma once
#include <stdlib.h>
#include <string.h>

#include "base.h"

#define VEC(T)                                                                                                    \
    struct {                                                                                                      \
        T *data;                                                                                                  \
        size_t len, cap;                                                                                          \
    }

/* Makes room for at least `need` elements of `elem` bytes (used by the macros below). */
void vec_reserve_(void **data, size_t *cap, size_t need, size_t elem);

#define vec_reserve(v, n) vec_reserve_((void **)&(v)->data, &(v)->cap, (n), sizeof *(v)->data)
#define vec_push(v, x) (vec_reserve((v), (v)->len + 1), (v)->data[(v)->len++] = (x))
/* Appends one zeroed element and returns a pointer to it. */
#define vec_push_zero(v)                                                                                          \
    (vec_reserve((v), (v)->len + 1), memset(&(v)->data[(v)->len], 0, sizeof *(v)->data), &(v)->data[(v)->len++])
#define vec_free(v) (free((v)->data), (v)->data = NULL, (v)->len = (v)->cap = 0)

typedef VEC(char *) StrList; /* a list of allocated strings: strlist_free frees them and the list */
typedef VEC(u32) U32Vec;

void strlist_free(StrList *list);
