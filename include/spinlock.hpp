#pragma once

typedef struct wlock {
    int flag;
} wlock;

#define COMPARE_AND_SWAP(lock_flag, expected_flag, new_flag) ({  \
    unsigned char result;\
    __asm__ __volatile__ ( \
        " CAS %w[ef], %w[nf], [%x[lf]]\n\t"\
        " MOV %w[res], %w[ef]" \
        : [res] "=r"(result) \
        : [lf] "r"(lock_flag), [ef] "r"(expected_flag), [nf] "r"(new_flag) \
        : "memory"); \
    result; \
})

#define LOCK(lock) do {                              \
    while ((COMPARE_AND_SWAP(&lock->flag, 0, 1)) == 1);                  \
} while(0)

#define TRY_LOCK(lock) do {                          \
    if (lock.flag) {                                 \
        return false;                                \
    }                                                \
    lock.flag = true;                                \
    return true;                                     \
} while(0)

#define UNLOCK(lock) do {                            \
    lock->flag = 0;                                  \
} while(0)

