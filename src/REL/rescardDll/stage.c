#include "REL/rescardDll.h"

static unsigned int SpriteAnimFile[MDSPR_ANIM_MAX] = {
    RESCARD_DATA(0x33),
    RESCARD_DATA(0x34),
    RESCARD_DATA(0x35),
    RESCARD_DATA(0x36),
    RESCARD_DATA(0x37)
};

static MDSPR_INFO SpriteInfo[MDSPR_MAX] = {
    { 1, 2, { 0, 0 }, { 1, 8 }, 0.6f },
    { 0, 1, { 0, -28 }, { 72, 1 }, 1.0f },
    { 0, 1, { 0, 32 }, { 72, 1 }, 1.0f },
    { 2, 3, { 64, 0 }, { 1, 1 }, 1.0f },
    { 2, 3, { -64, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { -20, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { 0, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { 20, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { -20, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { 0, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { 20, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { -20, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { 0, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { 20, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { -20, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { 0, 0 }, { 1, 1 }, 1.0f },
    { 3, 4, { 20, 0 }, { 1, 1 }, 1.0f },
    { 3, 5, { 0, 0 }, { 2, 2 }, 1.0f },
};

static MDSPR_GRP_INFO SpriteGrpInfo[MDSPR_GRP_MAX] = {
    { 0, 2, 288, 408 },
    { 3, 4, 288, 240 },
    { 5, 7, 288, 240 },
    { 8, 10, 288, 240 },
    { 11, 13, 288, 240 },
    { 14, 16, 288, 240 },
    { 17, 17, 288, 240 },
};

static unsigned int StageFileTbl[MDMODEL_STAGE_NUM] = {
    RESCARD_DATA(1), RESCARD_DATA(2), RESCARD_DATA(3), RESCARD_DATA(4), RESCARD_DATA(5), RESCARD_DATA(6)
};

static unsigned int PinFileTbl[21] = {
    RESCARD_DATA(7), RESCARD_DATA(8), RESCARD_DATA(9), RESCARD_DATA(10), RESCARD_DATA(11), RESCARD_DATA(12), RESCARD_DATA(13),
    RESCARD_DATA(14), RESCARD_DATA(15), RESCARD_DATA(16), RESCARD_DATA(17), RESCARD_DATA(18), RESCARD_DATA(19), RESCARD_DATA(20),
    RESCARD_DATA(21), RESCARD_DATA(22), RESCARD_DATA(23), RESCARD_DATA(24), RESCARD_DATA(25), RESCARD_DATA(26), RESCARD_DATA(27)
};

static unsigned int CurFileTbl[7] = {
    RESCARD_DATA(28), RESCARD_DATA(29), RESCARD_DATA(30), RESCARD_DATA(31), RESCARD_DATA(32), RESCARD_DATA(33), RESCARD_DATA(34)
};

static unsigned int PopFileTbl[2] = {
    RESCARD_DATA(36), RESCARD_DATA(37)
};

static unsigned int StarMotFileTbl[2] = {
    RESCARD_DATA(46), RESCARD_DATA(47)
};

static unsigned int PinMotFileTbl[3] = {
    RESCARD_DATA(48), RESCARD_DATA(49), RESCARD_DATA(50)
};

void MdSpriteCreate(MDSPRITE_WORK *sprite)
{
    HUSPRGRPID grpId;
    MDSPR_INFO *sprInfo;
    int i;
    MDSPR_GRP_INFO *grpInfo;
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
    HuSprBankSet(grpId, 0, 3);
    HuSprBankSet(grpId, 1, 2);
    grpId = sprite->grpId[2];
    HuSprBankSet(grpId, 0, 10);
    HuSprBankSet(grpId, 1, 1);
    HuSprBankSet(grpId, 2, 2);
    HuSprGrpDrawNoSet(grpId, 64);
    grpId = sprite->grpId[3];
    HuSprBankSet(grpId, 0, 10);
    HuSprBankSet(grpId, 1, 1);
    HuSprBankSet(grpId, 2, 2);
    HuSprGrpDrawNoSet(grpId, 64);
    grpId = sprite->grpId[4];
    HuSprBankSet(grpId, 0, 10);
    HuSprBankSet(grpId, 1, 1);
    HuSprBankSet(grpId, 2, 2);
    HuSprGrpDrawNoSet(grpId, 64);
    grpId = sprite->grpId[5];
    HuSprBankSet(grpId, 0, 10);
    HuSprBankSet(grpId, 1, 1);
    HuSprBankSet(grpId, 2, 2);
    HuSprGrpDrawNoSet(grpId, 64);
    grpId = sprite->grpId[6];
    HuSprBankSet(grpId, 0, 0);
    MdSpriteDispSet(sprite, 0, 0);
    MdSpriteDispSet(sprite, 1, 0);
    MdSpriteDispSet(sprite, 2, 0);
    MdSpriteDispSet(sprite, 3, 0);
    MdSpriteDispSet(sprite, 4, 0);
    MdSpriteDispSet(sprite, 5, 0);
    MdSpriteDispSet(sprite, 6, 0);
    sprite->tpLvl = 0.6f;
    HuSprExecLayerCameraSet(64, sysP->camera->camera[MDCAMERA_BG+1].bit, 3);
}

void MdSpriteDispSet(MDSPRITE_WORK *sprite, int grpNo, int dispF)
{
    int i;
    MDSPR_GRP_INFO *grpInfo;
    HUSPRGRPID grpId;
    int grpNum;
    grpInfo = &SpriteGrpInfo[grpNo];
    grpId = sprite->grpId[grpNo];
    grpNum = grpInfo->end-grpInfo->start+1;
    for(i=0; i<grpNum; i++) {
        if(dispF == 0) {
            HuSprDispOff(grpId, i);
        } else if(dispF == 1) {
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

static void RingMatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    Mtx trans;
    Mtx scale;
    Mtx texMtx;
    GXColor color = { 0, 255, 255, 64 };
    GXSetColorUpdate(TRUE);
    GXSetAlphaUpdate(TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_INVCOPY);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    MTXTrans(trans, 0, 0, 0);
    MTXScale(scale, 1, 1, 1);
    MTXConcat(scale, trans, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

static void FontBGFilter(HU3DMODEL *modelP, Mtx *mtx);
static void Layer1Clear(s16 layerNo);
static void Layer2Clear(s16 layerNo);

// Sets up a freshly created model: visible, layer, camera, identity transform
#define MDL_SETUP(id, layer, cam) \
    Hu3DModelDispOn(id); \
    Hu3DModelLayerSet(id, layer); \
    Hu3DModelCameraSet(id, cam); \
    Hu3DModelPosSet(id, 0, 0, 0); \
    Hu3DModelRotSet(id, 0, 0, 0); \
    Hu3DModelScaleSet(id, 1, 1, 1)

void MdModelCreate(MDMODEL_WORK *model, MDCAMERA_WORK *camera)
{
    struct {
        int charNo;
        int color;
    } info[4];
    int i;
    for(i=0; i<4; i++) {
        info[i].charNo = sysP->score->player[i].charNo;
        info[i].color = sysP->score->player[i].pedestalF;
    }
    model->ambLevel = 1;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        model->ambMdl[i] = -1;
    }
    model->mdlId[MDMODEL_STAR] = Hu3DModelCreateData(RESCARD_DATA(0));
    MDL_SETUP(model->mdlId[MDMODEL_STAR], 6, camera->camera[1].bit);
    Hu3DModelAttrSet(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDMODEL_STAR], 1);
    for(i=0; i<MDMODEL_STAGE_NUM; i++) {
        model->mdlId[MDMODEL_STAGE+i] = Hu3DModelCreateData(StageFileTbl[i]);
        MDL_SETUP(model->mdlId[MDMODEL_STAGE+i], 0, camera->camera[0].bit);
        MdModelAddAmb(model, model->mdlId[MDMODEL_STAGE+i]);
    }
    for(i=0; i<4; i++) {
        model->mdlId[MDMODEL_PIN+i] = Hu3DModelCreateData(PinFileTbl[info[i].color+info[i].charNo*3]);
        MDL_SETUP(model->mdlId[MDMODEL_PIN+i], 1, camera->camera[0].bit);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_PIN+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_PIN+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMODEL_PIN+i], 1);
        MdModelAddAmb(model, model->mdlId[MDMODEL_PIN+i]);
    }
    for(i=0; i<4; i++) {
        model->mdlId[MDMODEL_CUR+i] = Hu3DModelCreateData(CurFileTbl[info[i].charNo]);
        MDL_SETUP(model->mdlId[MDMODEL_CUR+i], 5, camera->camera[1].bit);
    }
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDMODEL_PEDESTAL+i] = Hu3DModelCreateData(RESCARD_DATA(0x23));
        } else {
            model->mdlId[MDMODEL_PEDESTAL+i] = Hu3DModelLink(model->mdlId[MDMODEL_PEDESTAL]);
        }
        MDL_SETUP(model->mdlId[MDMODEL_PEDESTAL+i], 1, camera->camera[0].bit);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_PEDESTAL+i], HU3D_MOTATTR_PAUSE);
        MdModelAddAmb(model, model->mdlId[MDMODEL_PEDESTAL+i]);
    }
    for(i=0; i<2; i++) {
        model->mdlId[MDMODEL_POP_STAR+i] = Hu3DModelCreateData(PopFileTbl[i]);
        MDL_SETUP(model->mdlId[MDMODEL_POP_STAR+i], 6, camera->camera[1].bit);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_POP_STAR+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDMODEL_POP_STAR+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMODEL_POP_STAR+i], 1);
    }
    for(i=0; i<MDMODEL_WIN_STAR_NUM; i++) {
        model->mdlId[MDMODEL_WIN_STAR+i] = Hu3DModelLink(model->mdlId[MDMODEL_POP_STAR]);
        MDL_SETUP(model->mdlId[MDMODEL_WIN_STAR+i], 1, camera->camera[0].bit);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_WIN_STAR+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDMODEL_WIN_STAR+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMODEL_WIN_STAR+i], 1);
    }
    for(i=0; i<MDMODEL_WIN_ZTAR_NUM; i++) {
        model->mdlId[MDMODEL_WIN_ZTAR+i] = Hu3DModelLink(model->mdlId[MDMODEL_POP_ZTAR]);
        MDL_SETUP(model->mdlId[MDMODEL_WIN_ZTAR+i], 1, camera->camera[0].bit);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_WIN_ZTAR+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDMODEL_WIN_ZTAR+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMODEL_WIN_ZTAR+i], 1);
    }
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDMODEL_CARD_STAR+i] = Hu3DModelCreateData(RESCARD_DATA(0x26));
        } else {
            model->mdlId[MDMODEL_CARD_STAR+i] = Hu3DModelLink(model->mdlId[MDMODEL_CARD_STAR]);
        }
        MDL_SETUP(model->mdlId[MDMODEL_CARD_STAR+i], 5, camera->camera[0].bit);
        if(i == 0) {
            model->mdlId[MDMODEL_CARD_ZTAR+i] = Hu3DModelCreateData(RESCARD_DATA(0x27));
        } else {
            model->mdlId[MDMODEL_CARD_ZTAR+i] = Hu3DModelLink(model->mdlId[MDMODEL_CARD_ZTAR]);
        }
        MDL_SETUP(model->mdlId[MDMODEL_CARD_ZTAR+i], 5, camera->camera[0].bit);
        if(i == 0) {
            model->mdlId[MDMODEL_CARD_SZTAR+i] = Hu3DModelCreateData(RESCARD_DATA(0x28));
        } else {
            model->mdlId[MDMODEL_CARD_SZTAR+i] = Hu3DModelLink(model->mdlId[MDMODEL_CARD_SZTAR]);
        }
        MDL_SETUP(model->mdlId[MDMODEL_CARD_SZTAR+i], 4, camera->camera[1].bit);
    }
    for(i=0; i<MDMODEL_DRAW_NUM; i++) {
        if(i == 0) {
            model->mdlId[MDMODEL_DRAW+i] = Hu3DModelLink(model->mdlId[MDMODEL_CARD_STAR]);
        } else {
            model->mdlId[MDMODEL_DRAW+i] = Hu3DModelLink(model->mdlId[MDMODEL_CARD_ZTAR]);
        }
        MDL_SETUP(model->mdlId[MDMODEL_DRAW+i], 5, camera->camera[1].bit);
    }
    model->mdlId[MDMODEL_EFF_STARFLASH] = Hu3DModelCreateData(RESCARD_DATA(0x29));
    MDL_SETUP(model->mdlId[MDMODEL_EFF_STARFLASH], 6, camera->camera[1].bit);
    Hu3DModelAttrSet(model->mdlId[MDMODEL_EFF_STARFLASH], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_EFF_STARFLASH], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDMODEL_EFF_STARFLASH], 1);
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDMODEL_EFF_DICEFLASH+i] = Hu3DModelCreateData(RESCARD_DATA(0x2A));
        } else {
            model->mdlId[MDMODEL_EFF_DICEFLASH+i] = Hu3DModelLink(model->mdlId[MDMODEL_EFF_DICEFLASH]);
        }
        MDL_SETUP(model->mdlId[MDMODEL_EFF_DICEFLASH+i], 5, camera->camera[1].bit);
        Hu3DModelAttrReset(model->mdlId[MDMODEL_EFF_DICEFLASH+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_EFF_DICEFLASH+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMODEL_EFF_DICEFLASH+i], 1);
    }
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDMODEL_EFF_CARDFLASH+i] = Hu3DModelCreateData(RESCARD_DATA(0x2B));
        } else {
            model->mdlId[MDMODEL_EFF_CARDFLASH+i] = Hu3DModelLink(model->mdlId[MDMODEL_EFF_CARDFLASH]);
        }
        MDL_SETUP(model->mdlId[MDMODEL_EFF_CARDFLASH+i], 0, camera->camera[0].bit);
        Hu3DModelAttrReset(model->mdlId[MDMODEL_EFF_CARDFLASH+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_EFF_CARDFLASH+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMODEL_EFF_CARDFLASH+i], 1);
    }
    model->mdlId[MDMODEL_RING] = Hu3DModelCreateData(RESCARD_DATA(0x2C));
    Hu3DModelDispOff(model->mdlId[MDMODEL_RING]);
    Hu3DModelLayerSet(model->mdlId[MDMODEL_RING], 1);
    Hu3DModelCameraSet(model->mdlId[MDMODEL_RING], camera->camera[0].bit);
    Hu3DModelPosSet(model->mdlId[MDMODEL_RING], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMODEL_RING], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMODEL_RING], 1, 1, 1);
    Hu3DModelMatHookSet(model->mdlId[MDMODEL_RING], RingMatHook);
    for(i=0; i<4; i++) {
        if(i == 0) {
            model->mdlId[MDMODEL_SPOT+i] = Hu3DModelCreateData(RESCARD_DATA(0x2D));
        } else {
            model->mdlId[MDMODEL_SPOT+i] = Hu3DModelLink(model->mdlId[MDMODEL_SPOT]);
        }
        Hu3DModelDispOff(model->mdlId[MDMODEL_SPOT+i]);
        Hu3DModelLayerSet(model->mdlId[MDMODEL_SPOT+i], 2);
        Hu3DModelCameraSet(model->mdlId[MDMODEL_SPOT+i], camera->camera[0].bit);
        Hu3DModelPosSet(model->mdlId[MDMODEL_SPOT+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDMODEL_SPOT+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMODEL_SPOT+i], 1, 1, 1);
    }
    model->mdlId[MDMODEL_FONTBGFILTER] = Hu3DHookFuncCreate(FontBGFilter);
    Hu3DModelLayerSet(model->mdlId[MDMODEL_FONTBGFILTER], 7);
    Hu3DModelCameraSet(model->mdlId[MDMODEL_FONTBGFILTER], camera->camera[1].bit);
    Hu3DModelDispOn(model->mdlId[MDMODEL_FONTBGFILTER]);
    for(i=0; i<2; i++) {
        model->motId[MDMODEL_MOT_STAR+i] = Hu3DJointMotionData(model->mdlId[MDMODEL_STAR], StarMotFileTbl[i]);
    }
    Hu3DMotionSet(model->mdlId[MDMODEL_STAR], model->motId[MDMODEL_MOT_STAR]);
    for(i=0; i<4; i++) {
        model->motId[MDMODEL_MOT_PIN_A+i] = Hu3DJointMotionData(model->mdlId[MDMODEL_PIN+i], PinMotFileTbl[0]);
        model->motId[MDMODEL_MOT_PIN_B+i] = Hu3DJointMotionData(model->mdlId[MDMODEL_PIN+i], PinMotFileTbl[1]);
        model->motId[MDMODEL_MOT_PIN_C+i] = Hu3DJointMotionData(model->mdlId[MDMODEL_PIN+i], PinMotFileTbl[2]);
        Hu3DMotionSet(model->mdlId[MDMODEL_PIN+i], model->motId[MDMODEL_MOT_PIN_B+i]);
    }
    for(i=0; i<MDMODEL_MAX; i++) {
        HU3DMODEL *modelP = &Hu3DData[model->mdlId[i]];
        model->posP[i] = &modelP->pos;
        model->rotP[i] = &modelP->rot;
        model->scaleP[i] = &modelP->scale;
    }
    Hu3DLayerHookSet(1, Layer1Clear);
    Hu3DLayerHookSet(2, Layer1Clear);
    Hu3DLayerHookSet(4, Layer2Clear);
    Hu3DLayerHookSet(5, Layer2Clear);
    Hu3DLayerHookSet(6, Layer2Clear);
    MdModelUpdateAmb(model);
}

