/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Problem report (P6), the pure part: the client-side scrub and the queue file format.  Header-only, plain C, no Vita calls, so tests/report_test.c and
 * net/tests/report_send_test.cpp run exactly what the console runs.
 *
 * mp5r_scrub removes what a report must never carry, with the rules of the server's scrubText (mp5-online src/core/reports.js; the server scrubs again):
 *   Bearer <anything>, e-mail addresses, IPv4 (with an optional :port, also glued to letters or underscores), IPv6 (a "::" or eight groups, so 12:34:56 stays),
 *   MAC addresses (colon, dash, dotted), runs of 40+ token characters or 32+ hex digits, and 4+ digits after profile / pid / account / uid / player.
 * Placeholders: <address> <email> <secret> <id>.  Output never exceeds cap - 1 bytes and is always NUL-terminated (it is cut, never overrun).
 *
 * Queue file (one report per file, 8 slots q0.rep .. q7.rep, written with the safe replace): "MP5REPORT 1 <seq> <kind>\n" then four sections
 * "note <n>\n<n bytes>\n", "log", "events", "conn".  A file that does not parse is deleted by the caller, never sent. */
#ifndef MP5_VITA_REPORT_CORE_H
#define MP5_VITA_REPORT_CORE_H

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MP5R_NOTE_MAX   400
#define MP5R_LOG_MAX    24000
#define MP5R_EVENTS_MAX 16000
#define MP5R_CONN_MAX   1200
#define MP5R_SLOTS      8

