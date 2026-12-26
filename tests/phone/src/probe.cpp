// One small runtime check per process: "s3test.exe 3" runs probe 3; "s3test.exe s3qt.exe" starts that
// program and logs how it ended.
#include <e32base.h>
#include "log.h"

#define STEP(...) do { __VA_ARGS__; Log("     " #__VA_ARGS__); } while (0)

static void P1() { for (TInt i = -1; i > -4; --i) { TRAPD(e, User::Leave(i)); Check("three leaves in a row", e == i); } }
// GetReason() here instead of Reason() hangs the thread: only the TRAP that ends the leave may call it.
static void P2()
{
  bool ok = false;
  TRAPD(e, { try { User::Leave(-2); } catch (XLeaveException& x) { STEP(ok = x.Reason() == -2); throw; } });
  Check("leave, catch, rethrow", ok && e == -2);
}
static void P3() { TRAPD(e, { try { User::Leave(-3); } catch (...) { Log("     in catch"); throw; } }); Check("leave, catch all, rethrow", e == -3); }
static void P4()
{
  bool ok = false;
  try { throw XLeaveException(-4); } catch (XLeaveException& x) { Log("     in catch"); ok = x.Reason() == -4; }
  Check("XLeaveException thrown by hand", ok);
}
struct Guard { int& o; ~Guard() { o = 1; } };
static void P5() { int o = 0; TRAPD(e, { Guard g = { o }; User::Leave(-5); }); Check("leave runs destructors", e == -5 && o == 1); }
static void P6()
{
  int n = 0;
  try { try { throw 6; } catch (int) { ++n; throw; } } catch (int v) { n += v; }
  Check("int rethrown", n == 7);
}
static void P7() { TRAPD(e, { try { throw 1; } catch (int) {} }); Check("exception inside TRAP", e == 0); }
bool RunProbe(const TDesC& aArgs)
{
  static void (*const probes[])() = { P1, P2, P3, P4, P5, P6, P7 };
  TInt n = 0;
  if (TLex(aArgs).Val(n) == KErrNone && n > 0 && n <= TInt(sizeof(probes) / sizeof(probes[0])))
    {
      TBuf8<32> t;
      t.Format(_L8("-- probe %d"), n);
      Log((const char*)t.PtrZ());
      probes[n - 1]();
      return true;
    }
  if (aArgs.Length() < 5)
    return false;
  RProcess p;
  TInt r = p.Create(aArgs, KNullDesC);
  TBuf8<96> t;
  if (r == KErrNone)
    {
      TRequestStatus done;
      p.Logon(done);
      p.Resume();
      User::WaitForRequest(done);
      t.Copy(p.ExitCategory());
      t.AppendFormat(_L8(" type %d reason %d"), p.ExitType(), p.ExitReason());
    }
  else
    t.Format(_L8("cannot start: %d"), r);
  Log((const char*)t.PtrZ());
  return true;
}
