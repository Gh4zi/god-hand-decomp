/* The C++ library: the types behind an iterator, given as a null pointer, and its kind. */
#ifndef __SGI_STL_INTERNAL_ITERATOR_H
#define __SGI_STL_INTERNAL_ITERATOR_H

extern "C++" {

struct input_iterator_tag {};
struct forward_iterator_tag : public input_iterator_tag {};
struct bidirectional_iterator_tag : public forward_iterator_tag {};
struct random_access_iterator_tag : public bidirectional_iterator_tag {};

template <class T>
inline random_access_iterator_tag __iterator_category(const T *) {
    return random_access_iterator_tag();
}

template <class T>
inline T *__value_type(const T *) {
    return (T *)0;
}

template <class T>
inline int *__distance_type(const T *) {
    return (int *)0;
}

} // extern "C++"

#endif
