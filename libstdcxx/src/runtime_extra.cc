// Small parts of GCC's exception runtime that the phone's runtime lacks.
#include <new>
#include <cxxabi.h>
#include <bits/cxxabi_forced.h>

namespace __cxxabiv1
{
  // Never thrown on Symbian; the iostreams only name it in catch clauses.
  __forced_unwind::~__forced_unwind() noexcept {}

  extern "C" void __cxa_throw_bad_array_new_length() { throw std::bad_array_new_length(); }
  extern "C" void __cxa_throw_bad_array_length() { throw std::bad_array_new_length(); }
}
