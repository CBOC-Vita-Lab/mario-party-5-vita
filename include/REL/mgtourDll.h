#ifndef _MGTOURDLL_H
#define _MGTOURDLL_H

#include "msm_se.h"
#include "msm_stream.h"
#include "msm.h"

#include "game/gamework.h"
#include "game/pad.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/charman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/window.h"
#include "game/hsfex.h"
#include "game/mgdata.h"
#include "game/flag.h"

#include "messdir_enum.h"

// Messages of the minigame tournament mode (message directory MGMODE_TO)
#define MESS_MGMODE_TO(n) MESSNUM(MESS_MGMODE_TO, n)

// Tournament work flag bits (work->flag)
#define TOURFLAG_WINBUSY (1 << 5)

// One player slot of the tournament work (stride 0x30)
typedef struct TourPlayer_s {
    /* 0x00 */ HU3DMODELID mdlId;
    /* 0x02 */ HU3DMOTID motId[8];
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ s16 no;
    /* 0x16 */ s16 charNo;
    /* 0x18 */ s16 padNo;
    /* 0x1A */ s8 mot;
    /* 0x1C */ float rotEnd;
    /* 0x20 */ float rot;
    /* 0x24 */ HuVecF pos;
} TOURPLAYER;

// Minigame entry of the tournament (stride 6, table at work+0x138)
typedef struct TourMg_s {
    /* 0x0 */ u16 ovl;
    /* 0x2 */ s16 mgNo;
    /* 0x4 */ s8 mgIdx;
} TOURMG;

#define TOUR_MG_MAX 15

// Game mode work (lives in mgModeWork, 0x44 bytes cleared at exit)
typedef struct TourModeWork_s {
    /* 0x00 */ s8 cur;
    /* 0x01 */ s8 list[TOUR_MG_MAX];
    /* 0x10 */ u8 flag;
    /* 0x11 */ s8 num;
    /* 0x12 */ s8 unk12[4];
    /* 0x16 */ s8 order[4];
    /* 0x1A */ u8 unk1A[2];
    /* 0x1C */ HuVecF camPos;
    /* 0x28 */ HuVecF camUp;
    /* 0x34 */ HuVecF camTarget;
    /* 0x40 */ float camFov;
} TOURMODEWORK;

#define TOUR_MODEFLAG_EXIT (1 << 0)

// Main work (bss lbl_1_bss_16820, size 0xEC0)
typedef struct TourWork_s {
    /* 0x000 */ TOURPLAYER player[4];
    /* 0x0C0 */ HU3DMODELID guideMdlId;
    /* 0x0C2 */ u8 unkC2[0xDC-0xC2];
    /* 0x0DC */ HuVecF guidePos;
    /* 0x0E8 */ HU3DMODELID unkE8;
    /* 0x0EA */ u8 unkEA[0x110-0xEA];
    /* 0x110 */ OMOBJMAN *objman;
    /* 0x114 */ ANIMDATA *scrollAnim;
    /* 0x118 */ float scrollU;
    /* 0x11C */ float scrollV;
    /* 0x120 */ s16 unk120;
    /* 0x122 */ HUWINID winId;
    /* 0x124 */ u32 mesFlag;
    /* 0x128 */ u32 flag;
    /* 0x12C */ u32 mesWaitFlag;
    /* 0x130 */ int streamNo;
    /* 0x134 */ int seNo;
    /* 0x138 */ TOURMG mg[TOUR_MG_MAX];
    /* 0x192 */ HU3DMODELID mdlId[0x12];
    /* 0x1B6 */ u8 unk1B6[2];
    /* 0x1B8 */ ANIMDATA *mgPic[TOUR_MG_MAX];
    /* 0x1F4 */ int mgNum;
    /* 0x1F8 */ HU3DPARMANID parMan[24];
    /* 0x228 */ s16 unk228;
    /* 0x22A */ s8 sortNo[4];
    /* 0x22E */ u8 unk22E[2];
    /* 0x230 */ int loadDone;
    /* 0x234 */ int mgIdx;
    /* 0x238 */ s8 rotMode;
    /* 0x239 */ u8 pad239[3];
    /* 0x23C */ float rotSpeed;
    /* 0x240 */ HuVecF camPosSave;
    /* 0x24C */ HuVecF camTargetSave;
    /* 0x258 */ CAMMOTIONWORK camMot[66];
    /* 0xEB8 */ int camMotNum;
    /* 0xEBC */ u8 unkEBC[4];
} TOURWORK;


// Accessors defined in mgtournament.c (original names kept)
HUWINID fn_1_660(void);
void fn_1_708(void);
void fn_1_750(void);
void fn_1_7AC(u32 flag);
void fn_1_7C8(u32 flag);
u32 fn_1_7E4(u32 flag);
void fn_1_854(u32 flag);
void fn_1_870(u32 flag);
u32 fn_1_88C(u32 flag);
u32 fn_1_8A4(void);
int fn_1_904(int no);
int fn_1_938(int no);
int fn_1_99C(void);
int fn_1_9D4(int no);
int fn_1_96C(void);
int fn_1_984(void);

// score.c
void fn_1_B8C4(s16 layerNo);
void fn_1_C434(s16 *mdlIds, TOURPLAYER *player);
void fn_1_C76C(void);
void fn_1_C7BC(int *order, int *charNo);
void fn_1_C804(void);
void fn_1_CB8C(int *order);
void fn_1_CFEC(int mode);
void fn_1_D29C(int mode);
void fn_1_D418(int mode);
void fn_1_D61C(int mode);
int fn_1_D630(void);
void fn_1_D820(int mode, TOURPLAYER *player);

// mess.c
void fn_1_FBD0(void);
void fn_1_FC34(void);
void fn_1_FC90(void);
void fn_1_FD3C(void);
void fn_1_FDE8(void);
void fn_1_FE94(void);
void fn_1_FF40(void);
void fn_1_FF9C(void);
void fn_1_10018(void);
void fn_1_10110(void);
void fn_1_10178(void);
void fn_1_101FC(void);
void fn_1_10288(void);
void fn_1_102E4(void);

#endif
