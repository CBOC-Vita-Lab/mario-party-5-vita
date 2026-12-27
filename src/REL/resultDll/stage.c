#include "REL/resultDll.h"

void StageModelCreate(StageModel *model_list)
{
    StageModel *list;
    s16 i;
    s16 model;
    s16 clear_i;
    void *data;
    Vec pos;
    list = model_list;
    for (clear_i = 0; clear_i < 128; clear_i++) {
        StageMdlId[clear_i] = StageMotId[clear_i] = -1;
    }
    for (i = 0; (u32)(list->datanum + 0x10000) != 0xFFFF; list++, i++) {
        if (list->type == 0) {
            data = HuDataSelHeapReadNum(list->datanum, HU_MEMNUM_OVL, HEAP_MODEL);
            model = Hu3DModelCreate(data);
            StageMdlId[i] = model;
            Hu3DModelCameraSet(model, list->camera);
            Hu3D2Dto3D((HuVecF *)&list->pos, 2, (HuVecF *)&pos);
            Hu3DModelAttrSet(model, list->attr);
            Hu3DModelPosSetV(model, &pos);
            Hu3DModelRotSetV(model, &list->rot);
            Hu3DModelScaleSetV(model, &list->scale);
            Hu3DModelLayerSet(model, list->layer);
        } else if (list->type == 1) {
            data = HuDataSelHeapReadNum(list->datanum, HU_MEMNUM_OVL, HEAP_MODEL);
            StageMotId[i] = Hu3DJointMotion(StageMdlId[list->mot_link], data);
        }
    }
    list = model_list;
    for (i = 0; (u32)(list->datanum + 0x10000) != 0xFFFF; list++, i++) {
        if (list->type == 2) {
            model = Hu3DModelLink(StageMdlId[list->link]);
            StageMdlId[i] = model;
            Hu3DModelCameraSet(model, list->camera);
            Hu3D2Dto3D((HuVecF *)&list->pos, 2, (HuVecF *)&pos);
            Hu3DModelAttrSet(model, list->attr);
            Hu3DModelPosSetV(model, &pos);
            Hu3DModelRotSetV(model, &list->rot);
            Hu3DModelScaleSetV(model, &list->scale);
            Hu3DModelLayerSet(model, list->layer);
        }
    }
}

void StageSpriteCreate(StageSprite *sprite_list)
{
    StageSprite *list;
    s16 sprite;
    s16 clear_i;
    s16 i;
    list = sprite_list;
    for (clear_i = 0; clear_i < 128; clear_i++) {
        StageSprId[clear_i] = -1;
    }
    for (i = 0; list->datanum; i++, list++) {
        sprite = espEntry(list->datanum, 100, 0);
        StageSprId[i] = sprite;
        espPosSet(sprite, list->x, list->y);
        espColorSet(sprite, list->color.r, list->color.g, list->color.b);
        espTPLvlSet(sprite, list->color.a / 255.0f);
        espPriSet(sprite, list->prio);
        espAttrSet(sprite, list->attr);
        espDrawNoSet(sprite, 64);
        HuSprExecLayerCameraSet(64, 2, 1);
    }
}

void StageSpriteKill(void)
{
    s16 i;
    for (i = 0; i < 128; i++) {
        if (StageSprId[i] != -1) {
            espKill(StageSprId[i]);
        }
    }
}
