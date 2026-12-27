#ifndef M522_FIRE_VEC_H
#define M522_FIRE_VEC_H
// ---------------------------------------------------------------------------------------------
// MSL std::vector<T> template bodies (weak instantiations in the original)
// ---------------------------------------------------------------------------------------------
namespace m522 {

// placement copy-construct (MSL std::construct)
template <class T>
inline void placeNew(T *p, const T &v)
{
    new (p) T(v);
}

#pragma dont_inline on
template <class T>
void CVecBase<T>::clear()
{
    T *last;
    T *first;
    T *p;
    T **pd;
    pd = &m_data;
    first = *pd;
    last = first + m_size;
    while (last > first) {
        last--;
        p = last;
        p->~T();
    }
    m_size = 0;
}

template <class T>
CVecBase<T>::~CVecBase()
{
    clear();
    T **pd = &m_data;
    if (*pd) {
        T **pd2 = &m_data;
        T *p = *pd2;
        ::operator delete(p);
    }
}

// vector(n, val)
template <class T>
void CVecImp<T>::fill(unsigned long n, const T &val)
{
    if (n != 0) {
        if (n > max_size()) {
            fprintf(&__files[2], "vector length error\n");
            abort();
        }
        T **pd = &this->m_data;
        T *mem = (T *)::operator new(n * sizeof(T));
        if (!mem) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        *pd = mem;
        setCap(n);
        T **pd1 = &this->m_data;
        T *end = *pd1 + n;
        T **pd2 = &this->m_data;
        T *first = *pd2;
        T *p = first;
        for (; p < end; p++) {
            placeNew(p, val);
            this->m_size++;
        }
    }
}

// vector(first, last)
template <class T>
void CVecImp<T>::copy(const T *first, const T *last)
{
    unsigned long n = last - first;
    unsigned long max = 0xFFFFFFFFUL / sizeof(T);
    if (this->m_size > max) {
        fprintf(&__files[2], "vector length error\n");
        abort();
    }
    if (n != 0) {
        T *mem = (T *)::operator new(n * sizeof(T));
        if (!mem) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        this->m_data = mem;
        this->m_cap = n;
        T *p = this->m_data;
        for (; first != last; first++, p++) {
            new (p) T(*first);
            this->m_size++;
        }
    }
}

template <class T>
void CVecImp<T>::assign(unsigned long n, const T &val)
{
    unsigned long max = 0xFFFFFFFFUL / sizeof(T);
    if (n <= this->m_cap) {
        unsigned long cnt = this->m_size < n ? this->m_size : n;
        T *p = this->m_data;
        T *end = p + cnt;
        for (; p < end; p++) {
            *p = val;
        }
        if (n < this->m_size) {
            T *e2 = this->m_data + this->m_size;
            for (; p < e2; p++) {
            }
            this->m_size = n;
            return;
        }
        if (this->m_size < n) {
            n -= this->m_size;
            for (; n != 0; n--) {
                new (p) T(val);
                p++;
                this->m_size++;
            }
        }
    }
    else {
        if (n > max) {
            fprintf(&__files[2], "vector::assign length error\n");
            abort();
        }
        this->clear();
        T **pd = &this->m_data;
        if (*pd) {
            T *old = *pd;
            ::operator delete(old);
            this->m_data = 0;
            this->m_cap = 0;
        }
        T *mem = (T *)::operator new(n * sizeof(T));
        if (!mem) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        this->m_data = mem;
        this->m_cap = n;
        T *p = this->m_data;
        for (; n != 0; n--) {
            new (p) T(val);
            p++;
            this->m_size++;
        }
    }
}

template <class T>
void CVecImp<T>::assign(const T *first, const T *last)
{
    unsigned long n = last - first;
    unsigned long max = 0xFFFFFFFFUL / sizeof(T);
    if (n <= this->m_cap) {
        unsigned long cnt = this->m_size < n ? this->m_size : n;
        T *p = this->m_data;
        T *end = p + cnt;
        for (; p < end; p++, first++) {
            *p = *first;
        }
        if (n < this->m_size) {
            T *e2 = this->m_data + this->m_size;
            for (; p < e2; p++) {
            }
            this->m_size = n;
            return;
        }
        if (this->m_size < n) {
            for (; first != last; first++, p++) {
                new (p) T(*first);
                this->m_size++;
            }
        }
    }
    else {
        if (n > max) {
            fprintf(&__files[2], "vector::assign length error\n");
            abort();
        }
        this->clear();
        T **pd = &this->m_data;
        if (*pd) {
            T *old = *pd;
            ::operator delete(old);
            this->m_data = 0;
            this->m_cap = 0;
        }
        T *mem = (T *)::operator new(n * sizeof(T));
        if (!mem) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        this->m_data = mem;
        this->m_cap = n;
        T *p = this->m_data;
        for (; first != last; first++, p++) {
            new (p) T(*first);
            this->m_size++;
        }
    }
}

// MSL non-POD vector::insert (see m501Dll/aisu.cpp for the same instantiation on another type)
template <class T>
void CVecImp<T>::insert(T *pos, unsigned long n, const T &val)
{
    if (n == 0) {
        return;
    }
    unsigned long max = 0xFFFFFFFFUL / sizeof(T);
    if (n > max || this->m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (this->m_size + n <= this->m_cap) {
        T **pd = &this->m_data;
        T *end = *pd + this->m_size;
        long cnt = end - pos;
        const T *x = &val;
        if (n > (unsigned long)cnt) {
            T *p = end;
            while (n > (unsigned long)cnt) {
                new (p) T(*x);
                p++;
                n--;
                this->m_size++;
            }
            for (T *q = pos; q < end; q++, p++) {
                new (p) T(*q);
                this->m_size++;
            }
        }
        else {
            T *p = end;
            for (T *q = end - n; q < end; q++, p++) {
                new (p) T(*q);
                this->m_size++;
            }
            if (end - (cnt - n) <= x && x < end) {
                x += n;
            }
            T *src = pos + (cnt - n);
            T *dst = end;
            while (src > pos) {
                --src;
                --dst;
                *dst = *src;
            }
        }
        T *d = pos;
        for (unsigned long i = n; i != 0; i--) {
            *d = *x;
            d++;
        }
    }
    else {
        struct {
            unsigned long cap;
            unsigned long size;
            T *data;
        } tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.data = 0;
        unsigned long newSize = this->m_size + n;
        unsigned long newCap = this->m_cap ? this->m_cap : 1;
        while (newSize > newCap) {
            if (newCap < max / 2) {
                newCap *= 2;
            }
            else {
                newCap = max;
            }
        }
        T *nd = (T *)::operator new(newCap * sizeof(T));
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        tmp.data = nd;
        tmp.cap = newCap;
        T *dst = nd;
        T **pd1 = &this->m_data;
        T *src = *pd1;
        T **pd2 = &this->m_data;
        T *endp = *pd2 + this->m_size;
        while (src < pos) {
            new (dst) T(*src);
            src++;
            dst++;
            tmp.size++;
        }
        while (n != 0) {
            new (dst) T(val);
            dst++;
            n--;
            tmp.size++;
        }
        while (src < endp) {
            new (dst) T(*src);
            src++;
            dst++;
            tmp.size++;
        }
        if ((void *)&tmp != (void *)this) {
            unsigned long t;
            t = tmp.cap; tmp.cap = this->m_cap; this->m_cap = t;
            T *td = tmp.data; tmp.data = this->m_data; this->m_data = td;
            t = tmp.size; tmp.size = this->m_size; this->m_size = t;
        }
        ((CVecBase<T> *)&tmp)->clear();
        if (tmp.data) {
            ::operator delete(tmp.data);
        }
    }
}

template <class T>
T *CVecImp<T>::erase(T *pos)
{
    T *end = this->m_data + this->m_size;
    unsigned long cnt = (end - pos) - 1;
    if (cnt != 0) {
        T *dst = pos;
        T *src = pos + 1;
        for (; src < end; src++, dst++) {
            *dst = *src;
        }
    }
    this->m_size--;
    T *last = this->m_data + this->m_size;
    last->~T();
    return pos;
}
#pragma dont_inline reset

} // namespace m522

#endif
