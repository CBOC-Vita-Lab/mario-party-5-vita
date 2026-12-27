#include "game/hu3d.h"

#include "REL/sd00dll.h"

float SdMachineHookSet(s32 machineType, s16 modelId, s16 *tireMdl, s16 mdl3, s16 mdl4)
{
    float ofs = 0.0f;
    u32 flags;
    s32 layout;
    s32 i;

    if (modelId == -1) {
        return ofs;
    }
    flags = sdMachineTireTbl[machineType].flags;
    layout = flags & 0xF;
    for (i = 0; i < 4; i++) {
        if (tireMdl[i] == -1) {
            continue;
        }
        if (layout == 0) {
            Hu3DModelHookSet(modelId, sdMachineHookTbl[i], tireMdl[i]);
            ofs = sdMachineTireTbl[machineType].hookOfs;
        } else if (layout == 1) {
            if (i < 2) {
                Hu3DModelHookSet(modelId, sdMachineHookTbl[i + 4], tireMdl[i]);
                ofs = sdMachineTireTbl[machineType].hookOfs;
            }
        } else if (i < 1) {
            Hu3DModelHookSet(modelId, sdMachineHookTbl[7], tireMdl[i]);
            ofs = sdMachineTireTbl[machineType].hookOfs + sdMachineTireTbl[machineType].hookOfs2;
        }
    }
    if (mdl3 != -1) {
        Hu3DModelHookSet(modelId, sdMachineHookTbl[6], mdl3);
    }
    if (mdl4 != -1) {
        Hu3DModelHookSet(modelId, sdMachineHookTbl[12], mdl4);
    }
    return ofs;
}
