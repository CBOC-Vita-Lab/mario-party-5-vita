#ifndef M517_A_SET_H
#define M517_A_SET_H

#include "REL/mg_cpp/assert.h"
#include "REL/mg_cpp/linknode.h"

// The original header is "a_set.h": a list of objects whose single instance is reachable through a
// static pointer (sm_ptr). The assertion text/lines (21, 46) come from the original.
#undef ASSERT_LINE
#define ASSERT_LINE(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "a_set.h", line)))

template <typename T>
class CSet : public CLinkList<T> {
public:
    CSet()
    {
        ASSERT_LINE(sm_ptr == NULL, 21);
        sm_ptr = this;
    }
    // the set owns its elements
    ~CSet()
    {
        while(!this->IsEmpty()) {
            delete this->Last();
        }
    }
    static CSet<T> *GetSet()
    {
        ASSERT_LINE(sm_ptr != 0, 46);
        return sm_ptr;
    }
    static CSet<T> *sm_ptr;
};

#endif
