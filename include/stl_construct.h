/* The C++ library: makes and destroys objects in memory that is there already. */
#ifndef __SGI_STL_INTERNAL_CONSTRUCT_H
#define __SGI_STL_INTERNAL_CONSTRUCT_H

#include <new>

#include <stl_iterator.h>
#include <type_traits.h>

extern "C++" {

template <class T1, class T2>
inline void construct(T1 *p, const T2 &value) {
    new (p) T1(value);
}

template <class T>
inline void destroy(T *pointer) {
    pointer->~T();
}

template <class ForwardIter>
inline void __destroy_aux(ForwardIter first, ForwardIter last, __false_type) {
    for (; first < last; ++first) {
        destroy(&*first);
    }
}

template <class ForwardIter>
inline void __destroy_aux(ForwardIter, ForwardIter, __true_type) {
}

template <class ForwardIter, class T>
inline void __destroy(ForwardIter first, ForwardIter last, T *) {
    typedef typename __type_traits<T>::has_trivial_destructor trivial_destructor;
    __destroy_aux(first, last, trivial_destructor());
}

template <class ForwardIter>
inline void destroy(ForwardIter first, ForwardIter last) {
    __destroy(first, last, __value_type(first));
}

} // extern "C++"

#endif
