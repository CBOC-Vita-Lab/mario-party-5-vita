#include "REL/e3setupdll.h"

static HU3DMODELID DummyMdlId;
HU3DMOTID StageMotId[STAGE_MOT_MAX];
HU3DMODELID StageMdlId[STAGE_MODEL_MAX];

STAGE_MODEL StageMdlTbl[] = {
    { DATANUM(DATA_e3setup, 2), STAGE_MODEL_NONE, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 2, 2 }, HU3D_CAM0 },
    { DATANUM(DATA_e3setup, 6), STAGE_MODEL_NONE, { -356, -240, 0 }, { 0, 5, 0 }, { 2, 2, 2 }, HU3D_CAM1 },
    { DATANUM(DATA_e3setup, 7), 1, { -356, -240, 0 }, { 0, 5, 0 }, { 2, 2, 2 }, HU3D_CAM1 },
    { DATANUM(DATA_e3setup, 4), STAGE_MODEL_NONE, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 1, 1.5f }, HU3D_CAM1 },
    { HU_DATANUM_NONE, STAGE_MODEL_NONE, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, HU3D_CAM1 },
};

void StageModelCreate(STAGE_MODEL *model)
{
    STAGE_MODEL *modelP;
    s16 i;
    for(modelP=model, i=0; modelP->dataNum != HU_DATANUM_NONE; modelP++, i++) {
        if(modelP->motMdl == STAGE_MODEL_NONE) {
            StageMdlId[i] = Hu3DModelCreateData(modelP->dataNum);
            Hu3DModelPosSetV(StageMdlId[i], &modelP->pos);
            Hu3DModelRotSetV(StageMdlId[i], &modelP->rot);
            Hu3DModelScaleSetV(StageMdlId[i], &modelP->scale);
            Hu3DModelCameraSet(StageMdlId[i], modelP->cameraBit);
            Hu3DModelLayerSet(StageMdlId[i], 1);
        } else {
            StageMotId[i] = Hu3DJointMotionData(StageMdlId[modelP->motMdl], modelP->dataNum);
        }
    }
}
