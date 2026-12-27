/* M5-3 (instrumented half of fuzz_json): the vendored JSON reader (np_json.h) that every mp5svc answer goes through: parse arbitrary bytes, then walk the tree the way the client does. */
#include <stdint.h>
#include <stddef.h>
#include <string>
#include "vlink/online/np_json.h"

using NpNet::Json;
static int g_nodes;
static void walk(const Json& j, int n, int depth) {
    if (depth > 200 || g_nodes++ > 20000) return;
    switch (j.TypeOf(n)) {
    case Json::ARR: case Json::OBJ: for (int i = 0; i < j.Size(n); i++) walk(j, j.At(n, i), depth + 1); break;
    case Json::STR: (void)j.Str(n).size(); break;
    case Json::NUM: (void)j.Num(n); break;
    case Json::BOOL: (void)j.Bool(n); break;
    default: break;
    }
    (void)j.Get(n, "code"); (void)j.GetStr(n, "name"); (void)j.GetNum(n, "version", 0); (void)j.GetBool(n, "ok", false); (void)j.Has(j.Get(n, "rooms"));
}


void json_one(const uint8_t* d, size_t n) {
    Json j;
    if (j.Parse((const char*)d, n)) { g_nodes = 0; walk(j, j.Root(), 0); }
}
