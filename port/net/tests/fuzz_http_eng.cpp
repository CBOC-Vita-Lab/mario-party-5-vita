/* M5-3 (instrumented half of fuzz_http): the Vita HTTPS client's answer parser (vendor/vlink/np_https.cpp: status line + header block + Content-Length / chunked /
 * until-close body framing) driven without TLS. The .cpp is included so its anonymous-namespace parsers (ParseHead, Feed, Append) can be called directly. */
#include "vlink/np_https.h"
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

/* np_https.cpp compiles its request machinery (and so the parsers) only with a TLS backend. The build script (fuzz_build.sh http) extracts the parser
 * section of the vendored file verbatim (from "enum BodyMode" to just before "int Exchange") into $OUT/np_https_parse.inc; the three small types it needs
 * are restated here (same field names as np_https.cpp's Slot / Ctx / Fail). */
namespace {
struct Slot {
    uint32_t max_response;
    volatile int stage;
    volatile size_t got;
    NpHttpsResult res;
    uint8_t* resp;
    size_t resp_len, resp_cap;
};
struct Ctx { Slot* s; };
int Fail(Ctx& c, NpHttpsError e, const char* message, int tls_code = 0, int sys = 0) {
    Slot* s = c.s;
    s->res.error = e; s->res.stage = (NpHttpsStage)s->stage; s->res.tls_code = tls_code; s->res.sys_code = sys;
    if (message) snprintf(s->res.message, sizeof s->res.message, "%s", message);
    return -1;
}
#include "np_https_parse.inc"
}

void http_one(const uint8_t* d, size_t n) {
    if (n < 3) return;
    Slot s; memset(&s, 0, sizeof s);
    s.max_response = (uint32_t)(d[0] & 1 ? 300 : 70000);
    Ctx c; c.s = &s;
    size_t headlen = (size_t)(d[1] | (d[2] & 1) << 8); if (headlen > n - 3) headlen = n - 3;
    const char* head = (const char*)d + 3;
    Head h; memset(&h, 0, sizeof h);
    if (ParseHead(c, head, headlen, h) == 0) {
        Body b; memset(&b, 0, sizeof b);
        const bool no_body = h.status == 204 || h.status == 304;
        if (no_body) b.mode = BM_NONE;
        else if (h.chunked) { b.mode = BM_CHUNKED; b.cs = CH_SIZE; }
        else if (h.has_length) {
            if (h.length > s.max_response) { free(s.resp); return; }
            b.mode = h.length == 0 ? BM_NONE : BM_LENGTH; b.remaining = h.length;
            if (h.length > 0) { s.resp = (uint8_t*)malloc((size_t)h.length + 1); s.resp_cap = (size_t)h.length + 1; s.resp[0] = 0; }
        } else b.mode = BM_CLOSE;
        if (b.mode == BM_NONE) b.complete = true;
        size_t pos = 3 + headlen;
        int guard = 0;
        while (!b.complete && pos < n && guard++ < 4000) {
            size_t piece = 1 + (d[pos] % 37); if (piece > n - pos) piece = n - pos;
            size_t used = 0;
            if (Feed(c, b, d + pos, piece, &used) != 0) break;
            pos += used ? used : piece;
            if (used < piece) break;
        }
        if (s.resp_len > s.max_response) abort(); /* the limit must hold */
        if (s.resp && s.resp[s.resp_len] != 0) abort(); /* NUL-terminated */
    }
    free(s.resp);
}
