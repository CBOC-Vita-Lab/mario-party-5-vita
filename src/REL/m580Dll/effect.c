#include "REL/m580Dll.h"

#include "game/frand.h"
#include "game/sprite.h"
#include "math.h"
#include "string.h"
#ifdef TARGET_PC
#include "prompts.h"
#endif

// TODO(shared header): include/game/sprite.h (declaration is commented out there)
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

// TODO(shared header): include/dolphin/gx (GXSetVtxAttrFmtv is not declared)
void GXSetVtxAttrFmtv(GXVtxFmt fmt, const GXVtxAttrFmtList *list);

typedef struct M580EffectHud_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 state;
    /* 0x08 */ float alpha;
    /* 0x0C */ HUSPRGRPID grp;
    /* 0x10 */ float scale;
} M580EffectHud;

typedef struct M580EffectWork_s {
    /* 0x00 */ ANIMDATA *shadowAnim;
    /* 0x04 */ float camScale;
    /* 0x08 */ M580EffectHud hud;
} M580EffectWork; // size 0x1C

typedef struct M580ShadowHook_s {
    M580ShadowEntry *entry[7];
} M580ShadowHook;

void fn_1_D86C(OMOBJ *obj);
void fn_1_D8C0(OMOBJ *obj);
void fn_1_D8F8(OMOBJ *obj);
void fn_1_DA00(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_DC10(OMOBJ *obj);
void fn_1_DD18(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_DF28(OMOBJ *obj);
void fn_1_DFD8(OMOBJ *obj);
void fn_1_E114(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_E36C(M580ShadowEntry *entry, Mtx *mtx);
void fn_1_E8D0(OMOBJ *obj);
void fn_1_E9B8(OMOBJ *obj);

static s32 lbl_1_data_7A0[16] = {
    0x860025, 0x860026, 0x860027, 0x860028, 0x860029, 0x86002A, 0x86002B, 0x86002C,
    0x86002D, 0x86002E, 0x86002F, 0x860030, 0x860031, 0x860032, 0x860025, 0x860025,
};

OMOBJ *lbl_1_bss_248;

void fn_1_D7E0(HUPROCESS *process)
{
    OMOBJ *obj;
    M580EffectWork *work;

    obj = omAddObjEx(process, 0x14, 3, 0, -1, fn_1_D86C);
    lbl_1_bss_248 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580EffectWork), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M580EffectWork));
}

void fn_1_D868(void)
{
}

void fn_1_D86C(OMOBJ *obj)
{
    fn_1_DF28(obj);
    fn_1_E8D0(obj);
    fn_1_D8F8(obj);
    fn_1_DC10(obj);
    obj->objFunc = fn_1_D8C0;
}

void fn_1_D8C0(OMOBJ *obj)
{
    fn_1_DFD8(obj);
    fn_1_E9B8(obj);
}

void fn_1_D8F8(OMOBJ *obj)
{
    HU3DMODELID mdlId;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    ANIMDATA *anim;
    s32 i;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x860022, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 0x100);
    obj->mdlId[0] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_DA00);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_DA00(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;
    s32 alpha;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->vel.x = 2.0 * (0.000030517578125 * (float)((s32)(frand() & 0xFFFF) - 0x8000));
                data->vel.y = 5.0 + 2.0 * (0.0000152587890625 * (float)(s32)(frand() & 0xFFFF));
                data->vel.z = 2.0 * (0.000030517578125 * (float)((s32)(frand() & 0xFFFF) - 0x8000));
                data->color.r = 0xFF;
                data->color.g = 0xFF;
                data->color.b = 0xFF;
                data->color.a = 0x80;
                data->scale = 30.0f;
            case 1:
                PSVECAdd(&data->vel, &data->pos, &data->pos);
                alpha = data->color.a - 8;
                if (alpha < 0) {
                    alpha = 0;
                    data->scale = 0.0f;
                    data->time = -1;
                }
                data->color.a = alpha;
                break;
        }
    }
}

void fn_1_DC10(OMOBJ *obj)
{
    HU3DMODELID mdlId;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    ANIMDATA *anim;
    s32 i;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x860021, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 0x100);
    obj->mdlId[1] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_DD18);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_DD18(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;
    s32 alpha;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->vel.x = 2.0 * (0.000030517578125 * (float)((s32)(frand() & 0xFFFF) - 0x8000));
                data->vel.y = 5.0 + 2.0 * (0.0000152587890625 * (float)(s32)(frand() & 0xFFFF));
                data->vel.z = 2.0 * (0.000030517578125 * (float)((s32)(frand() & 0xFFFF) - 0x8000));
                data->color.r = 0xE0;
                data->color.g = 0xE0;
                data->color.b = 0x80;
                data->color.a = 0x80;
                data->scale = 150.0f;
            case 1:
                PSVECAdd(&data->vel, &data->pos, &data->pos);
                alpha = data->color.a - 4;
                if (alpha < 0) {
                    alpha = 0;
                    data->scale = 0.0f;
                    data->time = -1;
                }
                data->color.a = alpha;
                break;
        }
    }
}

