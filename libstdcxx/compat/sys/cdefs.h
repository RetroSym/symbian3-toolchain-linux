#include_next <sys/cdefs.h>
#ifndef SYMBIAN3_COMPAT_CDEFS
#define SYMBIAN3_COMPAT_CDEFS
// Strict modes (-std=c++17) make the SDK hide C99 functions that libstdc++ needs.
#undef __ISO_C_VISIBLE
#undef __POSIX_VISIBLE
#undef __XSI_VISIBLE
#undef __BSD_VISIBLE
#define __ISO_C_VISIBLE 1999
#define __POSIX_VISIBLE 200112
#define __XSI_VISIBLE 600
#define __BSD_VISIBLE 1
#ifndef __LONG_LONG_SUPPORTED
#define __LONG_LONG_SUPPORTED
#endif
#endif
