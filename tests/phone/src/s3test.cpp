#include <e32base.h>
#include <e32std.h>
#include <algorithm>
#include <any>
#include <array>
#include <atomic>
#include <bitset>
#include <charconv>
#include <chrono>
#include <complex>
#include <condition_variable>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <future>
#include <iomanip>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <numeric>
#include <optional>
#include <random>
#include <regex>
#include <set>
#include <shared_mutex>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <tuple>
#include <unordered_map>
#include <variant>
#include <vector>
#include "log.h"
#include "s3dll.h"

using namespace std::chrono_literals;

static void Containers()
{
  std::vector<int> v(1000);
  std::iota(v.begin(), v.end(), 0);
  std::shuffle(v.begin(), v.end(), std::mt19937(7));
  std::sort(v.begin(), v.end());
  Check("vector, sort", std::is_sorted(v.begin(), v.end()) && v[999] == 999);
  std::map<std::string, int> m{{"b", 2}, {"a", 1}};
  std::unordered_map<std::string, int> u(m.begin(), m.end());
  Check("map, unordered_map", m.begin()->first == "a" && u.at("b") == 2);
  std::deque<int> d{1, 2, 3};
  std::list<int> l(d.rbegin(), d.rend());
  std::set<int> s(l.begin(), l.end());
  Check("deque, list, set", l.front() == 3 && *s.begin() == 1);
  std::optional<int> o = 4;
  std::variant<int, std::string> w = std::string("x");
  std::any a = 2.5;
  Check("optional, variant, any", *o == 4 && std::get<1>(w) == "x" && std::any_cast<double>(a) == 2.5);
  auto p = std::make_shared<int>(3);
  std::weak_ptr<int> weak = p;
  auto q = p;
  bool two = p.use_count() == 2;
  p.reset();
  q.reset();
  Check("shared_ptr, weak_ptr", two && weak.expired());
}

static void Text()
{
  std::ostringstream os;
  os << std::hex << 255 << ' ' << std::dec << std::fixed << std::setprecision(3) << 3.14159 << ' ' << 1234567890123LL;
  Check("ostringstream", os.str() == "ff 3.142 1234567890123");
  double x = 0;
  std::istringstream("2.75") >> x;
  Check("istringstream", x == 2.75);
  Check("to_string, stod, stoll", std::to_string(-42) == "-42" && std::stod("1e3") == 1000.0 && std::stoll("9000000000") == 9000000000LL);
  char buf[32];
  auto r = std::to_chars(buf, buf + 32, 0.1);
  double back = 0;
  std::from_chars(buf, r.ptr, back);
  Check("to_chars, from_chars", std::string(buf, r.ptr) == "0.1" && back == 0.1);
  std::wstring ws = L"wide";
  std::u16string u16 = u"\u20ac";
  Check("wstring, u16string", ws.size() == 4 && u16[0] == 0x20ac);
  std::smatch m;
  std::string s = "phone 808 test";
  Check("regex", std::regex_search(s, m, std::regex("([0-9]+)")) && m[1] == "808");
  std::time_t t = 0;
  Check("put_time", (std::ostringstream() << std::put_time(std::gmtime(&t), "%Y")).str() == "1970");
}

static void Maths()
{
  Check("cmath", std::abs(std::log2(8.0) - 3) < 1e-12 && std::abs(std::tgamma(5.0) - 24) < 1e-9
                 && std::abs(std::sin(1.0) - 0.8414709848078965) < 1e-15 && std::isnan(std::nan("")));
  Check("long double", std::abs(std::sqrt(2.0L) - 1.4142135623730951L) < 1e-15L);
  std::complex<double> c = std::exp(std::complex<double>(0, 3.141592653589793));
  Check("complex", std::abs(c.real() + 1) < 1e-12);
  std::random_device rd;
  unsigned a = rd(), b = rd(), d = rd();
  Check("random_device", a != b || b != d);
}