static void FontBGFilter(HU3DMODEL *modelP, Mtx *mtx)
{
    MDDEBUGFONT_WORK *debugFont = sysP->debugFont;
    GXColor color = { 0, 0, 0, 128 };
    s16 width = 0;
    if(debugFont->printF == TRUE) {
        Mtx44 proj;
        width = debugFont->maxLen*(int)(8.0f*debugFont->size);
        GXSetViewport(0, 0, HU_FB_WIDTH, HU_FB_HEIGHT, 0, 1);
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

static void Layer1Clear(s16 layerNo)
{
    if(Hu3DCameraNo == 0) {
        Hu3DZClear();
    }
}

static void Layer2Clear(s16 layerNo)
{
    if(Hu3DCameraNo == 1) {
        Hu3DZClear();
    }
}

void MdModelAddAmb(MDMODEL_WORK *model, s16 mdlId)
{
    int i;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        if(model->ambMdl[i] == -1) {
            model->ambMdl[i] = mdlId;
            return;
        }
    }
}

void MdModelRemoveAmb(MDMODEL_WORK *model, s16 mdlId)
{
    int i;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        if(model->ambMdl[i] == mdlId) {
            model->ambMdl[i] = -1;
            return;
        }
    }
}

void MdModelUpdateAmb(MDMODEL_WORK *model)
{
    int i;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        if(model->ambMdl[i] != -1) {
            Hu3DModelAmbSet(model->ambMdl[i], model->ambLevel, model->ambLevel, model->ambLevel);
        }
    }
}
