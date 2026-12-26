// Appends lines to E:\s3test.txt (C:\Data\s3test.txt without an E: drive).
#ifndef S3_LOG_H
#define S3_LOG_H
void LogReset();
void Log(const char* aText);                 // one line
void Check(const char* aName, bool aOk);     // "PASS name" or "FAIL name"
int Failures();
#endif