static std::atomic<int> gHits;
static thread_local int tValue = 5;
struct Slow { Slow() { std::this_thread::sleep_for(20ms); ++gHits; } };
static void Once() { static Slow s; }

static void Threads()
{
  std::atomic<int> n{0};
  std::atomic<long long> wide{0};
  int plain = 0;
  std::mutex m;
  std::vector<std::thread> t;
  for (int i = 0; i < 4; ++i)
    t.emplace_back([&] {
      for (int k = 0; k < 2000; ++k)
        { ++n; wide += 3000000000LL; std::lock_guard<std::mutex> g(m); ++plain; }
    });
  for (auto& x : t) x.join();
  Check("thread, atomic, mutex", n == 8000 && plain == 8000);
  Check("64-bit atomic", wide == 24000000000000LL);

  tValue = 9;
  int seen = 0;
  std::thread([&] { seen = tValue; tValue = 1; }).join();
  Check("thread_local", seen == 5 && tValue == 9);

  std::thread a(Once), b(Once);
  a.join(); b.join();
  Check("static local, one constructor run", gHits == 1);

  std::condition_variable cv;
  bool ready = false;
  std::thread w([&] { std::this_thread::sleep_for(30ms); { std::lock_guard<std::mutex> g(m); ready = true; } cv.notify_one(); });
  {
    std::unique_lock<std::mutex> g(m);
    Check("condition_variable", cv.wait_for(g, 5s, [&] { return ready; }));
  }
  w.join();
  {
    std::unique_lock<std::mutex> g(m);
    auto t0 = std::chrono::steady_clock::now();
    int wakes = 0;
    while (cv.wait_until(g, t0 + 100ms) == std::cv_status::no_timeout && wakes < 50) ++wakes;
    auto took = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
    Log(("   100 ms wait took " + std::to_string(took) + " ms, early wakes " + std::to_string(wakes)).c_str());
    Check("wait_until timeout, steady_clock", took >= 100 && took < 1000);
    auto s0 = std::chrono::system_clock::now();
    t0 = std::chrono::steady_clock::now();
    std::this_thread::sleep_for(500ms);
    took = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
    auto wall = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now() - s0).count();
    Log(("   500 ms sleep: steady " + std::to_string(took) + " ms, system " + std::to_string(wall) + " ms").c_str());
    Check("sleep_for, clocks agree", took >= 490 && took < 1000 && wall > took - 50 && wall < took + 50);
  }
  std::shared_timed_mutex rw;
  { std::shared_lock<std::shared_timed_mutex> r1(rw), r2(rw, std::try_to_lock); Check("shared_mutex", r2.owns_lock()); }
  Check("async, future", std::async(std::launch::async, [] { return 6 * 7; }).get() == 42);
  bool caught = false;
  auto bad = std::async(std::launch::async, []() -> int { throw std::out_of_range("far"); });
  try { bad.get(); } catch (const std::out_of_range& e) { caught = std::string(e.what()) == "far"; }
  Check("exception carried between threads", caught);
}