void fn_1_DF28(OMOBJ *obj)
{
    M580EffectWork *work = obj->data;
    HU3DMODELID mdlId;
    HU3DMODEL *model;
    void *hook;

    work->shadowAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x860023, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DHookFuncCreate(fn_1_E114);
    obj->mdlId[2] = mdlId;
    Hu3DModelLayerSet(mdlId, 1);
    model = &Hu3DData[mdlId];
    hook = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580ShadowHook), HU_MEMNUM_OVL);
    model->hookData = hook;
    memset(hook, 0, sizeof(M580ShadowHook));
}

void fn_1_DFD8(OMOBJ *obj)
{
    M580EffectWork *work = obj->data;
    HU3DMODELID mdlId = obj->mdlId[2];
    HU3DMODEL *model = &Hu3DData[mdlId];
    M580ShadowHook *hook = model->hookData;
    M580ShadowEntry *entry;
    float ang;
    float scale;
    s32 frame;
    s32 i;

    scale = fn_1_1970();
    work->camScale = scale;
    for (i = 0; i < 7; i++) {
        entry = hook->entry[i];
        if (entry != NULL) {
            ang = fmod((float)(11.25 + *entry->rotY), 360.0);
            if (ang < 0.0f) {
                ang = ang + 360.0;
            }
            frame = ang / 22.5;
            if (frame < 0) {
                frame = 0;
            }
            if (frame >= 15) {
                frame = 15;
            }
            entry->frame = frame;
        }
    }
}

