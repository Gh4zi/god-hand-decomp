/* The C++ library: the functions of basic_string that are not in its class. The two conditions of replace() name the file and the line
   they had in the library. */
#include <assert.h>

extern "C++" {

template <class charT, class traits, class Allocator>
inline void *basic_string<charT, traits, Allocator>::Rep::operator new(size_t s, size_t extra) {
    return Allocator::allocate(s + extra * sizeof(charT));
}

template <class charT, class traits, class Allocator>
inline void basic_string<charT, traits, Allocator>::Rep::operator delete(void *ptr) {
    Allocator::deallocate(ptr, sizeof(Rep) + reinterpret_cast<Rep *>(ptr)->res * sizeof(charT));
}

/* the next power of two, at least 16 */
template <class charT, class traits, class Allocator>
inline size_t basic_string<charT, traits, Allocator>::Rep::frob_size(size_t s) {
    size_t i = 16;
    while (i < s) i *= 2;
    return i;
}

template <class charT, class traits, class Allocator>
inline basic_string<charT, traits, Allocator>::Rep *basic_string<charT, traits, Allocator>::Rep::create(size_t extra) {
    extra = frob_size(extra + 1);
    Rep *p = new (extra) Rep;
    p->res = extra;
    p->ref = 1;
    p->selfish = false;
    return p;
}

template <class charT, class traits, class Allocator>
charT *basic_string<charT, traits, Allocator>::Rep::clone() {
    Rep *p = Rep::create(len);
    p->copy(0, data(), len);
    p->len = len;
    return p->data();
}

template <class charT, class traits, class Allocator>
inline bool basic_string<charT, traits, Allocator>::Rep::excess_slop(size_t s, size_t r) {
    return 2 * (s <= 16 ? 16 : s) < r;
}

template <class charT, class traits, class Allocator>
inline void basic_string<charT, traits, Allocator>::Rep::copy(size_t pos, const charT *s, size_t n) {
    if (n) traits::copy(data() + pos, s, n);
}

template <class charT, class traits, class Allocator>
inline void basic_string<charT, traits, Allocator>::Rep::move(size_t pos, const charT *s, size_t n) {
    if (n) traits::move(data() + pos, s, n);
}

template <class charT, class traits, class Allocator>
inline void basic_string<charT, traits, Allocator>::Rep::set(size_t pos, const charT c, size_t n) {
    traits::set(data() + pos, c, n);
}

template <class charT, class traits, class Allocator>
inline bool basic_string<charT, traits, Allocator>::check_realloc(size_type s) const {
    s += sizeof(charT);
    rep()->selfish = false;
    return (rep()->ref > 1 || s > capacity() || Rep::excess_slop(s, capacity()));
}

template <class charT, class traits, class Allocator>
void basic_string<charT, traits, Allocator>::alloc(size_type size, bool save) {
    if (!check_realloc(size)) return;

    Rep *p = Rep::create(size);

    if (save) {
        p->copy(0, data(), length());
        p->len = length();
    } else {
        p->len = 0;
    }
    repup(p);
}

#define OUTOFRANGE(cond) assert(!(cond))
#define LENGTHERROR(cond) assert(!(cond))

template <class charT, class traits, class Allocator>
basic_string<charT, traits, Allocator> &basic_string<charT, traits, Allocator>::replace(size_type pos1, size_type n1, const basic_string &str, size_type pos2, size_type n2) {
    const size_t len2 = str.length();

    if (pos1 == 0 && n1 >= length() && pos2 == 0 && n2 >= len2) return operator=(str);

    OUTOFRANGE(pos2 > len2);

    if (n2 > len2 - pos2) n2 = len2 - pos2;

    return replace(pos1, n1, str.data() + pos2, n2);
}

template <class charT, class traits, class Allocator>
basic_string<charT, traits, Allocator> &basic_string<charT, traits, Allocator>::replace(size_type pos, size_type n1, const charT *s, size_type n2) {
    const size_type len = length();
#line 156 "C:/usr/local/sce/ee/gcc/include/g++-2/std/bastring.cc"
    OUTOFRANGE(pos > len);
    if (n1 > len - pos)
        n1 = len - pos;
    LENGTHERROR(len - n1 > max_size () - n2);
    size_type newlen = len - n1 + n2;

    if (check_realloc(newlen)) {
        Rep *p = Rep::create(newlen);
        p->copy(0, data(), pos);
        p->copy(pos + n2, data() + pos + n1, len - (pos + n1));
        p->copy(pos, s, n2);
        repup(p);
    } else {
        rep()->move(pos + n2, data() + pos + n1, len - (pos + n1));
        rep()->copy(pos, s, n2);
    }
    rep()->len = newlen;

    return *this;
}

template <class charT, class traits, class Allocator>
basic_string<charT, traits, Allocator>::size_type basic_string<charT, traits, Allocator>::rfind(charT c, size_type pos) const {
    if (1 > length()) return npos;

    size_type xpos = length() - 1;
    if (xpos > pos) xpos = pos;

    for (++xpos; xpos-- > 0;)
        if (traits::eq(data()[xpos], c)) return xpos;
    return npos;
}

template <class charT, class traits, class Allocator>
basic_string<charT, traits, Allocator>::Rep basic_string<charT, traits, Allocator>::nilRep = {0, 0, 1, false};

} // extern "C++"
