/* The C++ library: the allocator. Small pieces come from lists of free pieces, one list for each size; large ones from malloc(). */
#ifndef __SGI_STL_INTERNAL_ALLOC_H
#define __SGI_STL_INTERNAL_ALLOC_H

#include <iostream.h>
#include <stdlib.h>

extern "C++" {

/* straight from malloc() */
template <int inst>
class __malloc_alloc_template {
private:
    static void *_S_oom_malloc(size_t n);

    static void (*__malloc_alloc_oom_handler)();

public:
    static void *allocate(size_t n) {
        void *result = malloc(n);
        if (0 == result) {
            result = _S_oom_malloc(n);
        }
        return result;
    }
    static void deallocate(void *p, size_t) { free(p); }
};

template <int inst>
void (*__malloc_alloc_template<inst>::__malloc_alloc_oom_handler)() = 0;

template <int inst>
void *__malloc_alloc_template<inst>::_S_oom_malloc(size_t n) {
    void (*handler)();
    void *result;

    for (;;) {
        handler = __malloc_alloc_oom_handler;
        if (0 == handler) {
            cerr << "out of memory" << endl;
            exit(1);
        }
        (*handler)();
        result = malloc(n);
        if (result) {
            return result;
        }
    }
}

typedef __malloc_alloc_template<0> malloc_alloc;

/* counts in objects of a type */
template <class T, class Alloc>
class simple_alloc {
public:
    static T *allocate(size_t n) { return 0 == n ? 0 : (T *)Alloc::allocate(n * sizeof(T)); }
    static T *allocate() { return (T *)Alloc::allocate(sizeof(T)); }
    static void deallocate(T *p, size_t n) {
        if (0 != n) {
            Alloc::deallocate(p, n * sizeof(T));
        }
    }
    static void deallocate(T *p) { Alloc::deallocate(p, sizeof(T)); }
};

template <bool threads, int inst>
class __default_alloc_template {
private:
    enum {
        _ALIGN = 8,
        _MAX_BYTES = 128,
        _NFREELISTS = _MAX_BYTES / _ALIGN
    };

    union _Obj {
        union _Obj *_M_free_list_link;
        char _M_client_data[1];
    };

    static size_t _S_round_up(size_t bytes) { return (bytes + _ALIGN - 1) & ~(_ALIGN - 1); }
    static size_t _S_freelist_index(size_t bytes) { return (bytes + _ALIGN - 1) / _ALIGN - 1; }

    static void *_S_refill(size_t n);
    static char *_S_chunk_alloc(size_t size, int &nobjs);

    static _Obj *_S_free_list[_NFREELISTS];
    static char *_S_start_free;
    static char *_S_end_free;
    static size_t _S_heap_size;

public:
    static void *allocate(size_t n) {
        if (n > (size_t)_MAX_BYTES) {
            return malloc_alloc::allocate(n);
        }
        _Obj **list = _S_free_list + _S_freelist_index(n);
        _Obj *result = *list;
        if (result == 0) {
            return _S_refill(_S_round_up(n));
        }
        *list = result->_M_free_list_link;
        return result;
    }
    static void deallocate(void *p, size_t n) {
        if (n > (size_t)_MAX_BYTES) {
            malloc_alloc::deallocate(p, n);
            return;
        }
        _Obj *q = (_Obj *)p;
        _Obj **list = _S_free_list + _S_freelist_index(n);
        q->_M_free_list_link = *list;
        *list = q;
    }
};

/* a new piece of memory for nobjs elements; fewer when there is not enough */
template <bool threads, int inst>
char *__default_alloc_template<threads, inst>::_S_chunk_alloc(size_t size, int &nobjs) {
    char *result;
    size_t totalBytes = size * nobjs;
    size_t bytesLeft = _S_end_free - _S_start_free;

    if (bytesLeft >= totalBytes) {
        result = _S_start_free;
        _S_start_free += totalBytes;
        return result;
    } else if (bytesLeft >= size) {
        nobjs = (int)(bytesLeft / size);
        totalBytes = size * nobjs;
        result = _S_start_free;
        _S_start_free += totalBytes;
        return result;
    } else {
        size_t bytesToGet = 2 * totalBytes + _S_round_up(_S_heap_size >> 4);
        /* what is left goes into its list */
        if (bytesLeft > 0) {
            _Obj **list = _S_free_list + _S_freelist_index(bytesLeft);
            *(_Obj **)_S_start_free = *list; /* FAKE: the library sets _M_free_list_link here; only without the member is _S_start_free loaded again */
            *list = (_Obj *)_S_start_free;
        }
        _S_start_free = (char *)malloc(bytesToGet);
        if (0 == _S_start_free) {
            size_t i;
            _Obj **list;
            _Obj *p;
            for (i = size; i <= _MAX_BYTES; i += _ALIGN) {
                list = _S_free_list + _S_freelist_index(i);
                p = *list;
                if (0 != p) {
                    *list = p->_M_free_list_link;
                    _S_start_free = (char *)p;
                    _S_end_free = _S_start_free + i;
                    return _S_chunk_alloc(size, nobjs);
                }
            }
            _S_end_free = 0;
            _S_start_free = (char *)malloc_alloc::allocate(bytesToGet);
        }
        _S_heap_size += bytesToGet;
        _S_end_free = _S_start_free + bytesToGet;
        return _S_chunk_alloc(size, nobjs);
    }
}

/* fills the list of the pieces of n bytes; the first new one is the result */
template <bool threads, int inst>
void *__default_alloc_template<threads, inst>::_S_refill(size_t n) {
    int nobjs = 20;
    char *chunk = _S_chunk_alloc(n, nobjs);
    _Obj **list;
    _Obj *result;
    _Obj *current;
    _Obj *next;
    int i;

    if (1 == nobjs) {
        return chunk;
    }
    list = _S_free_list + _S_freelist_index(n);
    result = (_Obj *)chunk;
    *list = next = (_Obj *)(chunk + n);
    for (i = 1;; i++) {
        current = next;
        next = (_Obj *)((char *)next + n);
        if (nobjs - 1 == i) {
            current->_M_free_list_link = 0;
            break;
        } else {
            current->_M_free_list_link = next;
        }
    }
    return result;
}

template <bool threads, int inst>
typename __default_alloc_template<threads, inst>::_Obj *__default_alloc_template<threads, inst>::_S_free_list[_NFREELISTS] = {0};

template <bool threads, int inst>
char *__default_alloc_template<threads, inst>::_S_start_free = 0;

template <bool threads, int inst>
char *__default_alloc_template<threads, inst>::_S_end_free = 0;

template <bool threads, int inst>
size_t __default_alloc_template<threads, inst>::_S_heap_size = 0;

typedef __default_alloc_template<false, 0> alloc;

/* an allocator as an object, which the containers take for their constructor */
template <class T, class Alloc>
struct __allocator {
    Alloc __underlying_alloc;

    __allocator() {}
    __allocator(const __allocator &a) : __underlying_alloc(a.__underlying_alloc) {}
    ~__allocator() {}
};

} // extern "C++"

#endif
