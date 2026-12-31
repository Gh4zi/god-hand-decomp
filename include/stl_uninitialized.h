/* The C++ library: copies of objects in memory without objects. */
#ifndef __SGI_STL_INTERNAL_UNINITIALIZED_H
#define __SGI_STL_INTERNAL_UNINITIALIZED_H

#include <stl_copy.h>
#include <stl_construct.h>

extern "C++" {

template <class InputIter, class ForwardIter>
inline ForwardIter __uninitialized_copy_aux(InputIter first, InputIter last, ForwardIter result, __true_type) {
    return copy(first, last, result);
}

template <class InputIter, class ForwardIter>
ForwardIter __uninitialized_copy_aux(InputIter first, InputIter last, ForwardIter result, __false_type) {
    ForwardIter cur = result;
    for (; first != last; ++first, ++cur) {
        construct(&*cur, *first);
    }
    return cur;
}

template <class InputIter, class ForwardIter, class T>
inline ForwardIter __uninitialized_copy(InputIter first, InputIter last, ForwardIter result, T *) {
    typedef typename __type_traits<T>::is_POD_type is_POD;
    return __uninitialized_copy_aux(first, last, result, is_POD());
}

template <class InputIter, class ForwardIter>
inline ForwardIter uninitialized_copy(InputIter first, InputIter last, ForwardIter result) {
    return __uninitialized_copy(first, last, result, __value_type(result));
}

} // extern "C++"

#endif
