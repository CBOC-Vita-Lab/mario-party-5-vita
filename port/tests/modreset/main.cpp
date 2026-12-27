// host test: modules linked exactly like modules.cmake (ld -r + modfold.ld, objcopy localise + rename), reset like gen_module_table.py
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define RESET(m) \
extern "C" void (*__start_pm_##m##_ctors[])(void) __attribute__((weak)), (*__stop_pm_##m##_ctors[])(void) __attribute__((weak)); \
extern "C" char __start_pm_##m##_data[] __attribute__((weak)), __stop_pm_##m##_data[] __attribute__((weak)); \
extern "C" char __start_pm_##m##_bss[] __attribute__((weak)), __stop_pm_##m##_bss[] __attribute__((weak)); \
static void reset_##m(void) { static char *snap; size_t n = __stop_pm_##m##_data - __start_pm_##m##_data; \
  if (!snap) { snap = (char*)malloc(n ? n : 1); memcpy(snap, __start_pm_##m##_data, n); } else memcpy(__start_pm_##m##_data, snap, n); \
  memset(__start_pm_##m##_bss, 0, __stop_pm_##m##_bss - __start_pm_##m##_bss); \
  for (void (**c)(void) = __start_pm_##m##_ctors; c < __stop_pm_##m##_ctors; c++) (*c)(); }
static int seed_calls;
extern "C" int seed() { ++seed_calls; return 100; }   // counts constructor runs
RESET(A) RESET(B)
extern "C" int pm_A_entry(), pm_B_entry();
int main() {
  int pre = seed_calls;                    // renamed .init_array: global startup must not have run any module ctor
  reset_A(); reset_B();                    // first load: snapshot pristine .data
  int a0 = pm_A_entry(), a1 = pm_A_entry(), b0 = pm_B_entry();
  reset_A();                               // overlay A unloaded and reloaded
  int a2 = pm_A_entry(), b1 = pm_B_entry();
  printf("A first=%d second=%d after-reload=%d | B first=%d second=%d (B not reset)\n", a0, a1, a2, b0, b1);
  printf("ctor runs: before first load %d, after A,B first load + A reload %d\n", pre, seed_calls);
  int ok = pre == 0 && seed_calls == 3 && a2 == a0 && a1 != a0 && b0 == a0 && b1 != b0;
  puts(ok ? "PASS" : "FAIL");
  return !ok;
}
