#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Settings audit: every Settings row and choice must reach a live reader (Strikers item 7).

Dumps every row / choice of port/config/mp5_settings.c (by compiling a small dumper against it), then for each row:
  * round-trips each choice through config.ini (write, reload, same value),
  * collects what the row feeds: direct reads of the row through mp5s_get / mp5s_*_pct / mp5s_widescreen_mode (READERS_DIRECT),
    and the environment variables mp5s_apply_env() sets for it (READERS_ENV),
  * requires a READERS entry (file + function) for each of them, checks the reader file still contains the token next to a config/env read
    in that function, and that the written value passes the reader's parse rule and changes what the reader sees.
Also lists config / environment keys that the port reads but that have no Settings row (fine for debug switches; informational).
Exit status 1 on any failure.   Usage: python3 -I audit_settings_keys.py [--quiet]
"""
import os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.abspath(os.path.join(HERE, '..', '..'))          # .../port
CFG = os.path.join(PORT, 'config')
QUIET = '--quiet' in sys.argv

# ---- parse rules of the readers: value string (None = unset) -> what the reader does -------------------------------------------------------------
def cint(v, fb):                    # melee_cfg_int: strtol, the whole string must be digits, else the fallback
    if v is None or v == '': return fb
    return int(v) if re.fullmatch(r'[+-]?\d+', v) else fb
def clamp(x, lo, hi): return max(lo, min(hi, x))

RULES = {
    'MP5_VITA_STRETCH': lambda v: 1 if v is not None and v[:1] == '1' else 0,            # getenv, first char '1'
    'GXV_RENDER_MSAA':  lambda v: {1: 1, 2: 2, 3: 2, 4: 4}[clamp(cint(v, 2), 1, 4)],      # EnvInt clamp 1..4 -> samples
    'MP5_MSAA':         lambda v: 4 if cint(v, 2) >= 4 else (2 if cint(v, 2) == 2 else 1), # gxm_core: >=4 4x, ==2 2x, else none
    'MP5_PACE_CATCHUP': lambda v: cint(v, 1) != 0,
    'MP5_PSVSHELL':     lambda v: cint(v, 1) != 0,
    'MP5_ARM_MHZ':      lambda v: cint(v, 500) >= 470,                                      # >= 470: the OC check / clock request apply
    'MP5_CLOCKS_SYSTEM': lambda v: cint(v, 0) != 0,
    'core3':            lambda v: not (v is not None and v[:1] == '0'),                     # vita_cores.cpp: first char '0' = off
    'MP5_REQUIRE_OC':   lambda v: cint(v, 1) != 0,
    'MP5_SKIP_DRAW':    lambda v: cint(v, 1) != 0,
    'MP5_GXM_AUTOQ':    lambda v: cint(v, 1) != 0,
    'MP5_AUDIO_OUT_RATE': lambda v: cint(v, 48000) == 32000,                                  # vita_audio_sink.c: 32000 = 32 kHz port, anything else 48 kHz
}

# ---- READERS: Settings row -> where it is read ----------------------------------------------------------------------------------------------------
# direct reads of a row (token searched in the file, inside the named function): (file under port/ or repo root, function, token)
READERS_DIRECT = {
    'MP5S_LAYOUT':    [('runtime/pad_vita_emul.c', None, 'MP5S_LAYOUT'), ('vita/src/pad_map.c', None, 'MP5S_LAYOUT'), ('vita/src/ui/prompts.c', None, 'MP5S_LAYOUT')],
    'MP5S_REAR':      [('vita/src/pad_map.c', None, 'MP5S_REAR'), ('vita/src/ui/prompts.c', None, 'MP5S_REAR')],
    'MP5S_STICK':     [('vita/src/pad_map.c', None, 'mp5s_stick_scale_pct'), ('runtime/pad_vita_emul.c', None, 'mp5s_stick_scale_pct')],
    'MP5S_DEADZONE':  [('vita/src/pad_map.c', None, 'mp5s_deadzone_pct'), ('runtime/pad_vita_emul.c', None, 'mp5s_deadzone_pct')],
    'MP5S_ZOOM':      [('gxm/gxm_efb.cpp', None, 'mp5s_zoom_pct')],
    'MP5S_AUTOQ':     [('vita/src/ui/settings_page.c', 'applied', 'mp5s_autoq_enabled')],
    'MP5S_UNLOCK':    [('runtime/unlock_all.c', 'PortUnlockAll', 'mp5s_unlock_all')],
    'MP5S_COMTURN':   [('runtime/play_options.c', 'fast_wanted', 'mp5s_fast_turns')],
    'MP5S_SETUP':     [('runtime/play_options.c', 'PortPartyLast', 'mp5s_party_last_used'), ('src/REL/mdpartyDll/mdparty.c', 'PartyLast', 'PortPartyLast')],
    'MP5S_SHAKE':     [('runtime/play_options.c', 'PortShake', 'mp5s_screen_shake')],
    'MP5S_LANGUAGE':  [('vita/src/vita_lang.c', 'mp5_lang_init', 'MP5S_LANGUAGE')],
    'MP5S_VIBRATION': [('vita/src/pad_map.c', None, 'MP5S_VIBRATION')],
    'MP5S_TOUCH':     [('vita/src/pad_map.c', None, 'MP5S_TOUCH')],
    'MP5S_DPAD':      [('vita/src/pad_map.c', None, 'MP5S_DPAD'), ('runtime/pad_vita_emul.c', None, 'MP5S_DPAD')],
    'MP5S_PADS':      [('vita/src/pad_map.c', None, 'MP5S_PADS')],
    'MP5S_MUSIC':     [('vita/src/ui/settings_page.c', 'mp5_settings_apply_audio', 'MP5S_MUSIC')],
    'MP5S_SFX':       [('vita/src/ui/settings_page.c', 'mp5_settings_apply_audio', 'MP5S_SFX')],
    'MP5S_ASPECT':    [('runtime/widescreen.c', 'PortWsGetMode', 'mp5s_widescreen_mode'), ('src/game/window.c', None, 'MP5S_ASPECT')],
    'MP5S_HUD':       [('runtime/widescreen.c', 'ws_place', 'mp5s_hud_edges')],
    'MP5S_MOVIES':    [('runtime/widescreen.c', None, 'mp5s_movies_fill')],   # placeholder: movie code reads it (WS1 item 5)
    'MP5S_FPS':       [('src/game/window.c', None, 'MP5S_FPS')],
    'MP5S_CORE4':     [('vita/src/vita_main.c', None, 'MP5S_CORE4')],       # the About line; the behaviour itself is the env var core3 (READERS_ENV)
    'MP5S_BOOTCHECK': [('vita/src/ui/firstrun.c', 'oc_requirements_check', 'MP5S_BOOTCHECK')],   # written there; the behaviour is MP5_REQUIRE_OC
    # P12: the multiplayer rows are read by the net layer (net/mp5net_settings.c hands them to the engine / service client; the ping HUD reads its own row)
    'MP5S_PING':       [('net/ui/ping_hud.c', 'mp5_ping_poll', 'mp5s_ping_hud')],
    'MP5S_CONNECTION': [('net/mp5net_settings.c', 'mp5net_settings_relay_only', 'mp5s_relay_only'), ('net/mp5net_settings.c', 'mp5net_settings_apply', 'mp5s_relay_only')],
    'MP5S_DELAY':      [('net/mp5net_settings.c', 'mp5net_settings_delay', 'mp5s_input_delay_frames'), ('net/mp5net_settings.c', 'mp5net_settings_apply', 'mp5s_input_delay_frames')],
}
# rows whose only effect is the environment (set by mp5s_apply_env): they need >= 1 env reader below
ENV_ONLY = ['MP5S_AUDIO_RATE', 'MP5S_SCREEN', 'MP5S_AA', 'MP5S_PERF', 'MP5S_CLOCKS', 'MP5S_CORE4', 'MP5S_BOOTCHECK']
# environment variable set by mp5s_apply_env -> readers: (file, function, token-line regex of the read)
READERS_ENV = {
    'MP5_VITA_STRETCH':  [('vita/src/vgx_host_vita_mp5.cpp', 'WantStretch', r'getenv\("MP5_VITA_STRETCH"\)')],
    'GXV_RENDER_MSAA':   [('gx/vgx/vgx/src/vgx_backend_gl.cpp', 'FixedEfbSamples', r'EnvInt\("GXV_RENDER_MSAA"')],
    'MP5_MSAA':          [('vita/src/vgx_host_vita_mp5.cpp', None, r'melee_cfg_int\("MP5_MSAA"')],
    'MP5_PACE_CATCHUP':  [('vita/src/vita_pace.c', None, r'melee_cfg_int\("MP5_PACE_CATCHUP"')],
    'MP5_SKIP_DRAW':     [('runtime/skip_draw.c', 'skip_init', r'PortCfgInt\("MP5_SKIP_DRAW"')],
    'MP5_GXM_AUTOQ':     [('gxm/gxm_core.cpp', None, r'getenv\("MP5_GXM_AUTOQ"\)')],
    'MP5_PSVSHELL':      [('vita/src/vita_psvshell.c', None, r'melee_cfg_int\("MP5_PSVSHELL"')],
    'MP5_ARM_MHZ':       [('vita/src/vita_clocks.c', 'arm_decision', r'melee_cfg_int\("MP5_ARM_MHZ"'), ('vita/src/ui/firstrun.c', 'oc_requirements_check', r'melee_cfg_int\("MP5_ARM_MHZ"')],
    'MP5_CLOCKS_SYSTEM': [('vita/src/vita_clocks.c', 'mp5_clocks_start', r'melee_cfg_int\("MP5_CLOCKS_SYSTEM"')],
    'core3':             [('vita/src/vita_cores.cpp', 'ReadSwitchesOnce', r'CfgGet\("core3"\)'), ('vita/src/ui/firstrun.c', 'oc_requirements_check', r'melee_cfg_int\("core3"')],
    'MP5_AUDIO_OUT_RATE': [('vita/src/vita_audio_sink.c', 'sink_open', r'melee_cfg_int\("MP5_AUDIO_OUT_RATE"')],
    'MP5_REQUIRE_OC':    [('vita/src/ui/firstrun.c', 'oc_requirements_check', r'melee_cfg_int\("MP5_REQUIRE_OC"')],
}
# the UI files that must list the rows from the table (so a row cannot be missing from a page)
UI_FILES = ['vita/src/ui/settings_page.c', 'vita/src/ui/settings_screen.c']

failures, notes = [], []
def fail(m): failures.append(m)
def say(m=''):
    if not QUIET: print(m)

def resolve(rel):
    for base in (PORT, os.path.abspath(os.path.join(PORT, '..'))):
        p = os.path.join(base, rel)
        if os.path.exists(p): return p
    return None

FUNC_DEF = re.compile(r'^[A-Za-z_][\w \t\*:<>,]*[ \t\*&]([A-Za-z_]\w*)\s*\([^;]*$')
def function_at(lines, idx):
    """name of the function that contains line idx (last column-0 definition line above it)"""
    for i in range(idx, -1, -1):
        m = FUNC_DEF.match(lines[i])
        if m and not lines[i].startswith(('#', 'static const', 'extern')) and lines[i][0] not in ' \t}':
            return m.group(1)
    return None

def check_token(rel, func, token_re, label):
    p = resolve(rel)
    if not p: fail('%s: reader file %s not found' % (label, rel)); return False
    lines = open(p, encoding='utf-8', errors='replace').read().split('\n')
    hit = [i for i, l in enumerate(lines) if re.search(token_re, l) and not l.lstrip().startswith(('//', '*', '/*'))]
    if not hit: fail('%s: %s no longer contains %s' % (label, rel, token_re)); return False
    if func:
        fns = [function_at(lines, i) for i in hit]
        if func not in fns: fail('%s: %s reads it in %s, READERS says %s' % (label, rel, sorted(set(map(str, fns))), func)); return False
    return True

# ---- dump the table by compiling a dumper against mp5_settings.c -----------------------------------------------------------------------------------
DUMPER = r'''
#include "mp5_settings.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
extern char** environ;
static char* snap[400]; static int nsnap;
static void take(void){ int i; for(i=0;i<nsnap;i++) free(snap[i]); nsnap=0; for(i=0;environ[i]&&nsnap<400;i++) snap[nsnap++]=strdup(environ[i]); }
static const char* in_snap(const char* name, size_t n){ int i; for(i=0;i<nsnap;i++) if(!strncmp(snap[i],name,n)&&snap[i][n]=='=') return snap[i]+n+1; return NULL; }
int main(int argc,char**argv){
  int id,v,i; char t[64]; const char* ini=argv[1];
  mp5s_set_path(ini);
  for(id=0;id<MP5S_COUNT;id++){
    const mp5s_desc* d=mp5s_info(id);
    int lo=d->is_scale?1:0, hi=d->is_scale?10:d->nchoice-1;
    printf("ROW\t%d\t%s\t%d\t%d\t%d\t%d\t%s\n",id,d->key,d->page,d->is_scale,d->def,d->nchoice,d->name);
    for(v=lo;v<=hi;v++){
      char line[200]="", env[600]=""; int rt=0, k; FILE* f;
      mp5s_reset(); mp5s_apply_env(); take();
      mp5s_set(id,v); mp5s_apply_env();
      for(i=0;environ[i];i++){ char* e=strchr(environ[i],'='); size_t n=e-environ[i]; const char* o=in_snap(environ[i],n);
        if(!o||strcmp(o,e+1)){ strcat(env,environ[i]); strcat(env," "); } }
      for(i=0;i<nsnap;i++){ size_t n=strchr(snap[i],'=')-snap[i]; if(!getenv_n(snap[i],n)){} }
      mp5s_value_text(id,t,sizeof t);
      remove(ini); mp5s_save();
      f=fopen(ini,"r"); if(f){ char b[200]; while(fgets(b,sizeof b,f)) if(b[0]!='#') { b[strcspn(b,"\r\n")]=0; strcat(line,b); } fclose(f); }
      mp5s_reset(); mp5s_load(); rt=(mp5s_get(id)==v);
      for(k=0;k<MP5S_COUNT;k++) if(k!=id && !mp5s_is_default(k)) rt=0;
      printf("CHOICE\t%d\t%d\t%s\t%s\t%d\t%s\n",id,v,t,line,rt,env);
    }
  }
  remove(ini);
  return 0;
}
'''
DUMPER = DUMPER.replace('      for(i=0;i<nsnap;i++){ size_t n=strchr(snap[i],\'=\')-snap[i]; if(!getenv_n(snap[i],n)){} }\n', '')

tmp = tempfile.mkdtemp(prefix='mp5audit')
src, exe, ini = os.path.join(tmp, 'dump.c'), os.path.join(tmp, 'dump'), os.path.join(tmp, 'a.ini')
open(src, 'w').write(DUMPER)
cc = subprocess.run(['gcc', '-w', '-I' + CFG, src, os.path.join(CFG, 'mp5_settings.c'), '-o', exe], capture_output=True, text=True)
if cc.returncode: print(cc.stderr); sys.exit(2)
env = {k: v for k, v in os.environ.items() if k not in RULES and not k.startswith('MP5_')}
out = subprocess.run([exe, ini], capture_output=True, text=True, env=env, cwd=tmp)
if out.returncode: print(out.stderr); sys.exit(2)

# enum names in the header, in order
hdr = open(os.path.join(CFG, 'mp5_settings.h')).read()
enum_body = re.search(r'typedef enum \{(.*?)MP5S_COUNT', hdr, re.S).group(1)
enum_body = re.sub(r'/\*.*?\*/', '', enum_body, flags=re.S)
ENUM = re.findall(r'\b(MP5S_[A-Z0-9_]+)\b', enum_body)

rows, choices = {}, {}
for ln in out.stdout.splitlines():
    f = ln.split('\t')
    if f[0] == 'ROW': rows[int(f[1])] = dict(key=f[2], page=int(f[3]), scale=int(f[4]), dflt=int(f[5]), n=int(f[6]), name=f[7])
    elif f[0] == 'CHOICE': choices.setdefault(int(f[1]), []).append(dict(v=int(f[2]), text=f[3], line=f[4], rt=f[5] == '1', env=dict(e.split('=', 1) for e in f[6].split())))

say('== Settings rows and choices (%d rows) ==' % len(rows))
env_seen = set()
for id, r in sorted(rows.items()):
    name = ENUM[id] if id < len(ENUM) else '?%d' % id
    label = '%s (%s)' % (name, r['key'])
    say('%-16s page %d  key %-20s default %s' % (name, r['page'], r['key'], r['dflt']))
    if len(r['name']) > 24: fail('%s: row name "%s" longer than 24 characters' % (label, r['name']))
    direct = READERS_DIRECT.get(name, [])
    # choices
    env_effects = {}
    for c in choices[id]:
        is_def = c['v'] == r['dflt']
        say('    %-3s %-18s ini: %-28s env: %s' % (c['v'], c['text'], c['line'] or '(not stored: default)', ' '.join('%s=%s' % kv for kv in sorted(c['env'].items())) or '-'))
        if not c['rt']: fail('%s: choice %d "%s" does not survive write + reload (line "%s")' % (label, c['v'], c['text'], c['line']))
        if is_def and c['line']: fail('%s: the default choice must not be stored, got "%s"' % (label, c['line']))
        if not is_def:
            exp = '%s=%d' % (r['key'], c['v']) if r['scale'] else None
            if not c['line'].startswith(r['key'] + '='): fail('%s: choice %d is stored as "%s"' % (label, c['v'], c['line']))
            elif exp and c['line'] != exp: fail('%s: scale value stored as "%s", expected %s' % (label, c['line'], exp))
        for var, val in c['env'].items():
            env_seen.add(var)
            env_effects.setdefault(var, []).append((c['v'], val, is_def))
            if var not in RULES or var not in READERS_ENV:
                fail('%s: environment variable %s set for choice %d has no READERS/RULES entry' % (label, var, c['v']))
                continue
            if is_def: fail('%s: default choice sets %s' % (label, var))
            # the value must pass the reader's parse rule and change what the reader sees compared with the variable being unset
            if RULES[var](val) == RULES[var](None):
                fail('%s: %s=%s is read as the unset default by its reader (the choice has no effect)' % (label, var, val))
    # the row needs a live reader
    n_env = len(env_effects)
    if not direct and not n_env: fail('%s: no READERS entry and no environment variable: nobody reads this row' % label)
    if name in ENV_ONLY and not n_env: fail('%s: expected to reach the platform through the environment, mp5s_apply_env sets nothing for it' % label)
    for (rel, fn, tok) in direct:
        if check_token(rel, fn, re.escape(tok), label): say('    reader: %s%s  [%s]' % (rel, ' ' + fn + '()' if fn else '', tok))
    # non-default choices of an env-only row must each set something
    if name in ENV_ONLY and name not in ('MP5S_CORE4', 'MP5S_BOOTCHECK') or (name in ENV_ONLY and not direct):
        for c in choices[id]:
            if c['v'] != r['dflt'] and not c['env']: fail('%s: choice %d "%s" sets no environment variable' % (label, c['v'], c['text']))
    for var in sorted(env_effects):
        for (rel, fn, tok) in READERS_ENV.get(var, []):
            if check_token(rel, fn, tok, label + ' -> ' + var): say('    reader: %s%s  [%s]' % (rel, ' ' + fn + '()' if fn else '', var))

# ids in the header vs the table
if len(ENUM) != len(rows): fail('enum has %d ids, table dumped %d rows' % (len(ENUM), len(rows)))
keys = [r['key'] for r in rows.values()]
if len(set(keys)) != len(keys): fail('duplicate config.ini keys in the table')
for name in READERS_DIRECT:
    if name not in ENUM: fail('READERS_DIRECT names %s, which is not a Settings id any more' % name)
for var in READERS_ENV:
    if var not in env_seen: fail('READERS_ENV has %s but mp5s_apply_env sets it for no choice (stale entry)' % var)
# the per-page limit (the UI shows 5 rows per page)
for p in range(7):
    n = sum(1 for r in rows.values() if r['page'] == p)
    if n == 0 or n > 5: fail('page %d has %d rows (1..5 allowed)' % (p, n))
# the Online Settings page (rows shown by the hub, not a Settings tab): 1..5 rows; its rows are not on a tab page, so a row with page >= 7 must be on it
MP5S_PAGE_ONLINE = int(re.search(r'#define MP5S_PAGE_ONLINE\s+(\d+)', hdr).group(1))
online = [r for r in rows.values() if r['page'] == MP5S_PAGE_ONLINE]
if not 1 <= len(online) <= 5: fail('Online Settings page has %d rows (1..5 allowed)' % len(online))
for r in rows.values():
    if r['page'] >= 7 and r['page'] != MP5S_PAGE_ONLINE: fail('%s is on page %d, which is neither a Settings tab nor the Online page' % (r['key'], r['page']))
# the Online Settings player name (text, not a table row): written, read back, sanitized (a second small dumper)
NAME_T = r'''
#include "mp5_settings.h"
#include <stdio.h>
#include <string.h>
int main(int argc,char**argv){ int n; mp5s_set_path(argv[1]); mp5s_load(); n=mp5s_set_player_name("  Ki=ra #1;  and a long name here"); mp5s_save();
  mp5s_set_player_name(""); mp5s_load(); printf("%d\t%s\n", n, mp5s_player_name()); remove(argv[1]); return 0; }
'''
nsrc, nexe = os.path.join(tmp, 'name.c'), os.path.join(tmp, 'name')
open(nsrc, 'w').write(NAME_T)
if subprocess.run(['gcc', '-w', '-I' + CFG, nsrc, os.path.join(CFG, 'mp5_settings.c'), '-o', nexe], capture_output=True).returncode: fail('player-name dumper did not build')
else:
    o = subprocess.run([nexe, ini], capture_output=True, text=True, cwd=tmp).stdout.rstrip('\n').split('\t')
    if len(o) != 2 or not (0 < len(o[1]) <= 15 and not re.search(r'[=#;]', o[1]) and o[1].startswith('Ki')): fail('player_name did not round-trip / sanitize: %r' % o)
for rel, fn, tok in [('net/mp5net_settings.c', 'mp5net_settings_name', 'mp5s_player_name')]:
    check_token(rel, fn, re.escape(tok), 'player_name')

# both UIs list their rows from the table
for rel in UI_FILES:
    pth = resolve(rel)
    txt = open(pth).read() if pth else ''
    if 'mp5s_page_rows' not in txt: fail('%s does not list its rows through mp5s_page_rows' % rel)

# ---- config keys / environment variables that are read but have no Settings row -------------------------------------------------------------------
SCAN_DIRS = ['runtime', 'vita/src', 'net', 'host', 'config']
rd = re.compile(r'(?:getenv|melee_cfg_int|melee_cfg_get|CfgGet|cfg_int|EnvInt)\(\s*"([A-Za-z0-9_]+)"')
read_by = {}
for d in SCAN_DIRS:
    for root, _, files in os.walk(os.path.join(PORT, d)):
        if '/tests' in root or '/vendor' in root: continue
        for f in files:
            if not f.endswith(('.c', '.cpp', '.h')): continue
            pth = os.path.join(root, f)
            for i, l in enumerate(open(pth, encoding='utf-8', errors='replace')):
                if l.lstrip().startswith(('//', '*', '/*')): continue
                for m in rd.finditer(l): read_by.setdefault(m.group(1), set()).add('%s:%d' % (os.path.relpath(pth, PORT), i + 1))
no_row = sorted(k for k in read_by if k not in env_seen)
say('\n== Read by the port but with no Settings row (%d; debug / tester switches unless listed below) ==' % len(no_row))
for k in no_row: say('  %-26s %s' % (k, ', '.join(sorted(read_by[k])[:3])))
# player-facing keys worth a second look: not debug-prefixed test hooks
PLAYER_LIKELY = [k for k in no_row if re.search(r'(ARM_MHZ|CLOCK|PAD|ASPECT|WIDESCREEN|VOLUME|AUDIO|VIBR|TOUCH)', k) and not re.search(r'(LOG|TEST|STRICT|SCRIPT|PROBE|TRACE)', k)]
say('\n  possibly player-facing (review): %s' % (', '.join(PLAYER_LIKELY) or 'none'))
# a Settings-produced env var that nobody reads would already have failed above; also flag Settings env vars not seen by the scan
for var in sorted(env_seen):
    if var not in read_by and not any(var == v for v in ('GXV_RENDER_MSAA',)): notes.append('%s is set by Settings but the scan of runtime/vita/net/host/config does not see a read (reader in %s)' % (var, READERS_ENV.get(var, [('?',)])[0][0]))

for n in notes: say('note: ' + n)
if failures:
    print('\nSETTINGS AUDIT FAILED (%d):' % len(failures))
    for f in failures: print('  - ' + f)
    sys.exit(1)
print('settings audit ok: %d rows, %d choices, %d environment variables, %d keys read without a row' % (len(rows), sum(len(c) for c in choices.values()), len(env_seen), len(no_row)))
