#include_next <unistd.h>
#ifndef SYMBIAN3_COMPAT_UNISTD
#define SYMBIAN3_COMPAT_UNISTD
#ifdef __cplusplus
extern "C"
#endif
int getentropy(void* buffer, size_t length); // libstdcxx/src/entropy.cc
#endif
