#ifndef M517_AUTOPTR_H
#define M517_AUTOPTR_H

namespace m517 {
    // owning pointer (deletes through the destructor)
    template <typename T>
    class CAutoPtr {
    public:
        CAutoPtr(T *ptr = 0) : m_ptr(ptr) {}
        ~CAutoPtr()
        {
            delete m_ptr;
        }
        void operator=(T *ptr)
        {
            if(m_ptr != ptr) {
                delete m_ptr;
                m_ptr = ptr;
            }
        }
        T *get() { return m_ptr; }
        T *m_ptr;
    };
};

#endif