// Races that show up only now and then. The last "stress" line in the log names a test that hangs.
static void Stress()
{
  Log("   stress: condition_variable");
  std::mutex m;
  std::condition_variable cv;
  int turn = 0;
  std::thread other([&] {
    for (int i = 0; i < 500; ++i)
      { std::unique_lock<std::mutex> g(m); cv.wait(g, [&] { return turn == 1; }); turn = 0; cv.notify_one(); }
  });
  for (int i = 0; i < 500; ++i)
    { std::unique_lock<std::mutex> g(m); turn = 1; cv.notify_one(); cv.wait(g, [&] { return turn == 0; }); }
  other.join();
  Check("condition_variable x500", true);

  Log("   stress: call_once");
  int runs = 0;
  for (int i = 0; i < 100; ++i)
    {
      std::once_flag outer, inner;
      std::atomic<int> n{0};
      auto f = [&] { std::call_once(outer, [&] { std::call_once(inner, [&] { ++n; }); std::this_thread::yield(); }); };
      std::thread a(f), b(f);
      a.join(); b.join();
      runs += n;
    }
  Check("call_once x100, nested", runs == 100);
  std::once_flag retry;
  int tries = 0;
  for (int i = 0; i < 3; ++i)
    try { std::call_once(retry, [&] { if (++tries == 1) throw 1; }); } catch (int) {}
  Check("call_once retries after a throw", tries == 2);

  Log("   stress: async");
  int sum = 0;
  for (int i = 0; i < 200; ++i)
    sum += std::async(std::launch::async, [i] { return i; }).get();
  Check("async x200", sum == 19900);
  Log("   stress: async that throws");
  int caught = 0;
  for (int i = 0; i < 200; ++i)
    try { std::async(std::launch::async, []() -> int { throw std::out_of_range("far"); }).get(); }
    catch (const std::out_of_range&) { ++caught; }
  Check("async that throws x200", caught == 200);
}

struct Custom { int v; };

static void Exceptions()
{
  bool ok = false;
  try { std::vector<int>().at(1); } catch (const std::out_of_range&) { ok = true; }
  Check("throw from the library", ok);
  int order = 0;
  struct Guard { int& o; ~Guard() { o = 1; } };
  try { Guard g{order}; throw Custom{3}; } catch (const Custom& c) { ok = c.v == 3 && order == 1; }
  Check("custom type, destructors run", ok);
  std::exception_ptr p = std::make_exception_ptr(Custom{8});
  ok = false;
  try { std::rethrow_exception(p); } catch (const Custom& c) { ok = c.v == 8; }
  Check("make_exception_ptr", ok);
  ok = false;
  try { try { throw std::runtime_error("in"); } catch (...) { std::throw_with_nested(std::logic_error("out")); } }
  catch (const std::exception& e)
    { try { std::rethrow_if_nested(e); } catch (const std::runtime_error& i) { ok = std::string(i.what()) == "in"; } }
  Check("nested exceptions", ok);
  Shape* s = DllNewSquare(1);
  Check("dynamic_cast, typeid", dynamic_cast<Shape*>(s) == s && typeid(*s) != typeid(Shape));
  delete s;

  TRAPD(e1, User::Leave(-7));
  Check("TRAP, Leave", e1 == -7);
  ok = false;
  TRAPD(e8, { try { User::Leave(-8); } catch (XLeaveException& x) { ok = x.Reason() == -8; throw; } });
  Check("Leave seen by catch, rethrown", ok && e8 == -8);
  std::exception_ptr leave;
  TRAPD(e4, { try { User::Leave(-10); } catch (...) { leave = std::current_exception(); throw; } });
  TRAPD(e5, std::rethrow_exception(leave));
  Check("Leave kept in an exception_ptr", e4 == -10 && e5 == -10);
  order = 0;
  TRAPD(e2, { Guard g{order}; User::Leave(-9); });
  Check("Leave runs destructors", e2 == -9 && order == 1);
  TRAPD(e3, { try { throw 1; } catch (int) {} });
  Check("exception inside TRAP", e3 == 0);
  ok = false;
  try { ::operator delete(::operator new(0x30000000)); } catch (const std::bad_alloc&) { ok = true; }
  Check("bad_alloc", ok);
}