void fn_1_E114(HU3DMODEL *modelP, Mtx *mtx)
{
    static const float indMtx[2][3] = { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } };
    static const GXVtxDescList vtxDesc[5] = {
        { GX_VA_POS, GX_DIRECT },
        { GX_VA_CLR0, GX_DIRECT },
        { GX_VA_TEX0, GX_DIRECT },
        { GX_VA_TEX1, GX_DIRECT },
        { GX_VA_NULL, GX_NONE },
    };
    static const GXVtxAttrFmtList vtxAttr[5] = {
        { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
        { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
        { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
        { GX_VA_TEX1, GX_TEX_ST, GX_F32, 0 },
        { GX_VA_NULL, (GXCompCnt)0, (GXCompType)0, 0 },
    };
    OMOBJ *obj;
    M580EffectWork *work;
    M580ShadowHook *hook;
    s32 i;

    obj = lbl_1_bss_248;
    work = obj->data;
    hook = modelP->hookData;

    HuSprTexLoad(work->shadowAnim, 0, 1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumIndStages(1);
    GXSetIndTexMtx(GX_ITM_0, (float(*)[3])indMtx, 0);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_ALPHA0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, 0x1E, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, vtxAttr);
    for (i = 0; i < 7; i++) {
        fn_1_E36C(hook->entry[i], mtx);
    }
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumIndStages(0);
}

void fn_1_E36C(M580ShadowEntry *entry, Mtx *mtx)
{
    Vec pos;
    Mtx m;
    float u0;
    float u1;
    s32 alphaTop;
    s32 alphaBot;
    M580EffectWork *work;
    float scale;

    if (entry != NULL && entry->frame != -1 && entry->enabled != 0) {
        pos.x = entry->pos->x + entry->offset->x;
        pos.y = -entry->pos->y + entry->offset->y;
        pos.z = entry->pos->z + entry->offset->z;
        PSMTXScale(m, 205.0f, 205.0f, 80.0f);
        PSMTXTransApply(m, m, pos.x, pos.y, pos.z);
        PSMTXConcat(*mtx, m, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        HuSprTexLoad(entry->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        u0 = entry->frame * 0.0625;
        u1 = (entry->frame + 1) * 0.0625;
        PSMTXScale(m, 0.5f, 0.5f, 1.0f);
        PSMTXTransApply(m, m, 0.0025f * pos.x, 0.0025f * pos.z, 0.0f);
        GXLoadTexMtxImm(m, GX_TEXMTX0 + 0x0, GX_MTX2x4);
        work = lbl_1_bss_248->data;
        scale = work->camScale;
        alphaTop = 96.0f * scale;
        alphaBot = 24.0f * scale;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-0.5f, 0.0f, 0.0f);
        GXColor4u8(0, 0, 0, alphaTop);
        GXTexCoord2f32(u0, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(0.5f, 0.0f, 0.0f);
        GXColor4u8(0, 0, 0, alphaTop);
        GXTexCoord2f32(u1, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(0.5f, -1.0f, 1.0f);
        GXColor4u8(0, 0, 0, alphaBot);
        GXTexCoord2f32(u1, 1.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-0.5f, -1.0f, 1.0f);
        GXColor4u8(0, 0, 0, alphaBot);
        GXTexCoord2f32(u0, 1.0f);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

void fn_1_E8D0(OMOBJ *obj)
{
    M580EffectWork *work = obj->data;
    M580EffectHud *hud;
    ANIMDATA *anim;
    HUSPRGRPID grp;
    s16 member;

    hud = &work->hud;
    hud->active = 0;
    hud->state = 0;
    hud->alpha = 0.0f;
    hud->scale = 0.0f;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x860024, HU_MEMNUM_OVL, HEAP_MODEL));
#ifdef TARGET_PC
    mp5_prompts_patch_ab_discs(anim);    // Vita symbols on the A / B discs
#endif
    grp = HuSprGrpCreate(1);
    hud->grp = grp;
    HuSprGrpPosSet(grp, 288.0f, 350.0f);
    member = 0;
    HuSprGrpMemberSet(grp, member, HuSprCreate(anim, 10, 0));
    HuSprAttrSet(grp, member, 4);
}

void fn_1_E9B8(OMOBJ *obj)
{
    M580EffectWork *work = obj->data;
    M580EffectHud *hud;
    HUSPRGRPID grp;
    s16 member;

    hud = &work->hud;
    grp = hud->grp;
    member = 0;
    if (hud->active != 0) {
        if ((hud->alpha = hud->alpha + 0.2) > 1.0) {
            hud->alpha = 1.0f;
        }
        HuSprTPLvlSet(grp, member, hud->alpha);
        HuSprAttrReset(grp, member, 4);
    } else {
        if ((hud->alpha = hud->alpha - 0.2) <= 0.0) {
            hud->alpha = 0.0f;
            HuSprAttrSet(grp, member, 4);
        } else {
            HuSprTPLvlSet(grp, member, hud->alpha);
        }
    }
    switch (hud->state) {
        case 0:
            if (hud->active != 0) {
                hud->state++;
        case 1:
                if (!((hud->scale = hud->scale + 0.3) < 1.5)) {
                    hud->state++;
                }
            }
            break;
        case 2:
            if (!((hud->scale = hud->scale - 0.1) > 1.0)) {
                hud->state++;
                hud->scale = 1.0f;
            }
            break;
        case 3:
            if (hud->active == 0) {
                hud->state = 0;
            }
            break;
    }
    HuSprScaleSet(grp, member, hud->scale, hud->scale);
}

void fn_1_EBCC(Vec *pos)
{
    OMOBJ *obj = lbl_1_bss_248;
    HU3DMODELID mdlId = obj->mdlId[0];
    HU3DMODEL *model = &Hu3DData[mdlId];
    HU3DPARTICLE *particle = model->hookData;
    HU3DPARTICLEDATA *data = particle->data;
    s32 i;

    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            return;
        }
    }
}

void fn_1_EC74(Vec *pos, Vec *vel)
{
    OMOBJ *obj = lbl_1_bss_248;
    HU3DMODELID mdlId = obj->mdlId[1];
    HU3DMODEL *model = &Hu3DData[mdlId];
    HU3DPARTICLE *particle = model->hookData;
    HU3DPARTICLEDATA *data = particle->data;
    s32 i;

    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            data->accel = *vel;
            return;
        }
    }
}

void fn_1_ED34(M580ShadowEntry *entry)
{
    OMOBJ *obj = lbl_1_bss_248;
    HU3DMODELID mdlId = obj->mdlId[2];
    HU3DMODEL *model = &Hu3DData[mdlId];
    M580ShadowEntry **slot = model->hookData;
    s32 i;

    for (i = 0; i < 7; i++, slot++) {
        if (*slot == NULL) {
            *slot = entry;
            entry->anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_7A0[entry->type], HU_MEMNUM_OVL, HEAP_MODEL));
            entry->frame = -1;
            return;
        }
    }
}

void fn_1_EDF8(s32 active)
{
    OMOBJ *obj = lbl_1_bss_248;
    M580EffectWork *work = obj->data;
    M580EffectHud *hud = &work->hud;

    hud->active = active;
}
