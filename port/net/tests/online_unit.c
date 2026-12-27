/* M3-4: unit test of the model of the Online pages (error classification, code and name checks).  No game code: ui/online_page.c with MP5_ONLINE_NO_UI. */
#include "../ui/online_page.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)

int main(void)
{
    char o[32], t[200];
    int i;
    /* error classification: every sentence the client and the hub can give */
    CHECK(mp5_online_err_kind("The online service could not be reached. Check your connection.") == MP5_OERR_NO_NETWORK);
    CHECK(mp5_online_err_kind("Could not connect to the server.") == MP5_OERR_NO_NETWORK);
    CHECK(mp5_online_err_kind("The online service did not answer.") == MP5_OERR_NO_NETWORK);
    CHECK(mp5_online_err_kind("That room is full.") == MP5_OERR_FULL);
    CHECK(mp5_online_err_kind("That room is closed.") == MP5_OERR_CLOSED);
    CHECK(mp5_online_err_kind("That party has already started.") == MP5_OERR_CLOSED);
    CHECK(mp5_online_err_kind("No room has that code.") == MP5_OERR_CLOSED);
    CHECK(mp5_online_err_kind("The host left the room.") == MP5_OERR_CLOSED);
    CHECK(mp5_online_err_kind("That room runs a different version of the game.") == MP5_OERR_VERSION);
    CHECK(mp5_online_err_kind("The party settings could not be shared. Update the game.") == MP5_OERR_VERSION);
    CHECK(mp5_online_err_kind("That name is taken. Pick another.") == MP5_OERR_NAME);
    CHECK(mp5_online_err_kind("The online service answered with an error (500).") == MP5_OERR_SERVER);
    CHECK(mp5_online_err_kind("There is no open room right now. Create one!") == MP5_OERR_CLOSED);
    CHECK(mp5_online_err_kind("Connection refused") == MP5_OERR_NO_NETWORK);
    CHECK(mp5_online_err_kind("Online play is busy. Please try again later.") == MP5_OERR_SERVER);
    mp5_online_err_text(MP5_OERR_NO_NETWORK, "connect() failed: ECONNREFUSED", t, sizeof t);
    CHECK(strcmp(t, "The online service could not be reached.") == 0);
    CHECK(mp5_online_err_kind("") == MP5_OERR_GENERIC);
    CHECK(mp5_online_err_kind(NULL) == MP5_OERR_GENERIC);
    /* no developer text: codes, brackets, numbers, paths and long text are replaced */
    mp5_online_err_text(MP5_OERR_SERVER, "The online service answered with an error (500).", t, sizeof t);
    CHECK(!strchr(t, '(') && !strstr(t, "500"));
    mp5_online_err_text(MP5_OERR_GENERIC, "room_not_found at /v1/rooms/ABC", t, sizeof t);
    CHECK(!strstr(t, "room_not_found") && !strchr(t, '/'));
    mp5_online_err_text(MP5_OERR_GENERIC, "X-Msc-App must look like 1.2.0", t, sizeof t);
    CHECK(!strstr(t, "X-Msc") && !strstr(t, "1.2.0"));
    mp5_online_err_text(MP5_OERR_GENERIC, "this client is too old for the server", t, sizeof t);
    CHECK(!strstr(t, "client"));
    mp5_online_err_text(MP5_OERR_GENERIC, "Connect to 192.0.2.2 failed", t, sizeof t);
    CHECK(!strstr(t, "192"));
    mp5_online_err_text(MP5_OERR_FULL, "That room is full.", t, sizeof t);
    CHECK(strcmp(t, "That room is full.") == 0);
    mp5_online_err_text(MP5_OERR_NO_NETWORK, NULL, t, sizeof t);
    CHECK(t[0] != 0);
    mp5_online_err_text(MP5_OERR_NO_NETWORK, "x", t, 4);
    CHECK(strlen(t) <= 3);
    for (i = 0; i <= MP5_OERR_NAME; i++) {
        CHECK(mp5_online_err_title(i)[0] != 0);
        CHECK(!strpbrk(mp5_online_err_title(i), "_(){}"));
        mp5_online_err_text(i, NULL, t, sizeof t);
        CHECK(t[0] != 0 && !strpbrk(t, "_(){}[]/"));
    }
    /* room codes: the server's alphabet has no I L O 0 1 */
    CHECK(mp5_online_norm_room_code("abc234", o) && !strcmp(o, "ABC234"));
    CHECK(mp5_online_norm_room_code(" ab-c 234 ", o) && !strcmp(o, "ABC234"));
    CHECK(!mp5_online_norm_room_code("ABC23", o));
    CHECK(!mp5_online_norm_room_code("ABC2345", o));
    CHECK(!mp5_online_norm_room_code("ABCO34", o));
    CHECK(!mp5_online_norm_room_code("ABC134", o));
    CHECK(!mp5_online_norm_room_code("", o));
    CHECK(!mp5_online_norm_room_code(NULL, o));
    /* connect codes */
    CHECK(mp5_online_norm_connect_code("falco#482", o, sizeof o) && !strcmp(o, "FALCO#482"));
    CHECK(mp5_online_norm_connect_code("  Kira#12", o, sizeof o) && !strcmp(o, "KIRA#12"));
    CHECK(!mp5_online_norm_connect_code("FALCO", o, sizeof o));
    CHECK(!mp5_online_norm_connect_code("#482", o, sizeof o));
    CHECK(!mp5_online_norm_connect_code("A#482", o, sizeof o));
    CHECK(!mp5_online_norm_connect_code("FALCO#4", o, sizeof o));
    CHECK(!mp5_online_norm_connect_code("FALCO#48x", o, sizeof o));
    CHECK(!mp5_online_norm_connect_code("FA#LCO#482", o, sizeof o));
    CHECK(!mp5_online_norm_connect_code("FALCO#482", o, 8));
    /* names */
    CHECK(mp5_online_name_ok("KIRA") && mp5_online_name_ok("Mr Game-2") && mp5_online_name_ok("ab"));
    CHECK(!mp5_online_name_ok("A") && !mp5_online_name_ok("ABCDEFGHIJK") && !mp5_online_name_ok(" AB") && !mp5_online_name_ok("AB ") && !mp5_online_name_ok("AB#1") && !mp5_online_name_ok(""));
    CHECK(strcmp(mp5_online_presence_text(0), "Offline") == 0 && strcmp(mp5_online_presence_text(2), "In a room") == 0 && strcmp(mp5_online_presence_text(99), "Offline") == 0);
    /* fuzz: random input never crashes and a valid code is always 6 characters of the alphabet */
    srand(7);
    for (i = 0; i < 200000; i++) {
        char in[40];
        int n = rand() % 20, k;
        for (k = 0; k < n; k++) in[k] = (char) (rand() % 256);
        in[n] = 0;
        if (mp5_online_norm_room_code(in, o)) CHECK(strlen(o) == 6);
        if (mp5_online_norm_connect_code(in, o, sizeof o)) CHECK(strchr(o, '#') != NULL);
        mp5_online_err_text(mp5_online_err_kind(in), in, t, sizeof t);
    }
    printf("online_unit: %d checks, %d failed\n", checks, fails);
    return fails != 0;
}
