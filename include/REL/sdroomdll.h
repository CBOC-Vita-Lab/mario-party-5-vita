#ifndef _REL_SDROOMDLL_H
#define _REL_SDROOMDLL_H

// Super Duel Mode garage/menus (sdroomdll). Header owner: the sdroom/machine/filename/
// picture/desk/tournament/ending worker. garage.c and garagesave.c use this too.
// Names that still read lbl_1_* are original symbols whose purpose is not fully known yet.

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/gamework.h"

// ---- machine.c data ----
// lbl_1_data_150.. part tables (one per category), entry size 0x10
typedef struct SdRoomPart_s {
    /* 0x00 */ s32 dataNum[3];
    /* 0x0C */ u8 cost;
    /* 0x0D */ s8 val[3];
} SdRoomPart;

// lbl_1_data_500 entry, size 0x38 (11 entries)
typedef struct SdRoomTire_s {
    /* 0x00 */ s32 dataNum[4];
    /* 0x10 */ s32 unk10[3];
    /* 0x1C */ float hookOfs;
    /* 0x20 */ float hookOfs2;
    /* 0x24 */ float unk24;
    /* 0x28 */ float unk28;
    /* 0x2C */ float unk2C;
    /* 0x30 */ float unk30;
    /* 0x34 */ u32 flags; // low nibble = tire layout type
} SdRoomTire;

// lbl_1_data_768 entry, size 0x1C (11 entries)
typedef struct SdRoomBody_s {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ float unk10;
    /* 0x14 */ float unk14;
    /* 0x18 */ s32 unk18;
} SdRoomBody;

// lbl_1_data_89C entry, size 0x1C (13 entries)
typedef struct SdRoomGun_s {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ s32 bulletDataNum;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} SdRoomGun;

// Garage machine model set built by fn_1_42E0 (original struct size not known; 0x2C used)
typedef struct SdRoomMachine_s {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ s16 bodyNo;
    /* 0x14 */ s16 tireNo;
    /* 0x16 */ s16 gunNo;
    /* 0x18 */ s16 armorNo;
    /* 0x1A */ s16 bodyMdl;
    /* 0x1C */ s16 tireMdl[4];
    /* 0x24 */ s16 gunMdl;
    /* 0x26 */ s16 armorMdl;
    /* 0x28 */ float hookOfs;
} SdRoomMachine;

extern SdRoomPart *lbl_1_data_4E0[5];
extern s16 lbl_1_data_4F4[6];
extern SdRoomTire lbl_1_data_500[11];
extern SdRoomBody lbl_1_data_768[11];
// lbl_1_data_A08 entry, size 0x54 (13 entries): per-gun bullet parameters
typedef struct SdRoomBullet_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ float unkC[6];
    /* 0x24 */ s32 particleCnt[12];
} SdRoomBullet;

extern SdRoomGun lbl_1_data_89C[13];
extern SdRoomBullet lbl_1_data_A08[13];
extern s32 lbl_1_data_B4C[11][5];
extern s32 lbl_1_data_F28[12];
extern char *lbl_1_data_101C[17];

// ---- bss owned by garage.c's range but used by machine.c / others ----
extern float lbl_1_bss_5B8;   // fade alpha of the dark overlay (fn_1_4D0C/fn_1_4E14)
extern s16 lbl_1_bss_5BC[4];  // last pad button state read per player
extern s16 lbl_1_bss_5C4;     // layer of the overlay hook
extern s16 lbl_1_bss_5C6;     // overlay hook refcount
extern s16 lbl_1_bss_5C8[4];  // part unlock mask per category (fn_1_3F00)

// Shared bss that lies in garage.c's bss range (0x568..0x750) but is used by several units.
// Types follow the load/store width in the asm (lha = s16); purpose notes are guesses.
extern s16 lbl_1_bss_568[2];
extern s16 lbl_1_bss_56C;
extern s16 lbl_1_bss_56E;     // window id (info window), used by name entry
extern s16 lbl_1_bss_570;     // window id (help window), used by name entry
extern s16 lbl_1_bss_584[3];
extern s16 lbl_1_bss_58A;
extern s16 lbl_1_bss_58C[]; // model ids ([2]..[5] are hidden while the shop is open)
extern s32 lbl_1_bss_5AC;

// ---- machine.c ----
void fn_1_3E8C(s16 cat, s16 no);
s32 fn_1_3EC0(s16 cat, s16 no);
void fn_1_3F00(void);
s16 fn_1_414C(s16 cat, s16 no);
void fn_1_4238(s16 arg0);
void fn_1_42E0(SdRoomMachine *m, s16 body, s16 tire, s16 gun, s16 armor);
void fn_1_44E4(SdRoomMachine *m, s16 body, s16 tire, s16 gun, s16 armor);
void fn_1_4534(SdRoomMachine *m, float x, float y, float z);
void fn_1_4590(SdRoomMachine *m, float x, float y, float z);
void fn_1_45E4(SdRoomMachine *m, float x, float y, float z);
void fn_1_4638(SdRoomMachine *m, s16 cameraBit);
void fn_1_4680(SdRoomMachine *m, s16 layerNo);
void fn_1_46C4(SdRoomMachine *m, s32 visible);
void fn_1_4724(SdRoomMachine *m);
void fn_1_480C(SdRoomMachine *m);
void fn_1_484C(s16 layerNo);
void fn_1_4D0C(s16 layerNo);
void fn_1_4E14(void);
u16 fn_1_4F24(u16 playerMask);
u16 fn_1_4FD0(u16 playerMask);
u16 fn_1_507C(u16 playerMask);
u16 fn_1_5118(u16 playerMask);

// ---- filename.c ----
void NameEnterInit(void);
s32 NameEnterMain(char *dst, s32 playerMask);

// ---- picture.c ----
void fn_1_19324(void);
void fn_1_193C0(void);
void fn_1_1A528(s16 no);

// ---- functions of other units used across units ----
void fn_1_7298(void);  // garage.c
void fn_1_7320(void);  // garage.c
void fn_1_16024(void); // garagesave.c
void fn_1_16064(void); // garagesave.c


// ---- sdroom.c / tournament.c / ending.c / garage.c entry points used across units ----
void fn_1_13B1C(void);  // garagesave.c
void fn_1_13D08(void);  // garagesave.c
void fn_1_556C(void);   // garage.c
void fn_1_5854(s16 garageNo); // garage.c
void fn_1_1C25C(void);  // tournament.c
void fn_1_1C260(void);  // tournament.c
void fn_1_256B4(void);  // desk.c
void fn_1_1C13C(void);  // picture.c
void fn_1_20870(s16 *pair); // ending.c
void fn_1_23280(void);  // ending.c
extern s32 lbl_1_data_1DAC[12]; // tournament.c, used by ending.c

#endif
