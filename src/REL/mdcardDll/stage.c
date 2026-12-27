#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "REL/mdcardDll.h"
#include "datanum/mdcard.h"

static unsigned int SpriteAnimFile[MDSPR_ANIM_MAX] = {
    MDCARD_ANM_spr_anim0,
    MDCARD_ANM_spr_anim1,
    MDCARD_ANM_spr_anim2,
    MDCARD_ANM_spr_anim3,
    MDCARD_ANM_spr_anim4,
    MDCARD_ANM_spr_anim5
};

static MDSPR_INFO SpriteInfo[MDSPR_MAX] = {
    { 1, 2, { 0, 0 }, { 1, 8 }, 0.6f },
    { 0, 1, { 0, -28 }, { 72, 1 }, 1.0f },
    { 0, 1, { 0, 32 }, { 72, 1 }, 1.0f },
    { 2, 4, { 0, 0 }, { 1, 1 }, 1.0f },
    { 2, 4, { 0, 0 }, { 1, 1 }, 1.0f },
    { 3, 3, { 0, 0 }, { 1, 1 }, 1.0f },
    { 3, 3, { 0, 0 }, { 1, 1 }, 1.0f },
    { 5, 5, { 0, 0 }, { 1, 1 }, 1.0f },
    { 5, 5, { 0, 0 }, { 1, 1 }, 1.0f },
    { 5, 5, { 0, 0 }, { 1, 1 }, 1.0f },
    { 5, 5, { 0, 0 }, { 1, 1 }, 1.0f },
    { 2, 6, { 64, 0 }, { 1, 1 }, 1.0f },
    { 2, 6, { -64, 0 }, { 1, 1 }, 1.0f },
};

static MDSPR_GRP_INFO SpriteGrpInfo[MDSPR_GRP_MAX] = {
    { 0, 2, 288, 408 },
    { 3, 6, 288, 240 },
    { 7, 10, 288, 240 },
    { 11, 12, 288, 240 },
};

static unsigned int PinFileTbl[MDMODEL_PIN_NUM] = {
    MDCARD_HSF_pin0_mario,
    MDCARD_HSF_pin1_mario,
    MDCARD_HSF_pin2_mario,
    MDCARD_HSF_pin0_luigi,
    MDCARD_HSF_pin1_luigi,
    MDCARD_HSF_pin2_luigi,
    MDCARD_HSF_pin0_peach,
    MDCARD_HSF_pin1_peach,
    MDCARD_HSF_pin2_peach,
    MDCARD_HSF_pin0_yoshi,
    MDCARD_HSF_pin1_yoshi,
    MDCARD_HSF_pin2_yoshi,
    MDCARD_HSF_pin0_wario,
    MDCARD_HSF_pin1_wario,
    MDCARD_HSF_pin2_wario,
    MDCARD_HSF_pin0_daisy,
    MDCARD_HSF_pin1_daisy,
    MDCARD_HSF_pin2_daisy,
    MDCARD_HSF_pin0_waluigi,
    MDCARD_HSF_pin1_waluigi,
    MDCARD_HSF_pin2_waluigi
};

static unsigned int ManFileTbl[2] = {
    MDCARD_HSF_man,
    MDCARD_HSF_com
};

static unsigned int CardFileTbl[MDMODEL_CARD_NUM] = {
    MDCARD_HSF_card_root,
    MDCARD_HSF_card_item,
    MDCARD_HSF_card_event,
    MDCARD_HSF_card_koopa,
    MDCARD_HSF_card_star
};

static unsigned int StarMotFileTbl[2] = {
    MDCARD_MOT_star_mot0,
    MDCARD_MOT_star_mot1
};

static s16 ToueiAnmNoTbl[MDMODEL_ANIM_MAX] = { 4 };
static s16 ToueiMdlNoTbl[MDMODEL_ANIM_MAX] = { MDMODEL_FINGER };
static char *ToueiTexNameTbl[MDMODEL_ANIM_MAX] = { "dummy" };

