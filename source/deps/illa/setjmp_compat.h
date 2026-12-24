#ifndef ILLA_SETJMP_COMPAT_H
#define ILLA_SETJMP_COMPAT_H

#include <setjmp.h>

// MinGW-w64 on x86_64 uses SEH-aware setjmp by default.  longjmp from a C
// library callback (libpng/libjpeg) can then try to unwind through frames
// without SEH metadata and crash.  Passing a null frame pointer makes the
// x86_64 CRT use the plain register/stack restore path instead.
#if defined(_WIN32) && defined(__x86_64__)
#define ILLA_SETJMP(buf) _setjmp((buf), nullptr)
#else
#define ILLA_SETJMP(buf) setjmp(buf)
#endif

#endif
