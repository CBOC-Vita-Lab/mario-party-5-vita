#include "REL/systemDll/work.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "humath.h"

static void TexBufFBCopy(SYS *sys, int unitNo);
static void ToueiZClear(void);
void MdTexBufObjPosSet(MDTEXBUF_UNIT *unit, HU3DMODELID modelId, char *objName, u16 cameraBit, HuVecF *ofsP);
void MdTexBufPosSet(MDTEXBUF_UNIT *unit, HuVecF *posP, u16 cameraBit);
// NOTE: hsfex.h declares the camera bit as s16; the original passes it as u16
void Hu3D3Dto2D(HuVecF *pos3D, u16 cameraBit, HuVecF *pos2D);
extern char *MdToueiHookNameTbl[10];

// TODO(shared header): these belong in include/REL/systemDll.h
void MdDebugFontPrint(const char *str, ...);

void MdSpriteCreate(SYS *sys);
void MdSpriteDispSet(int grpNo, int dispF);
HuVec2f *MdSpriteGrpPosGet(int grpNo);
HuVec2f *MdSpriteGrpScaleGet(int grpNo);
HuVec2f *MdSpritePosGet(int grpNo, int memberNo);
HuVec2f *MdSpriteScaleGet(int grpNo, int memberNo);
float *MdSpriteAlphaGet(int grpNo, int memberNo);
void MdSpriteDebug(SYS *sys);

// Unreferenced zero-initialized global of the original (bss 0x390)
int lbl_1_bss_390;

// File numbers below are data-dir 0xC3 numbers (no datanum header exists for that dir)
static u32 SpriteAnimFile[MDSPR_ANIM_MAX] = {
    0xC30044,
    0xC30045,
    0xC30046,
    0xC30047,
    0xC30048,
    0xC3005D,
    0xC30049,
    0xC3004A,
    0xC3004B,
    0xC3004C,
    0xC3004D,
    0xC3004E,
    0xC3004F,
    0xC30050,
    0xC30051,
    0xC30052,
    0xC30053,
    0xC30054,
    0xC30055,
    0xC30056,
    0xC30057,
    0xC30058,
    0xC30059,
    0xC3005A,
    0xC3005B,
    0xC3005C,
    0xC30061,
    0xC3005F,
    0xC30060,
    0x25001A,
    0xC3005E,
};

