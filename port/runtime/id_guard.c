/* SPDX-License-Identifier: GPL-3.0-or-later
 * The log line of include/port/id_guard.h: an engine function was called with an id that is not there. */
#include <stdio.h>

int PortIdBad(const char *fn, int id)
{
    static struct { const char *fn; int id; } seen[32];
    static int num;
    int i;
    for (i = 0; i < num; i++) {
        if (seen[i].fn == fn && seen[i].id == id) return 1;
    }
    if (num < 32) {   /* every pair once, the first 32 of them */
        seen[num].fn = fn;
        seen[num++].id = id;
        fprintf(stderr, "[id] %s(%d): not there, ignored\n", fn, id);
#ifdef MP5_SANITIZE
        { extern void __sanitizer_print_stack_trace(void); __sanitizer_print_stack_trace(); }
#endif
    }
    return 1;
}