static void FontBGFilter(HU3DMODEL *modelP, Mtx *mtx);
static void Layer1Hook(s16 layerNo);
static void MdModelUpdateAmb(MDMODEL_WORK *model);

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
    HuSprBankSet(grpId, 2, 3);
    HuSprBankSet(grpId, 3, 2);
    HuSprAttrSet(grpId, 2, HUSPR_ATTR_ADDCOL);
    HuSprAttrSet(grpId, 3, HUSPR_ATTR_ADDCOL);
    grpId = sprite->grpId[2];
    HuSprBankSet(grpId, 0, 0);
    HuSprBankSet(grpId, 1, 1);
    HuSprBankSet(grpId, 2, 2);
    HuSprBankSet(grpId, 3, 3);
    grpId = sprite->grpId[3];
    HuSprBankSet(grpId, 0, 3);
    HuSprBankSet(grpId, 1, 2);
    MdSpriteDispSet(sprite, 0, FALSE);
    MdSpriteDispSet(sprite, 1, FALSE);
    MdSpriteDispSet(sprite, 2, FALSE);
    MdSpriteDispSet(sprite, 3, FALSE);
    sprite->unk3C = 0.6f;
    HuSprExecLayerCameraSet(0x40, sysP->camera->camera[MDCAMERA_BG].bit, 1);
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

// NOTE: MdSpriteCreate is 99.1% only because HuSprExecLayerCameraSet's camera parameter is s16 in include/game/sprite.h;
// the original passes the u16 camera bit without extsh (TODO(shared header): include/game/sprite.h, probably u16)

void MdModelCreate(MDMODEL_WORK *model, MDCAMERA_WORK *camera)
{
    int i;
    model->ambLvl = 1;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        model->ambMdlId[i] = -1;
    }
    model->mdlId[MDMODEL_STAR] = Hu3DModelCreateData(MDCARD_HSF_star);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_STAR], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMODEL_STAR], 2);
    Hu3DModelCameraSet(model->mdlId[MDMODEL_STAR], camera->camera[MDCAMERA_MAIN].bit);
    Hu3DModelPosSet(model->mdlId[MDMODEL_STAR], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMODEL_STAR], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMODEL_STAR], 1, 1, 1);
    Hu3DModelAttrSet(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDMODEL_STAR], 1);
    model->mdlId[MDMODEL_STAGE] = Hu3DModelCreateData(MDCARD_HSF_stage);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_STAGE], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMODEL_STAGE], 0);
    Hu3DModelCameraSet(model->mdlId[MDMODEL_STAGE], camera->camera[MDCAMERA_BG].bit);
    Hu3DModelPosSet(model->mdlId[MDMODEL_STAGE], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMODEL_STAGE], 0, 0, 0);
#ifdef TARGET_PC
    /* WS3: the backdrop mesh ends in an octagon; widened to the 16:9 view so no black corners show */
    Hu3DModelScaleSet(model->mdlId[MDMODEL_STAGE], PortWsGetMode() ? PORT_WS_SCALE : 1.0f, 1, 1);
#else
    Hu3DModelScaleSet(model->mdlId[MDMODEL_STAGE], 1, 1, 1);
