/* A file that is there and cannot be read is not a file that is not there.  Built three times by unread_test.sh; card_fault.c plays the card. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(T_SETTINGS)
#include "mp5_settings.h"
int main(void)
{   /* the player changes one row in a run that could not read the file at its start */
    mp5s_load();
    printf("loaded %d %d", mp5s_get(MP5S_REAR), mp5s_get(MP5S_VIBRATION));
    mp5s_set(MP5S_VIBRATION, 1);
    printf(" saved %d\n", mp5s_save());
    return 0;
}
#elif defined(T_DISC)
#include <dolphin.h>
void host_log(const char *f, ...) { (void) f; }
void host_gx_notify_write(const void *p, size_t n) { (void) p; (void) n; }
int host_card_session_active(void) { return 0; }
void host_set_disc_path(const char *p);
int main(int argc, char **argv)
{
    DVDFileInfo fi;
    static char b[64];
    host_set_disc_path(argv[1]);
    if (!DVDOpen(argv[2], &fi)) { puts("not found"); return 0; }
    printf("found %u %d\n", (unsigned) fi.length, (int) DVDReadPrio(&fi, b, 4, 0, 2));
    return 0;
}
#endif
