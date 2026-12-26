#include <e32std.h>
#include <sstream>
#include "s3dll.h"

namespace
{
  int counter = 40;
  struct Init { std::string text; Init() : text("constructed by the DLL's static initialiser") {} } init;
  class Square : public Shape
  {
  public:
    explicit Square(double s) : side(s) {}
    double Area() const override { return side * side; }
  private:
    double side;
  };
}

EXPORT_C int DllCounter() { return ++counter; }
EXPORT_C bool DllConstructed() { return init.text.size() == 43; }
EXPORT_C Shape* DllNewSquare(double aSide) { return new Square(aSide); }
EXPORT_C std::vector<std::string> DllSplit(const std::string& s, char sep)
{
  std::vector<std::string> out;
  std::istringstream in(s);
  for (std::string part; std::getline(in, part, sep);)
    out.push_back(part);
  return out;
}
EXPORT_C int DllApply(const std::function<int(int)>& f, int v) { return f(v); }
EXPORT_C void DllThrow(int aKind)
{
  if (aKind == 0)
    throw DllError("from the dll", 77);
  if (aKind == 1)
    std::vector<int>(3).at(9);
  throw 5;
}
EXPORT_C void DllLeaveL(int aError) { User::Leave(aError); }