static MDSPR_INFO SpriteInfo[MDSPR_MAX] = {
    { 1, 2, { 0.0f, 0.0f }, { 1.0f, 8.0f }, 0.6f },
    { 0, 1, { 0.0f, -28.0f }, { 72.0f, 1.0f }, 1.0f },
    { 0, 1, { 0.0f, 32.0f }, { 72.0f, 1.0f }, 1.0f },
    { 2, 4, { -64.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 2, 4, { 64.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 2, 4, { 0.0f, -32.0f }, { 1.0f, 1.0f }, 1.0f },
    { 2, 4, { 0.0f, 32.0f }, { 1.0f, 1.0f }, 1.0f },
    { 3, 3, { -64.0f, 0.0f }, { 1.0f, 1.0f }, 0.5f },
    { 3, 3, { 64.0f, 0.0f }, { 1.0f, 1.0f }, 0.5f },
    { 3, 3, { 0.0f, -32.0f }, { 1.0f, 1.0f }, 0.5f },
    { 3, 3, { 0.0f, 32.0f }, { 1.0f, 1.0f }, 0.5f },
    { 4, 6, { -192.0f, -120.0f }, { 1.0f, 1.0f }, 1.0f },
    { 4, 6, { -128.0f, -120.0f }, { 1.0f, 1.0f }, 1.0f },
    { 4, 6, { -64.0f, -120.0f }, { 1.0f, 1.0f }, 1.0f },
    { 4, 6, { 0.0f, -120.0f }, { 1.0f, 1.0f }, 1.0f },
    { 4, 6, { 64.0f, -120.0f }, { 1.0f, 1.0f }, 1.0f },
    { 4, 6, { 128.0f, -120.0f }, { 1.0f, 1.0f }, 1.0f },
    { 4, 6, { 192.0f, -120.0f }, { 1.0f, 1.0f }, 1.0f },
    { 6, 7, { -192.0f, -80.0f }, { 1.0f, 1.0f }, 1.0f },
    { 6, 7, { -128.0f, -80.0f }, { 1.0f, 1.0f }, 1.0f },
    { 6, 7, { -64.0f, -80.0f }, { 1.0f, 1.0f }, 1.0f },
    { 6, 7, { 0.0f, -80.0f }, { 1.0f, 1.0f }, 1.0f },
    { 6, 7, { 64.0f, -80.0f }, { 1.0f, 1.0f }, 1.0f },
    { 6, 7, { 128.0f, -80.0f }, { 1.0f, 1.0f }, 1.0f },
    { 6, 7, { 192.0f, -80.0f }, { 1.0f, 1.0f }, 1.0f },
    { 7, 8, { -64.0f, -40.0f }, { 1.0f, 1.0f }, 1.0f },
    { 7, 8, { 0.0f, -40.0f }, { 1.0f, 1.0f }, 1.0f },
    { 7, 8, { 64.0f, -40.0f }, { 1.0f, 1.0f }, 1.0f },
    { 8, 5, { -64.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 9, 5, { 64.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0xA, 9, { 0.0f, -176.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0xB, 9, { 0.0f, -176.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0xC, 9, { 0.0f, -176.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0xD, 9, { 0.0f, -176.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0xE, 9, { 0.0f, -176.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0xF, 9, { 0.0f, -176.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x10, 9, { 0.0f, -176.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x12, 0xB, { -120.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x12, 0xB, { -40.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x12, 0xB, { 40.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x12, 0xB, { 120.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x11, 0xA, { -104.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x11, 0xA, { -24.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x11, 0xA, { 56.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x11, 0xA, { 136.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 0x1A, 0xC, { 0.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 2, 0xD, { 64.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
    { 2, 0xD, { -64.0f, 0.0f }, { 1.0f, 1.0f }, 1.0f },
};

static MDSPR_GRP_INFO SpriteGrpInfo[MDSPR_GRP_MAX] = {
    { 0, 2, 288.0f, 408.0f },
    { 3, 0xA, 288.0f, 240.0f },
    { 0xB, 0x11, 288.0f, 240.0f },
    { 0x12, 0x18, 288.0f, 240.0f },
    { 0x19, 0x1B, 288.0f, 240.0f },
    { 0x1C, 0x1D, 288.0f, 240.0f },
    { 0x1E, 0x24, 288.0f, 240.0f },
    { 0x25, 0x2C, 288.0f, 240.0f },
    { 0x2D, 0x2D, 288.0f, 240.0f },
    { 0x2E, 0x2F, 288.0f, 240.0f },
};

typedef struct MdCharFile_s {
    u32 model; //0x00
    u32 idleMot; //0x04
    u32 winMot; //0x08
} MDCHAR_FILE;

static void Touei1MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Touei2MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Touei3MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Touei4MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Touei5MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Touei6MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Touei7MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Touei8MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Touei9MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Touei10MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring1MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring2MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring3MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring4MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring5MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring6MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring7MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring8MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring9MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring10MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void Ring11MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void DrawMirror(HU3DMODEL *modelP, Mtx *mtx);
static void FontBGFilter(HU3DMODEL *modelP, Mtx *mtx);
static void ToneDownFilter(HU3DMODEL *modelP, Mtx *mtx);
void MdCopyWarpFilter(s16 layerNo);

static GXColor RingColorTbl[8] = {
    { 0xFF, 0x80, 0x00, 0x00 },
    { 0x00, 0x80, 0xFF, 0x00 },
    { 0x80, 0xFF, 0x00, 0x00 },
    { 0x00, 0xFF, 0x00, 0x00 },
    { 0xFF, 0x80, 0x00, 0x00 },
    { 0x00, 0xFF, 0xFF, 0x00 },
    { 0xFF, 0x00, 0x00, 0x00 },
    { 0x00, 0x80, 0xFF, 0x00 },
};

static void (*ToueiMatHookTbl[10])(HU3DDRAWOBJ *, HSFMATERIAL *) = {
    Touei1MatHook,
    Touei2MatHook,
    Touei3MatHook,
    Touei4MatHook,
    Touei5MatHook,
    Touei6MatHook,
    Touei7MatHook,
    Touei8MatHook,
    Touei9MatHook,
    Touei10MatHook,
};

static void (*RingMatHookTbl[11])(HU3DDRAWOBJ *, HSFMATERIAL *) = {
    Ring1MatHook,
    Ring2MatHook,
    Ring3MatHook,
    Ring4MatHook,
    Ring5MatHook,
    Ring6MatHook,
    Ring7MatHook,
    Ring8MatHook,
    Ring9MatHook,
    Ring10MatHook,
    Ring11MatHook,
};

void MdSpriteCreate(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDSPR_GRP_INFO *grpInfo;
    MDSPR_INFO *sprInfo;
    HUSPRGRPID grpId;
    int i;
    int j;
    int grpNum;
    for(i=0; i<MDSPR_ANIM_MAX; i++) {
        sprite->animP[i] = HuSprAnimRead(HuDataReadNum(SpriteAnimFile[i], HU_MEMNUM_OVL));
    }
    for(i=0; i<MDSPR_MAX; i++) {
        sprInfo = &SpriteInfo[i];
        sprite->sprId[i] = HuSprCreate(sprite->animP[sprInfo->animNo], 0, 0);
    }
    for(grpInfo=&SpriteGrpInfo[0], i=0; i<MDSPR_GRP_MAX; i++, grpInfo++) {
        grpNum = grpInfo->end-grpInfo->start+1;
        grpId = HuSprGrpCreate(grpNum);
        sprite->grpId[i] = grpId;
        for(sprInfo=&SpriteInfo[grpInfo->start], j=0; j<grpNum; j++, sprInfo++) {
            HuSprGrpMemberSet(grpId, j, sprite->sprId[grpInfo->start+j]);
            HuSprPriSet(grpId, j, sprInfo->pri);
            HuSprDispOn(grpId, j);
            HuSprPosSet(grpId, j, sprInfo->pos.x, sprInfo->pos.y);
            HuSprZRotSet(grpId, j, 0);
            HuSprScaleSet(grpId, j, sprInfo->scale.x, sprInfo->scale.y);
            HuSprColorSet(grpId, j, 255, 255, 255);
            HuSprTPLvlSet(grpId, j, sprInfo->tpLvl);
        }
        HuSprGrpPosSet(grpId, grpInfo->posX, grpInfo->posY);
        HuSprGrpCenterSet(grpId, 0, 0);
        HuSprGrpZRotSet(grpId, 0);
        HuSprGrpScaleSet(grpId, 1, 1);
        HuSprGrpDrawNoSet(grpId, 0);
        HuSprGrpScissorSet(grpId, 0, 0, 640, 480);
    }
    grpId = sprite->grpId[1];
    HuSprBankSet(grpId, 2, 0);
    HuSprBankSet(grpId, 3, 1);
    HuSprBankSet(grpId, 1, 2);
    HuSprBankSet(grpId, 0, 3);
    HuSprBankSet(grpId, 6, 0);
    HuSprBankSet(grpId, 7, 1);
    HuSprBankSet(grpId, 5, 2);
    HuSprBankSet(grpId, 4, 3);
    HuSprAttrSet(grpId, 6, HUSPR_ATTR_ADDCOL);
    HuSprAttrSet(grpId, 7, HUSPR_ATTR_ADDCOL);
    HuSprAttrSet(grpId, 5, HUSPR_ATTR_ADDCOL);
    HuSprAttrSet(grpId, 4, HUSPR_ATTR_ADDCOL);
    grpId = sprite->grpId[2];
    HuSprBankSet(grpId, 0, 0);
    HuSprBankSet(grpId, 1, 1);
    HuSprBankSet(grpId, 2, 2);
    HuSprBankSet(grpId, 3, 3);
    HuSprBankSet(grpId, 4, 4);
    HuSprBankSet(grpId, 5, 4);
    HuSprBankSet(grpId, 6, 4);
    grpId = sprite->grpId[3];
    HuSprBankSet(grpId, 0, 0);
    HuSprBankSet(grpId, 1, 1);
    HuSprBankSet(grpId, 2, 2);
    HuSprBankSet(grpId, 3, 3);
    HuSprBankSet(grpId, 4, 4);
    HuSprBankSet(grpId, 5, 4);
    HuSprBankSet(grpId, 6, 4);
    grpId = sprite->grpId[4];
    HuSprBankSet(grpId, 0, 0);
    HuSprBankSet(grpId, 1, 1);
    HuSprBankSet(grpId, 2, 2);
    grpId = sprite->grpId[7];
    HuSprBankSet(grpId, 4, 0);
    HuSprBankSet(grpId, 5, 1);
    HuSprBankSet(grpId, 6, 2);
    HuSprBankSet(grpId, 7, 3);
    grpId = sprite->grpId[9];
    HuSprBankSet(grpId, 0, 3);
    HuSprBankSet(grpId, 1, 2);
    MdSpriteDispSet(1, FALSE);
    MdSpriteDispSet(2, FALSE);
    MdSpriteDispSet(3, FALSE);
    MdSpriteDispSet(4, FALSE);
    MdSpriteDispSet(5, FALSE);
    MdSpriteDispSet(6, FALSE);
    MdSpriteDispSet(7, FALSE);
    MdSpriteDispSet(8, FALSE);
    MdSpriteDispSet(9, FALSE);
    sprite->tpLvl = 0.6f;
}

void MdSpriteDispSet(int grpNo, int dispF)
{
    SYS *sys = &sysWork;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDSPR_GRP_INFO *grpInfo = &SpriteGrpInfo[grpNo];
    HUSPRGRPID grpId = sprite->grpId[grpNo];
    int grpNum = grpInfo->end-grpInfo->start+1;
    int i;
    for(i=0; i<grpNum; i++) {
        if(dispF == 0) {
            HuSprDispOff(grpId, i);
        } else if(dispF == 1) {
            HuSprDispOn(grpId, i);
        }
    }
}

HuVec2f *MdSpriteGrpPosGet(int grpNo)
{
    SYS *sys = &sysWork;
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    return &grp->pos;
}

HuVec2f *MdSpriteGrpScaleGet(int grpNo)
{
    SYS *sys = &sysWork;
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    return &grp->scale;
}

HuVec2f *MdSpritePosGet(int grpNo, int memberNo)
{
    SYS *sys = &sysWork;
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    HUSPRITE *spr = &HuSprData[grp->sprId[memberNo]];
    return &spr->pos;
}

HuVec2f *MdSpriteScaleGet(int grpNo, int memberNo)
{
    SYS *sys = &sysWork;
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    HUSPRITE *spr = &HuSprData[grp->sprId[memberNo]];
    return &spr->scale;
}

float *MdSpriteAlphaGet(int grpNo, int memberNo)
{
    SYS *sys = &sysWork;
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    HUSPRITE *spr = &HuSprData[grp->sprId[memberNo]];
    return &spr->a;
}

void MdSpriteDebug(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    if(HuPadStkX[0] <= -36) {
        sprite->tpLvl -= 0.01f;
        if(sprite->tpLvl < 0) {
            sprite->tpLvl = 0;
        }
        HuSprTPLvlSet(grpId, 0, sprite->tpLvl);
    } else if(HuPadStkX[0] >= 36) {
        sprite->tpLvl += 0.01f;
        if(sprite->tpLvl > 1) {
            sprite->tpLvl = 1;
        }
        HuSprTPLvlSet(grpId, 0, sprite->tpLvl);
    }
    MdDebugFontPrint("tpl(%.2f)", sprite->tpLvl);
}

static MDCHAR_FILE CharFileTbl[10] = {
    { 0xC30000, 0xC30001, 0xC30002 },
    { 0xC30003, 0xC30004, 0xC30005 },
    { 0xC30006, 0xC30007, 0xC30008 },
    { 0xC30009, 0xC3000A, 0xC3000B },
    { 0xC3000C, 0xC3000D, 0xC3000E },
    { 0xC3000F, 0xC30010, 0xC30011 },
    { 0xC30012, 0xC30013, 0xC30014 },
    { 0xC30015, 0xC30016, 0xC30017 },
    { 0xC30018, 0xC30019, 0xC3001A },
    { 0xC3001B, 0xC3001C, 0xC3001D },
};

static HuVecF CharPosTbl[10] = {
    { -250, 0, 0 },
    { -125, 0, 0 },
    { 0, 0, 0 },
    { 125, 0, 0 },
    { 250, 0, 0 },
    { -250, -250, 0 },
    { -125, -250, 0 },
    { 0, -250, 0 },
    { 125, -250, -1800 },
    { 250, -250, -1000 },
};

static u32 StarFileTbl[6] = { 0xC3001E, 0xC3001F, 0xC30020, 0xC30021, 0xC30022, 0xC30023 };
static u32 MapFileTbl[7] = { 0xC3002F, 0xC30030, 0xC30031, 0xC30032, 0xC30033, 0xC30034, 0xC30035 };
static u32 PackFileTbl[5] = { 0xC30036, 0xC30037, 0xC30038, 0xC30039, 0xC3003A };
static s16 ToueiAnmNoTbl[7] = { 0x18, 0x17, 0x19, 5, 5, 5, 5 };
static s16 ToueiMdlNoTbl[7] = { 0x3B, 0x3C, 0x41, 0x42, 0x43, 0x44, 0x45 };

static char *ToueiTexNameTbl[7] = {
    "number",
    "normalpack",
    "bonusyes",
    "dummy",
    "dummy",
    "dummy",
    "dummy",
};

static HuVecF ToueiTexObjOfs[10] = {
    { 0, 15, 0 },
    { 0, 18, 0 },
    { 0, 12, 0 },
    { 0, 20, 0 },
    { 0, 15, 0 },
    { 0, 6, 0 },
    { 0, -5, 0 },
    { 0, 20, 0 },
    { 0, 70, 0 },
    { 0, 10, 0 },
};

void MdModelCreate(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HU3DMODEL *modelP;
    int i;
    model->mdlId[MDMDL_BG] = Hu3DModelCreateData(0xC30027);
    Hu3DMotionSpeedSet(model->mdlId[MDMDL_BG], -0.2f);
    Hu3DModelAttrSet(model->mdlId[MDMDL_BG], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(model->mdlId[MDMDL_BG], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model->mdlId[MDMDL_BG], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(model->mdlId[MDMDL_BG], 0);
    Hu3DModelCameraSet(model->mdlId[MDMDL_BG], sys->camera->camera[0].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_BG], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMDL_BG], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_BG], 1, 1, 1);
    model->mdlId[MDMDL_1] = Hu3DModelCreateData(0xC30029);
    Hu3DMotionSpeedSet(model->mdlId[MDMDL_1], 0.5f);
    Hu3DModelAttrSet(model->mdlId[MDMDL_1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(model->mdlId[MDMDL_1], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model->mdlId[MDMDL_1], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(model->mdlId[MDMDL_1], 0);
    Hu3DModelCameraSet(model->mdlId[MDMDL_1], sys->camera->camera[1].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_1], 0, -300, 0);
    Hu3DModelRotSet(model->mdlId[MDMDL_1], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_1], 2, 2, 1);
    for(i=0; i<10; i++) {
        model->mdlId[MDMDL_CHAR+i] = Hu3DModelCreateData(CharFileTbl[i].model);
        model->motId[i*2] = Hu3DJointMotionData(model->mdlId[MDMDL_CHAR+i], CharFileTbl[i].idleMot);
        model->motId[i*2+1] = Hu3DJointMotionData(model->mdlId[MDMDL_CHAR+i], CharFileTbl[i].winMot);
        Hu3DMotionSet(model->mdlId[MDMDL_CHAR+i], model->motId[i*2]);
        Hu3DMotionSpeedSet(model->mdlId[MDMDL_CHAR+i], 1);
        Hu3DModelAttrSet(model->mdlId[MDMDL_CHAR+i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(model->mdlId[MDMDL_CHAR+i], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(model->mdlId[MDMDL_CHAR+i], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(model->mdlId[MDMDL_CHAR+i], 1);
        Hu3DModelCameraSet(model->mdlId[MDMDL_CHAR+i], sys->camera->camera[1].bit);
        Hu3DModelPosSet(model->mdlId[MDMDL_CHAR+i], CharPosTbl[i].x, CharPosTbl[i].y, CharPosTbl[i].z);
        Hu3DModelRotSet(model->mdlId[MDMDL_CHAR+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMDL_CHAR+i], 0.8f, 0.8f, 0.8f);
    }
    model->mdlId[MDMDL_12] = Hu3DModelCreateData(0xC30042);
    Hu3DMotionSpeedSet(model->mdlId[MDMDL_12], 0.2f);
    Hu3DModelAttrSet(model->mdlId[MDMDL_12], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(model->mdlId[MDMDL_12], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model->mdlId[MDMDL_12], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(model->mdlId[MDMDL_12], 0);
    Hu3DModelCameraSet(model->mdlId[MDMDL_12], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_12], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMDL_12], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_12], 1, 1, 1);
    model->mdlId[MDMDL_MIRROR] = Hu3DHookFuncCreate(DrawMirror);
    Hu3DModelLayerSet(model->mdlId[MDMDL_MIRROR], 1);
    Hu3DModelCameraSet(model->mdlId[MDMDL_MIRROR], sys->camera->camera[2].bit);
    Hu3DModelAttrSet(model->mdlId[MDMDL_MIRROR], HU3D_ATTR_DISPOFF);
    for(i=0; i<10; i++) {
        if(i == 0) {
            model->mdlId[MDMDL_TOUEI] = Hu3DModelCreateData(0xC30028);
        } else {
            model->mdlId[MDMDL_TOUEI+i] = Hu3DModelLink(model->mdlId[MDMDL_TOUEI]);
        }
        Hu3DModelAttrSet(model->mdlId[MDMDL_TOUEI+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMDL_TOUEI+i], 3);
        Hu3DModelCameraSet(model->mdlId[MDMDL_TOUEI+i], sys->camera->camera[2].bit);
        if(i < 5) {
            Hu3DModelPosSet(model->mdlId[MDMDL_TOUEI+i], -500.0f+(250.0f*i), 350, -1000);
        } else {
            Hu3DModelPosSet(model->mdlId[MDMDL_TOUEI+i], -500.0f+(250.0f*(i-5)), 100, -1000);
        }
        Hu3DModelRotSet(model->mdlId[MDMDL_TOUEI+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMDL_TOUEI+i], 1, 1, 0.1f);
        Hu3DModelMatHookSet(model->mdlId[MDMDL_TOUEI+i], ToueiMatHookTbl[i]);
    }
    for(i=0; i<6; i++) {
        model->mdlId[MDMDL_STAR+i] = Hu3DModelCreateData(StarFileTbl[i]);
        Hu3DModelAttrReset(model->mdlId[MDMDL_STAR+i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(model->mdlId[MDMDL_STAR+i], HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(model->mdlId[MDMDL_STAR+i], 1);
        Hu3DModelLayerSet(model->mdlId[MDMDL_STAR+i], 3);
        Hu3DModelCameraSet(model->mdlId[MDMDL_STAR+i], sys->camera->camera[2].bit);
        Hu3DModelPosSet(model->mdlId[MDMDL_STAR+i], 200*HuCos(60.0f*i), -200, 200*HuSin(60.0f*i));
        Hu3DModelRotSet(model->mdlId[MDMDL_STAR+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMDL_STAR+i], 1, 1, 1);
    }
    model->motId[20] = Hu3DJointMotionData(model->mdlId[MDMDL_STAR], 0xC30025);
    model->motId[21] = Hu3DJointMotionData(model->mdlId[MDMDL_STAR], 0xC30026);
    Hu3DMotionSet(model->mdlId[MDMDL_STAR], model->motId[20]);
    Hu3DMotionSpeedSet(model->mdlId[MDMDL_STAR], 1);
    Hu3DModelAttrSet(model->mdlId[MDMDL_STAR], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[MDMDL_STAR], HU3D_MOTATTR_PAUSE);
    for(i=0; i<7; i++) {
        model->mdlId[MDMDL_MAP+i] = Hu3DModelCreateData(MapFileTbl[i]);
        Hu3DModelAttrSet(model->mdlId[MDMDL_MAP+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMDL_MAP+i], 2);
        Hu3DModelCameraSet(model->mdlId[MDMDL_MAP+i], sys->camera->camera[2].bit);
        Hu3DModelPosSet(model->mdlId[MDMDL_MAP+i], -600.0f+(300.0f*i), 0, 500);
        Hu3DModelRotSet(model->mdlId[MDMDL_MAP+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMDL_MAP+i], 1, 1, 1);
    }
    for(i=0; i<11; i++) {
        if(i == 0) {
            model->mdlId[MDMDL_RING] = Hu3DModelCreateData(0xC3002C);
        } else {
            model->mdlId[MDMDL_RING+i] = Hu3DModelLink(model->mdlId[MDMDL_RING]);
        }
        Hu3DModelAttrSet(model->mdlId[MDMDL_RING+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMDL_RING+i], 6);
        Hu3DModelCameraSet(model->mdlId[MDMDL_RING+i], sys->camera->camera[2].bit);
        Hu3DModelPosSet(model->mdlId[MDMDL_RING+i], -450.0f+(150.0f*i), 0, 30.0f*i);
        Hu3DModelRotSet(model->mdlId[MDMDL_RING+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMDL_RING+i], 1, 1, 1);
        Hu3DModelMatHookSet(model->mdlId[MDMDL_RING+i], RingMatHookTbl[i]);
    }
    model->mdlId[MDMDL_50] = Hu3DModelCreateData(0xC3002A);
    Hu3DModelAttrSet(model->mdlId[MDMDL_50], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMDL_50], 4);
    Hu3DModelCameraSet(model->mdlId[MDMDL_50], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_50], -500, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMDL_50], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_50], 1, 1, 1);
    Hu3DModelAttrSet(model->mdlId[MDMDL_50], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[MDMDL_50], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDMDL_50], 1);
    model->mdlId[MDMDL_51] = Hu3DModelCreateData(0xC3002B);
    Hu3DModelAttrSet(model->mdlId[MDMDL_51], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMDL_51], 4);
    Hu3DModelCameraSet(model->mdlId[MDMDL_51], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_51], 500, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMDL_51], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_51], 1, 1, 1);
    Hu3DModelAttrSet(model->mdlId[MDMDL_51], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[MDMDL_51], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDMDL_51], 1);
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDMDL_52] = Hu3DModelCreateData(0xC3002D);
        } else {
            model->mdlId[MDMDL_52+i] = Hu3DModelLink(model->mdlId[MDMDL_52]);
        }
        Hu3DModelAttrSet(model->mdlId[MDMDL_52+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMDL_52+i], 4);
        Hu3DModelCameraSet(model->mdlId[MDMDL_52+i], sys->camera->camera[2].bit);
        Hu3DModelPosSet(model->mdlId[MDMDL_52+i], -300.0f-(200.0f*i), 0, -250);
        Hu3DModelRotSet(model->mdlId[MDMDL_52+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMDL_52+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDMDL_52+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDMDL_52+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMDL_52+i], 1);
    }
    for(i=0; i<3; i++) {
        if(i == 0) {
            model->mdlId[MDMDL_56] = Hu3DModelCreateData(0xC3002E);
        } else {
            model->mdlId[MDMDL_56+i] = Hu3DModelLink(model->mdlId[MDMDL_56]);
        }
        Hu3DModelAttrSet(model->mdlId[MDMDL_56+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMDL_56+i], 4);
        Hu3DModelCameraSet(model->mdlId[MDMDL_56+i], sys->camera->camera[2].bit);
        Hu3DModelPosSet(model->mdlId[MDMDL_56+i], 300.0f+(200.0f*i), 0, -250);
        Hu3DModelRotSet(model->mdlId[MDMDL_56+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMDL_56+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDMDL_56+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDMDL_56+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMDL_56+i], 1);
    }
    model->mdlId[MDMDL_59] = Hu3DModelCreateData(0xC3003B);
    Hu3DModelAttrSet(model->mdlId[MDMDL_59], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMDL_59], 5);
    Hu3DModelCameraSet(model->mdlId[MDMDL_59], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_59], -300, 0, 250);
    Hu3DModelRotSet(model->mdlId[MDMDL_59], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_59], 1, 1, 1);
    for(i=0; i<5; i++) {
        model->mdlId[MDMDL_PACK+i] = Hu3DModelCreateData(PackFileTbl[i]);
        Hu3DModelAttrSet(model->mdlId[MDMDL_PACK+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMDL_PACK+i], 5);
        Hu3DModelCameraSet(model->mdlId[MDMDL_PACK+i], sys->camera->camera[2].bit);
        Hu3DModelPosSet(model->mdlId[MDMDL_PACK+i], 0, 0, 250);
        Hu3DModelRotSet(model->mdlId[MDMDL_PACK+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMDL_PACK+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDMDL_PACK+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDMDL_PACK+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMDL_PACK+i], 1);
    }
    model->mdlId[MDMDL_65] = Hu3DModelCreateData(0xC3003C);
    Hu3DModelAttrSet(model->mdlId[MDMDL_65], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMDL_65], 5);
    Hu3DModelCameraSet(model->mdlId[MDMDL_65], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_65], 300, 0, 250);
    Hu3DModelRotSet(model->mdlId[MDMDL_65], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_65], 1, 1, 1);
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDMDL_66] = Hu3DModelCreateData(0xC3003D);
        } else {
            model->mdlId[MDMDL_66+i] = Hu3DModelLink(model->mdlId[MDMDL_66]);
        }
        Hu3DModelAttrSet(model->mdlId[MDMDL_66+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMDL_66+i], 6);
        Hu3DModelCameraSet(model->mdlId[MDMDL_66+i], sys->camera->camera[2].bit);
        Hu3DModelAmbSet(model->mdlId[MDMDL_66+i], 1, 1, 1);
        Hu3DModelPosSet(model->mdlId[MDMDL_66+i], -150.0f+(100.0f*i), -200, 500);
        Hu3DModelRotSet(model->mdlId[MDMDL_66+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMDL_66+i], 4, 4, 4);
        Hu3DModelAttrSet(model->mdlId[MDMDL_66+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDMDL_66+i], HU3D_MOTATTR_PAUSE);
    }
    model->mdlId[MDMDL_70] = Hu3DModelCreateData(0xC3003E);
    Hu3DModelAttrSet(model->mdlId[MDMDL_70], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMDL_70], 5);
    Hu3DModelCameraSet(model->mdlId[MDMDL_70], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_70], 300, 0, 250);
    Hu3DModelRotSet(model->mdlId[MDMDL_70], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_70], 1, 1, 1);
    model->mdlId[MDMDL_71] = Hu3DModelCreateData(0xC3003F);
    Hu3DModelAttrSet(model->mdlId[MDMDL_71], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMDL_71], 5);
    Hu3DModelCameraSet(model->mdlId[MDMDL_71], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_71], -300, 0, 250);
    Hu3DModelRotSet(model->mdlId[MDMDL_71], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_71], 1, 1, 1);
    model->mdlId[MDMDL_72] = Hu3DModelCreateData(0xC30040);
    Hu3DModelAttrSet(model->mdlId[MDMDL_72], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMDL_72], 5);
    Hu3DModelCameraSet(model->mdlId[MDMDL_72], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_72], 0, 0, 250);
    Hu3DModelRotSet(model->mdlId[MDMDL_72], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_72], 1, 1, 1);
    model->mdlId[MDMDL_73] = Hu3DModelCreateData(0xC30041);
    Hu3DModelAttrSet(model->mdlId[MDMDL_73], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMDL_73], 5);
    Hu3DModelCameraSet(model->mdlId[MDMDL_73], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_73], 300, 0, 250);
    Hu3DModelRotSet(model->mdlId[MDMDL_73], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_73], 1, 1, 1);
    model->mdlId[MDMDL_74] = Hu3DModelCreateData(0xC30043);
    Hu3DModelAttrSet(model->mdlId[MDMDL_74], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMDL_74], 0);
    Hu3DModelCameraSet(model->mdlId[MDMDL_74], sys->camera->camera[2].bit);
    Hu3DModelPosSet(model->mdlId[MDMDL_74], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMDL_74], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMDL_74], 1, 1, 1);
    Hu3DModelAttrSet(model->mdlId[MDMDL_74], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[MDMDL_74], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDMDL_74], 1);
    model->mdlId[MDMDL_TONEDOWN] = Hu3DHookFuncCreate(ToneDownFilter);
    Hu3DModelLayerSet(model->mdlId[MDMDL_TONEDOWN], 1);
    Hu3DModelCameraSet(model->mdlId[MDMDL_TONEDOWN], sys->camera->camera[2].bit);
    Hu3DModelAttrSet(model->mdlId[MDMDL_TONEDOWN], HU3D_ATTR_DISPOFF);
    model->mdlId[MDMDL_FONTBG] = Hu3DHookFuncCreate(FontBGFilter);
    Hu3DModelLayerSet(model->mdlId[MDMDL_FONTBG], 7);
    Hu3DModelCameraSet(model->mdlId[MDMDL_FONTBG], sys->camera->camera[2].bit);
    Hu3DModelAttrReset(model->mdlId[MDMDL_FONTBG], HU3D_ATTR_DISPOFF);
    if(sys->mode == 1) {
        Hu3DModelAttrReset(model->mdlId[MDMDL_MIRROR], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(model->mdlId[MDMDL_BG], HU3D_ATTR_DISPOFF);
        Hu3DLayerHookSet(8, MdCopyWarpFilter);
    }
    for(i=0; i<77; i++) {
        modelP = &Hu3DData[model->mdlId[i]];
        model->posP[i] = &modelP->pos;
        model->rotP[i] = &modelP->rot;
        model->scaleP[i] = &modelP->scale;
    }
}

