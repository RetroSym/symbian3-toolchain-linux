// Clocks for std::chrono.

// Milliseconds since start-up for std::chrono::steady_clock. The kernel's counter is 32 bits and
// wraps after 49.7 days, so the upper half is kept here.
// shortcut: a wrap is missed if the program does not read the clock for 24 days; then time stands
// still instead of going back. Switch to User::FastCounter() if finer than 1 ms is needed.
#include <e32std.h>
#include <e32atomics.h>

extern "C" long long __symbian_ticks()
{
  static volatile TUint64 last;
  TUint64 seen = __e32_atomic_load_acq64(&last);
  for (;;)
    {
      TUint32 ticks = User::NTickCount();
      TInt32 step = TInt32(ticks - TUint32(seen));
      TUint64 now = seen == 0 ? ticks : seen + (step > 0 ? step : 0);
      if (__e32_atomic_cas_ord64(&last, &seen, now))
        return now;
    }
}

// Microseconds since 1970, UTC, for system_clock: Open C's clock_gettime() counts whole seconds.
extern "C" long long __symbian_utc()
{
  TTime now;
  now.UniversalTime();
  return now.Int64() - 0x00dcddb30f2f8000LL;     // Symbian counts from the year 0
}
