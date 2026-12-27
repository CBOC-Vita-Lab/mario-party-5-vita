#include "REL/mdbeachDll.h"
#include "datadir_enum.h"
#include "game/data.h"

// Data file numbers are DATANUM(DATA_mdbeach, n); the file names are not known yet.
#define MDBEACH_FILE(n) DATANUM(DATA_mdbeach, n)

static void FontBGFilter(HU3DMODEL *modelP, Mtx *mtx);
static void Layer2Hook(s16 layerNo);
static void Layer1Hook(s16 layerNo);

static unsigned int SpriteAnimFile[MDBEACH_SPR_ANIM_MAX] = {
    MDBEACH_FILE(0x4C),
    MDBEACH_FILE(0x4D),
    MDBEACH_FILE(0x4A),
    MDBEACH_FILE(0x4B),
    MDBEACH_FILE(0x59),
    MDBEACH_FILE(0x5A),
    MDBEACH_FILE(0x5B),
    MDBEACH_FILE(0x4E),
    MDBEACH_FILE(0x4F),
    MDBEACH_FILE(0x50),
    MDBEACH_FILE(0x51),
    MDBEACH_FILE(0x52),
    MDBEACH_FILE(0x57),
    MDBEACH_FILE(0x58),
    MDBEACH_FILE(0x53),
    MDBEACH_FILE(0x54),
    MDBEACH_FILE(0x55),
    MDBEACH_FILE(0x56),
};

static MDSPR_INFO SpriteInfo[MDBEACH_SPR_MAX] = {
    { 0, 5, { 0, -28 }, { 72, 1 }, 1.0f },
    { 0, 5, { 0, 32 }, { 72, 1 }, 1.0f },
    { 1, 6, { 0, 0 }, { 1, 8 }, 0.6f },
    { 2, 14, { 64, 0 }, { 1, 1 }, 1.0f },
    { 2, 14, { -64, 0 }, { 1, 1 }, 1.0f },
    { 2, 8, { 64, 0 }, { 1, 1 }, 1.0f },
    { 2, 8, { -64, 0 }, { 1, 1 }, 1.0f },
    { 2, 8, { 64, 0 }, { 1, 1 }, 1.0f },
    { 2, 8, { -64, 0 }, { 1, 1 }, 1.0f },
    { 2, 7, { 64, 0 }, { 1, 1 }, 1.0f },
    { 2, 7, { -64, 0 }, { 1, 1 }, 1.0f },
    { 2, 7, { 64, 0 }, { 1, 1 }, 1.0f },
    { 2, 7, { -64, 0 }, { 1, 1 }, 1.0f },
    { 4, 9, { 0, 0 }, { 1, 1 }, 1.0f },
    { 4, 9, { 0, 0 }, { 1, 1 }, 1.0f },
    { 4, 9, { 0, 0 }, { 1, 1 }, 1.0f },
    { 4, 9, { 0, 0 }, { 1, 1 }, 1.0f },
    { 5, 10, { 0, 0 }, { 1, 1 }, 1.0f },
    { 5, 10, { 0, 0 }, { 1, 1 }, 1.0f },
    { 5, 10, { 0, 0 }, { 1, 1 }, 1.0f },
    { 5, 10, { 0, 0 }, { 1, 1 }, 1.0f },
    { 9, 16, { 0, 0 }, { 0.9f, 0.93333334f }, 1.0f },
    { 10, 16, { 0, 0 }, { 0.9f, 0.93333334f }, 1.0f },
    { 11, 15, { 0, 0 }, { 72, 60 }, 0.0f },
    { 12, 11, { 0, 0 }, { 1, 1 }, 1.0f },
    { 13, 11, { 0, 0 }, { 1, 1 }, 1.0f },
    { 14, 13, { 0, 0 }, { 1, 1 }, 1.0f },
    { 16, 12, { 3, 10 }, { 1, 1 }, 1.0f },
    { 15, 13, { 0, 0 }, { 1, 1 }, 1.0f },
    { 17, 12, { -3, -3 }, { 1, 1 }, 1.0f },
};

