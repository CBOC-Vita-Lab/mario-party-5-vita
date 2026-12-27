/* The hub's online half against a service that only writes down what it is asked: a kick in the lobby has to reach the service, with the SERVICE's slot of that
 * member (the engine numbers the consoles in another order), and the engine; closing a room says goodbye before the code is thrown away.
 * The hub is included as it is, its engine is the real one on the simulated network of fuzz_net_env.h.  port/net/tests/sec_unit.sh kick */
#define MP5HUB_VLINK 1
#define MP5HUB_ONLINE 1
#include "fuzz_common.h"
#include "fuzz_net_env.h"
#include "../mp5net_hub.cpp"

static int fails = 0, s_kicked = -1, s_kicks = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
/* the room as the service knows it: slot 0 us, slot 1 empty, slot 2 Eve, slot 3 Ann */
static const int k_addr_of_slot[4] = { 0, -1, 1, 2 };

extern "C" {
void mp5svc_room_kick(int slot) { s_kicked = slot; s_kicks++; }
const char* mp5svc_room_code(void) { return "ABCDEF"; }
const char* mp5svc_account_name(void) { return "Me"; }
void mp5svc_account_options(int*, int*) {}
uint32_t mp5svc_build_fingerprint(void) { return kFp; }
bool mp5svc_end(int, int, int, int, const char*, const char*) { return true; }
int mp5svc_end_state(void) { return 0; }
bool mp5svc_keep_awake_active(void) { return false; }
bool mp5svc_lost(unsigned) { return true; }
bool mp5svc_playing(int) { return true; }
bool mp5svc_prepare_transport(void) { return true; }
void mp5svc_pump(void) {}
void mp5svc_room_leave(void) {}
void mp5svc_set_match_active(bool) {}
const char* NpLanPlayerName(void) { return "Me"; }
int NpLanRadioFailKind(const char**) { return 0; }
int NpLanRadioPoll(int) { return 2; }
void NpLanRadioStop(void) {}
int NpNetActive(void) { return 0; }
int NpNetAttach(const char*, int, const char*) { return 1; }
const char* NpNetError(void) { return ""; }
void NpNetFrame(void) {}
int NpNetHostSlot(void) { return 0; }
void NpNetLeave(void) {}
int NpNetMySlot(void) { return 0; }
int NpNetPhase(void) { return 0; }
const char* NpNetRelayText(void) { return ""; }
void NpNetSetAutoStarted(int) {}
void NpNetSetRelayOnly(int) {}
int NpNetSlotInfo(int s, unsigned int* vip, char*, int, int* con) {
    if (s < 0 || s > 3 || k_addr_of_slot[s] < 0) return 0;
    if (vip) *vip = mock_addr(k_addr_of_slot[s]).ip;
    if (con) *con = 1;
    return 1;
}
int NpNetUsingRelay(void) { return 0; }
}
void NpNetGetInfo(NpNet::OnlineInfo*) {}
NpNet::OnlineNet* NpNetController() { return NULL; }
namespace VLink {
void Link::Stop() {}
bool Link::IsUp() const { return false; }
bool Link::IsLost() const { return false; }
uint32_t Link::LocalVip() const { return 0; }
Link& Default() { alignas(16) static char mem[sizeof(Link)]; return *reinterpret_cast<Link*>(mem); }
}

static void room(int link) {
    mocks_reset(); mp5net_shutdown(); g_ids.clear(); g_proof = 1;
    Mp5netConfig c = base_cfg(1); c.drop_ms = 4000;
    if (mp5net_init(&c, NULL) != 0) abort();
    memset(&H.cfg, 0, sizeof H.cfg); H.cfg.link = (Mp5HubLink)link; O = Online(); O.active = link == MP5HUB_LINK_ONLINE; H.net_up = true;
    mp5net_host(); H.ph = MP5HUB_HOSTING;
    mock_join(1, 1, "Eve"); settle(2); mock_join(2, 1, "Ann"); settle(2);
    s_kicked = -1; s_kicks = 0;
}

int main() {
    Mp5netConsoleInfo ci;
    room(MP5HUB_LINK_ONLINE);
    CHECK(mp5net_console_count() == 3 && mp5net_console_info(1, &ci) && !strcmp(ci.name, "Eve"));
    CHECK(mp5hub_kick(1) == 0 && s_kicks == 1 && s_kicked == 2);          /* Eve: console 1 of the engine, slot 2 of the service's room */
    CHECK(mp5net_console_count() == 2);
    mock_join(1, 1, "Eve"); settle(2); CHECK(mp5net_console_count() == 2);  /* still linked for a moment: the engine refuses her by itself */
    CHECK(mp5hub_kick(0) != 0 && mp5hub_kick(1) != 0 && s_kicks == 1);      /* not us, not an empty place */
    room(MP5HUB_LINK_WIFI);
    CHECK(mp5hub_kick(1) == 0 && s_kicks == 0 && mp5net_console_count() == 2);
    /* closing: everything that says goodbye is on the way before the passcode changes */
    { const uint64_t before = g_tx_pkts; mp5hub_close(); CHECK(g_tx_pkts > before && g_code_at == g_tx_pkts); }
    printf(fails ? "hub_kick_test: %d FAILED\n" : "hub_kick_test: all passed\n", fails);
    return fails != 0;
}
