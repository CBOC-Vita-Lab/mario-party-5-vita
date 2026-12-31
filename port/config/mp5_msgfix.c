/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "port/test_env.h"
#include "mp5_msgfix.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* rules, first match at a position wins: write specific phrases before general ones.  ' ' in a find text matches one or more spaces / line breaks,
 * "{S}" matches one inserted-message code (31 n) and in a replacement writes that code again. */
static const struct { const char* find; const char* repl; } kRules[] = {
    /* wording2: sentences with a hand-set line break or a literal slot name, before the general rules */
    { "the Memory Card in Slot A has already been loaded", "Save A has already\nbeen loaded" },
    { "from a Memory Card in Slot B", "from\nSave B" },
    { "no Memory Card in Slot", "no save data in Save" },
    { "There is no Memory Card inserted", "There is no save data available" },
    { "reinsert the original Memory Card", "restore your original save data" },
    { "Please insert a Memory Card in {S}", "Please free up some storage space" },
    { "The device in {S} is not supported", "This storage is not supported" },
    { "needs to be formatted", "needs to be reset" },
    { "couldn't be formatted", "couldn't be reset" },
    { "has been formatted", "has been reset" },
    { "is formatted", "is reset" },
    { "Formatting failed", "Reset failed" },
    { "Formatting...", "Resetting..." },
    { "Select a Slot", "Select a save" },
    { "Do not touch the Memory Card in {S} or the POWER Button", "Do not turn off the system" },
    { "Do not touch the Memory Card or the POWER Button", "Do not turn off the system" },
    { "Saving to the Memory Card in {S}", "Saving your game" },
    { "{S} Saving...", "Saving..." },                                      /* the plate while it saves: "Save A Saving..." */
    { "Formatting the Memory Card in {S}", "Resetting your save data" },
    { "Format the Memory Card in Slot A", "Reset your save data" },
    { "Manage Memory Card data", "Manage save data" },
    { "manage files from the GameCube Memory Card screen", "free up some storage space" },
    { "The data on the Memory Card in {S}", "Your save data" },
    { "The Memory Card in {S} is full", "Your storage is full" },
    { "The Memory Card in {S}", "Your save data" },
    { "the Memory Card in {S}", "your save data" },
    { "Insert a Memory Card into {S} and then", "Check your storage and then" },
    { "Insert the original Memory Card into {S} and then", "Restore your original save data and then" },
    { "Insert the original Memory Card into Slot B and", "Restore your original save data and" },
    { "You must insert a Memory Card in {S}", "You must free up some storage space" },
    { "insert a Memory Card", "free up some storage space" },
    { "A Memory Card has been inserted into {S}", "Your save data has changed" },
    { "A Memory Card has been inserted into Slot B", "Your save data has changed" },
    { "The game will reset to the Memory Card Screen", "The game will restart" },
    { "The Memory Card originally inserted into Slot A is now in Slot B", "Your save data has changed" },
    { "Please insert a different Memory Card into Slot B", "Please choose a different save file" },
    { "Memory Card in {S}", "save data" },
    { "a Memory Card", "a save file" },
    { "the Memory Card", "the save data" },
    { "The Memory Card", "The save data" },
    { "Memory Card", "Save Data" },
    { "insert a Controller into Controller Socket {S}", "connect a controller for Player {S}" },
    { "insert a Controller into Controller Socket", "connect a controller for the player" },
    { "controlled only with P1's Controller", "controlled only by Player 1" },
    { "controlled only with P2's Controller", "controlled only by Player 2" },
    { "controlled only with P3's Controller", "controlled only by Player 3" },
    { "controlled only with P4's Controller", "controlled only by Player 4" },
    { "Saved data in {S} was corrupted and will be repaired", "Your saved data was corrupted and will be repaired" },
    { "Slot A", "Save A" },
    { "Slot B", "Save B" },
    { "Set the Rumble Feature", "Settings: controls, picture and more" },   /* Options wheel: the Rumble slot is the port's Settings item */
    { "The Rumble Feature", "Vibration" },
    { "the Rumble Feature", "Vibration" },
    { "Rumble Feature", "Vibration" },
    { "Rumble ON", "Vibration ON" },
    { "Rumble OFF", "Vibration OFF" },
    { "Control Stick", "Left Stick" },
    /* rumble minigames: the games fall back to an "!" mark when vibration is off or the pad has no motor (the handheld) */
    { "Check Rumble When Approaching Buckets", "Check Vibration or ! Marks" },
    /* (the minigame names "Rumble Ready" / "Rumble Fumble" stay as Nintendo named them: they are titles, not hardware words) */
    { "the rumble pattern", "the buzz pattern" },
    { "the rumble", "the buzz" },
};
#define NRULES ((int) (sizeof kRules / sizeof kRules[0]))

