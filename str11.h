#ifndef STR11_H
#define STR11_H

#ifndef STR11_INTERNAL_DEF
   #define STR11_INTERNAL_DEF static
#endif

#ifndef STR11_DEF
   #define STR11_DEF
#endif

#ifndef STR11_NULL
   #define STR11_NULL ((void*)0)
#endif

// TODO: support C++ and C23 {}
#ifndef STR11_EMPTY
   #define STR11_EMPTY {0}
#endif

#ifndef STR11_CHAR_T
   #define STR11_CHAR_T char
#endif

#ifndef STR11_COMPARE_T
   #define STR11_COMPARE_T signed int
#endif

#ifndef STR11_SZ_T
   #define STR11_SZ_T int
#endif

#ifndef STR11_BOOL_T
   #define STR11_BOOL_T int
#endif

#ifndef STR11_ASSERT
   #if defined(STR11_DEFAULT_ASSERT_IMPL)
      #include <assert.h>
      #define STR11_ASSERT(condition) assert((condition))
   #else
      #define STR11_ASSERT(condition)
   #endif
#endif

typedef struct {
   const STR11_CHAR_T* data;
   STR11_SZ_T len;
} String;

typedef struct {
   STR11_SZ_T len;
   STR11_SZ_T cap;
} StringBuffer;

#ifndef STR11_FMT_ARG
   #define STR11_FMT_ARG(s) (int)(s).len, (s).data
#endif

#ifndef STR11_LITERAL
   #define STR11_LITERAL(s) (STR11_T){ .data = (s), .len = sizeof((s)) - 1 }
#endif

#ifndef STR11_BUF_LITERAL
   #define STR11_BUFFER_LITERAL(s) (STR11_T){ .data = (s), .len = sizeof((s)) - 1 }
#endif

STR11_DEF STR11_SZ_T str11_bytes_len(const STR11_CHAR_T* s);
STR11_DEF STR11_CHAR_T* str11_bytes_copy(STR11_CHAR_T* destination, const STR11_CHAR_T* source, STR11_SZ_T n);

#endif // STR11_H

#if defined(STR11_IMPL)
#undef STR11_IMPL

STR11_DEF STR11_SZ_T str11_bytes_len(const STR11_CHAR_T* s)
{
   STR11_SZ_T len = 0;
   while (*s++) {
      len++;
   }
   return len;
}

STR11_DEF STR11_CHAR_T* str11_bytes_copy(STR11_CHAR_T* destination, const STR11_CHAR_T* source, STR11_SZ_T n)
{
   for (STR11_SZ_T i = 0; i < n; i++) {
      destination[i] = source[i];
   }
   destination[n] = '\0';
   return destination;
}

#endif // STR11_IMPL