/* ---- scrub --------------------------------------------------------------------------------------------------------------------------------- */
typedef struct { char* o; size_t cap, n; } Mp5rOut;
static inline void mp5r_put(Mp5rOut* w, const char* s, size_t n) { while (n-- && w->n + 1 < w->cap) w->o[w->n++] = *s++; }
static inline int mp5r_isdig(int c) { return c >= '0' && c <= '9'; }
static inline int mp5r_ishex(int c) { return mp5r_isdig(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }
static inline int mp5r_isalnum(int c) { return mp5r_isdig(c) || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
static inline int mp5r_istok(int c) { return mp5r_isalnum(c) || c == '_' || c == '-'; }

/* IPv4 "d.d.d.d" at s[i] (prev char not a digit, checked by the caller); returns the length incl. an optional :port, or 0 */
static inline size_t mp5r_ipv4(const char* s, size_t n, size_t i)
{
    size_t p = i; int q;
    for (q = 0; q < 4; q++) {
        size_t st = p; int v = 0;
        while (p < n && mp5r_isdig(s[p]) && p - st < 3) { v = v * 10 + (s[p] - '0'); p++; }
        if (p == st || v > 255) return 0;
        if (q < 3) { if (p >= n || s[p] != '.') return 0; p++; }
    }
    if (p < n && mp5r_isdig(s[p])) return 0;
    if (p + 1 < n && s[p] == ':' && mp5r_isdig(s[p + 1])) {
        size_t e = p + 1; int k = 0;
        while (e < n && mp5r_isdig(s[e]) && k < 5) { e++; k++; }
        if (e >= n || !mp5r_isdig(s[e])) p = e;
    }
    return p - i;
}

/* a run of hex digits, colons (and an IPv4 tail) that is an IPv6 address */
static inline int mp5r_is_ipv6(const char* t, size_t n)
{
    char b[80]; size_t i, g = 0, glen = 0, colons = 0; int dc = 0, hasgrp = 0;
    if (n < 2 || n >= sizeof b) return 0;
    memcpy(b, t, n); b[n] = 0;
    { char* dot = strchr(b, '.');
      if (dot) {   /* an embedded IPv4 tail counts as two groups */
          char* lc = strrchr(b, ':'); size_t l;
          if (!lc || lc > dot) return 0;
          l = mp5r_ipv4(lc + 1, strlen(lc + 1), 0);
          if (l == 0 || l != strlen(lc + 1) || strchr(lc + 1, ':')) return 0;
          strcpy(lc + 1, "0:0"); n = strlen(b); } }
    for (i = 0; i < n; i++) if (b[i] == ':') colons++;
    if (colons < 2) return 0;
    for (i = 0; i + 1 < n; i++) if (b[i] == ':' && b[i + 1] == ':') { if (dc) return 0; dc = 1; if (i + 2 < n && b[i + 2] == ':') return 0; }
    for (i = 0; i <= n; i++) {
        if (i == n || b[i] == ':') { if (glen > 4) return 0; if (glen) { g++; hasgrp = 1; } glen = 0; }
        else if (mp5r_ishex((unsigned char) b[i])) glen++;
        else return 0;
    }
    (void) hasgrp;
    /* single leading/trailing colon without "::" is not an address */
    if (!dc && (b[0] == ':' || b[n - 1] == ':')) return 0;
    if (dc) { if ((b[0] == ':' && b[1] != ':') || (b[n - 1] == ':' && b[n - 2] != ':')) return 0; return g <= 7; }
    return g == 8;
}

/* aa:bb:cc:dd:ee:ff or aa-bb-cc-dd-ee-ff or aabb.ccdd.eeff at s[i]: 17 / 14, else 0 (the char before and after must not be a hex digit, ':' or '-' / '.') */
static inline size_t mp5r_mac(const char* s, size_t n, size_t i)
{
    size_t k;
    if (i > 0 && (mp5r_ishex((unsigned char) s[i - 1]) || s[i - 1] == ':' || s[i - 1] == '-' || s[i - 1] == '.')) return 0;
    if (i + 17 <= n && (s[i + 2] == ':' || s[i + 2] == '-')) {
        const char sep = s[i + 2];
        for (k = 0; k < 17; k++) { if (k % 3 == 2) { if (s[i + k] != sep) return 0; } else if (!mp5r_ishex((unsigned char) s[i + k])) return 0; }
        if (i + 17 < n && mp5r_ishex((unsigned char) s[i + 17])) return 0;
        return 17;
    }
    if (i + 14 <= n && s[i + 4] == '.') {
        for (k = 0; k < 14; k++) { if (k == 4 || k == 9) { if (s[i + k] != '.') return 0; } else if (!mp5r_ishex((unsigned char) s[i + k])) return 0; }
        if (i + 14 < n && mp5r_ishex((unsigned char) s[i + 14])) return 0;
        return 14;
    }
    return 0;
}

static inline int mp5r_ieq(const char* s, const char* w) { while (*w) { if (tolower((unsigned char) *s) != *w) return 0; s++; w++; } return 1; }

/* e-mail pass: user@host.tld around each '@' */
static inline size_t mp5r_scrub_email(const char* in, size_t n, char* out, size_t cap)
{
    Mp5rOut w; size_t i = 0;
    w.o = out; w.cap = cap; w.n = 0;
    while (i < n) {
        if (in[i] == '@') {
            size_t l = w.n, r = i + 1, back = 0, tld, dotp = 0;
            while (l > 0 && back < 64 && (mp5r_isalnum((unsigned char) out[l - 1]) || strchr("._%+-", out[l - 1]))) { l--; back++; }
            while (r < n && r - (i + 1) < 255 && (mp5r_isalnum((unsigned char) in[r]) || in[r] == '.' || in[r] == '-')) r++;
            /* last dot in the host part with 2+ letters after it */
            tld = r;
            while (tld > i + 1 && in[tld - 1] != '.') tld--;
            dotp = tld;
            if (back > 0 && dotp > i + 2 && r - dotp >= 2) {
                size_t k, ok = 1;
                for (k = dotp; k < r; k++) if (!isalpha((unsigned char) in[k])) ok = 0;
                if (ok) { w.n = l; mp5r_put(&w, "<email>", 7); i = r; continue; }
            }
        }
        if (w.n + 1 < w.cap) out[w.n++] = in[i];
        i++;
    }
    out[w.n < cap ? w.n : cap - 1] = 0;
    return w.n;
}

static inline size_t mp5r_scrub(const char* in, size_t n, char* out, size_t cap)
{
    char* tmp; Mp5rOut w; size_t i = 0, m, j;
    if (!out || cap == 0) return 0;
    out[0] = 0;
    if (!in) return 0;
    tmp = (char*) malloc(cap + 1);
    if (!tmp) return 0;
    /* control characters out (not \n \t), then e-mail */
    { char* c = (char*) malloc(n + 1); size_t k = 0;
      if (!c) { free(tmp); return 0; }
      for (j = 0; j < n; j++) { const unsigned char ch = (unsigned char) in[j]; if (ch == '\n' || ch == '\t' || (ch >= 32 && ch != 127)) c[k++] = (char) ch; }
      c[k] = 0;
      m = mp5r_scrub_email(c, k, tmp, cap);
      free(c); }
    w.o = out; w.cap = cap; w.n = 0;
    while (i < m) {
        const char ch = tmp[i];
        const int prev = i ? (unsigned char) tmp[i - 1] : 0;
        size_t l;
        /* Bearer */
        if ((ch == 'B' || ch == 'b') && !mp5r_isalnum(prev) && prev != '_' && mp5r_ieq(tmp + i, "bearer") && i + 6 < m && (tmp[i + 6] == ' ' || tmp[i + 6] == '\t')) {
            size_t e = i + 6;
            while (e < m && (tmp[e] == ' ' || tmp[e] == '\t')) e++;
            if (e < m && !isspace((unsigned char) tmp[e])) {
                while (e < m && !isspace((unsigned char) tmp[e])) e++;
                mp5r_put(&w, "Bearer <secret>", 15); i = e; continue;
            }
        }
        /* MAC */
        if (mp5r_ishex((unsigned char) ch) && (l = mp5r_mac(tmp, m, i)) != 0) { mp5r_put(&w, "<address>", 9); i += l; continue; }
        /* long token / long hex run (start of a run only) */
        if (mp5r_istok((unsigned char) ch) && !mp5r_istok(prev)) {
            size_t e = i; int hex = 1;
            while (e < m && mp5r_istok((unsigned char) tmp[e])) { if (!mp5r_ishex((unsigned char) tmp[e])) hex = 0; e++; }
            if (e - i >= 40 || (hex && e - i >= 32)) { mp5r_put(&w, "<secret>", 8); i = e; continue; }
            /* a hex run of 32+ glued after non-hex chars is not caught here (the server catches it) */
        }
        /* profile 123456 */
        if (!mp5r_isalnum(prev) && prev != '_' && (mp5r_ieq(tmp + i, "profile") || mp5r_ieq(tmp + i, "pid") || mp5r_ieq(tmp + i, "account") || mp5r_ieq(tmp + i, "uid") || mp5r_ieq(tmp + i, "player"))) {
            size_t e = i, k;
            while (e < m && mp5r_isalnum((unsigned char) tmp[e])) e++;
            k = e;
            if (k < m && (tmp[k] == ' ' || tmp[k] == '\t' || tmp[k] == '=' || tmp[k] == ':')) {
                int sep = 0;
                while (k < m && (tmp[k] == ' ' || tmp[k] == '\t')) k++;
                if (k < m && (tmp[k] == '=' || tmp[k] == ':')) { k++; sep = 1; while (k < m && (tmp[k] == ' ' || tmp[k] == '\t')) k++; }
                else sep = 1;
                if (sep) {
                    size_t d = k;
                    while (d < m && mp5r_isdig((unsigned char) tmp[d])) d++;
                    if (d - k >= 4 && !mp5r_isalnum(d < m ? (unsigned char) tmp[d] : 0)) { mp5r_put(&w, tmp + i, k - i); mp5r_put(&w, "<id>", 4); i = d; continue; }
                }
            }
        }
        /* IPv4 */
        if (mp5r_isdig((unsigned char) ch) && !mp5r_isdig(prev) && (l = mp5r_ipv4(tmp, m, i)) != 0) { mp5r_put(&w, "<address>", 9); i += l; continue; }
        /* IPv6 */
        if ((mp5r_ishex((unsigned char) ch) || ch == ':') && !mp5r_isalnum(prev) && prev != '_' && prev != ':' && prev != '.') {
            size_t e = i;
            while (e < m && (mp5r_ishex((unsigned char) tmp[e]) || tmp[e] == ':')) e++;
            if (e < m && tmp[e] == '.') {   /* embedded IPv4 tail */
                size_t t = e;
                while (t > i && tmp[t - 1] != ':') t--;
                { size_t q = mp5r_ipv4(tmp, m, t); if (q && t > i) e = t + q; }
            }
            if (e - i >= 2 && mp5r_is_ipv6(tmp + i, e - i)) { mp5r_put(&w, "<address>", 9); i = e; continue; }
        }
        if (w.n + 1 < w.cap) w.o[w.n++] = ch;
        i++;
    }
    w.o[w.n] = 0;
    free(tmp);
    return w.n;
}

/* ---- queue file ----------------------------------------------------------------------------------------------------------------------------- */
typedef struct Mp5rReport {
    unsigned seq;
    char kind[12];       /* "manual" "freeze" "fatal" "stuck" "desync" */
    char* note;          /* all four heap strings, never NULL after mp5r_parse */
    char* log;
    char* events;
    char* conn;
} Mp5rReport;

static inline void mp5r_free(Mp5rReport* r) { free(r->note); free(r->log); free(r->events); free(r->conn); r->note = r->log = r->events = r->conn = NULL; }

/* serialises into a malloc'ed buffer (caller frees); the strings are cut at their caps */
static inline char* mp5r_pack(const Mp5rReport* r, size_t* out_len)
{
    const char* parts[4] = { r->note ? r->note : "", r->log ? r->log : "", r->events ? r->events : "", r->conn ? r->conn : "" };
    static const char* const names[4] = { "note", "log", "events", "conn" };
    static const size_t caps[4] = { MP5R_NOTE_MAX, MP5R_LOG_MAX, MP5R_EVENTS_MAX, MP5R_CONN_MAX };
    size_t total = 64, len = 0; int i; char* b;
    for (i = 0; i < 4; i++) { size_t l = strlen(parts[i]); if (l > caps[i]) l = caps[i]; total += l + 24; }
    b = (char*) malloc(total);
    if (!b) return NULL;
    len = (size_t) snprintf(b, total, "MP5REPORT 1 %u %.11s\n", r->seq, r->kind);
    for (i = 0; i < 4; i++) {
        size_t l = strlen(parts[i]), from = 0;
        if (l > caps[i]) { from = l - caps[i]; l = caps[i]; }   /* the END of a long text is what matters */
        len += (size_t) snprintf(b + len, total - len, "%s %u\n", names[i], (unsigned) l);
        memcpy(b + len, parts[i] + from, l); len += l; b[len++] = '\n';
    }
    if (out_len) *out_len = len;
    return b;
}

/* parses a queue file; returns 1 and fills r (heap strings), or 0 (r untouched) */
static inline int mp5r_parse(const char* b, size_t n, Mp5rReport* r)
{
    static const char* const names[4] = { "note", "log", "events", "conn" };
    static const size_t caps[4] = { MP5R_NOTE_MAX, MP5R_LOG_MAX, MP5R_EVENTS_MAX, MP5R_CONN_MAX };
    char* sec[4] = { 0, 0, 0, 0 };
    unsigned seq = 0; char kind[12] = "";
    size_t p = 0; int i;
    char line[64];
    #define MP5R_LINE() do { size_t q = 0; while (p < n && b[p] != '\n') { if (q + 1 < sizeof line) line[q++] = b[p]; p++; } if (p >= n) goto bad; p++; line[q] = 0; } while (0)
    MP5R_LINE();
    if (sscanf(line, "MP5REPORT 1 %u %11s", &seq, kind) < 1) goto bad;
    for (i = 0; i < 4; i++) {
        unsigned len; char nm[16];
        MP5R_LINE();
        if (sscanf(line, "%15s %u", nm, &len) != 2 || strcmp(nm, names[i]) != 0 || len > caps[i] || p + len + 1 > n || b[p + len] != '\n') goto bad;
        sec[i] = (char*) malloc((size_t) len + 1);
        if (!sec[i]) goto bad;
        memcpy(sec[i], b + p, len); sec[i][len] = 0; p += len + 1;
    }
    #undef MP5R_LINE
    r->seq = seq; snprintf(r->kind, sizeof r->kind, "%s", kind);
    r->note = sec[0]; r->log = sec[1]; r->events = sec[2]; r->conn = sec[3];
    return 1;
bad:
    for (i = 0; i < 4; i++) free(sec[i]);
    return 0;
}

#endif
