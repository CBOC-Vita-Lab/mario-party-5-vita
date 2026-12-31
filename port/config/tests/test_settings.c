#include "mp5_settings.h"
#include "../vita/src/ui/controls_layout.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
int main(void){
  unlink("/tmp/mp5_test_settings.ini");
  mp5s_set_path("/tmp/mp5_test_settings.ini");
  mp5s_load();
  for(int i=0;i<MP5S_COUNT;i++) assert(mp5s_is_default(i));
  assert(mp5s_save()==1); assert(access("/tmp/mp5_test_settings.ini",F_OK)!=0); /* nothing written */
  mp5s_set(MP5S_LAYOUT,1); mp5s_set(MP5S_STICK,8); mp5s_set(MP5S_MUSIC,3); mp5s_set(MP5S_SFX,99);
  assert(mp5s_get(MP5S_SFX)==10);
  assert(mp5s_save()==1);
  FILE*f=fopen("/tmp/mp5_test_settings.ini","r"); char b[400]; size_t n=fread(b,1,399,f); b[n]=0; fclose(f); puts(b);
  assert(strstr(b,"control_layout=nintendo")&&strstr(b,"stick_sensitivity=8")&&strstr(b,"music_volume=3")&&!strstr(b,"sfx_volume"));
  mp5s_set_path("/tmp/mp5_test_settings.ini"); mp5s_load();
  assert(mp5s_get(MP5S_LAYOUT)==1&&mp5s_get(MP5S_STICK)==8&&mp5s_get(MP5S_MUSIC)==3&&mp5s_get(MP5S_SFX)==10);
  assert(mp5s_stick_scale_pct()==130);
  mp5s_reset(); mp5s_save(); assert(access("/tmp/mp5_test_settings.ini",F_OK)!=0);
  int ids[8]; for(int p=0;p<MP5S_PAGES;p++){int c=mp5s_page_rows(p,ids); printf("%s: %d rows\n",mp5s_page_title(p),c); assert(c>0&&c<=5);}
  for(int i=0;i<MP5S_COUNT;i++) assert(strlen(mp5s_info(i)->name)<=24);
  /* Speed page: defaults are the shipped required ones; changes reach the environment, tester keys win */
  mp5s_reset(); assert(mp5s_get(MP5S_CLOCKS)==0 && mp5s_get(MP5S_CORE4)==0 && mp5s_get(MP5S_BOOTCHECK)==0 && mp5s_get(MP5S_PERF)==0);
  unsetenv("MP5_PSVSHELL"); unsetenv("core3"); unsetenv("MP5_REQUIRE_OC"); unsetenv("MP5_PACE_CATCHUP"); unsetenv("MP5_CLOCKS_SYSTEM");
  mp5s_apply_env(); assert(!getenv("MP5_PSVSHELL") && !getenv("core3") && !getenv("MP5_REQUIRE_OC") && !getenv("MP5_PACE_CATCHUP"));
  mp5s_set(MP5S_CLOCKS,1); mp5s_set(MP5S_CORE4,1); mp5s_set(MP5S_BOOTCHECK,1); mp5s_set(MP5S_PERF,1);
  mp5s_apply_env(); assert(!strcmp(getenv("MP5_PSVSHELL"),"0") && !strcmp(getenv("core3"),"0") && !strcmp(getenv("MP5_REQUIRE_OC"),"0") && !strcmp(getenv("MP5_PACE_CATCHUP"),"0") && !strcmp(getenv("MP5_CLOCKS_SYSTEM"),"1"));
  mp5s_reset(); mp5s_apply_env(); assert(!getenv("MP5_PSVSHELL") && !getenv("core3"));   /* back to default clears them */
  { char l[120]; int n=0; while(mp5s_about_line(n,l,sizeof l)) { printf("about: %s\n",l); n++; } assert(n>=8);
    mp5s_status st={1,500,222,1,1,0}; mp5s_set_status(&st); mp5s_about_line(2,l,sizeof l); assert(l[0]!='!'); st.arm_mhz=444; mp5s_set_status(&st); mp5s_about_line(2,l,sizeof l); assert(l[0]=='!'); }
  /* About: the disc image line and the "Convert for faster loading" row (set by the Vita's first-run check) */
  { char l[120]; int i, n0=0, n1=0, found=0;
    while(mp5s_about_line(n0,l,sizeof l)) n0++;
    assert(!mp5s_about_convert_row());
    mp5s_set_disc("Mario Party 5 (USA).rvz","RVZ, zstd",0);
    assert(!mp5s_about_convert_row());
    for(i=0; mp5s_about_line(i,l,sizeof l); i++) { n1++; if(strstr(l,"Disc image: Mario Party 5 (USA).rvz (RVZ, zstd)")) { found=1; assert(l[0]=='-'); } }
    assert(found && n1==n0);                 /* the line takes a place, the page does not grow */
    mp5s_set_disc("game.gcz","GCZ",1);
    assert(mp5s_about_convert_row());
    for(i=0,found=0; mp5s_about_line(i,l,sizeof l); i++) if(strstr(l,"Disc image: game.gcz (GCZ)")) { found=1; assert(l[0]=='!'); }   /* a slow format is a warning line */
    assert(found);
    mp5s_set_disc("an_extremely_long_name_of_a_dump_file_that_goes_on_and_on_and_on_forever.wia","WIA, lzma",1);
    for(i=0; mp5s_about_line(i,l,sizeof l); i++) if(strstr(l,"Disc image:")) assert(strlen(l)<=80 && strstr(l,".wia (WIA, lzma)"));
    mp5s_set_disc("","",0); assert(!mp5s_about_convert_row()); }
  /* P12: Online Settings (Connection, Input Delay, player name) and the ping display row */
  { int ids2[8], k; char t[64];
    mp5s_reset(); mp5s_save();
    k=mp5s_page_rows(MP5S_PAGE_ONLINE,ids2); assert(k==2 && ids2[0]==MP5S_CONNECTION && ids2[1]==MP5S_DELAY);
    k=mp5s_page_rows(3,ids2); assert(k==5);   /* Picture: 4 rows + Ping Display, the 5-row limit */
    assert(!mp5s_relay_only() && mp5s_input_delay_frames()==0 && !mp5s_ping_hud() && !mp5s_player_name()[0]);
    mp5s_set(MP5S_CONNECTION,1); mp5s_set(MP5S_DELAY,4); mp5s_set(MP5S_PING,1);
    assert(mp5s_relay_only() && mp5s_input_delay_frames()==4 && mp5s_ping_hud());
    mp5s_value_text(MP5S_DELAY,t,sizeof t); assert(!strcmp(t,"4 frames"));
    assert(mp5s_set_player_name("  KIRA=#;\x01\x7f \xc3\xa9 and a very long name indeed ")==15 && !strchr(mp5s_player_name(),'='));
    assert(mp5s_set_player_name("  Kira  ")==4 && !strcmp(mp5s_player_name(),"Kira"));
    assert(mp5s_dirty() && mp5s_save()==1 && !mp5s_dirty());
    { FILE*g=fopen("/tmp/mp5_test_settings.ini","r"); char bb[400]; size_t nn=fread(bb,1,399,g); bb[nn]=0; fclose(g);
      assert(strstr(bb,"connection=relay")&&strstr(bb,"input_delay=4")&&strstr(bb,"ping_display=on")&&strstr(bb,"player_name=Kira")); }
    mp5s_load();
    assert(mp5s_relay_only() && mp5s_input_delay_frames()==4 && mp5s_ping_hud() && !strcmp(mp5s_player_name(),"Kira"));
    mp5s_set_player_name("Other"); assert(mp5s_dirty()); mp5s_discard(); assert(!strcmp(mp5s_player_name(),"Kira") && !mp5s_dirty());
    mp5s_set_player_name(""); assert(mp5s_dirty());   /* only the name changed: saving keeps the other settings */
    mp5s_save(); mp5s_load(); assert(!mp5s_player_name()[0] && mp5s_relay_only());
    mp5s_set_player_name("Kira"); mp5s_reset(); assert(!mp5s_player_name()[0] && mp5s_input_delay_frames()==0);   /* Reset to Defaults clears the name too */
    mp5s_save(); assert(access("/tmp/mp5_test_settings.ini",F_OK)!=0);
    /* a name alone is stored, and a bad delay in the file is ignored */
    { FILE*g=fopen("/tmp/mp5_test_settings.ini","w"); fputs("player_name=Zed\ninput_delay=9\nconnection=banana\n",g); fclose(g); }
    mp5s_load(); assert(!strcmp(mp5s_player_name(),"Zed") && mp5s_input_delay_frames()==0 && !mp5s_relay_only());
    mp5s_reset(); mp5s_save(); }
  /* Zoom, Auto-60 MSAA, Stick Deadzone, 6th page (Graphics) */
  { int ids3[8], k; char b[800], t[64];
    static const int exp_zoom[6] = { 100, 105, 110, 115, 120, 95 };
    mp5s_reset(); mp5s_save();
    assert(MP5S_PAGES == 7 && !strcmp(mp5s_page_title(5), "Graphics") && !strcmp(mp5s_page_title(6), "Game"));
    k = mp5s_page_rows(0, ids3); assert(k == 5);
    k = mp5s_page_rows(5, ids3); assert(k == 2 && ids3[0] == MP5S_AA && ids3[1] == MP5S_AUTOQ);
    assert(mp5s_zoom_pct() == 100 && mp5s_autoq_enabled() == 1 && mp5s_deadzone_pct() == 10);
    for (int zi = 0; zi < 6; zi++) { mp5s_set(MP5S_ZOOM, zi); assert(mp5s_zoom_pct() == exp_zoom[zi]); }
    assert(mp5s_set(MP5S_ZOOM, 99) == 0 && mp5s_zoom_pct() == 100);
    mp5s_set(MP5S_ZOOM, 5); mp5s_value_text(MP5S_ZOOM, t, sizeof t); assert(!strcmp(t, "95%"));
    mp5s_set(MP5S_DEADZONE, 0); assert(mp5s_get(MP5S_DEADZONE) == 1 && mp5s_deadzone_pct() == 6);
    mp5s_set(MP5S_DEADZONE, 99); assert(mp5s_get(MP5S_DEADZONE) == 10 && mp5s_deadzone_pct() == 24);
    mp5s_set(MP5S_DEADZONE, 7); assert(mp5s_deadzone_pct() == 18);
    mp5s_set(MP5S_AUTOQ, 1); assert(!mp5s_autoq_enabled() && !mp5s_needs_restart());
    unsetenv("MP5_GXM_AUTOQ");
    mp5s_apply_env(); assert(!strcmp(getenv("MP5_GXM_AUTOQ"), "0"));
    assert(mp5s_save() == 1 && !mp5s_dirty());
    { FILE* g = fopen("/tmp/mp5_test_settings.ini", "r"); size_t nn = fread(b, 1, sizeof b - 1, g); b[nn] = 0; fclose(g);
      assert(strstr(b, "zoom=95%") && strstr(b, "autoq=off") && strstr(b, "deadzone=7")); }
    mp5s_load();
    assert(mp5s_get(MP5S_ZOOM) == 5 && mp5s_zoom_pct() == 95);
    assert(mp5s_get(MP5S_AUTOQ) == 1 && !mp5s_autoq_enabled());
    assert(mp5s_get(MP5S_DEADZONE) == 7 && mp5s_deadzone_pct() == 18);
    mp5s_set(MP5S_AUTOQ, 0); mp5s_apply_env(); assert(!getenv("MP5_GXM_AUTOQ"));
    mp5s_reset(); mp5s_save(); assert(access("/tmp/mp5_test_settings.ini", F_OK) != 0); }
  /* Game page: Unlock Everything is off by default, applies at once and is stored as unlock_everything=on */
  { int ids4[8], k; char b[400];
    mp5s_reset(); mp5s_save();
    k = mp5s_page_rows(6, ids4); assert(k == 5 && ids4[0] == MP5S_UNLOCK && ids4[4] == MP5S_LANGUAGE);
    assert(!mp5s_unlock_all());
    mp5s_set(MP5S_UNLOCK, 1); assert(mp5s_unlock_all() && !mp5s_needs_restart());
    assert(mp5s_save() == 1);
    { FILE* g = fopen("/tmp/mp5_test_settings.ini", "r"); size_t nn = fread(b, 1, sizeof b - 1, g); b[nn] = 0; fclose(g); assert(strstr(b, "unlock_everything=on")); }
    mp5s_load(); assert(mp5s_unlock_all());
    mp5s_set(MP5S_UNLOCK, 0); assert(!mp5s_unlock_all()); mp5s_discard(); assert(mp5s_unlock_all());
    mp5s_reset(); mp5s_save(); assert(!mp5s_unlock_all() && access("/tmp/mp5_test_settings.ini", F_OK) != 0); }
  /* Game page: Computer Turns, Party Setup, Screen Shake and the last party's choices */
  { static const int kP[MP5S_PARTY_N] = { 0, 3, 8, 4, 1,  5, 4, 6, 9,  0, 1, 2, 3,  0, 9, 1, 0 };
    int v[MP5S_PARTY_N], bad[MP5S_PARTY_N], i; char b2[800];
    mp5s_reset(); mp5s_save();
    assert(!mp5s_fast_turns() && mp5s_screen_shake() && !mp5s_party_last_used() && !mp5s_last_party(v));
    assert(mp5s_set_last_party(kP) == 1 && !mp5s_last_party(v) && mp5s_save() == 1);   /* Standard: nothing is handed out and nothing is written */
    assert(access("/tmp/mp5_test_settings.ini", F_OK) != 0);
    mp5s_set(MP5S_COMTURN, 1); mp5s_set(MP5S_SETUP, 1); mp5s_set(MP5S_SHAKE, 1);
    assert(mp5s_fast_turns() && !mp5s_screen_shake() && mp5s_party_last_used() && !mp5s_needs_restart());
    assert(!mp5s_last_party(v));                                                /* what was offered under Standard is forgotten */
    assert(mp5s_set_last_party(kP) == 1 && mp5s_set_last_party(kP) == 0 && mp5s_last_party(v) && !memcmp(v, kP, sizeof v));
    for (i = 0; i < MP5S_PARTY_N; i++) { memcpy(bad, kP, sizeof bad); bad[i] = 10 + i; assert(!mp5s_set_last_party(bad)); bad[i] = -1; assert(!mp5s_set_last_party(bad)); }
    memcpy(bad, kP, sizeof bad); bad[6] = bad[5]; assert(!mp5s_set_last_party(bad));   /* the same character twice */
    assert(mp5s_save() == 1);
    { FILE* g = fopen("/tmp/mp5_test_settings.ini", "r"); size_t nn = fread(b2, 1, sizeof b2 - 1, g); b2[nn] = 0; fclose(g);
      assert(strstr(b2, "computer_turns=fast\n") && strstr(b2, "party_setup=last\n") && strstr(b2, "screen_shake=off\n") && strstr(b2, "last_party=0,3,8,4,1,5,4,6,9,0,1,2,3,0,9,1,0\n")); }
    mp5s_load(); memset(v, 0, sizeof v); assert(mp5s_last_party(v) && !memcmp(v, kP, sizeof v));
    { static const char* const kBad[] = { "0,3,8,4,1,5,4,6,9,0,1,2,3,0,9,1", "0,3,8,4,1,5,4,6,9,0,1,2,3,0,9,1,0,0", "0,7,8,4,1,5,4,6,9,0,1,2,3,0,9,1,0", "", "x", "0,3,8,4,1,5,5,6,9,0,1,2,3,0,9,1,0", "0,3,8,4,1,5,4,6,9,0,1,2,3,0,9,1,-1" };
      unsigned k;
      for (k = 0; k < sizeof kBad / sizeof kBad[0]; k++) { FILE* g = fopen("/tmp/mp5_test_settings.ini", "w"); fprintf(g, "party_setup=last\nlast_party=%s\n", kBad[k]); fclose(g); mp5s_load(); assert(mp5s_party_last_used() && !mp5s_last_party(v)); } }
    mp5s_set_last_party(kP); mp5s_save(); mp5s_set(MP5S_SETUP, 0); assert(!mp5s_last_party(v)); mp5s_discard(); assert(mp5s_last_party(v));
    mp5s_reset(); assert(!mp5s_last_party(v)); mp5s_save(); assert(access("/tmp/mp5_test_settings.ini", F_OK) != 0);
    { int ids3[8]; assert(mp5s_page_rows(MP5S_PAGES - 1, ids3) == 5 && ids3[0] == MP5S_UNLOCK && ids3[1] == MP5S_COMTURN && ids3[2] == MP5S_SETUP && ids3[3] == MP5S_SHAKE && ids3[4] == MP5S_LANGUAGE); } }
  /* Custom Controls (MP5_LAYOUT_CUSTOM + custom_bind_*) */
  { static const char* const exp_act[MP5_CUSTOM_BIND_COUNT] = { "Confirm / Jump", "Back / Cancel", "Erase / Quit", "Map / Copy", "Practice", "Left Shoulder", "Right Shoulder", "Pause" };
    static const int exp_def[MP5_CUSTOM_BIND_COUNT] = { VS_CROSS, VS_CIRCLE, VS_SQUARE, VS_TRIANGLE, VS_SELECT, VS_L, VS_R, VS_START };
    char b[800];
    mp5s_reset(); mp5s_save();
    for (int r = 0; r < MP5_CUSTOM_BIND_COUNT; r++) {
      assert(!strcmp(mp5s_custom_bind_action_name(r), exp_act[r]));
      assert(mp5s_custom_bind_get(r) == exp_def[r]);
    }
    assert(!strcmp(mp5s_custom_bind_action_name(-1), "") && !strcmp(mp5s_custom_bind_action_name(8), ""));
    assert(mp5s_custom_bind_get(-1) == VS_NONE && mp5s_custom_bind_get(8) == VS_NONE);
    assert(!mp5s_dirty());
    mp5s_set(MP5S_LAYOUT, MP5_LAYOUT_CUSTOM);
    mp5s_custom_bind_set(GCB_A, VS_TRIANGLE);
    mp5s_custom_bind_set(GCB_Z, VS_REAR);
    mp5s_custom_bind_set(GCB_START, VS_SELECT);
    mp5s_custom_bind_set(GCB_A, VS_NONE);   /* invalid: ignored */
    mp5s_custom_bind_set(GCB_B, VS_LSTICK); /* invalid: ignored */
    mp5s_custom_bind_set(99, VS_CROSS);     /* invalid: ignored */
    assert(mp5s_custom_bind_get(GCB_A) == VS_TRIANGLE && mp5s_custom_bind_get(GCB_B) == VS_CIRCLE);
    assert(mp5s_dirty() && mp5s_save() == 1 && !mp5s_dirty());
    { FILE* g = fopen("/tmp/mp5_test_settings.ini", "r"); size_t nn = fread(b, 1, sizeof b - 1, g); b[nn] = 0; fclose(g);
      assert(strstr(b, "control_layout=custom") && strstr(b, "bind_a=triangle") && strstr(b, "bind_z=rear") && strstr(b, "bind_start=select") && !strstr(b, "bind_b=")); }
    mp5s_load();
    assert(mp5s_get(MP5S_LAYOUT) == MP5_LAYOUT_CUSTOM);
    assert(mp5s_custom_bind_get(GCB_A) == VS_TRIANGLE && mp5s_custom_bind_get(GCB_Z) == VS_REAR && mp5s_custom_bind_get(GCB_START) == VS_SELECT);
    assert(mp5s_custom_bind_get(GCB_L) == VS_L && mp5s_custom_bind_get(GCB_R) == VS_R);
    /* dirty / discard on custom binds */
    mp5s_custom_bind_set(GCB_L, VS_R); assert(mp5s_dirty());
    mp5s_custom_bind_set(GCB_L, VS_L); assert(!mp5s_dirty());
    mp5s_custom_bind_set(GCB_L, VS_R); assert(mp5s_dirty());
    mp5s_discard(); assert(!mp5s_dirty() && mp5s_custom_bind_get(GCB_L) == VS_L);
    /* custom_bind_reset resets only custom bindings and marks dirty */
    mp5s_custom_bind_reset(); assert(mp5s_dirty() && mp5s_get(MP5S_LAYOUT) == MP5_LAYOUT_CUSTOM);
    for (int r = 0; r < MP5_CUSTOM_BIND_COUNT; r++) assert(mp5s_custom_bind_get(r) == exp_def[r]);
    mp5s_discard(); assert(mp5s_custom_bind_get(GCB_A) == VS_TRIANGLE);
    /* bad values in config.ini ignored */
    { FILE* g = fopen("/tmp/mp5_test_settings.ini", "w"); fputs("zoom=999%\nbind_a=banana\nbind_x=r\n", g); fclose(g); }
    mp5s_load(); assert(mp5s_get(MP5S_ZOOM) == 0 && mp5s_custom_bind_get(GCB_A) == VS_CROSS && mp5s_custom_bind_get(GCB_X) == VS_R);
    mp5s_reset(); assert(mp5s_custom_bind_get(GCB_X) == VS_SQUARE && mp5s_get(MP5S_LAYOUT) == MP5_LAYOUT_STANDARD);
    mp5s_save(); assert(access("/tmp/mp5_test_settings.ini", F_OK) != 0); }
  mp5s_save();
  puts("settings ok"); return 0; }