static void TexBufSet(int unitNo)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    GXColor color = { 16, 16, 16, 128 };
    MDTEXBUF_UNIT *unit;
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    unit = &texbuf->unit[unitNo];
    GXLoadTexObj(&unit->texObj, GX_TEXMAP0);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

static void Touei1MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(0);
}

static void Touei2MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(1);
}

static void Touei3MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(2);
}

static void Touei4MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(3);
}

static void Touei5MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(4);
}

static void Touei6MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(5);
}

static void Touei7MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(6);
}

static void Touei8MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(7);
}

static void Touei9MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(8);
}

static void Touei10MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    TexBufSet(9);
}

static void RingDraw(int no)
{
    SYS *sys = &sysWork;
    MDCTRL *ctrl = &sys->ctrl;
    MDRING *ring = &sys->ring->ring[no];
    Mtx trans;
    Mtx scale;
    Mtx texMtx;
    if(ring->disp) {
        GXSetColorUpdate(TRUE);
        GXSetAlphaUpdate(TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_INVCOPY);
        GXSetNumTevStages(1);
        GXSetTevColor(GX_TEVREG0, ring->color);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
        MTXTrans(trans, 0.02f, 0.02f, 0);
        MTXScale(scale, 0.99f, 0.99f, 1);
        MTXConcat(scale, trans, texMtx);
        GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }
}

