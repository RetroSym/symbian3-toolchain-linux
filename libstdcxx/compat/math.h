#include_next <math.h>
#if defined(__cplusplus) && !defined(SYMBIAN3_COMPAT_MATH)
#define SYMBIAN3_COMPAT_MATH
// long double is the same as double on ARM. The SDK aliases the ...l functions with macros, which
// breaks std::sinl and friends; the phone has no log2, nan or tgamma. Real functions replace both.
#undef acosl
#undef acoshl
#undef asinl
#undef asinhl
#undef atanl
#undef atanhl
#undef cbrtl
#undef ceill
#undef cosl
#undef coshl
#undef erfl
#undef erfcl
#undef expl
#undef exp2l
#undef expm1l
#undef floorl
#undef lgammal
#undef logl
#undef log10l
#undef log1pl
#undef logbl
#undef nearbyintl
#undef rintl
#undef roundl
#undef sinl
#undef sinhl
#undef sqrtl
#undef tanl
#undef tanhl
#undef atan2l
#undef fminl
#undef fmodl
#undef hypotl
#undef nextafterl
#undef powl
#undef remainderl
#undef frexpl
#undef nexttoward
#undef nexttowardl
#undef ldexpl
#undef ldexpf
#undef scalbnl
#undef lrintl
#undef lroundl
#undef llrintl
#undef llroundl
#undef fmal
#undef modfl
#undef remquol
#undef log2
#undef log2f
#undef log2l
#undef nan
#undef nanf
#undef nanl
#undef tgamma
#undef tgammaf
#undef tgammal
extern "C" {
inline long double acosl(long double x) { return acos((double)x); }
inline long double acoshl(long double x) { return acosh((double)x); }
inline long double asinl(long double x) { return asin((double)x); }
inline long double asinhl(long double x) { return asinh((double)x); }
inline long double atanl(long double x) { return atan((double)x); }
inline long double atanhl(long double x) { return atanh((double)x); }
inline long double cbrtl(long double x) { return cbrt((double)x); }
inline long double ceill(long double x) { return ceil((double)x); }
inline long double cosl(long double x) { return cos((double)x); }
inline long double coshl(long double x) { return cosh((double)x); }
inline long double erfl(long double x) { return erf((double)x); }
inline long double erfcl(long double x) { return erfc((double)x); }
inline long double expl(long double x) { return exp((double)x); }
inline long double exp2l(long double x) { return exp2((double)x); }
inline long double expm1l(long double x) { return expm1((double)x); }
inline long double floorl(long double x) { return floor((double)x); }
inline long double lgammal(long double x) { return lgamma((double)x); }
inline long double logl(long double x) { return log((double)x); }
inline long double log10l(long double x) { return log10((double)x); }
inline long double log1pl(long double x) { return log1p((double)x); }
inline long double logbl(long double x) { return logb((double)x); }
inline long double nearbyintl(long double x) { return nearbyint((double)x); }
inline long double rintl(long double x) { return rint((double)x); }
inline long double roundl(long double x) { return round((double)x); }
inline long double sinl(long double x) { return sin((double)x); }
inline long double sinhl(long double x) { return sinh((double)x); }
inline long double sqrtl(long double x) { return sqrt((double)x); }
inline long double tanl(long double x) { return tan((double)x); }
inline long double tanhl(long double x) { return tanh((double)x); }
inline long double atan2l(long double x, long double y) { return atan2((double)x, (double)y); }
inline long double fminl(long double x, long double y) { return fmin((double)x, (double)y); }
inline long double fmodl(long double x, long double y) { return fmod((double)x, (double)y); }
inline long double hypotl(long double x, long double y) { return hypot((double)x, (double)y); }
inline long double nextafterl(long double x, long double y) { return nextafter((double)x, (double)y); }
inline long double powl(long double x, long double y) { return pow((double)x, (double)y); }
inline long double remainderl(long double x, long double y) { return remainder((double)x, (double)y); }
inline float ldexpf(float x, int e) { return scalbnf(x, e); }
inline long double frexpl(long double x, int* e) { return frexp((double)x, e); }
inline long double ldexpl(long double x, int e) { return scalbn((double)x, e); }
inline long double scalbnl(long double x, int e) { return scalbn((double)x, e); }
inline double nexttoward(double x, long double y) { return nextafter(x, (double)y); }
inline long double nexttowardl(long double x, long double y) { return nextafter((double)x, (double)y); }
inline long lrintl(long double x) { return lrint((double)x); }
inline long lroundl(long double x) { return lround((double)x); }
inline long long llrintl(long double x) { return llrint((double)x); }
inline long long llroundl(long double x) { return llround((double)x); }
inline long double fmal(long double x, long double y, long double z) { return fma((double)x, (double)y, (double)z); }
inline long double modfl(long double x, long double* i) { double d; double r = modf((double)x, &d); *i = d; return r; }
inline long double remquol(long double x, long double y, int* q) { return remquo((double)x, (double)y, q); }
inline double nan(const char*) { return __builtin_nan(""); }
inline float nanf(const char*) { return __builtin_nanf(""); }
inline long double nanl(const char*) { return __builtin_nanl(""); }
double log2(double);      // libstdcxx/src/c99math.cc
double tgamma(double);
inline float log2f(float x) { return (float)log2(x); }
inline long double log2l(long double x) { return log2((double)x); }
inline float tgammaf(float x) { return (float)tgamma(x); }
inline long double tgammal(long double x) { return tgamma((double)x); }
}
#endif