static MDSPR_GRP_INFO SpriteGrpInfo[MDBEACH_SPR_GRP_MAX] = {
    { 0, 2, 288, 408 },
    { 3, 4, 288, 240 },
    { 5, 12, 288, 240 },
    { 13, 16, 0, 0 },
    { 17, 20, 0, 0 },
    { 21, 23, 288, 240 },
    { 24, 25, 0, 0 },
    { 26, 27, 0, 0 },
    { 28, 29, 0, 0 },
};

static unsigned int CharMdlTbl[10] = {
    MDBEACH_FILE(0x00),
    MDBEACH_FILE(0x04),
    MDBEACH_FILE(0x08),
    MDBEACH_FILE(0x0C),
    MDBEACH_FILE(0x10),
    MDBEACH_FILE(0x14),
    MDBEACH_FILE(0x18),
    MDBEACH_FILE(0x1C),
    MDBEACH_FILE(0x20),
    MDBEACH_FILE(0x24),
};

static unsigned int CharVolleyMdlTbl[10] = {
    MDBEACH_FILE(0x28),
    MDBEACH_FILE(0x29),
    MDBEACH_FILE(0x2A),
    MDBEACH_FILE(0x2B),
    MDBEACH_FILE(0x2C),
    MDBEACH_FILE(0x2D),
    MDBEACH_FILE(0x2E),
    MDBEACH_FILE(0x2F),
    MDBEACH_FILE(0x30),
    MDBEACH_FILE(0x31),
};

static unsigned int CharHockeyMdlTbl[10] = {
    MDBEACH_FILE(0x32),
    MDBEACH_FILE(0x33),
    MDBEACH_FILE(0x34),
    MDBEACH_FILE(0x35),
    MDBEACH_FILE(0x36),
    MDBEACH_FILE(0x37),
    MDBEACH_FILE(0x38),
    MDBEACH_FILE(0x39),
    MDBEACH_FILE(0x3A),
    MDBEACH_FILE(0x3B),
};

static unsigned int CapManFileTbl[2] = {
    MDBEACH_FILE(0x43),
    MDBEACH_FILE(0x44),
};

static unsigned int VsFileTbl[3] = {
    MDBEACH_FILE(0x45),
    MDBEACH_FILE(0x46),
    0,
};

static unsigned int BallMdlTbl[3] = {
    MDBEACH_FILE(0x3E),
    MDBEACH_FILE(0x3F),
    MDBEACH_FILE(0x40),
};

static unsigned int StarMotFileTbl[3] = {
    MDBEACH_FILE(0x47),
    MDBEACH_FILE(0x48),
    MDBEACH_FILE(0x49),
};

static unsigned int CharMotTbl[30] = {
    MDBEACH_FILE(0x01),
    MDBEACH_FILE(0x02),
    MDBEACH_FILE(0x03),
    MDBEACH_FILE(0x05),
    MDBEACH_FILE(0x06),
    MDBEACH_FILE(0x07),
    MDBEACH_FILE(0x09),
    MDBEACH_FILE(0x0A),
    MDBEACH_FILE(0x0B),
    MDBEACH_FILE(0x0D),
    MDBEACH_FILE(0x0E),
    MDBEACH_FILE(0x0F),
    MDBEACH_FILE(0x11),
    MDBEACH_FILE(0x12),
    MDBEACH_FILE(0x13),
    MDBEACH_FILE(0x15),
    MDBEACH_FILE(0x16),
    MDBEACH_FILE(0x17),
    MDBEACH_FILE(0x19),
    MDBEACH_FILE(0x1A),
    MDBEACH_FILE(0x1B),
    MDBEACH_FILE(0x1D),
    MDBEACH_FILE(0x1E),
    MDBEACH_FILE(0x1F),
    MDBEACH_FILE(0x21),
    MDBEACH_FILE(0x22),
    MDBEACH_FILE(0x23),
    MDBEACH_FILE(0x25),
    MDBEACH_FILE(0x26),
    MDBEACH_FILE(0x27),
};

