#include_next <stddef.h>
#if !defined(_GCC_MAX_ALIGN_T) && (__cplusplus >= 201103L || __STDC_VERSION__ >= 201112L)
#define _GCC_MAX_ALIGN_T
typedef struct {
  long long __max_align_ll __attribute__((__aligned__(__alignof__(long long))));
  long double __max_align_ld __attribute__((__aligned__(__alignof__(long double))));
} max_align_t;
#endif
