// std::exception_ptr, nested exceptions and uncaught_exceptions on the phone's exception runtime.
// make_exception_ptr() keeps any type exactly. current_exception() has to copy what is being
// handled, and the runtime gives no copy constructor: standard types and Symbian leaves are kept
// exactly; other types become std::runtime_error (with the same what()) or std::bad_exception.
#include <e32std.h>
#include <any>
#include <filesystem>
#include <functional>
#include <future>
#include <ios>
#include <memory>
#include <new>
#include <optional>
#include <regex>
#include <stdexcept>
#include <system_error>
#include <typeinfo>
#include <variant>
#include <exception>

extern "C" std::type_info* __cxa_current_exception_type();

namespace std
{
  namespace __exception_ptr
  {
    static __symbian_holder* __h(void* __p) { return static_cast<__symbian_holder*>(__p); }

    exception_ptr::exception_ptr(void* __p) noexcept : _M_exception_object(__p) { _M_addref(); }

    void exception_ptr::_M_addref() noexcept
    { __atomic_add_fetch(&__h(_M_exception_object)->_M_refs, 1, __ATOMIC_ACQ_REL); }

    void exception_ptr::_M_release() noexcept
    {
      if (__atomic_sub_fetch(&__h(_M_exception_object)->_M_refs, 1, __ATOMIC_ACQ_REL) == 0)
        delete __h(_M_exception_object);
      _M_exception_object = 0;
    }

    void* exception_ptr::_M_get() const noexcept { return _M_exception_object; }

    const type_info* exception_ptr::__cxa_exception_type() const noexcept
    { return _M_exception_object ? __h(_M_exception_object)->_M_type() : 0; }

    exception_ptr __symbian_adopt(void* __p) noexcept { return exception_ptr(__p); }
  }

  void rethrow_exception(exception_ptr __p)
  {
    if (!__p)
      terminate();
    if (*__p.__cxa_exception_type() == typeid(XLeaveException))
      {
        // a leave also has to unwind the cleanup stack
        int __reason = KErrGeneral;
        try { static_cast<__exception_ptr::__symbian_holder*>(__p._M_get())->_M_throw(); }
        catch (const XLeaveException& __e) { __reason = __e.Reason(); }
        __p = nullptr;
        User::Leave(__reason);
      }
    static_cast<__exception_ptr::__symbian_holder*>(__p._M_get())->_M_throw();
    __builtin_unreachable();
  }

  exception_ptr current_exception() noexcept
  {
    if (!__cxa_current_exception_type())
      return exception_ptr();
    try
      {
        try { throw; }
        catch (const XLeaveException& __e) { return make_exception_ptr(__e); }
        catch (const exception& __e)
          {
            const type_info& __t = typeid(__e);
#define S3_KEEP(T) if (__t == typeid(T)) return make_exception_ptr(static_cast<const T&>(__e));
            S3_KEEP(bad_alloc) S3_KEEP(bad_array_new_length) S3_KEEP(bad_cast) S3_KEEP(bad_typeid)
            S3_KEEP(bad_exception) S3_KEEP(bad_function_call) S3_KEEP(bad_weak_ptr) S3_KEEP(bad_any_cast)
            S3_KEEP(bad_optional_access) S3_KEEP(bad_variant_access) S3_KEEP(exception)
            S3_KEEP(logic_error) S3_KEEP(domain_error) S3_KEEP(invalid_argument) S3_KEEP(length_error)
            S3_KEEP(out_of_range) S3_KEEP(future_error)
            S3_KEEP(runtime_error) S3_KEEP(range_error) S3_KEEP(overflow_error) S3_KEEP(underflow_error)
            S3_KEEP(regex_error) S3_KEEP(system_error) S3_KEEP(ios_base::failure)
            S3_KEEP(filesystem::filesystem_error)
#undef S3_KEEP
            return make_exception_ptr(runtime_error(__e.what()));
          }
        catch (int __e) { return make_exception_ptr(__e); }
        catch (const char* __e) { return make_exception_ptr(__e); }
        catch (...) { return make_exception_ptr(bad_exception()); }
      }
    catch (...)
      { return exception_ptr(); }         // out of memory while copying
  }

  nested_exception::~nested_exception() noexcept = default;

  // shortcut: the runtime only says whether one is in flight, not how many
  int uncaught_exceptions() noexcept { return uncaught_exception() ? 1 : 0; }
}