static s16 ToueiAnmNoTbl[4] = { 6, 6, 6, 6 };
static s16 ToueiMdlNoTbl[4] = { 39, 40, 41, 42 };

char lbl_1_data_15E8[8] = "dummy";

static char *ToueiTexNameTbl[4] = {
    lbl_1_data_15E8,
    lbl_1_data_15E8,
    lbl_1_data_15E8,
    lbl_1_data_15E8,
};

void MdSpriteCreate(MDSPRITE_WORK *sprite)
{
    HUSPRGRPID grpId;
    MDSPR_INFO *sprInfo;
    int i;
    MDSPR_GRP_INFO *grpInfo;
    int j;
    int grpNum;
    for(i=0; i<MDBEACH_SPR_ANIM_MAX; i++) {
        sprite->animP[i] = HuSprAnimRead(HuDataSelHeapReadNum(SpriteAnimFile[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for(i=0; i<MDBEACH_SPR_MAX; i++) {
        sprInfo = &SpriteInfo[i];
        sprite->sprId[i] = HuSprCreate(sprite->animP[sprInfo->animNo], 0, 0);
    }
    for(grpInfo=&SpriteGrpInfo[0], i=0; i<MDBEACH_SPR_GRP_MAX; i++, grpInfo++) {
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
    HuSprBankSet(grpId, 0, 3);
    HuSprBankSet(grpId, 1, 2);
    grpId = sprite->grpId[2];
    HuSprBankSet(grpId, 0, 3);
    HuSprBankSet(grpId, 1, 2);
    HuSprBankSet(grpId, 2, 0);
    HuSprBankSet(grpId, 3, 1);
    HuSprBankSet(grpId, 4, 3);
    HuSprBankSet(grpId, 5, 2);
    HuSprBankSet(grpId, 6, 0);
    HuSprBankSet(grpId, 7, 1);
    HuSprAttrSet(grpId, 4, HUSPR_ATTR_ADDCOL);
    HuSprAttrSet(grpId, 5, HUSPR_ATTR_ADDCOL);
    HuSprAttrSet(grpId, 6, HUSPR_ATTR_ADDCOL);
    HuSprAttrSet(grpId, 7, HUSPR_ATTR_ADDCOL);
    grpId = sprite->grpId[5];
    HuSprGrpDrawNoSet(grpId, 127);
#ifdef TARGET_PC
    /* 16:9: the photos of the beach and of the rink are 576x448 in the 4:3 layout: they left a black strip at the top and at the bottom and were stretched in width */
    HuSprWsCoverSet(grpId, 0);
    HuSprWsCoverSet(grpId, 1);
#endif
    grpId = sprite->grpId[7];
    HuSprBankSet(grpId, 1, 0);
    grpId = sprite->grpId[8];
    HuSprBankSet(grpId, 1, 0);
    MdSpriteDispSet(sprite, 0, FALSE);
    MdSpriteDispSet(sprite, 1, FALSE);
    MdSpriteDispSet(sprite, 2, FALSE);
    MdSpriteDispSet(sprite, 3, FALSE);
    MdSpriteDispSet(sprite, 4, FALSE);
    MdSpriteDispSet(sprite, 5, FALSE);
    MdSpriteDispSet(sprite, 6, FALSE);
    MdSpriteDispSet(sprite, 7, FALSE);
    MdSpriteDispSet(sprite, 8, FALSE);
}

void MdSpriteDispSet(MDSPRITE_WORK *sprite, int grpNo, BOOL dispF)
{
    int i;
    MDSPR_GRP_INFO *grpInfo;
    HUSPRGRPID grpId;
    int grpNum;
    grpInfo = &SpriteGrpInfo[grpNo];
    grpId = sprite->grpId[grpNo];
    grpNum = grpInfo->end-grpInfo->start+1;
    for(i=0; i<grpNum; i++) {
        if(dispF == FALSE) {
            HuSprDispOff(grpId, i);
        } else if(dispF == TRUE) {
            HuSprDispOn(grpId, i);
        }
    }
}

HuVec2f *MdSpriteGrpPosGet(MDSPRITE_WORK *sprite, int grpNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    return &grp->pos;
}

HuVec2f *MdSpriteGrpScaleGet(MDSPRITE_WORK *sprite, int grpNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    return &grp->scale;
}

HuVec2f *MdSpritePosGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    HUSPRITE *spr = &HuSprData[grp->sprId[memberNo]];
    return &spr->pos;
}

HuVec2f *MdSpriteScaleGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    HUSPRITE *spr = &HuSprData[grp->sprId[memberNo]];
    return &spr->scale;
}

float *MdSpriteAlphaGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo)
{
    HUSPRGRP *grp = &HuSprGrpData[sprite->grpId[grpNo]];
    HUSPRITE *spr = &HuSprData[grp->sprId[memberNo]];
    return &spr->a;
}

#define MDBEACH_MDL_STAR 0
#define MDBEACH_MDL_CHR 1
#define MDBEACH_MDL_CHR_VOLLEY 11
#define MDBEACH_MDL_CHR_HOCKEY 21
#define MDBEACH_MDL_CAP_MAN 31
#define MDBEACH_MDL_CAP_COM 35
#define MDBEACH_MDL_TOUEI0 39
#define MDBEACH_MDL_TOUEI1 43
#define MDBEACH_MDL_VS 47
#define MDBEACH_MDL_BALL 49
#define MDBEACH_MDL_FILTER 52

#define MDBEACH_MDL_COMMON_INIT(id, layer, cameraBit) \
    Hu3DModelLayerSet(id, layer); \
    Hu3DModelCameraSet(id, cameraBit); \
    Hu3DModelPosSet(id, 0, 0, 0); \
    Hu3DModelRotSet(id, 0, 0, 0)

void MdModelCreate(MDMODEL_WORK *model, MDCAMERA_WORK *camera)
{
    int i;
    for(i=0; i<10; i++) {
        model->mdlId[MDBEACH_MDL_CHR+i] = Hu3DModelCreateData(CharMdlTbl[i]);
        Hu3DModelDispOff(model->mdlId[MDBEACH_MDL_CHR+i]);
        Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_CHR+i], 1);
        Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_CHR+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_CHR+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_CHR+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_CHR+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDBEACH_MDL_CHR+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDBEACH_MDL_CHR+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDBEACH_MDL_CHR+i], 1.0f);
    }
    for(i=0; i<10; i++) {
        model->mdlId[MDBEACH_MDL_CHR_VOLLEY+i] = Hu3DModelCreateData(CharVolleyMdlTbl[i]);
        Hu3DModelDispOff(model->mdlId[MDBEACH_MDL_CHR_VOLLEY+i]);
        Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_CHR_VOLLEY+i], 0);
        Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_CHR_VOLLEY+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_CHR_VOLLEY+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_CHR_VOLLEY+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_CHR_VOLLEY+i], 1, 1, 1);
    }
    for(i=0; i<10; i++) {
        model->mdlId[MDBEACH_MDL_CHR_HOCKEY+i] = Hu3DModelCreateData(CharHockeyMdlTbl[i]);
        Hu3DModelDispOff(model->mdlId[MDBEACH_MDL_CHR_HOCKEY+i]);
        Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_CHR_HOCKEY+i], 0);
        Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_CHR_HOCKEY+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_CHR_HOCKEY+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_CHR_HOCKEY+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_CHR_HOCKEY+i], 1, 1, 1);
    }
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDBEACH_MDL_CAP_MAN+i] = Hu3DModelCreateData(CapManFileTbl[0]);
        } else {
            model->mdlId[MDBEACH_MDL_CAP_MAN+i] = Hu3DModelLink(model->mdlId[MDBEACH_MDL_CAP_MAN]);
        }
        Hu3DModelDispOff(model->mdlId[MDBEACH_MDL_CAP_MAN+i]);
        Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_CAP_MAN+i], 1);
        Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_CAP_MAN+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_CAP_MAN+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_CAP_MAN+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_CAP_MAN+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDBEACH_MDL_CAP_MAN+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDBEACH_MDL_CAP_MAN+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDBEACH_MDL_CAP_MAN+i], 1.0f);
        if(i == 0) {
            model->mdlId[MDBEACH_MDL_CAP_COM+i] = Hu3DModelCreateData(CapManFileTbl[1]);
        } else {
            model->mdlId[MDBEACH_MDL_CAP_COM+i] = Hu3DModelLink(model->mdlId[MDBEACH_MDL_CAP_COM]);
        }
        Hu3DModelDispOff(model->mdlId[MDBEACH_MDL_CAP_COM+i]);
        Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_CAP_COM+i], 1);
        Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_CAP_COM+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_CAP_COM+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_CAP_COM+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_CAP_COM+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDBEACH_MDL_CAP_COM+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDBEACH_MDL_CAP_COM+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDBEACH_MDL_CAP_COM+i], 1.0f);
    }
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDBEACH_MDL_TOUEI0+i] = Hu3DModelCreateData(MDBEACH_FILE(0x3D));
        } else {
            model->mdlId[MDBEACH_MDL_TOUEI0+i] = Hu3DModelLink(model->mdlId[MDBEACH_MDL_TOUEI0]);
        }
        Hu3DModelDispOff(model->mdlId[MDBEACH_MDL_TOUEI0+i]);
        Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_TOUEI0+i], 4);
        Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_TOUEI0+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_TOUEI0+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_TOUEI0+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_TOUEI0+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDBEACH_MDL_TOUEI0+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDBEACH_MDL_TOUEI0+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDBEACH_MDL_TOUEI0+i], 1.0f);
    }
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDBEACH_MDL_TOUEI1+i] = Hu3DModelCreateData(MDBEACH_FILE(0x41));
        } else {
            model->mdlId[MDBEACH_MDL_TOUEI1+i] = Hu3DModelLink(model->mdlId[MDBEACH_MDL_TOUEI1]);
        }
        Hu3DModelDispOff(model->mdlId[MDBEACH_MDL_TOUEI1+i]);
        Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_TOUEI1+i], 1);
        Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_TOUEI1+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_TOUEI1+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_TOUEI1+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_TOUEI1+i], 0.8f, 0.8f, 0.8f);
        Hu3DModelAttrReset(model->mdlId[MDBEACH_MDL_TOUEI1+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(model->mdlId[MDBEACH_MDL_TOUEI1+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDBEACH_MDL_TOUEI1+i], 1.0f);
    }
    for(i=0; i<2; i++) {
        model->mdlId[MDBEACH_MDL_VS+i] = Hu3DModelCreateData(VsFileTbl[i]);
        Hu3DModelDispOn(model->mdlId[MDBEACH_MDL_VS+i]);
        Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_VS+i], 1);
        Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_VS+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_VS+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_VS+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_VS+i], 1, 1, 1);
    }
    for(i=0; i<3; i++) {
        model->mdlId[MDBEACH_MDL_BALL+i] = Hu3DModelCreateData(BallMdlTbl[i]);
        Hu3DModelDispOn(model->mdlId[MDBEACH_MDL_BALL+i]);
        Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_BALL+i], 1);
        Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_BALL+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_BALL+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_BALL+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_BALL+i], 1, 1, 1);
    }
    model->mdlId[MDBEACH_MDL_STAR] = Hu3DModelCreateData(MDBEACH_FILE(0x3C));
    Hu3DModelDispOff(model->mdlId[MDBEACH_MDL_STAR]);
    Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_STAR], 0);
    Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_STAR], camera->camera[MDCAMERA_MAIN].bit);
    Hu3DModelPosSet(model->mdlId[MDBEACH_MDL_STAR], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDBEACH_MDL_STAR], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDBEACH_MDL_STAR], 1, 1, 1);
    Hu3DModelAttrSet(model->mdlId[MDBEACH_MDL_STAR], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[MDBEACH_MDL_STAR], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDBEACH_MDL_STAR], 1.0f);
    model->mdlId[MDBEACH_MDL_FILTER] = Hu3DHookFuncCreate(FontBGFilter);
    Hu3DModelLayerSet(model->mdlId[MDBEACH_MDL_FILTER], 7);
    Hu3DModelCameraSet(model->mdlId[MDBEACH_MDL_FILTER], camera->camera[MDCAMERA_MAIN].bit);
    Hu3DModelDispOn(model->mdlId[MDBEACH_MDL_FILTER]);
    for(i=0; i<3; i++) {
        model->motId[i] = Hu3DJointMotionData(model->mdlId[MDBEACH_MDL_STAR], StarMotFileTbl[i]);
    }
    Hu3DMotionSet(model->mdlId[MDBEACH_MDL_STAR], model->motId[0]);
    for(i=0; i<30; i++) {
        model->motId[i+3] = Hu3DJointMotionData(model->mdlId[MDBEACH_MDL_CHR+i/3], CharMotTbl[i]);
        if(i%3 == 0) {
            Hu3DMotionSet(model->mdlId[MDBEACH_MDL_CHR+i/3], model->motId[i+3]);
        }
    }
    for(i=0; i<MDBEACH_MDL_MAX; i++) {
        HU3DMODEL *modelP = &Hu3DData[model->mdlId[i]];
        model->posP[i] = &modelP->pos;
        model->rotP[i] = &modelP->rot;
        model->scaleP[i] = &modelP->scale;
    }
    Hu3DLayerHookSet(1, Layer2Hook);
    Hu3DLayerHookSet(2, Layer2Hook);
    Hu3DLayerHookSet(4, Layer2Hook);
    Hu3DLayerHookSet(0, Layer1Hook);
}