#endif
    Hu3DModelShadowMapObjSet(model->mdlId[MDMODEL_STAGE], "stage-cloth");
    model->mdlId[MDMODEL_BOX] = Hu3DModelCreateData(MDCARD_HSF_box);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_BOX], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMODEL_BOX], 0);
    Hu3DModelCameraSet(model->mdlId[MDMODEL_BOX], camera->camera[MDCAMERA_BG].bit);
    Hu3DModelPosSet(model->mdlId[MDMODEL_BOX], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMODEL_BOX], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMODEL_BOX], 1, 1, 1);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_BOX], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(model->mdlId[MDMODEL_BOX], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDMODEL_BOX], 1);
    Hu3DModelShadowSet(model->mdlId[MDMODEL_BOX]);
    for(i=0; i<MDMODEL_PIN_NUM; i++) {
        model->mdlId[MDMODEL_PIN_START+i] = Hu3DModelCreateData(PinFileTbl[i]);
        Hu3DModelAttrReset(model->mdlId[MDMODEL_PIN_START+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMODEL_PIN_START+i], 0);
        Hu3DModelCameraSet(model->mdlId[MDMODEL_PIN_START+i], camera->camera[MDCAMERA_BG].bit);
        Hu3DModelPosSet(model->mdlId[MDMODEL_PIN_START+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDMODEL_PIN_START+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMODEL_PIN_START+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_PIN_START+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_PIN_START+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMODEL_PIN_START+i], 1);
        Hu3DModelShadowSet(model->mdlId[MDMODEL_PIN_START+i]);
    }
    for(i=0; i<MDMODEL_MAN_NUM; i++) {
        if(i == 0) {
            model->mdlId[MDMODEL_MAN_START+i] = Hu3DModelCreateData(ManFileTbl[0]);
        } else {
            model->mdlId[MDMODEL_MAN_START+i] = Hu3DModelLink(model->mdlId[MDMODEL_MAN_START]);
        }
        Hu3DModelAttrReset(model->mdlId[MDMODEL_MAN_START+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMODEL_MAN_START+i], 2);
        Hu3DModelCameraSet(model->mdlId[MDMODEL_MAN_START+i], camera->camera[MDCAMERA_MAIN].bit);
        Hu3DModelPosSet(model->mdlId[MDMODEL_MAN_START+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDMODEL_MAN_START+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMODEL_MAN_START+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_MAN_START+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDMODEL_MAN_START+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMODEL_MAN_START+i], 1);
        if(i == 0) {
            model->mdlId[MDMODEL_COM_START+i] = Hu3DModelCreateData(ManFileTbl[1]);
        } else {
            model->mdlId[MDMODEL_COM_START+i] = Hu3DModelLink(model->mdlId[MDMODEL_COM_START]);
        }
        Hu3DModelAttrReset(model->mdlId[MDMODEL_COM_START+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMODEL_COM_START+i], 2);
        Hu3DModelCameraSet(model->mdlId[MDMODEL_COM_START+i], camera->camera[MDCAMERA_MAIN].bit);
        Hu3DModelPosSet(model->mdlId[MDMODEL_COM_START+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDMODEL_COM_START+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMODEL_COM_START+i], 1, 1, 1);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_COM_START+i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(model->mdlId[MDMODEL_COM_START+i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(model->mdlId[MDMODEL_COM_START+i], 1);
    }
    model->mdlId[MDMODEL_FINGER] = Hu3DModelCreateData(MDCARD_HSF_finger);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_FINGER], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model->mdlId[MDMODEL_FINGER], 2);
    Hu3DModelCameraSet(model->mdlId[MDMODEL_FINGER], camera->camera[MDCAMERA_BG].bit);
    Hu3DModelPosSet(model->mdlId[MDMODEL_FINGER], 0, 0, 0);
    Hu3DModelRotSet(model->mdlId[MDMODEL_FINGER], 0, 0, 0);
    Hu3DModelScaleSet(model->mdlId[MDMODEL_FINGER], 1, 1, 1);
    Hu3DModelAttrSet(model->mdlId[MDMODEL_FINGER], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_FINGER], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDMODEL_FINGER], 1);
    for(i=0; i<MDMODEL_CARD_NUM; i++) {
        model->mdlId[MDMODEL_CARD_START+i] = Hu3DModelCreateData(CardFileTbl[i]);
        Hu3DModelAttrReset(model->mdlId[MDMODEL_CARD_START+i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(model->mdlId[MDMODEL_CARD_START+i], 2);
        Hu3DModelCameraSet(model->mdlId[MDMODEL_CARD_START+i], camera->camera[MDCAMERA_MAIN].bit);
        Hu3DModelPosSet(model->mdlId[MDMODEL_CARD_START+i], 0, 0, 0);
        Hu3DModelRotSet(model->mdlId[MDMODEL_CARD_START+i], 0, 0, 0);
        Hu3DModelScaleSet(model->mdlId[MDMODEL_CARD_START+i], 1, 1, 1);
    }
    model->mdlId[MDMODEL_FONTBGFILTER] = Hu3DHookFuncCreate(FontBGFilter);
    Hu3DModelLayerSet(model->mdlId[MDMODEL_FONTBGFILTER], 6);
    Hu3DModelCameraSet(model->mdlId[MDMODEL_FONTBGFILTER], camera->camera[MDCAMERA_BG].bit);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_FONTBGFILTER], HU3D_ATTR_DISPOFF);
    for(i=0; i<2; i++) {
        model->motId[MDMODEL_MOT_STAR_0+i] = Hu3DJointMotionData(model->mdlId[MDMODEL_STAR], StarMotFileTbl[i]);
    }
    Hu3DMotionSet(model->mdlId[MDMODEL_STAR], model->motId[MDMODEL_MOT_STAR_0]);
    for(i=0; i<MDMODEL_PIN_NUM; i++) {
        model->motId[MDMODEL_MOT_PIN_A_START+i] = Hu3DJointMotionData(model->mdlId[MDMODEL_PIN_START+i], MDCARD_MOT_pin_mot_a);
        model->motId[MDMODEL_MOT_PIN_B_START+i] = Hu3DJointMotionData(model->mdlId[MDMODEL_PIN_START+i], MDCARD_MOT_pin_mot_b);
        Hu3DMotionSet(model->mdlId[MDMODEL_PIN_START+i], model->motId[MDMODEL_MOT_PIN_B_START+i]);
    }
    for(i=0; i<MDMODEL_FONTBGFILTER-MDMODEL_STAR+1; i++) {
        HU3DMODEL *modelP = &Hu3DData[model->mdlId[i]];
        model->posP[i] = &modelP->pos;
        model->rotP[i] = &modelP->rot;
        model->scaleP[i] = &modelP->scale;
    }
    Hu3DLayerHookSet(9, Layer1Hook);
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
        GXSetTevColor(GX_COLOR1, color);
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

