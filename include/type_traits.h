/* The C++ library: what can be done with a type as with plain memory. */
#ifndef __TYPE_TRAITS_H
#define __TYPE_TRAITS_H

struct __true_type {};
struct __false_type {};

template <class type>
struct __type_traits {
    typedef __false_type has_trivial_default_constructor;
    typedef __false_type has_trivial_copy_constructor;
    typedef __false_type has_trivial_assignment_operator;
    typedef __false_type has_trivial_destructor;
    typedef __false_type is_POD_type;
};

template <class T>
struct __type_traits<T *> {
    typedef __true_type has_trivial_default_constructor;
    typedef __true_type has_trivial_copy_constructor;
    typedef __true_type has_trivial_assignment_operator;
    typedef __true_type has_trivial_destructor;
    typedef __true_type is_POD_type;
};

#endif
