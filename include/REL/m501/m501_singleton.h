#ifndef M501_SINGLETON_H
#define M501_SINGLETON_H

// TODO(shared header): the original CSingleton has a default constructor that registers
// static_cast<T *>(this) (the subclass constructors show the base-to-derived adjustment).
// REL/mg_cpp/singleton.h takes the pointer as a constructor argument instead.
#define MGCPP_SINGLETON_H

#include "REL/mg_cpp/assert.h"

// __FILE__ must read "singleton.h" like the original string data
#undef ASSERT_LINE
#ifdef M501_NO_SINGLETON_ASSERT
// camera.cpp: the singleton in that unit was compiled without its assertions
#define ASSERT_LINE(x, line) ((void)0)
#else
#define ASSERT_LINE(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "singleton.h", line)))
#endif

template <typename T>
class CSingleton {
public:
    CSingleton()
    {
        ASSERT_LINE(ms_pointer == 0, 53);
        ms_pointer = static_cast<T *>(this);
    }
    
    ~CSingleton()
    {
        ResetSingletonPtr();
    }
    
    static T *GetSingletonPtrRaw(void)
    {
        return ms_pointer;
    }
    
    static T *GetSingletonPtr(void)
    {
        ASSERT_LINE(ms_pointer != 0, 39);
        return ms_pointer;
    }
    static void SetSingletonPtr(T *ptr)
    {
        ASSERT_LINE(ms_pointer == 0, 53);
        ms_pointer = ptr;
    }
        
    static void ResetSingletonPtr(void)
    {
        ASSERT_LINE(ms_pointer != 0, 61);
        ms_pointer = 0;
    }
    
private:
    static T *ms_pointer;
};

#endif
