#include <e32std.h>
#include <f32file.h>
#include "log.h"

static TInt gFailures;

static void Write(const char* a, const char* b, bool aReset)
{
  RFs fs;
  if (fs.Connect() != KErrNone)
    return;
  RFile f;
  _LIT(KCard, "E:\\s3test.txt");
  _LIT(KPhone, "C:\\Data\\s3test.txt");
  const TDesC* names[2] = { &KCard, &KPhone };
  TInt e = KErrNotFound;
  for (TInt i = 0; i < 2 && e != KErrNone; ++i)
    {
      e = aReset ? f.Replace(fs, *names[i], EFileWrite) : f.Open(fs, *names[i], EFileWrite);
      if (e == KErrNotFound)
        e = f.Create(fs, *names[i], EFileWrite);
    }
  if (e == KErrNone)
    {
      TInt end = 0;
      f.Seek(ESeekEnd, end);
      f.Write(TPtrC8((const TUint8*)a));
      f.Write(TPtrC8((const TUint8*)b));
      f.Write(_L8("\r\n"));
      f.Flush();
      f.Close();
    }
  fs.Close();
}

void LogReset() { Write("s3test ", "start", true); }
void Log(const char* aText) { Write("", aText, false); }
void Check(const char* aName, bool aOk)
{
  if (!aOk)
    ++gFailures;
  Write(aOk ? "PASS " : "FAIL ", aName, false);
}
int Failures() { return gFailures; }
