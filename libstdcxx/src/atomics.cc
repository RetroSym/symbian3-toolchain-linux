// GCC's __sync_* library calls on Symbian's own atomic operations. ARMv5 Thumb code has no
// atomic instructions, so std::atomic and shared_ptr end up here.
#include <e32atomics.h>

// Declared under C names that differ from the builtins, then given the builtin's symbol name.
#define OPS(N, B, T) \
  extern "C" T s3_add_##N(volatile void*, T) __asm__("__sync_fetch_and_add_" #N); \
  extern "C" T s3_add_##N(volatile void* p, T v) { return __e32_atomic_add_ord##B(p, v); } \
  extern "C" T s3_sub_##N(volatile void*, T) __asm__("__sync_fetch_and_sub_" #N); \
  extern "C" T s3_sub_##N(volatile void* p, T v) { return __e32_atomic_add_ord##B(p, T(-v)); } \
  extern "C" T s3_and_##N(volatile void*, T) __asm__("__sync_fetch_and_and_" #N); \
  extern "C" T s3_and_##N(volatile void* p, T v) { return __e32_atomic_and_ord##B(p, v); } \
  extern "C" T s3_or_##N(volatile void*, T) __asm__("__sync_fetch_and_or_" #N); \
  extern "C" T s3_or_##N(volatile void* p, T v) { return __e32_atomic_ior_ord##B(p, v); } \
  extern "C" T s3_xor_##N(volatile void*, T) __asm__("__sync_fetch_and_xor_" #N); \
  extern "C" T s3_xor_##N(volatile void* p, T v) { return __e32_atomic_xor_ord##B(p, v); } \
  extern "C" T s3_swp_##N(volatile void*, T) __asm__("__sync_lock_test_and_set_" #N); \
  extern "C" T s3_swp_##N(volatile void* p, T v) { return __e32_atomic_swp_ord##B(p, v); } \
  extern "C" T s3_cas_##N(volatile void*, T, T) __asm__("__sync_val_compare_and_swap_" #N); \
  extern "C" T s3_cas_##N(volatile void* p, T o, T v) { __e32_atomic_cas_ord##B(p, &o, v); return o; } \
  extern "C" T s3_ald_##N(const volatile void*, int) __asm__("__atomic_load_" #N); \
  extern "C" T s3_ald_##N(const volatile void* p, int) { return __e32_atomic_load_acq##B(const_cast<volatile void*>(p)); } \
  extern "C" void s3_ast_##N(volatile void*, T, int) __asm__("__atomic_store_" #N); \
  extern "C" void s3_ast_##N(volatile void* p, T v, int) { __e32_atomic_store_ord##B(p, v); } \
  extern "C" T s3_aex_##N(volatile void*, T, int) __asm__("__atomic_exchange_" #N); \
  extern "C" T s3_aex_##N(volatile void* p, T v, int) { return __e32_atomic_swp_ord##B(p, v); } \
  extern "C" bool s3_acx_##N(volatile void*, void*, T, int, int) __asm__("__atomic_compare_exchange_" #N); \
  extern "C" bool s3_acx_##N(volatile void* p, void* o, T v, int, int) { return __e32_atomic_cas_ord##B(p, (T*)o, v); } \
  extern "C" T s3_aad_##N(volatile void*, T, int) __asm__("__atomic_fetch_add_" #N); \
  extern "C" T s3_aad_##N(volatile void* p, T v, int) { return __e32_atomic_add_ord##B(p, v); } \
  extern "C" T s3_asu_##N(volatile void*, T, int) __asm__("__atomic_fetch_sub_" #N); \
  extern "C" T s3_asu_##N(volatile void* p, T v, int) { return __e32_atomic_add_ord##B(p, T(-v)); } \
  extern "C" T s3_aan_##N(volatile void*, T, int) __asm__("__atomic_fetch_and_" #N); \
  extern "C" T s3_aan_##N(volatile void* p, T v, int) { return __e32_atomic_and_ord##B(p, v); } \
  extern "C" T s3_aor_##N(volatile void*, T, int) __asm__("__atomic_fetch_or_" #N); \
  extern "C" T s3_aor_##N(volatile void* p, T v, int) { return __e32_atomic_ior_ord##B(p, v); } \
  extern "C" T s3_axo_##N(volatile void*, T, int) __asm__("__atomic_fetch_xor_" #N); \
  extern "C" T s3_axo_##N(volatile void* p, T v, int) { return __e32_atomic_xor_ord##B(p, v); }

OPS(1, 8, TUint8)
OPS(2, 16, TUint16)
OPS(4, 32, TUint32)
OPS(8, 64, TUint64)

extern "C" void s3_sync() __asm__("__sync_synchronize");
extern "C" void s3_sync() { __e32_memory_barrier(); }
extern "C" bool s3_lockfree(unsigned n, const volatile void*) __asm__("__atomic_is_lock_free");
extern "C" bool s3_lockfree(unsigned n, const volatile void*) { return n == 1 || n == 2 || n == 4 || n == 8; }
