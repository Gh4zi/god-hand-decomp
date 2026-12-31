/* The C++ library: what a string does with its characters. */
#ifndef __STRING_CHAR_TRAITS__
#define __STRING_CHAR_TRAITS__

#include <string.h>

extern "C++" {

template <class charT>
struct string_char_traits;

template <>
struct string_char_traits<char> {
    typedef char char_type;

    static void assign(char_type &c1, const char_type &c2) { c1 = c2; }
    static bool eq(const char_type &c1, const char_type &c2) { return c1 == c2; }
    static bool ne(const char_type &c1, const char_type &c2) { return !(c1 == c2); }
    static bool lt(const char_type &c1, const char_type &c2) { return c1 < c2; }
    static char_type eos() { return 0; }

    static int compare(const char_type *s1, const char_type *s2, size_t n) { return memcmp(s1, s2, n); }
    static size_t length(const char_type *s) { return strlen(s); }
    static char_type *copy(char_type *s1, const char_type *s2, size_t n) { return (char_type *)memcpy(s1, s2, n); }
    static char_type *move(char_type *s1, const char_type *s2, size_t n) { return (char_type *)memmove(s1, s2, n); }
    static char_type *set(char_type *s1, const char_type &c, size_t n) { return (char_type *)memset(s1, c, n); }
};

} // extern "C++"

#endif
