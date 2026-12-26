#include_next <ctype.h>
#ifndef SYMBIAN3_COMPAT_CTYPE
#define SYMBIAN3_COMPAT_CTYPE
#undef isblank
#ifdef __cplusplus
extern "C" inline int isblank(int c) { return c == ' ' || c == '\t'; }
#else
static inline int isblank(int c) { return c == ' ' || c == '\t'; }
#endif
#endif
