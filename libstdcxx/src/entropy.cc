// Random bytes for std::random_device, from Symbian's own generator.
#include <e32math.h>
#include <unistd.h>

extern "C" int getentropy(void* buffer, size_t length)
{
  if (length > 256)
    return -1;
  TPtr8 out(static_cast<TUint8*>(buffer), length, length);
  Math::Random(out);
  return 0;
}
