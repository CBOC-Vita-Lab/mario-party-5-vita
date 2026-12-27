// shared by modA/modB: template static, inline static local, plain static
template<class T> struct S { static int cnt; static int zz; };
template<class T> int S<T>::cnt = 5;
template<class T> int S<T>::zz;
inline int f() { static int s = 7; static int u; return ++s + ++u; }
static int plain;
extern "C" int seed();
static int gc = seed();   // dynamic initialiser -> .init_array (pm_<M>_ctors)
extern "C" int ENTRY() { f(); ++S<int>::cnt; ++S<char>::zz; ++plain; ++gc; return gc * 100000 + S<int>::cnt * 1000 + S<char>::zz * 100 + plain * 10 + (f() & 7) ; }
