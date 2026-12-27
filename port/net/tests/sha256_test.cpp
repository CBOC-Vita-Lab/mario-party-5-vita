/* SHA-256 known-answer test for the session block check: compiled with the engine source so the anonymous-namespace Sha256 is reachable. */
#include "../mp5net_core.cpp"
int main() {
    struct { const char* in; const char* hex; } v[] = {
        {"abc", "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"},
        {"", "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"},
        {"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq", "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"},
    };
    int bad = 0;
    for (auto& t : v) {
        Sha256 s; uint8_t h[32]; char hex[65];
        s.init(); s.update(t.in, strlen(t.in)); s.final(h);
        for (int i = 0; i < 32; i++) sprintf(hex + i * 2, "%02x", h[i]);
        if (strcmp(hex, t.hex)) { printf("FAIL \"%s\": %s\n", t.in, hex); bad++; }
    }
    { Sha256 s; uint8_t h[32]; char hex[65]; s.init(); for (int i = 0; i < 1000000; i++) s.update("a", 1); s.final(h);
      for (int i = 0; i < 32; i++) sprintf(hex + i * 2, "%02x", h[i]);
      if (strcmp(hex, "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0")) { printf("FAIL million a: %s\n", hex); bad++; } }
    printf(bad ? "SHA256 FAIL\n" : "SHA256 OK\n");
    return bad;
}