static void Ring1MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(0);
}

static void Ring2MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(1);
}

static void Ring3MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(2);
}

static void Ring4MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(3);
}

static void Ring5MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(4);
}

static void Ring6MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(5);
}

static void Ring7MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(6);
}

static void Ring8MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(7);
}

static void Ring9MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(8);
}

static void Ring10MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(9);
}

static void Ring11MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    RingDraw(10);
}

static void InitGxWarpFilter(void)
{
    SYS *sys = &sysWork;
    GXColor color = { 255, 255, 255, 255 };
    GXSetColorUpdate(TRUE);
    GXSetAlphaUpdate(TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_INVCOPY);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

static void DrawWarpFilter(HU3DMODEL *modelP, Mtx *mtx)
{
    SYS *sys = &sysWork;
    Mtx44 proj;
    Mtx modelview;
    s16 x, y;
    MDTEXBUF_UNIT *unit;
    s16 w, h;
    s16 left, right, top, bottom;
    if(Hu3DCameraNo == 2) {
        x = 0;
        y = 0;
        w = 640;
        h = 480;
        GXSetViewport(0, 0, 640, 480, 0, 1);
        MTXOrtho(proj, 0, 480, 0, 640, 0, -0.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        MTXIdentity(modelview);
        GXLoadPosMtxImm(modelview, GX_PNMTX0);
        GXSetColorUpdate(TRUE);
        GXSetAlphaUpdate(TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_INVCOPY);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
        unit = &sys->texbuf->unit[MDTEXBUF_WARPFILTER];
        GXLoadTexObj(&unit->texObj, GX_TEXMAP0);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        left = x-1;
        right = x+w;
        top = y-1;
        bottom = y+h;
        GXBegin(GX_QUADS, GX_VTXFMT1, 4);
        GXPosition3s16(0, 0, 0);
        GXColor4u8(255, 255, 0, 32);
        GXTexCoord2f32(0, 0);
        GXPosition3s16(640, 0, 0);
        GXColor4u8(255, 255, 0, 32);
        GXTexCoord2f32(1, 0);
        GXPosition3s16(640, 480, 0);
        GXColor4u8(255, 255, 0, 32);
        GXTexCoord2f32(1, 1);
        GXPosition3s16(0, 480, 0);
        GXColor4u8(255, 255, 0, 32);
        GXTexCoord2f32(0, 1);
    }
}

void MdLayer1Hook(s16 layerNo)
{
    if(Hu3DCameraNo == 2) {
        Hu3DZClear();
    }
}

void MdCopyWarpFilter(s16 layerNo)
{
    SYS *sys = &sysWork;
    if(Hu3DCameraNo == 0) {
        TexBufFBCopy(sys, MDTEXBUF_WARPFILTER);
        ToueiZClear();
    }
}

void MdToueiLayerHook(s16 layerNo)
{
    SYS *sys = &sysWork;
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    MDMODEL_WORK *model = sys->model;
    int i;
    if(Hu3DCameraNo == 1) {
        for(i=0; i<10; i++) {
            TexBufFBCopy(sys, i);
        }
        ToueiZClear();
        sys->texbuf->unk210 = 0;
    }
}

void MdLayer2Hook(s16 layerNo)
{
    SYS *sys = &sysWork;
    if(Hu3DCameraNo == 0) {
        TexBufFBCopy(sys, MDTEXBUF_WARPFILTER);
        ToueiZClear();
    }
}

static void DrawMirror(HU3DMODEL *modelP, Mtx *mtx)
{
    SYS *sys = &sysWork;
    MDCTRL *ctrl = &sys->ctrl;
    GXColor color = { 0, 255, 0, 144 };
    Mtx44 proj;
    MDTEXBUF_UNIT *unit;
    if(ctrl->filterF) {
        color = ctrl->color;
        GXSetViewport(0, 0, 640, 480, 0, 1);
        MTXOrtho(proj, 0, 480, 0, 640, 0, -16777215);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        MTXIdentity(*mtx);
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        GXSetColorUpdate(TRUE);
        GXSetAlphaUpdate(TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(ctrl->blendType, ctrl->blendSrc, ctrl->blendDst, ctrl->blendOp);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
        unit = &sys->texbuf->unit[MDTEXBUF_WARPFILTER];
        GXLoadTexObj(&unit->texObj, GX_TEXMAP0);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXBegin(GX_QUADS, GX_VTXFMT1, 4);
        GXPosition3s16(0, 0, 0);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXTexCoord2f32(0, 0);
        GXPosition3s16(640, 0, 0);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXTexCoord2f32(1, 0);
        GXPosition3s16(640, 480, 0);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXTexCoord2f32(1, 1);
        GXPosition3s16(0, 480, 0);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXTexCoord2f32(0, 1);
    }
}

static void FontBGFilter(HU3DMODEL *modelP, Mtx *mtx)
{
    SYS *sys = &sysWork;
    MDDEBUGFONT_WORK *debugFont = sys->debugFont;
    GXColor color = { 0, 0, 0, 128 };
    s16 width = 0;
    Mtx44 proj;
    if(debugFont->printF == TRUE) {
        width = debugFont->maxLen*(int)(8.0f*debugFont->size);
        GXSetViewport(0, 0, 640, 480, 0, 1);
        MTXOrtho(proj, 0, 480, 0, 640, 0, -16777215);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        MTXIdentity(*mtx);
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        GXSetColorUpdate(TRUE);
        GXSetAlphaUpdate(FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3s16(debugFont->posX, debugFont->posY+debugFont->ofsY, 0);
        GXPosition3s16(debugFont->posX+width, debugFont->posY+debugFont->ofsY, 0);
        GXPosition3s16(debugFont->posX+width, debugFont->posY+debugFont->rowOfsY, 0);
        GXPosition3s16(debugFont->posX, debugFont->posY+debugFont->rowOfsY, 0);
    }
}

static void ToneDownFilter(HU3DMODEL *modelP, Mtx *mtx)
{
    SYS *sys = &sysWork;
    MDCTRL *ctrl = &sys->ctrl;
    GXColor color = { 0, 255, 0, 144 };
    Mtx44 proj;
    MDTEXBUF_UNIT *unit;
    if(ctrl->filterF) {
        color = ctrl->color;
        GXSetViewport(0, 0, 640, 480, 0, 1);
        MTXOrtho(proj, 0, 480, 0, 640, 0, -16777215);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        MTXIdentity(*mtx);
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        GXSetColorUpdate(TRUE);
        GXSetAlphaUpdate(TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(ctrl->blendType, ctrl->blendSrc, ctrl->blendDst, ctrl->blendOp);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
        unit = &sys->texbuf->unit[MDTEXBUF_WARPFILTER];
        GXLoadTexObj(&unit->texObj, GX_TEXMAP0);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXBegin(GX_QUADS, GX_VTXFMT1, 4);
        GXPosition3s16(0, 0, 0);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXTexCoord2f32(0, 0);
        GXPosition3s16(640, 0, 0);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXTexCoord2f32(1, 0);
        GXPosition3s16(640, 480, 0);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXTexCoord2f32(1, 1);
        GXPosition3s16(0, 480, 0);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXTexCoord2f32(0, 1);
    }
}

void MdToueiMdlInit(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    int i;
    for(i=0; i<MDMODEL_ANIM_MAX; i++) {
        HU3DANIMID animId = Hu3DAnimCreate(sprite->animP[ToueiAnmNoTbl[i]], model->mdlId[ToueiMdlNoTbl[i]], ToueiTexNameTbl[i]);
        model->animId[i] = animId;
        Hu3DAnimSpeedSet(animId, 1);
        Hu3DAnimAttrSet(animId, HU3D_ANIM_ATTR_ANIMON);
        Hu3DAnimAttrSet(animId, HU3D_ANIM_ATTR_LOOP);
    }
    Hu3DAnmNoSet(model->animId[3], 0);
    Hu3DAnmNoSet(model->animId[4], 1);
    Hu3DAnmNoSet(model->animId[5], 2);
    Hu3DAnmNoSet(model->animId[6], 3);
}

void MdToueiTextureNext(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    static int anmNo4;
    static int anmNo3;
    static int anmNo2;
    static int anmNo1;
    anmNo1++;
    if(anmNo1 % 60 == 1) {
        anmNo2 = ++anmNo2 % 9;
        Hu3DAnmNoSet(model->animId[0], anmNo2);
    }
    if(anmNo1 % 60 == 1) {
        anmNo3 = ++anmNo3 % 2;
        Hu3DAnmNoSet(model->animId[1], anmNo3);
    }
    if(anmNo1 % 60 == 1) {
        anmNo4 = ++anmNo4 % 2;
        Hu3DAnmNoSet(model->animId[2], anmNo4);
    }
}

void MdToueiTexBufInit(SYS *sys)
{
    MDTEXBUF_WORK *texbuf = sys->texbuf;
    MDMODEL_WORK *model = sys->model;
    int i;
    MDTEXBUF_UNIT *unit;
    for(i=0; i<MDTEXBUF_TOUEI_MAX; i++) {
        unit = &texbuf->unit[i];
        unit->w = 64;
        unit->h = 64;
        unit->texFmt = GX_TF_RGB565;
        MdTexBufObjPosSet(unit, model->mdlId[i+MDMDL_CHAR], MdToueiHookNameTbl[i], sys->camera->camera[1].bit, &ToueiTexObjOfs[i]);
        unit->addr = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(unit->w, unit->h, unit->texFmt, GX_FALSE, 0), HU_MEMNUM_OVL);
        if(!unit->addr) {
            OSReport("sys->texbuf->unit[NEL_TEXBUF_MIRROR + %d].addr = NULL...\n", i);
        }
        GXInitTexObj(&unit->texObj, unit->addr, unit->w, unit->h, unit->texFmt, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&unit->texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
    unit = &texbuf->unit[MDTEXBUF_WARPFILTER];
    unit->posX = 0;
    unit->posY = 0;
    unit->w = 640;
    unit->h = 480;
    unit->texFmt = GX_TF_RGB565;
    unit->addr = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(unit->w, unit->h, unit->texFmt, GX_FALSE, 0), HU_MEMNUM_OVL);
    if(!unit->addr) {
        OSReport("sys->texbuf->unit[NEL_TEXBUF_WARPFILTER].addr = NULL...\n");
    }
    GXInitTexObj(&unit->texObj, unit->addr, unit->w, unit->h, unit->texFmt, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&unit->texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

static void TexBufFBCopy(SYS *sys, int unitNo)
{
    MDTEXBUF_UNIT *unit = &sys->texbuf->unit[unitNo];
    Hu3DFbCopyExec(unit->posX, unit->posY, unit->w, unit->h, unit->texFmt, GX_FALSE, unit->addr);
}

void MdTexBufObjPosSet(MDTEXBUF_UNIT *unit, HU3DMODELID modelId, char *objName, u16 cameraBit, HuVecF *ofsP)
{
    HuVecF pos3D;
    HuVecF pos2D;
    s16 x;
    s16 y;
    Hu3DModelObjPosGet(modelId, objName, &pos3D);
    pos3D.x += ofsP->x;
    pos3D.y += ofsP->y;
    pos3D.z += ofsP->z;
    Hu3D3Dto2D(&pos3D, cameraBit, &pos2D);
#ifdef TARGET_PC
    x = (int)PortWsEfbX(pos2D.x) & 0xFFFE;
#else
    x = (int)((pos2D.x/576)*640) & 0xFFFE;
#endif
    y = (int)(pos2D.y) & 0xFFFE;
    unit->posX = x-(unit->w/2);
    unit->posY = y-(unit->h/2);
}

void MdTexBufPosSet(MDTEXBUF_UNIT *unit, HuVecF *posP, u16 cameraBit)
{
    HuVecF pos2D;
    s16 x;
    s16 y;
    Hu3D3Dto2D(posP, cameraBit, &pos2D);
#ifdef TARGET_PC
    x = (int)PortWsEfbX(pos2D.x) & 0xFFFE;
#else
    x = (int)((pos2D.x/576)*640) & 0xFFFE;
#endif
    y = (int)(pos2D.y) & 0xFFFE;
    unit->posX = x-(unit->w/2);
    unit->posY = y-(unit->h/2);
}

static void ParticleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void ParticleHook2(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void ParticleUpdate(MDPARTICLE_BUFFER *buffer);
static void TickParticle(MDPARTICLE_BUFFER *buffer, int num);
static void UpdateParticleData(MDPARTICLE_BUFFER *buffer);

void MdParticleCreate(SYS *sys)
{
    MDPARTICLE_BUFFER *buffer;
    MDPARTICLE *data;
    MDPARTICLE_PARAM *param;
    int i;
    MDSPRITE_WORK *sprite;
    MDMODEL_WORK *model;
    MDPARTICLE_WORK *particle;
    sprite = sys->sprite;
    model = sys->model;
    particle = sys->particle;
    param = &particle->param;
    param->baseAlpha = 224;
    param->fadeInSpeed2 = 8;
    param->fadeOutSpeed1 = 128;
    param->fadeInSpeed1 = 4;
    param->fadeOutSpeed2 = 16;
    param->unk14 = 0.6f;
    param->scaleSpeed1 = 2;
    param->scaleSpeed2 = 5;
    param->unk20 = 0.3f;
    param->color.r = 80;
    param->color.g = 198;
    param->color.b = 255;
    for(data=&particle->data[0], i=0; i<MDPARTICLE_MAX; i++, data++) {
        data->mode = 0;
        data->delay = 0;
        data->angle = 0;
        data->radius = 0;
        data->tpLvl = 0;
        data->radiusSpeed = 0;
        data->angleSpeed = 0;
        data->velY = 0;
        data->scale = 0;
        data->zRot = 0;
        data->pos.x = 0;
        data->pos.y = 0;
        data->pos.z = 0;
        data->color.r = data->color.g = data->color.b = data->color.a = 0;
    }
    buffer = &particle->buffer[0];
    buffer->pauseF = FALSE;
    buffer->animP = sprite->animP[27];
    buffer->num = MDPARTICLE_MAX/2;
    buffer->particle = &particle->data[0];
    buffer->param = param;
    buffer->hook = ParticleHook;
    buffer->updateHook = ParticleUpdate;
    model->mdlId[MDMDL_PARTICLE] = buffer->mdlId = Hu3DParticleCreate(buffer->animP, buffer->num);
    buffer->hookWork = Hu3DData[buffer->mdlId].hookData;
    buffer->dataBuf = buffer->hookWork->data;
    Hu3DParticleHookSet(buffer->mdlId, buffer->hook);
    Hu3DParticleBlendModeSet(buffer->mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(buffer->mdlId, 2);
    Hu3DModelCameraSet(buffer->mdlId, sys->camera->camera[2].bit);
    TickParticle(buffer, 240);
    UpdateParticleData(buffer);
    buffer = &particle->buffer[1];
    buffer->pauseF = FALSE;
    buffer->animP = sprite->animP[28];
    buffer->num = MDPARTICLE_MAX/2;
    buffer->particle = &particle->data[MDPARTICLE_MAX/2];
    buffer->param = param;
    buffer->hook = ParticleHook2;
    buffer->updateHook = ParticleUpdate;
    model->mdlId[MDMDL_PARTICLE+1] = buffer->mdlId = Hu3DParticleCreate(buffer->animP, buffer->num);
    buffer->hookWork = Hu3DData[buffer->mdlId].hookData;
    buffer->dataBuf = buffer->hookWork->data;
    Hu3DParticleHookSet(buffer->mdlId, buffer->hook);
    Hu3DParticleBlendModeSet(buffer->mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(buffer->mdlId, 2);
    Hu3DModelCameraSet(buffer->mdlId, sys->camera->camera[2].bit);
    UpdateParticleData(buffer);
    Hu3DModelAttrSet(model->mdlId[MDMDL_PARTICLE+1], HU3D_ATTR_DISPOFF);
}

static void UpdateParticleData(MDPARTICLE_BUFFER *buffer)
{
    MDPARTICLE *particle;
    HU3DPARTICLEDATA *dataBuf;
    int i;
    for(particle=&buffer->particle[0], dataBuf=&buffer->dataBuf[0], i=0; i<buffer->num; i++, particle++, dataBuf++) {
        dataBuf->scale = particle->scale;
        dataBuf->zRot = particle->zRot;
        dataBuf->pos = particle->pos;
        dataBuf->color = particle->color;
    }
    DCStoreRangeNoSync(&buffer->dataBuf[0], sizeof(HU3DPARTICLEDATA)*buffer->num);
}

static void TickParticle(MDPARTICLE_BUFFER *buffer, int num)
{
    int i;
    for(i=0; i<num; i++) {
        buffer->updateHook(buffer);
    }
}

void MdParticleDataUpdate(int bufIdx)
{
    SYS *sys = &sysWork;
    MDPARTICLE_BUFFER *buffer = &sys->particle->buffer[bufIdx];
    buffer->updateHook(buffer);
    UpdateParticleData(buffer);
}

static void ParticleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    MdParticleDataUpdate(0);
}

static void ParticleHook2(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    MdParticleDataUpdate(1);
}

static void ParticleUpdate(MDPARTICLE_BUFFER *buffer)
{
    MDPARTICLE *particle; //r31
    MDPARTICLE_PARAM *param; //r30
    int i; //r29
    int third; //r27
    int border; //r26
    
    param = buffer->param;
    third = buffer->num*0.33f;
    border = buffer->num-16;
    if(buffer->pauseF != TRUE) {
        for(particle=buffer->particle, i=0; i<buffer->num; i++, particle++) {
            switch(particle->mode) {
                case 0:
                    particle->mode++;
                    break;
                
                case 1:
                    particle->delay = frandmod(256);
                    particle->mode++;
                    break;
                
                case 2:
                    if(--particle->delay < 0) {
                        particle->delay = 0;
                        particle->mode++;
                    }
                    break;
                
                case 3:
                    particle->tpLvl = 0;
                    particle->radius = 0;
                    particle->angle = frandmod(360);
                    if(i < third) {
                        particle->velY = 0.5f+((frandmod(100)+1)/500.0f);
                        particle->radiusSpeed = 0.5f+((frandmod(100)+1)/200.0f);
                        particle->angleSpeed = -0.5f+((frandmod(100)+1)/100.0f);
                    } else {
                        particle->velY = 0.5f+((frandmod(100)+1)/100.0f);
                        particle->radiusSpeed = 0.5f+((frandmod(100)+1)/200.0f);
                        particle->angleSpeed = -0.5f+((frandmod(100)+1)/100.0f);
                    }
                    if(i >= border) {
                        particle->radius = 384;
                        particle->velY = 0;
                        particle->radiusSpeed = 0;
                        particle->angleSpeed = -0.5f+((frandmod(100)+1)/50.0f);
                    }
                    if(i < third) {
                        particle->color.r = 128;
                        particle->color.g = 64;
                        particle->color.b = 255;
                    } else {
                        particle->color.r = param->color.r;
                        particle->color.g = param->color.g;
                        particle->color.b = param->color.b;
                    }
                    particle->color.a = 0;
                    particle->scale = 0;
                    particle->zRot = 0;
                    particle->pos.x = 0;
                    particle->pos.y = 0;
                    particle->pos.z = 0;
                    if(i >= border) {
                        particle->pos.y = -200.0f+((frandmod(4000)+1)/10.0f);
                    }
                    particle->mode++;
                    break;
                
                
                case 4:
                case 5:
                case 6:
                    if(particle->mode == 4) {
                        if(i < third) {
                            particle->scale += param->scaleSpeed2;
                        } else {
                            particle->scale += param->scaleSpeed1;
                        }
                    }
                    particle->pos.x = particle->radius*HuCos(particle->angle);
                    particle->pos.y += particle->velY;
                    particle->pos.z = particle->radius*HuSin(particle->angle);
                    particle->radius += particle->radiusSpeed;
                    particle->angle += particle->angleSpeed;
                    if(particle->mode == 5) {
                        if(i < third) {
                            if(particle->pos.y >= 10) {
                                particle->mode = 6;
                            }
                        } else if(i < border) {
                            if(particle->pos.y >= 250) {
                                particle->mode = 6;
                            }
                        }
                    }
                    if(particle->mode == 4) {
                        if(i < third) {
                            particle->tpLvl += 1.0f/param->fadeInSpeed1;
                        } else {
                            particle->tpLvl += 1.0f/param->fadeInSpeed2;
                        }
                        if(particle->tpLvl >= 1) {
                            particle->tpLvl = 1;
                            particle->mode = 5;
                        }
                    } else if(particle->mode == 6) {
                        if(i < third) {
                            particle->tpLvl -= 1.0f/param->fadeOutSpeed2;
                        } else {
                            particle->tpLvl -= 1.0f/param->fadeOutSpeed1;
                        }
                        if(particle->tpLvl <= 0) {
                            particle->tpLvl = 0;
                        }
                    }
                    particle->color.a = param->baseAlpha*particle->tpLvl;
                    if(particle->mode == 6) {
                        if(particle->tpLvl <= 0) {
                            particle->tpLvl = 0;
                            particle->mode = 3;
                        }
                    }
                    break;
            }
        }
    }
}

void MdParticleDebug(SYS *sys)
{
    MDPARTICLE_WORK *particle = sys->particle;
    MDPARTICLE_PARAM *param = &particle->param;
    if(HuPadStkX[0] <= -36) {
        param->baseAlpha -= 1;
    } else if(HuPadStkX[0] >= 36) {
        param->baseAlpha += 1;
    }
    if(HuPadStkX[1] <= -36) {
        param->fadeInSpeed2 -= 1;
    } else if(HuPadStkX[1] >= 36) {
        param->fadeInSpeed2 += 1;
    }
    if(HuPadStkY[1] <= -36) {
        param->fadeOutSpeed1 -= 1;
    } else if(HuPadStkY[1] >= 36) {
        param->fadeOutSpeed1 += 1;
    }
    if(HuPadBtn[0] & PAD_BUTTON_LEFT) {
        param->color.r++;
    }
    if(HuPadBtn[0] & PAD_BUTTON_RIGHT) {
        param->color.g++;
    }
    if(HuPadBtn[0] & PAD_BUTTON_UP) {
        param->color.b++;
    }
    MdDebugFontPrint("pdebug->alpha  (%.2f)", param->baseAlpha);
    MdDebugFontPrint("pdebug->dalpha0(%.2f)", param->fadeInSpeed2);
    MdDebugFontPrint("pdebug->dalpha1(%.2f)", param->fadeOutSpeed1);
    MdDebugFontPrint("pdebug->len    (%.2f)", param->unk14);
    MdDebugFontPrint("pdebug->scale  (%.2f)", param->scaleSpeed1);
    MdDebugFontPrint("pdebug->dy     (%.2f)", param->unk20);
    MdDebugFontPrint("pdebug->red    (%d)", param->color.r);
    MdDebugFontPrint("pdebug->green  (%d)", param->color.g);
    MdDebugFontPrint("pdebug->blue   (%d)", param->color.b);
}

void MdRingMdlSet(SYS *sys, int no, int mdlNo);
void MdRingOfsSet(SYS *sys, int no, float x, float y, float z);
void MdRingColorReset(SYS *sys, int no);
void MdRingDispSet(SYS *sys, int no, int dispF);
void MdRingScaleSet(SYS *sys, int no, float scale);

void MdRingCreate(SYS *sys)
{
    MDRING *ring;
    int i;
    MDRING_WORK *ringWork;
    MDMODEL_WORK *model;
    ringWork = sys->ring;
    model = sys->model;
    for(ring=&ringWork->ring[0], i=0; i<MDRING_MAX; i++, ring++) {
        ring->disp = FALSE;
        ring->mode = 0;
        ring->mdlNo = i+MDMDL_RING;
        ring->posP = &model->posP[ring->mdlNo];
        ring->rotP = &model->rotP[ring->mdlNo];
        ring->scaleP = &model->scaleP[ring->mdlNo];
        MdRingMdlSet(sys, i, -1);
        MdRingOfsSet(sys, i, 0, 0, 0);
        if(i <= 3) {
            ring->color = RingColorTbl[i];
        } else if(i <= 6) {
            ring->color = RingColorTbl[4];
        } else {
            ring->color = RingColorTbl[5];
        }
        MdRingColorReset(sys, i);
    }
    ringWork->scale = 0.5f;
}

void MdRingMain(SYS *sys)
{
    MDRING *ring;
    int i;
    HuVecF *posP;
    HuVecF *basePosP;
    int colorIdx;
    MDRING_WORK *ringWork;
    MDMODEL_WORK *model;
    MDCAMERA_WORK *cameraWork;
    HuVecF *rotP;
    HuVecF *scaleP;
    MDCAMERA *camera;
    ringWork = sys->ring;
    model = sys->model;
    cameraWork = sys->camera;
    camera = &cameraWork->camera[2];
    for(ring=&ringWork->ring[0], i=0; i<MDRING_MAX; i++, ring++) {
        posP = *ring->posP;
        rotP = *ring->rotP;
        scaleP = *ring->scaleP;
        if(ring->baseMdlNo != -1) {
            basePosP = model->posP[ring->baseMdlNo];
            *posP = *basePosP;
            posP->x = basePosP->x+ring->baseOfs.x;
            posP->y = basePosP->y+ring->baseOfs.y;
            posP->z = basePosP->z+ring->baseOfs.z;
        }
        switch(ring->mode) {
            case 1:
                ring->baseOfs.x = 0;
                ring->baseOfs.y = 0;
                ring->baseOfs.z = 0;
                MdRingDispSet(sys, i, TRUE);
                MdRingColorReset(sys, i);
                ring->color.a = 0;
                ring->mode = 2;
                break;
            case 2:
                MdMathOscillate(MDMATH_OSC_90_REV, &ring->time, &ring->t, 16);
                MathLerpColor(&ring->color.a, 0, 192, ring->t);
                if(ring->time >= 1) {
                    MdRingColorReset(sys, i);
                    ring->mode = 3;
                }
                break;
            case 3:
                MdMathOscillate(MDMATH_OSC_180, &ring->time, &ring->t, 32);
                MathLerpColor(&ring->color.a, 192, 144, ring->t);
                if(ring->time >= 1) {
                    MdRingColorReset(sys, i);
                }
                break;
            case 4:
                MdRingColorReset(sys, i);
                ring->endColor = ring->color;
                ring->mode = 5;
                break;
            case 5:
                MdMathOscillate(MDMATH_OSC_90, &ring->time, &ring->t, 8);
                MathLerpColor(&ring->color.a, ring->endColor.a, 0, ring->t);
                if(ring->time >= 1) {
                    MdRingDispSet(sys, i, FALSE);
                    MdRingColorReset(sys, i);
                    ring->color.a = 0;
                    ring->mode = 0;
                }
                break;
            case 6:
                MdRingDispSet(sys, i, TRUE);
                MdRingColorReset(sys, i);
                ring->color.a = 0;
                MdRingScaleSet(sys, i, ringWork->scale);
                ring->mode = 7;
                break;
            case 7:
                MdMathOscillate(MDMATH_OSC_90, &ring->time, &ring->t, 4);
                MdMathOscillate(MDMATH_OSC_90, &ring->ofsTime, &ring->ofsT, 36);
                MathLerpColor(&ring->color.a, 0, 128, ring->t);
                MdMathLerpScale(*ring->scaleP, 0.8f, 1.8f, ring->ofsT);
                if(ring->time >= 1) {
                    ring->time = 0;
                    ring->t = 0;
                    ring->mode = 8;
                }
                break;
            case 8:
                MdMathOscillate(MDMATH_OSC_90, &ring->time, &ring->t, 32);
                MdMathOscillate(MDMATH_OSC_90, &ring->ofsTime, &ring->ofsT, 36);
                MathLerpColor(&ring->color.a, 128, 0, ring->t);
                MdMathLerpScale(*ring->scaleP, 0.8f, 1.8f, ring->ofsT);
                if(ring->time >= 1) {
                    MdRingDispSet(sys, i, FALSE);
                    MdRingColorReset(sys, i);
                    ring->color.a = 0;
                    ring->mode = 0;
                }
                break;
            case 9:
                MdRingColorReset(sys, i);
                ring->endColor = ring->color;
                ring->mode = 10;
                break;
            case 10:
                MdMathOscillate(MDMATH_OSC_90, &ring->time, &ring->t, 8);
                MathLerpColor(&ring->color.r, ring->endColor.r, RingColorTbl[6].r, ring->t);
                MathLerpColor(&ring->color.g, ring->endColor.g, RingColorTbl[6].g, ring->t);
                MathLerpColor(&ring->color.b, ring->endColor.b, RingColorTbl[6].b, ring->t);
                MathLerpColor(&ring->color.a, ring->endColor.a, 192, ring->t);
                if(ring->time >= 1) {
                    MdRingColorReset(sys, i);
                    ring->mode = 3;
                }
                break;
            case 11:
                MdRingColorReset(sys, i);
                ring->endColor = ring->color;
                ring->mode = 12;
                break;
            case 12:
                MdMathOscillate(MDMATH_OSC_90, &ring->time, &ring->t, 8);
                MathLerpColor(&ring->color.r, ring->endColor.r, RingColorTbl[7].r, ring->t);
                MathLerpColor(&ring->color.g, ring->endColor.g, RingColorTbl[7].g, ring->t);
                MathLerpColor(&ring->color.b, ring->endColor.b, RingColorTbl[7].b, ring->t);
                MathLerpColor(&ring->color.a, ring->endColor.a, 192, ring->t);
                if(ring->time >= 1) {
                    MdRingColorReset(sys, i);
                    ring->mode = 3;
                }
                break;
            case 13:
                MdRingColorReset(sys, i);
                ring->endColor = ring->color;
                ring->mode = 14;
                break;
            case 14:
                colorIdx = 0;
                if(i <= 3) {
                    colorIdx = i;
                } else if(i <= 6) {
                    colorIdx = 4;
                } else {
                    colorIdx = 5;
                }
                MdMathOscillate(MDMATH_OSC_90, &ring->time, &ring->t, 15);
                MathLerpColor(&ring->color.r, ring->endColor.r, RingColorTbl[colorIdx].r, ring->t);
                MathLerpColor(&ring->color.g, ring->endColor.g, RingColorTbl[colorIdx].g, ring->t);
                MathLerpColor(&ring->color.b, ring->endColor.b, RingColorTbl[colorIdx].b, ring->t);
                MathLerpColor(&ring->color.a, ring->endColor.a, 192, ring->t);
                if(ring->time >= 1) {
                    MdRingColorReset(sys, i);
                    ring->mode = 3;
                }
                break;
            case 15:
                if(i <= 3) {
                    ring->color = RingColorTbl[i];
                } else if(i <= 6) {
                    ring->color = RingColorTbl[4];
                }
                ring->mode = 0;
                break;
        }
    }
}

void MdRingModeSet(SYS *sys, int no, int mode)
{
    MDRING *ring = &sys->ring->ring[no];
    ring->mode = mode;
}

void MdRingDispSet(SYS *sys, int no, int dispF)
{
    MDRING *ring = &sys->ring->ring[no];
    MDMODEL_WORK *model = sys->model;
    ring->disp = dispF;
    if(dispF == FALSE) {
        Hu3DModelAttrSet(model->mdlId[ring->mdlNo], HU3D_ATTR_DISPOFF);
    } else if(dispF == TRUE) {
        Hu3DModelAttrReset(model->mdlId[ring->mdlNo], HU3D_ATTR_DISPOFF);
    }
}

void MdRingScaleSet(SYS *sys, int no, float scale)
{
    MDRING *ring = &sys->ring->ring[no];
    (*ring->scaleP)->x = scale;
    (*ring->scaleP)->y = scale;
    (*ring->scaleP)->z = scale;
}

void MdRingMdlSet(SYS *sys, int no, int mdlNo)
{
    MDRING *ring = &sys->ring->ring[no];
    ring->baseMdlNo = mdlNo;
}

void MdRingOfsSet(SYS *sys, int no, float x, float y, float z)
{
    MDRING *ring = &sys->ring->ring[no];
    ring->baseOfs.x = x;
    ring->baseOfs.y = y;
    ring->baseOfs.z = z;
}

void MdRingColorReset(SYS *sys, int no)
{
    MDRING *ring = &sys->ring->ring[no];
    ring->unk10 = 0;
    ring->time = 0;
    ring->ofsTime = 0;
    ring->t = 0;
    ring->ofsT = 0;
}

void MdFukiGrpSet(SYS *sys, int no, int grpNo);
void MdFukiMemberNoSet(SYS *sys, int no, int memberNo);
void MdFukiModeSet(SYS *sys, int no, int mode);

void MdFukiInit(SYS *sys)
{
    MDFUKI_WORK *fukiWork = sys->fuki;
    MDFUKI *fuki;
    int i;
    for(fuki=&fukiWork->fuki[0], i=0; i<MDFUKI_MAX; i++, fuki++) {
        fuki->mode = 0;
        fuki->time = 0;
        fuki->ofsTime = 0;
        fuki->t = 0;
        fuki->ofsT = 0;
        MdFukiGrpSet(sys, i, 3);
        MdFukiMemberNoSet(sys, i, i);
        MdFukiModeSet(sys, i, 0);
        fuki->hook = NULL;
    }
}

void MdFukiMain(SYS *sys)
{
    MDFUKI_WORK *fukiWork;
    MDFUKI *fuki;
    int i;
    HuVec2f *scale;
    s16 grpId;
    MDSPRITE_WORK *sprite;
    fukiWork = sys->fuki;
    sprite = sys->sprite;
    for(fuki=&fukiWork->fuki[0], i=0; i<MDFUKI_MAX; i++, fuki++) {
        grpId = sprite->grpId[fuki->grpNo];
        scale = MdSpriteScaleGet(fuki->grpNo, fuki->memberNo);
        switch(fuki->mode) {
            case 0:
                break;
            case 3:
                break;
            case 1:
                HuSprAttrReset(grpId, fuki->memberNo, HUSPR_ATTR_DISPOFF);
                scale->x = 0;
                scale->y = 0;
                fuki->time = 0;
                fuki->ofsTime = 0;
                fuki->t = 0;
                fuki->ofsT = 0;
                fuki->mode = 2;
                break;
            case 2:
                MdMathOscillate(MDMATH_OSC_90, &fuki->time, &fuki->t, 15);
                MdMathOscillate(MDMATH_OSC_180, &fuki->ofsTime, &fuki->ofsT, 15);
                MdMathLerpOfs(&scale->x, 0, 1, fuki->t, 0.5f*fuki->ofsT);
                scale->y = scale->x;
                if(fuki->time >= 1) {
                    if(fuki->hook) {
                        fuki->hook(sys, i);
                    }
                    fuki->mode = 3;
                }
                break;
            case 4:
                fuki->time = 0;
                fuki->ofsTime = 0;
                fuki->t = 0;
                fuki->ofsT = 0;
                fuki->mode = 5;
                break;
            case 5:
                MdMathOscillate(MDMATH_OSC_90, &fuki->time, &fuki->t, 15);
                MdMathLerp(&scale->x, 1, 0, fuki->t);
                scale->y = scale->x;
                if(fuki->time >= 1) {
                    HuSprAttrSet(grpId, fuki->memberNo, HUSPR_ATTR_DISPOFF);
                    if(fuki->hook) {
                        fuki->hook(sys, i);
                    }
                    fuki->mode = 0;
                }
                break;
        }
    }
}

void MdFukiGrpSet(SYS *sys, int no, int grpNo)
{
    MDFUKI *fuki = &sys->fuki->fuki[no];
    fuki->grpNo = grpNo;
}

void MdFukiMemberNoSet(SYS *sys, int no, int memberNo)
{
    MDFUKI *fuki = &sys->fuki->fuki[no];
    fuki->memberNo = memberNo;
}

void MdFukiModeSet(SYS *sys, int no, int mode)
{
    MDFUKI *fuki = &sys->fuki->fuki[no];
    fuki->mode = mode;
}

void MdFukiHookSet(SYS *sys, int no, void (*hook)(SYS *sys, int no))
{
    MDFUKI *fuki = &sys->fuki->fuki[no];
    fuki->hook = hook;
}

int MdFukiModeGet(SYS *sys, int no)
{
    MDFUKI *fuki = &sys->fuki->fuki[no];
    return fuki->mode;
}

static void ToueiZClear(void)
{
    HU3DCAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    Mtx44 proj;
    Mtx modelview;
    Vec pos;
    Vec target;
    Vec up;
    GXColor color;
    MTXPerspective(proj, cameraP->fov, cameraP->aspect, cameraP->near, cameraP->far);
    GXSetProjection(proj, GX_PERSPECTIVE);
    GXSetViewport(0, 0, 640, 480, 0, 1);
    GXSetScissor(0, 0, 640, 480);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    color.r = color.g = color.b = 0;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_AND, GX_GEQUAL, 0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    pos.x = pos.y = pos.z = 0;
    target.x = target.y = 0;
    target.z = -100;
    up.x = up.z = 0;
    up.y = 1;
    MTXLookAt(modelview, &pos, &up, &target);
    GXLoadPosMtxImm(modelview, GX_PNMTX0);
    pos.x = (10000*-sin(cameraP->fov/2))*1.2f;
#ifdef TARGET_PC
    pos.x *= PortWsCoverScale(); /* cover the side areas of a wide picture too */
#endif
    pos.y = 10000*-sin(cameraP->fov/2)*(1/1.2f);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-pos.x, -pos.y, -10000);
    GXPosition3f32(pos.x, -pos.y, -10000);
    GXPosition3f32(pos.x, pos.y, -10000);
    GXPosition3f32(-pos.x, pos.y, -10000);
}
