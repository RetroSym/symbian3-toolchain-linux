// C99 maths functions that Open C does not have.
#include <math.h>

extern "C" double log2(double x)
{
  if (!(x > 0) || __builtin_isinf(x))
    return log(x);                      // nan, -inf or inf, same as log2
  int e;
  double m = frexp(x, &e);              // x = m * 2^e, 0.5 <= m < 1
  if (m == 0.5)
    return e - 1;                       // exact for powers of two
  return e + log(m) * 1.4426950408889634074;
}

// shortcut: about 1e-13 relative error off the integers, use a Lanczos sum if more is needed
extern "C" double tgamma(double x)
{
  if (x == 0)
    return 1 / x;
  if (x == floor(x))
    {
      if (x < 0)
        return __builtin_nan("");
      if (x <= 171)
        {
          double r = 1;
          for (double i = 2; i < x; i += 1)
            r *= i;
          return r;
        }
    }
  int sign = 1;
  double r = exp(lgamma_r(x, &sign));
  return sign < 0 ? -r : r;
}
