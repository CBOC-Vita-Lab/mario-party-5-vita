/* M5-3: driver of the JSON fuzz target (the parser itself is in fuzz_json_eng.cpp, compiled with edge coverage). */
#include "fuzz_common.h"
void json_one(const uint8_t* d, size_t n);
static void fuzz_one(const uint8_t* d, size_t n) { json_one(d, n); }

int main(int argc, char** argv) {
    std::vector<Bytes> seeds;
    const char* s[] = {
        "{\"ok\":true,\"maintenance\":false,\"message\":\"hi\",\"rooms\":{\"public\":3,\"open\":2},\"kill\":[\"register\",\"turn\"]}",
        "{\"code\":\"ABC234\",\"state\":\"open\",\"name\":\"R\",\"mode\":\"party\",\"visibility\":\"public\",\"maxPlayers\":4,\"version\":7,\"role\":\"host\",\"slot\":0,\"hostSlot\":0,\"hostEpoch\":1,\"matchId\":\"m1\",\"members\":[{\"slot\":0,\"name\":\"A\",\"code\":\"1234-5678\",\"host\":true,\"link\":\"ok\"}],\"peers\":[{\"steer\":{\"relay\":false}}],\"nextWaitSec\":20,\"nextPollMs\":2000,\"heldMs\":1500,\"changed\":true}",
        "{\"error\":{\"code\":\"room_full\",\"message\":\"x\",\"retryAfterSec\":2.5},\"a\":[1,-2.5e3,null,true,false,\"\\u00e9\\n\\\\\"]}",
        "{\"friends\":[{\"name\":\"F\",\"code\":\"C\",\"presence\":{\"state\":\"room\",\"room\":\"ABC234\"},\"status\":\"s\"}],\"invites\":[{\"from\":{\"name\":\"N\",\"code\":\"C\"},\"room\":\"ABC234\",\"ageSec\":4,\"call\":true}],\"blocked\":[1,2]}",
        "[[[[[[[[[[1]]]]]]]]]]", "\"\\ud83d\\ude00\"", "-0.0e-9999", "{\"a\":1,\"a\":2,}", "",
    };
    for (const char* x : s) seeds.push_back(Bytes(x, x + strlen(x)));
    return fuzz_main(argc, argv, "json", fuzz_one, seeds);
}