int mp5_msgfix_rule_count(void) { return NRULES; }

static int enc_char(char c)
{
    switch (c) {
        case ' ': return 16;
        case ',': return 130;
        case '.': return 133;
        case '!': return 194;
        case '?': return 195;
        case '\'': return 92;
        case '-': return 61;
        case '+': return 60;
        case ':': return 123;
        case '/': return 95;
        case '(': return 93;
        case ')': return 94;
        case '&': return 126;
        case '%': return 124;
        case '#': return 135;
        case '_': return 134;
        case '"': return 91;
    }
    return (unsigned char) c;
}

/* Text of the port's own pages, names from other consoles included.  Only characters the game's font has are written: anything else (control codes, which the
 * window would obey, and one whole UTF-8 character) is one '?'.  The line break is for the port's own texts below (nl). */
static int encode(const char* s, unsigned char* out, int outmax, int nl)
{
    int n = 0;
    if (outmax <= 0) return 0;
    for (; *s && n < outmax - 1; s++) {
        const unsigned char c = (unsigned char) *s;
        const int e = enc_char(*s);
        if (c == 0xC3 && (unsigned char)s[1] == 0xA7) { out[n++] = 212; ++s; continue; }
        if (c >= 0x80 && c < 0xC0) continue;   /* the rest of a UTF-8 character: its first byte wrote the '?' */
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || e != c || (nl && c == '\n')) out[n++] = (unsigned char) e;
        else out[n++] = (unsigned char) enc_char('?');
    }
    out[n] = 0;
    return n;
}
int mp5_msg_encode(const char* s, unsigned char* out, int outmax) { return encode(s, out, outmax, 0); }

enum { P_LIT = 1, P_SPC, P_INS };
typedef struct { unsigned char kind, ch; } PItem;
typedef struct { PItem find[96]; int nf; unsigned char repl[96]; int nr; /* in repl, 0xFF = re-emit the captured insert */ } Rule;

static Rule s_rules[NRULES];
static int s_parsed;

static void parse_rules(void)
{
    int r;
    for (r = 0; r < NRULES; r++) {
        const char* f = kRules[r].find;
        const char* p = kRules[r].repl;
        Rule* R = &s_rules[r];
        R->nf = R->nr = 0;
        while (*f) {
            if (!strncmp(f, "{S}", 3)) { R->find[R->nf].kind = P_INS; R->nf++; f += 3; }
            else if (*f == ' ') { R->find[R->nf].kind = P_SPC; R->nf++; f++; }
            else { R->find[R->nf].kind = P_LIT; R->find[R->nf].ch = (unsigned char) enc_char(*f); R->nf++; f++; }
        }
        while (*p) {
            if (!strncmp(p, "{S}", 3)) { R->repl[R->nr++] = 0xFF; p += 3; }
            else R->repl[R->nr++] = (unsigned char) enc_char(*p++);
        }
    }
    s_parsed = 1;
}