static void Files()
{
  namespace fs = std::filesystem;
  std::error_code ec;
  fs::path dir = "C:\\Data\\s3testdir";
  fs::remove_all(dir, ec);
  Check("create_directory", fs::create_directory(dir, ec) && fs::is_directory(dir, ec));
  fs::path f = dir / "a.txt";
  { std::ofstream o(f); o << "line one\nline two\n"; }
  std::ifstream in(f);
  std::string l1, l2;
  std::getline(in, l1); std::getline(in, l2);
  in.close();
  Check("ofstream, ifstream", l1 == "line one" && l2 == "line two");
  int count = 0;
  for (auto it = fs::directory_iterator(dir, ec); !ec && it != fs::directory_iterator(); it.increment(ec)) ++count;
  Check("directory_iterator", !ec && count == 1);
  Check("file_size, rename", fs::file_size(f, ec) == 18 && (fs::rename(f, dir / "b.txt", ec), fs::exists(dir / "b.txt", ec)));
  Check("path parts", (dir / "b.txt").extension() == ".txt");
  Check("remove_all", fs::remove_all(dir, ec) == 2 && !fs::exists(dir, ec));
}

static void Dll()
{
  Check("dll static data", DllCounter() == 41 && DllCounter() == 42);
  Check("dll static constructor", DllConstructed());
  std::unique_ptr<Shape> s(DllNewSquare(3));
  Check("dll virtual call", s->Area() == 9.0);
  auto parts = DllSplit("a,bb,ccc", ',');
  Check("dll vector<string>", parts.size() == 3 && parts[2] == "ccc");
  int k = 10;
  Check("dll std::function", DllApply([&](int v) { return v + k; }, 5) == 15);
  bool ok = false;
  try { DllThrow(0); } catch (const DllError& e) { ok = e.code == 77 && std::string(e.what()) == "from the dll"; } catch (...) {}
  Check("dll throws its own type", ok);
  ok = false;
  try { DllThrow(1); } catch (const std::exception&) { ok = true; } catch (...) {}
  Check("dll throws a standard type", ok);
  ok = false;
  try { DllThrow(2); } catch (int v) { ok = v == 5; } catch (...) {}
  Check("dll throws an int", ok);
  TRAPD(e, DllLeaveL(-12));
  Check("dll leave", e == -12);
}

static void Run(const char* name, void (*f)())
{
  Log((std::string("== ") + name).c_str());
  try { f(); }
  catch (const std::exception& e) { Check((std::string(name) + " threw " + e.what()).c_str(), false); }
  catch (...) { Check((std::string(name) + " threw something").c_str(), false); }
}

static void Start(const TDesC& aExe, const char* aName)
{
  RProcess p;
  TInt r = p.Create(aExe, KNullDesC);
  if (r == KErrNone)
    {
      TRequestStatus done, timer;
      RTimer t;
      t.CreateLocal();
      p.Logon(done);
      t.After(timer, 40000000);
      p.Resume();
      User::WaitForRequest(done, timer);
      r = done == KRequestPending ? KErrTimedOut : p.ExitType() == EExitKill ? p.ExitReason() : KErrDied;
      if (done == KRequestPending)
        { p.LogonCancel(done); User::WaitForRequest(done); p.Kill(KErrTimedOut); }
      else
        { t.Cancel(); User::WaitForRequest(timer); }
      if (r == KErrDied)
        Log((std::string(aName) + " panic " + std::to_string(p.ExitReason())).c_str());
      t.Close();
      p.Close();
    }
  Check((std::string(aName) + " exit code " + std::to_string(r)).c_str(), r == 0);
}

bool RunProbe(const TDesC& aArgs);           // probe.cpp

TInt E32Main()
{
  CTrapCleanup* cleanup = CTrapCleanup::New();
  TBuf<64> args;
  if (User::CommandLineLength() < args.MaxLength())
    User::CommandLine(args);
  if (RunProbe(args))
    return 0;
  LogReset();
  Run("containers", Containers);
  Run("text", Text);
  Run("maths", Maths);
  Run("threads", Threads);
  Run("stress", Stress);
  Run("exceptions", Exceptions);
  Run("files", Files);
  Run("dll", Dll);
  Log("== opengl");
  Start(_L("s3gl.exe"), "s3gl");
  Log("== qt");
  Start(_L("s3qt.exe"), "s3qt");
  Log((std::string("DONE, failures: ") + std::to_string(Failures())).c_str());
  delete cleanup;
  return Failures();
}