static void Layer1Hook(s16 layerNo)
{
    Hu3DZClear();
}

void MdModelAddAmb(MDMODEL_WORK *model, HU3DMODELID mdlId)
{
    int i;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        if(model->ambMdlId[i] == -1) {
            model->ambMdlId[i] = mdlId;
            return;
        }
    }
}

void MdModelRemoveAmb(MDMODEL_WORK *model, HU3DMODELID mdlId)
{
    int i;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        if(model->ambMdlId[i] == mdlId) {
            model->ambMdlId[i] = -1;
            return;
        }
    }
}

static void MdModelUpdateAmb(MDMODEL_WORK *model)
{
    int i;
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        if(model->ambMdlId[i] != -1) {
            Hu3DModelAmbSet(model->ambMdlId[i], model->ambLvl, model->ambLvl, model->ambLvl);
        }
    }
}

void MdToueiMdlInit(void)
{
    HU3DANIMID animId;
    int i;
    MDSPRITE_WORK *sprite = sysP->sprite;
    MDMODEL_WORK *model = sysP->model;
    for(i=0; i<MDMODEL_ANIM_MAX; i++) {
        animId = Hu3DAnimCreate(sprite->animP[ToueiAnmNoTbl[i]], model->mdlId[ToueiMdlNoTbl[i]], ToueiTexNameTbl[i]);
        model->animId[i] = animId;
        Hu3DAnimSpeedSet(animId, 1);
        Hu3DAnimAttrSet(animId, HU3D_ANIM_ATTR_ANIMON);
        Hu3DAnimAttrSet(animId, HU3D_ANIM_ATTR_LOOP);
    }
    Hu3DAnmNoSet(model->animId[0], 0);
}
