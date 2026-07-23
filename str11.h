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

STR11_DEF int str11_char_is_space(int c);
STR11_DEF STR11_SZ_T str11_bytes_len(const STR11_CHAR_T* s);
STR11_DEF STR11_CHAR_T* str11_bytes_copy(STR11_CHAR_T* destination, const STR11_CHAR_T* source, STR11_SZ_T n);

#if __STDC_VERSION__ >= 201112L
   #ifndef string_new
      #define string_new(s) _Generic((s), \
         STR11_CHAR_T*: string_from_bytes, \
         const STR11_CHAR_T*: string_from_bytes, \
         StringBuffer*: string_from_stringbuffer, \
         const StringBuffer*: string_from_stringbuffer)(s)
   #endif
#endif

STR11_DEF String string_from_bytes(const STR11_CHAR_T* s);
STR11_DEF String string_from_bytes_with_len(const STR11_CHAR_T* s, STR11_SZ_T len);
STR11_DEF String string_from_stringbuffer(const StringBuffer* s);

STR11_DEF STR11_SZ_T string_compare(String a, String b);
STR11_DEF STR11_BOOL_T string_equal(String a, String b);

STR11_DEF String string_substring(String s, STR11_SZ_T begin, STR11_SZ_T end);
STR11_DEF String string_substring_by_len(String s, STR11_SZ_T begin, STR11_SZ_T len);

#if __STDC_VERSION__ >= 201112L
   #ifndef string_find_left
      #define string_find_left(s, a) _Generic((s, a), \
         STR11_CHAR_T: string_find_char_left(s, a), \
         STR11_CHAR_T*: string_find_string_left(s, string_from_bytes(a)), \
         const STR11_CHAR_T*: string_find_string_left(s, string_from_bytes(a)), \
         StringBuffer*: string_find_string_left(s, string_from_stringbuffer(a)), \
         const StringBuffer*: string_find_string_left(s, string_from_stringbuffer(a)), \
         String: string_find_string_left(s, a))
   #endif

   #ifndef string_find
      #define string_find(s, a) string_find_left(s, a)
   #endif

   #ifndef string_find_right
      #define string_find_right(s, a) _Generic((s, a), \
         STR11_CHAR_T: string_find_char_right(s, a), \
         STR11_CHAR_T*: string_find_string_right(s, string_from_bytes(a)), \
         const STR11_CHAR_T*: string_find_string_right(s, string_from_bytes(a)), \
         StringBuffer*: string_find_string_right(s, string_from_stringbuffer(a)), \
         const StringBuffer*: string_find_string_right(s, string_from_stringbuffer(a)), \
         String: string_find_string_right(s, a))
   #endif
#endif

STR11_DEF STR11_SZ_T string_find_char_left(String s, STR11_CHAR_T c);
STR11_DEF STR11_SZ_T string_find_char_right(String s, STR11_CHAR_T c);
STR11_DEF STR11_SZ_T string_find_string_left(String s, String a);
STR11_DEF STR11_SZ_T string_find_string_right(String s, String a);
STR11_DEF STR11_BOOL_T string_has_prefix(String s, String prefix);
STR11_DEF STR11_BOOL_T string_has_suffix(String s, String suffix);

STR11_DEF String string_trim_prefix(String s, String prefix);
STR11_DEF String string_trim_suffix(String s, String suffix);
STR11_DEF String string_trim_fn(String s, int trim_fn(int c));
STR11_DEF String string_trim_fn_left(String s, int trim_fn(int c));
STR11_DEF String string_trim_fn_right(String s, int trim_fn(int c));
STR11_DEF String string_trim_space(String s);
STR11_DEF String string_trim_space_left(String s);
STR11_DEF String string_trim_space_right(String s);

STR11_DEF STR11_CHAR_T* string_bytes(String s, void* mem_alloc(STR11_SZ_T n_bytes));
STR11_DEF STR11_CHAR_T* stringbuffer_bytes(const StringBuffer* s);

#endif // STR11_H

#if defined(STR11_IMPL)
#undef STR11_IMPL

STR11_DEF int str11_char_is_space(int c)
{
   return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v';
}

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


STR11_DEF String string_from_bytes(const STR11_CHAR_T* s)
{
   return (String){ .data = s, .len = str11_bytes_len(s) };
}

STR11_DEF String string_from_bytes_with_len(const STR11_CHAR_T* s, STR11_SZ_T len)
{
   STR11_ASSERT(len >= 0);
   return (String){ .data = s, .len = len };
}

STR11_DEF String string_from_stringbuffer(const StringBuffer* s)
{
   if (!s) {
      return (String)STR11_EMPTY;
   }
   return (String){ .data = stringbuffer_bytes(s), .len = s->len };
}


