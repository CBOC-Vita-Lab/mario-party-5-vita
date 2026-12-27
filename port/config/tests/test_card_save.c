/* P3 crash-safe card saves (host).  test_card_save <savedir> save <tag> | load | corrupt-main | big <tag> | fail
 * save <tag>  : mount, create "TESTSAVE" (8 KiB) if missing, write 8 KiB filled with <tag>, exit.   load : mount, print the tag byte (or NONE).
 * Run through card_save_test.sh, which sets MP5_TEST_CARD_CUT to kill the process inside the replace. */
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <signal.h>
#include <dolphin.h>
void host_set_save_dir(const char *d);
const char *host_card_last_error(void);
void host_log(const char *fmt, ...) { va_list a; va_start(a, fmt); fputs("[log] ", stdout); vprintf(fmt, a); putchar('\n'); va_end(a); }
/* the player at the port's screens: ASK=1 X every time, ASK=0 O (Exit at the damaged-save screen ends the program, as on the console), unset = no screen */
int host_card_ask(int what, const char *detail) {
    const char *a = getenv("ASK");
    printf("ASKED %s: %s\n", what == 1 ? "read" : "damaged", detail);
    if (!a) return -1;
    if (what == 2 && *a == '0') exit(0);
    return *a == '1';
}
static char buf[8192], rd[8192];
int main(int argc, char **argv) {
    if (argc < 3) return 2;
    signal(SIGXFSZ, SIG_IGN);   /* ulimit -f test: get EFBIG from write() instead of being killed */
    host_set_save_dir(argv[1]);
    static u8 work[40960]; CARDFileInfo fi;
    if (CARDMount(0, work, NULL) != CARD_RESULT_READY) { puts("mount failed"); return 3; }
    if (!strcmp(argv[2], "save")) {
        memset(buf, argc > 3 ? atoi(argv[3]) : 1, sizeof buf);
        s32 r = CARDOpen(0, "TESTSAVE", &fi);
        if (r == CARD_RESULT_NOFILE) r = CARDCreate(0, "TESTSAVE", 8192, &fi);
        if (r != CARD_RESULT_READY) { printf("open/create failed %d\n", r); return 4; }
        r = CARDWrite(&fi, buf, 8192, 0);
        if (r == CARD_RESULT_READY) r = CARDClose(&fi);   /* a newly created file is committed here (the game: CARDSetStatus) */
        if (r != CARD_RESULT_READY) { printf("write failed %d (%s)\n", r, host_card_last_error() ? host_card_last_error() : "?"); return 5; }
        printf("saved %d\n", buf[0]); return 0;
    }
    if (!strcmp(argv[2], "load")) {
        if (CARDOpen(0, "TESTSAVE", &fi) != CARD_RESULT_READY) { puts("LOADED NONE"); return 0; }
        CARDRead(&fi, rd, 8192, 0);
        for (int i = 1; i < 8192; i++) if (rd[i] != rd[0]) { puts("LOADED TORN"); return 6; }
        printf("LOADED %d\n", rd[0]); return 0;
    }
    if (!strcmp(argv[2], "twice")) {
        if (CARDOpen(0, "TESTSAVE", &fi) == CARD_RESULT_READY) { CARDRead(&fi, rd, 8192, 0); printf("LOADED %d\n", rd[0]); }
        CARDUnmount(0);
        puts(CARDMount(0, work, NULL) == CARD_RESULT_READY ? "second mount ready" : "second mount failed");
        return 0;
    }
    return 2;
}
