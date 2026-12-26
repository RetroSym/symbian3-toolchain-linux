#ifndef S3DLL_H
#define S3DLL_H
#include <e32def.h>
#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

struct DllError : std::runtime_error      // thrown in the DLL, caught in the exe
{
  DllError(const std::string& s, int c) : std::runtime_error(s), code(c) {}
  int code;
};

class Shape
{
public:
  virtual ~Shape() {}
  virtual double Area() const = 0;
};

IMPORT_C int DllCounter();                                   // writable static data
IMPORT_C bool DllConstructed();                              // static constructor ran
IMPORT_C Shape* DllNewSquare(double aSide);                  // virtual calls, dynamic_cast
IMPORT_C std::vector<std::string> DllSplit(const std::string& s, char sep);
IMPORT_C int DllApply(const std::function<int(int)>& f, int v);
IMPORT_C void DllThrow(int aKind);                           // 0 DllError, 1 out_of_range, 2 int
IMPORT_C void DllLeaveL(int aError);
#endif
