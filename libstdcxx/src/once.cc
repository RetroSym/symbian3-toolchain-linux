// __gthread_once() for libstdc++. The phone's pthread_once() is not used because the function run
// here may throw (std::call_once then has to allow another try) and may itself call __gthread_once().
#include <pthread.h>

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;

enum { KRunning = 0x51, KDone = 0x52 };       // anything else: not started

static void Finish(volatile int* aState, int aValue)
{
  pthread_mutex_lock(&lock);
  *aState = aValue;
  pthread_cond_broadcast(&changed);
  pthread_mutex_unlock(&lock);
}

extern "C" int __symbian_once(pthread_once_t* aOnce, void (*aFunction)(void))
{
  static_assert(sizeof(pthread_once_t) >= sizeof(int), "pthread_once_t is too small");
  volatile int* state = reinterpret_cast<volatile int*>(aOnce);
  if (__atomic_load_n(state, __ATOMIC_ACQUIRE) == KDone)
    return 0;
  pthread_mutex_lock(&lock);
  while (*state == KRunning)
    pthread_cond_wait(&changed, &lock);
  bool mine = *state != KDone;
  if (mine)
    *state = KRunning;
  pthread_mutex_unlock(&lock);
  if (mine)
    {
      try { aFunction(); }
      catch (...) { Finish(state, 0); throw; }
      Finish(state, KDone);
    }
  return 0;
}
