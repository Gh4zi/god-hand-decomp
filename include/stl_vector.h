/* The C++ library: vector. */
#ifndef __SGI_STL_INTERNAL_VECTOR_H
#define __SGI_STL_INTERNAL_VECTOR_H

#include <new>
#include <string.h>

extern "C++" {

/* of pointers, which are copied as memory */
template <class T>
inline T *__copy_trivial(T *first, T *last, T *result) {
    memmove(result, first, sizeof(T) * (last - first));
    return result + (last - first);
}

template <class T>
inline T *__copy_backward_trivial(T *first, T *last, T *result) {
    const int n = last - first;
    memmove(result - n, first, sizeof(T) * n);
    return result - n;
}

template <class T>
inline T *uninitialized_copy(T *first, T *last, T *result) {
    return __copy_trivial(first, last, result);
}

template <class T1, class T2>
inline void construct(T1 *p, const T2 &value) {
    new (p) T1(value);
}

template <class T, class Alloc>
class _Vector_base {
public:
    typedef Alloc allocator_type;

    _Vector_base(const allocator_type &a) : _M_data_allocator(a), _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    ~_Vector_base() { _M_deallocate(_M_start, _M_end_of_storage - _M_start); }

protected:
    allocator_type _M_data_allocator;
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;

    T *_M_allocate(size_t n) { return _M_data_allocator.allocate(n); }
    void _M_deallocate(T *p, size_t n) {
        if (p) {
            _M_data_allocator.deallocate(p, n);
        }
    }
};

template <class T, class Alloc>
class vector : protected _Vector_base<T, Alloc> {
public:
    typedef _Vector_base<T, Alloc> _Base;
    typedef typename _Base::allocator_type allocator_type;
    typedef T *iterator;
    typedef const T *const_iterator;
    typedef size_t size_type;

    explicit vector(const allocator_type &a = allocator_type()) : _Base(a) {}

    iterator begin() { return _M_start; }
    iterator end() { return _M_finish; }
    const_iterator begin() const { return _M_start; }
    const_iterator end() const { return _M_finish; }
    size_type size() const { return size_type(end() - begin()); }
    size_type capacity() const { return size_type(const_iterator(_M_end_of_storage) - begin()); }

    void reserve(size_type n) {
        if (capacity() < n) {
            const size_type oldSize = size();
            iterator tmp = _M_allocate_and_copy(n, _M_start, _M_finish);
            _M_deallocate(_M_start, _M_end_of_storage - _M_start);
            _M_start = tmp;
            _M_finish = tmp + oldSize;
            _M_end_of_storage = _M_start + n;
        }
    }

    void push_back(const T &x) {
        if (_M_finish != _M_end_of_storage) {
            construct(_M_finish, x);
            ++_M_finish;
        } else {
            _M_insert_aux(end(), x);
        }
    }

    iterator insert(iterator position, const T &x) {
        size_type n = position - begin();
        if (_M_finish != _M_end_of_storage && position == end()) {
            construct(_M_finish, x);
            ++_M_finish;
        } else {
            _M_insert_aux(position, x);
        }
        return begin() + n;
    }

    iterator erase(iterator position) {
        if (position + 1 != end()) {
            __copy_trivial(position + 1, _M_finish, position);
        }
        --_M_finish;
        return position;
    }

protected:
    void _M_insert_aux(iterator position, const T &x);

    iterator _M_allocate_and_copy(size_type n, iterator first, iterator last) {
        iterator result = _M_allocate(n);
        uninitialized_copy(first, last, result);
        return result;
    }
};

template <class T, class Alloc>
void vector<T, Alloc>::_M_insert_aux(iterator position, const T &x) {
    if (_M_finish != _M_end_of_storage) {
        construct(_M_finish, *(_M_finish - 1));
        ++_M_finish;
        T xCopy = x;
        __copy_backward_trivial(position, _M_finish - 2, _M_finish - 1);
        *position = xCopy;
    } else {
        const size_type oldSize = size();
        const size_type len = oldSize != 0 ? 2 * oldSize : 1;
        iterator newStart = _M_allocate(len);
        iterator newFinish = newStart;
        newFinish = uninitialized_copy(_M_start, position, newStart);
        construct(newFinish, x);
        ++newFinish;
        newFinish = uninitialized_copy(position, _M_finish, newFinish);
        _M_deallocate(_M_start, _M_end_of_storage - _M_start);
        _M_start = newStart;
        _M_finish = newFinish;
        _M_end_of_storage = newStart + len;
    }
}

} // extern "C++"

#endif