STR11_DEF STR11_COMPARE_T string_compare(String a, String b)
{
   STR11_SZ_T min_len = a.len < b.len ? a.len : b.len;
   for (STR11_SZ_T i = 0; i < min_len; i++) {
      if (a.data[i] < b.data[i]) {
         return -1;
      } else if (a.data[i] > b.data[i]) {
         return 1;
      } else {
         continue;
      }
   }

   if (a.len < b.len) {
      return -1;
   } else if (a.len > b.len) {
      return 1;
   } else {
      return 0;
   }
}

STR11_DEF STR11_BOOL_T string_equal(String a, String b)
{
   return string_compare(a, b) == 0;
}

STR11_DEF String string_substring(String s, STR11_SZ_T begin, STR11_SZ_T end)
{
   STR11_ASSERT(begin >= 0 && begin < end && end <= s.len);
   return string_from_bytes_with_len(s.data + begin, end - begin);
}

STR11_DEF String string_substring_by_len(String s, STR11_SZ_T begin, STR11_SZ_T len)
{
   STR11_ASSERT(begin >= 0 && begin <= s.len);
   STR11_ASSERT(len >= 0 && len <= s.len);
   STR11_ASSERT(begin + len <= s.len);
   return string_from_bytes_with_len(s.data + begin, len);
}

STR11_DEF STR11_SZ_T string_find_char_left(String s, STR11_CHAR_T c)
{
   for (STR11_SZ_T i = 0; i < s.len; i++) {
      if (s.data[i] == c) {
         return i;
      }
   }
   return s.len;
}

STR11_DEF STR11_SZ_T string_find_char_right(String s, STR11_CHAR_T c)
{
   for (STR11_SZ_T i = s.len; i-- > 0;) {
      if (s.data[i] == c) {
         return i;
      }
   }
   return s.len;
}

STR11_DEF STR11_SZ_T string_find_string_left(String s, String a)
{
   for (STR11_SZ_T i = 0; i < (s.len - a.len + 1); i++) {
      String current = string_substring_by_len(s, i, a.len);
      if (string_equal(current, a)) {
         return i;
      }
   }
   return s.len;
}

STR11_DEF STR11_SZ_T string_find_string_right(String s, String a)
{
   for (STR11_SZ_T i = (s.len - a.len + 1); i-- > 0;) {
      String current = string_substring_by_len(s, i, a.len);
      if (string_equal(current, a)) {
         return i;
      }
   }
   return s.len;
}

STR11_DEF STR11_BOOL_T string_has_prefix(String s, String prefix)
{
   if (s.len < prefix.len) {
      return 0;
   }
   String current = string_substring(s, 0, prefix.len);
   return string_equal(current, prefix);
}

STR11_DEF STR11_BOOL_T string_has_suffix(String s, String suffix)
{
   if (s.len < suffix.len) {
      return 0;
   }
   String current = string_substring(s, s.len - suffix.len, s.len);
   return string_equal(current, suffix);
}

STR11_DEF String string_trim_prefix(String s, String prefix)
{
   if (!string_has_prefix(s, prefix)) {
      return s;
   }
   return string_substring(s, prefix.len, s.len);
}

STR11_DEF String string_trim_suffix(String s, String suffix)
{
   if (!string_has_suffix(s, suffix)) {
      return s;
   }
   return string_substring(s, 0, s.len - suffix.len);
}

STR11_DEF String string_trim_fn(String s, int trim_fn(int c))
{
   return string_trim_fn_left(string_trim_fn_right(s, trim_fn), trim_fn);
}

STR11_DEF String string_trim_fn_left(String s, int trim_fn(int c))
{
   for (STR11_SZ_T i = 0; i < s.len; i++) {
      if (!trim_fn(s.data[i])) {
         return string_substring(s, i, s.len);
      }
   }
   return (String)STR11_EMPTY;
}

STR11_DEF String string_trim_fn_right(String s, int trim_fn(int c))
{
   for (STR11_SZ_T i = s.len; i-- > 0;) {
      if (!trim_fn(s.data[i])) {
         return string_substring(s, 0, i + 1);
      }
   }
   return (String)STR11_EMPTY;
}

STR11_DEF String string_trim_space(String s)
{
   return string_trim_fn(s, str11_char_is_space);
}

STR11_DEF String string_trim_space_left(String s)
{
   return string_trim_fn_left(s, str11_char_is_space);
}

STR11_DEF String string_trim_space_right(String s)
{
   return string_trim_fn_right(s, str11_char_is_space);
}

STR11_DEF STR11_CHAR_T* string_bytes(String s, void* mem_alloc(STR11_SZ_T n_bytes))
{
   STR11_CHAR_T* result = (STR11_CHAR_T*)mem_alloc((STR11_SZ_T)sizeof(*s.data) * (s.len + 1));
   if (!result) {
      return STR11_NULL;
   }
   str11_bytes_copy(result, s.data, s.len);
   return result;
}

STR11_DEF STR11_CHAR_T* stringbuffer_bytes(const StringBuffer* s)
{
   if (!s) {
      return STR11_NULL;
   }
   return (char*)s + (STR11_SZ_T)sizeof(STR11_CHAR_T) * s->cap;
}

#endif // STR11_IMPL