static int is_code(unsigned char c) { return c == 14 || c == 28 || c == 30 || c == 31; }
static int is_letter(unsigned char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'); }
static int lower(unsigned char c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }

/* Match rule at p (a token start).  Returns the end or NULL; *ins = captured insert code pointer. */
static const unsigned char* match(const Rule* R, const unsigned char* p, const unsigned char** ins)
{
    int i;
    *ins = NULL;
    for (i = 0; i < R->nf; i++) {
        const PItem* it = &R->find[i];
        if (!*p) return NULL;
        if (it->kind == P_LIT) {
            if (is_code(*p) || lower(*p) != lower(it->ch)) return NULL;
            if (i == 0 && *p != it->ch) return NULL;      /* the first letter is case sensitive: "The" and "the" are different rules */
            p++;
        } else if (it->kind == P_SPC) {
            if (*p != 16 && *p != 10) return NULL;
            while (*p == 16 || *p == 10) p++;
        } else {
            if (*p != 31) return NULL;
            *ins = p;
            p += 2;
        }
    }
    /* word boundaries: a rule that starts / ends with a letter must not cut a word */
    if (R->find[R->nf - 1].kind == P_LIT && is_letter(R->find[R->nf - 1].ch) && is_letter(*p)) return NULL;
    return p;
}

#define CACHE_N 4096
typedef struct { unsigned key; const unsigned char* src; unsigned char* out; int used; } Entry;
static Entry s_cache[CACHE_N];

void mp5_msgfix_reset(void)
{
    int i;
    for (i = 0; i < CACHE_N; i++) { free(s_cache[i].out); s_cache[i].out = NULL; s_cache[i].used = 0; }
}

/* ---- line re-flow: the game breaks lines by hand (code 10), so a longer replacement must not run out of its window ---- */
static int vis_width(const unsigned char* p, const unsigned char* e)    /* visible characters of p..e */
{
    int w = 0;
    while (p < e) {
        if (*p == 28 || *p == 30) p += 2;
        else if (*p == 14 || *p == 31) { w++; p += 2; }
        else { w++; p++; }
    }
    return w;
}

static int longest_line(const unsigned char* m)
{
    int best = 0;
    const unsigned char* ls = m;
    for (;; m++) {
        if (*m == 10 || *m == 255 || !*m) {
            int w = vis_width(ls, m);
            if (w > best) best = w;
            ls = m + 1;
            if (!*m) break;
        } else if (is_code(*m)) m++;
    }
    return best;
}

/* Rebuilds every page (text between 255 bytes) of out that has a line wider than the original message's widest line, breaking at spaces. */
static unsigned char* reflow(const unsigned char* orig, unsigned char* out)
{
    int W = longest_line(orig), orig_break = 0;
    { const unsigned char* t = orig; while (*t) { if (*t == 10) orig_break = 1; t += is_code(*t) ? 2 : 1; } }
    size_t n = 0, cap = 0;
    unsigned char *res, *q = out;
    while (out[cap]) cap++;
    res = (unsigned char*) malloc(cap * 2 + 64);
    if (!res) return out;
    for (;;) {
        unsigned char* pe = q;
        int too_long = 0, indent = 0, bad = 0;
        const unsigned char* ls = q;
        while (*pe && *pe != 255) {
            if (is_code(*pe)) { pe += 2; continue; }
            pe++;
        }
        /* inspect the page [q, pe) */
        {
            const unsigned char* t;
            for (t = q; t <= pe; ) {
                if (t == pe || *t == 10) {
                    if (vis_width(ls, t) > W) too_long = 1;
                    if (t != pe && (t[1] == 16 || t[1] == 32)) indent = 1;
                    ls = t + 1;
                    if (t == pe) break;
                    t++;
                } else t += is_code(*t) ? 2 : 1;
            }
            bad = indent || !orig_break;           /* indented choice lines or messages that never had a line break (titles) stay as they are */
        }
        if (too_long && !bad) {
            const unsigned char* w0 = q;
            int col = 0;
            while (w0 < pe) {
                const unsigned char* w1 = w0;
                int ww;
                while (w1 < pe && *w1 != 16 && *w1 != 10) w1 += is_code(*w1) ? 2 : 1;
                ww = vis_width(w0, w1);
                if (col > 0 && col + 1 + ww > W) { res[n++] = 10; col = 0; }
                else if (col > 0) { res[n++] = 16; col++; }
                memcpy(res + n, w0, (size_t) (w1 - w0));
                n += (size_t) (w1 - w0); col += ww;
                w0 = w1;
                while (w0 < pe && (*w0 == 16 || *w0 == 10)) w0++;
            }
        } else {
            memcpy(res + n, q, (size_t) (pe - q)); n += (size_t) (pe - q);
        }
        if (!*pe) break;
        res[n++] = *pe++;      /* the 255 */
        q = pe;
    }
    res[n] = 0;
    free(out);
    return res;
}

static unsigned char* rewrite(const unsigned char* msg)
{
    const unsigned char* p = msg;
    size_t cap = 0, n = 0;
    unsigned char* out;
    int changed = 0;
    while (msg[cap]) cap += is_code(msg[cap]) ? 2 : 1;
    cap = cap * 2 + 64;
    out = (unsigned char*) malloc(cap);
    if (!out) return NULL;
    while (*p) {
        int r, hit = 0;
        unsigned char c = *p;
        if (c == 31 || (is_letter(c) && (p == msg || !is_letter(p[-1]) || (p >= msg + 2 && is_code(p[-2]))))) {
            for (r = 0; r < NRULES && !hit; r++) {
                const unsigned char *ins, *end;
                if (s_rules[r].find[0].kind == P_LIT && s_rules[r].find[0].ch != c) continue;
                end = match(&s_rules[r], p, &ins);
                if (end) {
                    int k;
                    for (k = 0; k < s_rules[r].nr; k++) {
                        if (s_rules[r].repl[k] == 0xFF) { if (ins) { out[n++] = ins[0]; out[n++] = ins[1]; } }
                        else out[n++] = s_rules[r].repl[k];
                    }
                    p = end; hit = 1; changed = 1;
                }
            }
        }
        if (hit) continue;
        if (is_code(c)) { out[n++] = *p++; out[n++] = *p++; }
        else out[n++] = *p++;
        if (n + 80 > cap) { cap *= 2; out = (unsigned char*) realloc(out, cap); if (!out) return NULL; }
    }
    out[n] = 0;
    if (!changed) { free(out); return NULL; }
    return reflow(msg, out);
}

/* WS6: messages that are empty in the game's own data (the rules pages of Beach Volleyball / Ice Hockey): short rules adapted from those two games' own tutorials
 * (messages 0023:0018 and 0024:0014).  Key = dir << 16 | number. */
static unsigned char* fill_empty(unsigned key)
{
    static const struct { unsigned key; const char* text; } kFill[] = {
        { (63u << 16) | 376, "Two teams of two battle it out\non the sand. Bump or spike the\nball into the other court. The\nfirst team to the set score wins." },
        { (63u << 16) | 381, "Teams of three, goalie included,\nbattle it out on the ice. Score as\nmany goals as you can. The team\nwith the most goals wins." },
    };
    size_t i;
    for (i = 0; i < sizeof kFill / sizeof kFill[0]; i++) {
        if (kFill[i].key == key) {
            unsigned char* out = (unsigned char*) malloc(strlen(kFill[i].text) + 1);
            if (out) encode(kFill[i].text, out, (int) strlen(kFill[i].text) + 1, 1);
            return out;
        }
    }
    return NULL;
}

/* MP5_MSGFIX_LOG=1: prints "msgfix DDDD:NNNN" with the original and the rewritten text (before / after evidence on the host run) */
static void log_text(const char* tag, const unsigned char* m)
{
    fprintf(stderr, "  %s ", tag);
    for (; *m; m++) {
        if (is_code(*m)) { fprintf(stderr, "{%d:%d}", m[0], m[1]); m++; }
        else if (*m == 16) fputc(' ', stderr);
        else if (*m == 10) fputs("\\n", stderr);
        else if (*m == 133) fputc('.', stderr);
        else if (*m == 130) fputc(',', stderr);
        else if (*m == 92) fputc('\'', stderr);
        else if (*m == 194) fputc('!', stderr);
        else if (*m == 195) fputc('?', stderr);
        else if (*m == 255) fputs("<pg>", stderr);
        else if (*m >= 32 && *m < 127) fputc(*m, stderr);
        else fprintf(stderr, "<%d>", *m);
    }
    fputc('\n', stderr);
}

const unsigned char* mp5_msgfix(const unsigned char* msg, unsigned key)
{
    Entry* e;
    unsigned h, tries;
    if (!msg) return NULL;
    if (MP5_TEST_ENV("MP5_NO_VITA_TEXT")) return NULL;      /* debug: the original GameCube wording */
    if (!s_parsed) parse_rules();
    h = (key * 2654435761u) >> 20;
    for (tries = 0; tries < CACHE_N; tries++, h++) {
        e = &s_cache[h % CACHE_N];
        if (!e->used) {
            e->used = 1; e->key = key; e->src = msg;
            e->out = *msg ? rewrite(msg) : fill_empty(key);
            if (e->out && MP5_TEST_ENV("MP5_MSGFIX_LOG")) {
                fprintf(stderr, "[msgfix] %04u:%04u\n", key >> 16, key & 0xFFFF);
                log_text("-", msg);
                log_text("+", e->out);
            }
            return e->out;
        }
        if (e->key == key && e->src == msg) return e->out;
    }
    return (*msg ? rewrite(msg) : fill_empty(key)) /* table full: leaks one copy, cannot happen with < 4096 messages */;
}
