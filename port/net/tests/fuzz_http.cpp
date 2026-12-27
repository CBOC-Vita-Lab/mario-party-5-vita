/* M5-3: driver of the HTTP answer-parser fuzz target (fuzz_http_eng.cpp). Input = [flags][headlen lo][headlen hi bit][head bytes][body bytes]. */
#include "fuzz_common.h"
void http_one(const uint8_t* d, size_t n);
static void fuzz_one(const uint8_t* d, size_t n) { http_one(d, n); }
int main(int argc, char** argv) {
    std::vector<Bytes> seeds;
    auto mk = [&](int fl, const std::string& head, const std::string& body) { Bytes b = {(uint8_t)fl, (uint8_t)(head.size() & 255), (uint8_t)(head.size() >> 8)}; b.insert(b.end(), head.begin(), head.end()); b.insert(b.end(), body.begin(), body.end()); seeds.push_back(b); };
    mk(0, "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: 11\r\nConnection: keep-alive", "{\"ok\":true}");
    mk(0, "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked", "5\r\nhello\r\n6;ext=1\r\n world\r\n0\r\nX-T: 1\r\n\r\n");
    mk(1, "HTTP/1.0 200 OK\r\nConnection: close", "until the connection closes");
    mk(0, "HTTP/1.1 429 Too Many Requests\r\nRetry-After: 3\r\nContent-Length: 0", "");
    mk(0, "HTTP/1.1 204 No Content", "");
    mk(0, "HTTP/1.1 200 OK\r\nContent-Encoding: identity\r\nContent-Length: 3\r\nContent-Length: 3", "abcdef");
    return fuzz_main(argc, argv, "http", fuzz_one, seeds);
}
