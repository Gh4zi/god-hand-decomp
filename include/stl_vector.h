/* The C++ library: vector. */
#ifndef __SGI_STL_INTERNAL_VECTOR_H
#define __SGI_STL_INTERNAL_VECTOR_H

#include <new>
#include <string.h>

#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>

extern "C++" {

/* the memory of a vector, with its own allocator */
template <class T, class Alloc>
class _Vector_alloc_base {
public:
    typedef Alloc allocator_type;

    _Vector_alloc_base(const allocator_type &a) : _M_data_allocator(a), _M_start(0), _M_finish(0), _M_end_of_storage(0) {}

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

/* the allocator of the library has no object of its own */
template <class T, bool threads, int inst>
class _Vector_alloc_base<T, __default_alloc_template<threads, inst> > {
public:
    typedef __allocator<T, __default_alloc_template<threads, inst> > allocator_type;

    _Vector_alloc_base(const allocator_type &) : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}

protected:
    typedef simple_alloc<T, __default_alloc_template<threads, inst> > _Alloc_type;

    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;

    T *_M_allocate(size_t n) { return _Alloc_type::allocate(n); }
    void _M_deallocate(T *p, size_t n) { _Alloc_type::deallocate(p, n); }
};

template <class T, class Alloc>
class _Vector_base : public _Vector_alloc_base<T, Alloc> {
public:
    typedef _Vector_alloc_base<T, Alloc> _Base;
    typedef typename _Base::allocator_type allocator_type;

    _Vector_base(const allocator_type &a) : _Base(a) {}
    ~_Vector_base() { _M_deallocate(_M_start, _M_end_of_storage - _M_start); }
};

template <class T, class Alloc = alloc>
class vector : protected _Vector_base<T, Alloc> {
public:
    typedef _Vector_base<T, Alloc> _Base;
    typedef typename _Base::allocator_type allocator_type;
    typedef T *iterator;
    typedef const T *const_iterator;
    typedef size_t size_type;

    explicit vector(const allocator_type &a = allocator_type()) : _Base(a) {}
    ~vector() { destroy(_M_start, _M_finish); }

    iterator begin() { return _M_start; }
    iterator end() { return _M_finish; }
    const_iterator begin() const { return _M_start; }
    const_iterator end() const { return _M_finish; }
    size_type size() const { return size_type(end() - begin()); }
    size_type capacity() const { return size_type(const_iterator(_M_end_of_storage) - begin()); }

    T &operator[](size_type n) { return *(begin() + n); }
    const T &operator[](size_type n) const { return *(begin() + n); }

    void reserve(size_type n) {
        if (capacity() < n) {
            const size_type oldSize = size();
            iterator tmp = _M_allocate_and_copy(n, _M_start, _M_finish);
            destroy(_M_start, _M_finish);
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
            copy(position + 1, _M_finish, position);
        }
        --_M_finish;
        destroy(_M_finish);
        return position;
    }
    iterator erase(iterator first, iterator last) {
        iterator i = copy(last, _M_finish, first);
        destroy(i, _M_finish);
        _M_finish = _M_finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }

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
        copy_backward(position, _M_finish - 2, _M_finish - 1);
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
        destroy(begin(), end());
        _M_deallocate(_M_start, _M_end_of_storage - _M_start);
        _M_start = newStart;
        _M_finish = newFinish;
        _M_end_of_storage = newStart + len;
    }
}

} // extern "C++"

#endif
