// include/stddef.h
#ifndef _STDDEF_H
#define _STDDEF_H

/* Compiler-provided types for freestanding implementation */
typedef __SIZE_TYPE__        size_t;      // result of sizeof
typedef __PTRDIFF_TYPE__     ptrdiff_t;   // pointer difference
typedef __WCHAR_TYPE__       wchar_t;     // wide character

/* NULL pointer constant */
#define NULL ((void *)0)

/* offsetof macro - returns byte offset of a struct member */
#define offsetof(type, member) __builtin_offsetof(type, member)

#endif /* _STDDEF_H */