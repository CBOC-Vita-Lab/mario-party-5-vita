#ifndef M517_STDVEC_H
#define M517_STDVEC_H
// m517 copy of REL/m501/stdvec.h with at() added to the generic vector.

// Minimal stand-in for the Metrowerks std::vector used by m501Dll.
// Layout (from the asm): +0 capacity, +4 size, +8 data pointer.
// The insert() bodies follow the original algorithm but are not instruction-exact
// (the original is a deeply inlined MSL template).
#include "humath.h"
#include <stdio.h>

// TODO(shared header): libc decl missing
extern "C" void abort(void);

void *operator new(unsigned long);
void operator delete(void *);

namespace std {

template <class T> class allocator {};

template <class T, class A> class __vector_deleter {
public:
    unsigned long m_cap;
    unsigned long m_size;
    T *m_data;
    __vector_deleter()
    {
        m_cap = 0;
        m_size = 0;
        m_data = 0;
    }
    ~__vector_deleter();
    void clear();
};

#pragma dont_inline on
template <class T, class A> void __vector_deleter<T, A>::clear()
{
    T **pd = &m_data;
    T *first = *pd;
    T *last = first + m_size;
    while (last > first) {
        last--;
        T *p = last;
    }
    m_size = 0;
}

template <class T, class A> __vector_deleter<T, A>::~__vector_deleter()
{
    clear();
    T **pd = &m_data;
    if (*pd) {
        T **pd2 = &m_data;
        T *p = *pd2;
        ::operator delete(p);
    }
}
#pragma dont_inline reset

// Shared body of the vector insert() instantiations below (follows the original MSL algorithm:
// length check, in-place shift with aliasing fix-up, or reallocation with doubling).
#pragma dont_inline on
namespace std {
template <class T> inline void __vector_insert(unsigned long &cap, unsigned long &size, T *&data, T *pos, unsigned long n, const T &val)
{
    if (n == 0) {
        return;
    }
    unsigned long max = 0xFFFFFFFFUL / sizeof(T);
    if (n > max || size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (size + n <= cap) {
        T *end = data + size;
        long cnt = end - pos;
        const T *x = &val;
        if (pos + n <= x && x < end) {
            x += n;
        }
        if (cnt != 0) {
            T *src = end;
            T *dst = end + n;
            while (src > pos) {
                src--;
                dst--;
                *dst = *src;
            }
        }
        T *d = pos;
        for (unsigned long i = n; i != 0; i--) {
            *d = *x;
            d++;
        }
        size += n;
    } else {
        long idx = pos - data;
        T *old = data;
        unsigned long newSize = size + n;
        unsigned long newCap = cap ? cap : 1;
        while (newSize > newCap) {
            if (newCap < max / 2) {
                newCap *= 2;
            } else {
                newCap = max;
            }
        }
        T *nd = (T *)::operator new(newCap * sizeof(T));
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        data = nd;
        T *d = nd + idx;
        for (unsigned long i = n; i != 0; i--) {
            *d = val;
            d++;
        }
        if (old) {
            T *dst = data;
            for (T *src = old; src < old + idx; src++, dst++) {
                *dst = *src;
            }
            dst = data + idx + n;
            for (T *src = old + idx; src < old + size; src++, dst++) {
                *dst = *src;
            }
            ::operator delete(old);
        }
        size = newSize;
        cap = newCap;
    }
}
}
#pragma dont_inline reset


template <class T, class A> class __vector_pod {
public:
    unsigned long m_cap;
    unsigned long m_size;
    T *m_data;
    __vector_pod()
    {
        m_cap = 0;
        m_size = 0;
        m_data = 0;
    }
    ~__vector_pod()
    {
        T **pd2;
        T **pd = &m_data;
        if (*pd) {
            pd2 = &m_data;
#ifdef M517_VEC_DTOR_HOOKS
            dtorHookA();    // game_master.cpp: the original calls two (empty) out-of-line helpers here (fn_1_A744, fn_1_A740)
#endif
            T *p = *pd2;
#ifdef M517_VEC_DTOR_HOOKS
            dtorHookB();
#endif
            ::operator delete(p);
        }
    }
#ifdef M517_VEC_DTOR_HOOKS
    void dtorHookA();
    void dtorHookB();
#endif
    void clear()
    {
        m_size = 0;
    }
    void insert(T *pos, unsigned long n, const T &val);
    T &at(unsigned long idx);
    void reserve(unsigned long n);
};

template <class T, class A, int N> class __vector_imp : public __vector_deleter<T, A> {
public:
    void insert(T *pos, unsigned long n, const T &val);
};

// 4-byte POD element types are stored through __vector_pod<unsigned long>.
template <class T, class A> class vector;

// POD element types (int, unsigned int) share __vector_pod<unsigned long>.
template <class T, class A> class __vector_imp<T, A, 1> : public __vector_pod<unsigned long, allocator<unsigned long> > {
public:
    ~__vector_imp() {}
};

template <class T, class A = allocator<T> > class vector;

template <class A> class vector<unsigned int, A> : public __vector_imp<unsigned int, A, 1> {
public:
    unsigned long size() const { return this->m_size; }
    unsigned long *begin()
    {
        unsigned long **pd = &this->m_data;
        unsigned long *p = *pd;
        return p;
    }
    unsigned long *end()
    {
        unsigned long **pd = &this->m_data;
        return *pd + this->m_size;
    }
    ~vector() {}
};

template <class A> class vector<int, A> : public __vector_imp<int, A, 1> {
public:
    unsigned long size() const { return this->m_size; }
    int &at(unsigned long idx) { return (int &)__vector_pod<unsigned long, allocator<unsigned long> >::at(idx); }
    void reserve(unsigned long n) { __vector_pod<unsigned long, allocator<unsigned long> >::reserve(n); }
    unsigned long *end()
    {
        unsigned long **pd = &this->m_data;
        return *pd + this->m_size;
    }
    ~vector() {}
};

// 2-byte POD elements (m517 kuribo): own pod storage, not shared with unsigned long.
template <class A> class __vector_imp<short, A, 1> : public __vector_pod<short, allocator<short> > {
public:
    ~__vector_imp() {}
};

template <class A> class vector<short, A> : public __vector_imp<short, A, 1> {
public:
    unsigned long size() const { return this->m_size; }
    short &at(unsigned long idx) { return __vector_pod<short, allocator<short> >::at(idx); }
    short *end()
    {
        short **pd = &this->m_data;
        return *pd + this->m_size;
    }
    ~vector() {}
};

template <class T, class A> class vector : public __vector_imp<T, A, 0> {
public:
    unsigned long size() const { return this->m_size; }
    T &at(unsigned long idx)
    {
        if (idx >= this->m_size) {
            fprintf(&__files[2], "vector::at index out of range");
            abort();
        }
        return this->m_data[idx];
    }
    T *begin()
    {
        return *(&this->m_data);
    }
    T *end()
    {
        return *(&this->m_data) + this->m_size;
    }
};

} // namespace std


// Defined once, in aisu.cpp (the original has weak copies in several units).
template <> unsigned long &std::__vector_pod<unsigned long, std::allocator<unsigned long> >::at(unsigned long idx);
template <> void std::__vector_pod<unsigned long, std::allocator<unsigned long> >::reserve(unsigned long n);
template <> void std::__vector_pod<unsigned long, std::allocator<unsigned long> >::insert(unsigned long *pos, unsigned long n, const unsigned long &val);
template <> void std::__vector_imp<HuVec2f_s, std::allocator<HuVec2f_s>, 0>::insert(HuVec2f_s *pos, unsigned long n, const HuVec2f_s &val);

#endif
