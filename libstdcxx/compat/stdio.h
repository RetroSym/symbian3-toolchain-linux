#include_next <stdio.h>
#if defined(__cplusplus) && !defined(SYMBIAN3_COMPAT_STDIO)
#define SYMBIAN3_COMPAT_STDIO
// The SDK renames this with a macro, which <cstdio> removes.
#undef vfscanf
inline int vfscanf(FILE* f, const char* format, va_list args) { return __vfscanf(f, format, args); }
#endif
