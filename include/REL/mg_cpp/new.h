#ifndef MGCPP_NEW_H
#define MGCPP_NEW_H

// global allocator of the mg_cpp library (defined in new.cpp)
void *operator new(unsigned long n);
void *operator new[](unsigned long n);
void operator delete(void *p);
void operator delete[](void *p);

#endif