static void FontBGFilter(HU3DMODEL *modelP, Mtx *mtx)
{
    MDDEBUGFONT_WORK *debugFont = sysP->debugFont;
    GXColor color = { 0, 0, 0, 128 };
    s16 width = 0;
    if(debugFont->printF == TRUE) {
        Mtx44 proj;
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
        GXEnd();
    }
}

static void Layer2Hook(s16 layerNo)
{
    if(Hu3DCameraNo == MDCAMERA_BG) {
        Hu3DZClear();
    }
}

static void Layer1Hook(s16 layerNo)
{
    if(Hu3DCameraNo == MDCAMERA_MAIN) {
        Hu3DZClear();
    }
}

void MdToueiMdlInit(void)
{
    MDSPRITE_WORK *sprite = sysP->sprite;
    MDMODEL_WORK *model = sysP->model;
    int i;
    for(i=0; i<4; i++) {
        HU3DANIMID animId = Hu3DAnimCreate(sprite->animP[ToueiAnmNoTbl[i]], model->mdlId[ToueiMdlNoTbl[i]], ToueiTexNameTbl[i]);
        model->animId[i] = animId;
        Hu3DAnimSpeedSet(animId, 1);
        Hu3DAnimAttrSet(animId, HU3D_ANIM_ATTR_ANIMON);
        Hu3DAnimAttrSet(animId, HU3D_ANIM_ATTR_LOOP);
    }
    Hu3DAnmNoSet(model->animId[0], 0);
    Hu3DAnmNoSet(model->animId[1], 0);
    Hu3DAnmNoSet(model->animId[2], 0);
    Hu3DAnmNoSet(model->animId[3], 0);
}
