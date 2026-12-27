/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A service client without a service, for pictures of the Online pages: every call answers at once with made-up data of the greatest length the pages must hold
 * (10 wide letters, 12 rooms, 9 friends).  Linked in the place of mp5svc.o by online_pics.sh.  MP5_SVC_STUB=empty: no rooms and no friends;
 * full / closed / nothing: how joining and Quick Join end. */
#include "../mp5svc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static Mp5SvcStatus st = { MP5SVC_READY, true };
static Mp5SvcAccount ac;
static Mp5SvcRooms rooms;
static Mp5SvcFriends fr;
static Mp5SvcRoomView rv;
static Mp5SvcState op = MP5SVC_IDLE;
static const char* err = "";
static int noRoom, toast = 1, rep;
static int is(const char* w) { const char* e = getenv("MP5_SVC_STUB"); return e && strstr(e, w) != NULL; }
void mp5svc_configure(const char* a, const char* b, const char* c, const char* d) { (void) a; (void) b; (void) c; (void) d; }
void mp5svc_set_build(const char* h) { (void) h; }
const char* mp5svc_build_hex(void) { return "00000000"; }
uint32_t mp5svc_build_fingerprint(void) { return 1; }
void mp5svc_pump(void) { static int n; if (op == MP5SVC_LOADING && ++n % 90 == 0) op = err[0] ? MP5SVC_ERROR : MP5SVC_READY; if (rep == 1 && n++ % 60 == 0) rep = 2; }
void mp5svc_shutdown(void) {}
bool mp5svc_update_required(void) { return false; }
bool mp5svc_keep_awake_active(void) { return false; }
void mp5svc_status_request(void) {}
const Mp5SvcStatus* mp5svc_status(void) { return &st; }
const Mp5SvcAccount* mp5svc_account(void) { return &ac; }
static void begin(const char* e) { err = e; op = MP5SVC_LOADING; noRoom = 0; }
void mp5svc_register(const char* n) { snprintf(ac.name, sizeof ac.name, "%s", n); snprintf(ac.code, sizeof ac.code, "%s#987", n); ac.registered = true; begin(""); }
void mp5svc_rename(const char* n) { mp5svc_register(n); }
void mp5svc_set_relay_only(bool on) { ac.relay_only = on; }
void mp5svc_set_input_delay(int f) { ac.input_delay = f; }
void mp5svc_delete_account(void) { ac.registered = false; begin(""); }
int mp5svc_name_filtered(const char* s) { (void) s; return 0; }
Mp5SvcState mp5svc_op(void) { return op; }
const char* mp5svc_error(void) { return err; }
bool mp5svc_busy(void) { return op == MP5SVC_LOADING; }
void mp5svc_rooms_request(int m, bool o)
{
    int i;
    (void) m; (void) o;
    memset(&rooms, 0, sizeof rooms); rooms.state = MP5SVC_READY;
    if (is("empty")) return;
    rooms.count = rooms.total = 12;
    for (i = 0; i < 12; i++) {
        Mp5SvcRoomRow* r = &rooms.rows[i];
        snprintf(r->code, 8, "ABC%d34", 2 + i % 8); snprintf(r->name, sizeof r->name, "%s", i % 3 ? "Friday Party Night 2" : "WWWWWWWWWWWWWWWWWWWW"); snprintf(r->host, sizeof r->host, "WWWWWWWWWW");
        r->mode = i & 1; r->players = 1 + i % 4; r->max_players = 4; r->compatible = i != 2; r->full = i == 3; r->joinable = i != 4 && i != 3; r->ping_ms = -1;
    }
}
const Mp5SvcRooms* mp5svc_rooms(void) { return &rooms; }
static void enter(const char* code, const Mp5SvcRoomCreate* c)
{
    begin(is("full") ? "That room is full." : is("closed") ? "No room has that code." : "");
    if (err[0]) return;
    memset(&rv, 0, sizeof rv); rv.state = MP5SVC_READY; snprintf(rv.code, 8, "%s", code); rv.max_players = 4; rv.you_host = c != NULL; rv.member_count = 1;
    snprintf(rv.room_state, sizeof rv.room_state, "open"); snprintf(rv.members[0].name, 16, "%s", ac.name); rv.members[0].host = rv.members[0].you = true;
    if (c) { rv.mode = c->mode; rv.visibility = c->visibility; snprintf(rv.name, sizeof rv.name, "%s", c->name); }
}
void mp5svc_room_create(const Mp5SvcRoomCreate* c) { enter("WMWMWM", c); }
void mp5svc_room_join(const char* c) { enter(c, NULL); }
void mp5svc_room_quick(int m) { (void) m; if (is("nothing") || is("empty")) { begin("There is no open room right now. Create one!"); noRoom = 1; } else enter("ABC234", NULL); }
bool mp5svc_error_is_no_room(void) { return noRoom != 0; }
bool mp5svc_call(const char* c) { (void) c; begin("This player is not online right now."); return true; }
void mp5svc_hangup(void) { mp5svc_room_leave(); }
void mp5svc_room_leave(void) { memset(&rv, 0, sizeof rv); }
void mp5svc_room_kick(int s) { (void) s; }
const Mp5SvcRoomView* mp5svc_room(void) { return &rv; }
bool mp5svc_notice_take(char* o, int n) { (void) o; (void) n; return false; }
const char* mp5svc_room_code(void) { return rv.code; }
const char* mp5svc_match_id(void) { return ""; }
const char* mp5svc_room_ruleset(void) { return "party"; }
int mp5svc_room_player_count(void) { return rv.member_count; }
void mp5svc_friends_request(void)
{
    static const char* const s[4] = { "Offline", "Online", "In a room", "Playing" };
    int i;
    memset(&fr, 0, sizeof fr); fr.state = MP5SVC_READY;
    if (is("empty")) return;
    fr.count = 9; fr.request_count = 1; fr.recent_count = 2;
    for (i = 0; i < 9; i++) { Mp5SvcFriend* f = &fr.friends[i]; snprintf(f->name, 16, "%s", i & 1 ? "WWWWWWWWWW" : "Rio"); snprintf(f->code, 20, "WWWWWWWWWW#%d", 100 + i); f->presence = (i + 1) & 3; snprintf(f->status, 44, "%s", s[f->presence]); if (f->presence == 2) snprintf(f->room, 8, "ABC234"); }
    snprintf(fr.requests[0].name, 16, "MMMMMMMMMM"); snprintf(fr.requests[0].code, 20, "MMMMMMMMMM#123");
    for (i = 0; i < 2; i++) { snprintf(fr.recent[i].name, 16, "Player%d", i); snprintf(fr.recent[i].code, 20, "PLAYER#%d", 200 + i); }
}
void mp5svc_friends_watch(bool on) { (void) on; }
const Mp5SvcFriends* mp5svc_friends(void) { return &fr; }
void mp5svc_friend_add(const char* c) { (void) c; begin(""); }
void mp5svc_friend_accept(const char* c) { (void) c; begin(""); }
void mp5svc_friend_decline(const char* c) { (void) c; begin(""); }
void mp5svc_friend_remove(const char* c) { (void) c; begin(""); }
void mp5svc_friend_block(const char* c) { (void) c; begin(""); }
void mp5svc_friend_invite(const char* c) { (void) c; begin(""); }
void mp5svc_friend_set_status(const char* t) { (void) t; }
bool mp5svc_toast_take(char* o, int n, char* r) { if (!is("toast") || !toast || !ac.registered) return false; toast = 0; snprintf(o, (size_t) n, "WWWWWWWWWW invited you to a room"); if (r) strcpy(r, "ABC234"); return true; }
void mp5svc_set_match_active(bool on) { (void) on; }
bool mp5svc_match_active(void) { return false; }
bool mp5svc_playing(int l) { (void) l; return true; }
int mp5svc_playing_state(void) { return 0; }
bool mp5svc_lost(unsigned m) { (void) m; return true; }
int mp5svc_lost_state(void) { return 0; }
unsigned mp5svc_lost_removed(void) { return 0; }
bool mp5svc_end(int a, int b, int c, int d, const char* e, const char* f) { (void) a; (void) b; (void) c; (void) d; (void) e; (void) f; return true; }
int mp5svc_end_state(void) { return 0; }
int mp5svc_report_problem(const char* a, const char* b, const char* c, const char* d) { (void) a; (void) b; (void) c; (void) d; rep = 1; return 0; }
int mp5svc_report_state(void) { return rep; }
const char* mp5svc_report_error(void) { return ""; }
bool mp5svc_prepare_transport(void) { return true; }
const char* mp5svc_account_name(void) { return ac.name; }
void mp5svc_account_options(int* r, int* d) { if (r) *r = ac.relay_only; if (d) *d = ac.input_delay; }
