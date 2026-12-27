/* port: libco only registers stacks with valgrind when __VALGRIND_MAJOR__ is defined; this stub keeps the include satisfied
 * on hosts without valgrind.h (no valgrind support in this build). */
#ifndef PORT_VALGRIND_STUB_H
#define PORT_VALGRIND_STUB_H
#define VALGRIND_STACK_REGISTER(a, b) ((void)0)
#endif
