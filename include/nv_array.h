#ifndef NV_ARRAY_H_
#define NV_ARRAY_H_

#include <string.h>
#include "nv_utils.h"
#include "clib_mem.h"

// Dynamic array macros.
// Define a dynamic array as a struct with the fields `items`, `len` and `cap`.
// Items is required to be a pointer.

#define Arr(T) struct { T *items; size_t len, cap; }

#define arrReserve(arr, count)                                                 \
    do {                                                                       \
        if ((arr)->len + (count) > (arr)->cap) {                               \
            (arr)->cap = (size_t)(((arr)->len + (count)) * 1.5);               \
            (arr)->items = memExpand(                                          \
                (arr)->items,                                                  \
                (arr)->cap,                                                    \
                sizeof(*(arr)->items)                                          \
            );                                                                 \
        }                                                                      \
    } while (0)

#define arrAppend(arr, ...)                                                    \
    do {                                                                       \
        arrReserve((arr), 1);                                                  \
        (arr)->items[(arr)->len++] = (__VA_ARGS__);                            \
    } while (0)

#define arrAppendMany(arr, ptr, count)                                         \
    do {                                                                       \
        arrReserve((arr), (count));                                            \
        memcpy(&(arr)->items[(arr)->len], (ptr), (count) * sizeof(*ptr));      \
        (arr)->len += (count);                                                 \
    } while (0)

#define arrInsert(arr, idx, ...)                                               \
    do {                                                                       \
        nvAssertExpr((size_t)(idx) < (arr)->len);                              \
        arrReserve((arr), 1);                                                  \
        memmove(                                                               \
            &(arr)->items[(idx) + 1],                                          \
            &(arr)->items[(idx)],                                              \
            sizeof(*(arr)->items) * ((arr)->len - (idx))                       \
        );                                                                     \
        (arr)->items[(idx)] = (__VA_ARGS__);                                   \
        (arr)->len++;                                                          \
    } while (0)

#define arrRemove(arr, idx)                                                    \
    do {                                                                       \
        nvAssertExpr((size_t)(idx) < (arr)->len);                              \
        memmove(                                                               \
            &(arr)->items[(idx)],                                              \
            &(arr)->items[(idx) + 1],                                          \
            sizeof(*(arr)->items) * ((arr)->len - (idx) - 1)                   \
        );                                                                     \
        (arr)->len--;                                                          \
        if ((arr)->len < ((arr)->cap / 2)) {                                   \
            (arr)->items = memShrink(                                          \
                (arr)->items,                                                  \
                (arr)->cap / 2,                                                \
                sizeof(*(arr)->items)                                          \
            );                                                                 \
            (arr)->cap /= 2;                                                   \
        }                                                                      \
    } while (0)

#define arrRemoveUnordered(arr, idx)                                           \
    do {                                                                       \
        nvAssertExpr((size_t)(idx) < (arr)->len);                              \
        if ((arr)->len == 1) {                                                 \
            (arr)->len--;                                                      \
            break;                                                             \
        }                                                                      \
        (arr)->items[(idx)] = (arr)->items[--(arr)->len];                      \
        if ((arr)->len < ((arr)->cap / 2)) {                                   \
            (arr)->items = memShrink(                                          \
                (arr)->items,                                                  \
                (arr)->cap / 2,                                                \
                sizeof(*(arr)->items)                                          \
            );                                                                 \
            (arr)->cap /= 2;                                                   \
        }                                                                      \
    } while (0)

#define arrClear(arr)                                                          \
    do {                                                                       \
        memFree((arr)->items);                                                 \
        (arr)->items = NULL;                                                   \
        (arr)->len = 0;                                                        \
        (arr)->cap = 0;                                                        \
    } while (0)

#define arrClearAndReserve(arr, count)                                         \
    do {                                                                       \
        (arr)->items = memChange((arr)->items, count, sizeof(*(arr)->items));  \
        (arr)->len = 0;                                                        \
        (arr)->cap = count;                                                    \
    } while (0)

#endif // !NV_ARRAY_H_
