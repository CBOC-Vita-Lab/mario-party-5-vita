/* The online account when the card does not give its file (see unread_test.sh): no second account, nothing written over the first one. */
#include "mp5svc.h"
#include "vlink/online/np_http.h"
#include "vlink/online/np_net.h"
#include <stdio.h>
#include <string>
#include <vector>
static int g_requests;
namespace NpNet {
uint64_t SteadyNowMs(void*) { static uint64_t t = 100000; return t++; }
int HttpStart(const char*, const std::string&, const std::string&, const std::vector<std::string>&, uint32_t, std::string*) { return ++g_requests; }
int HttpStart(const char*, const std::string&, const std::string&, const std::vector<std::string>&, uint32_t, uint32_t, std::string*) { return ++g_requests; }
int HttpPoll(int, HttpResponse*) { return 0; }
void HttpCancel(int) {}
bool HttpOthersWaiting(int) { return false; }
void HttpFire(const char*, const std::string&, const std::string&, const std::vector<std::string>&, uint32_t) {}
unsigned HttpFireDropped() { return 0; }
void HttpPump() {}
}
extern "C" void NpNetConfigureService(const char*, const char*, const char*, const char*) {}
int main(int, char** argv)
{
    mp5svc_configure("http://test.invalid", "1.0", "00", argv[1]);
    printf("start %d", mp5svc_account()->registered);
    mp5svc_set_input_delay(3);
    mp5svc_register("Second");
    printf(" then %d requests %d\n", mp5svc_account()->registered, g_requests);
    mp5svc_shutdown();
    return 0;
}
