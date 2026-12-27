#ifndef _E3SETUPDLL_H
#define _E3SETUPDLL_H

#include "game/object.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/gamework.h"
#include "game/mgdata.h"
#include "game/audio.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/pad.h"
#include "game/thpmain.h"
#include "game/data.h"
#include "game/charman.h"

#include "datadir_enum.h"

#define STAGE_MOT_MAX 256
#define STAGE_MODEL_MAX 256
#define STAGE_MODEL_NONE -1

typedef struct StageModel_s {
    unsigned int dataNum;
    s16 motMdl;
    HuVecF pos;
    HuVecF rot;
    HuVecF scale;
    s16 cameraBit;
} STAGE_MODEL;

extern STAGE_MODEL StageMdlTbl[];
extern HU3DMODELID StageMdlId[];
extern HU3DMOTID StageMotId[];

extern GXColor lbl_1_data_2E;
extern HU3DMODELID lbl_1_bss_76[10];
extern HU3DMODELID lbl_1_bss_EE[11];

void StageModelCreate(STAGE_MODEL *model);
void ToueiDispInit(void);
void MgNameInit(void);
s16 MgNameCreate(u32 nameMes);

#endif
