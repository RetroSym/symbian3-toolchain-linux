#ifndef __STDC_FORMAT_MACROS
#define __STDC_FORMAT_MACROS
#endif
#ifndef __STDC_LIMIT_MACROS
#define __STDC_LIMIT_MACROS
#endif
#ifndef __STDC_CONSTANT_MACROS
#define __STDC_CONSTANT_MACROS
#endif
#include_next <inttypes.h>
#if defined(__cplusplus) && !defined(SYMBIAN3_COMPAT_INTTYPES)
#define SYMBIAN3_COMPAT_INTTYPES
extern "C" inline intmax_t imaxabs(intmax_t n) { return n < 0 ? -n : n; }
extern "C" inline imaxdiv_t imaxdiv(intmax_t n, intmax_t d) { imaxdiv_t r; r.quot = n / d; r.rem = n % d; return r; }
#endif
