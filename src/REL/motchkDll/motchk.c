#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/wipe.h"
#include "humath.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);
static void MotChkMain(void);
static void MotChkModelInit(s16 charNo, s16 motNo, s16 lodNo);
static void MotChkTimingHook(s16 modelId, s16 motId, int lagF);
static void MotChkMotionSet(s16 charNo, s16 motNo, s16 lodNo);
static void MotChkMotionKill(s16 charNo);
static void DebugCamUpdate(OMOBJ *obj);

// Unreferenced initialized datum at the very start of .data (original value 0x64).
static s32 lbl_1_data_0 = 100;

static char *motNameTbl[0xDC] = {
    "c000m1_300",
    "c000m1_301",
    "c000m1_302",
    "c000m1_303",
    "c000m1_304",
    "c000m1_305",
    "c000m1_306",
    "c000m1_307",
    "c000m1_308",
    "c000m1_309",
    "c000m1_310",
    "c000m1_311",
    "c000m1_312",
    "c000m1_313",
    "c000m1_314",
    "c000m1_315",
    "c000m1_316",
    "c000m1_317",
    "c000m1_318",
    "c000m1_319",
    "c000m1_320",
    "c000m1_321",
    "c000m1_322",
    "c000m1_323",
    "c000m1_324",
    "c000m1_325",
    "c000m1_326",
    "c000m1_327",
    "c000m1_328",
    "c000m1_329",
    "c000m1_332",
    "c000m1_333",
    "c000m1_336",
    "c000m1_338",
    "c000m1_339",
    "c000m1_340",
    "c000m1_341",
    "c000m1_343",
    "c000m1_344",
    "c000m1_345",
    "c000m1_346",
    "c000m1_347",
    "c000m1_348",
    "c000m1_349",
    "c000m1_350",
    "c000m1_351",
    "c000m1_352",
    "c000m1_353",
    "c000m1_354",
    "c000m1_355",
    "c000m1_356",
    "c000m1_357",
    "c000m1_358",
    "c000m1_359",
    "c000m1_360",
    "c000m1_361",
    "c000m1_362",
    "c000m1_363",
    "c000m1_364",
    "c000m1_365",
    "c000m1_366",
    "c000m1_367",
    "c000m1_368",
    "c000m1_369",
    "c000m1_370",
    "c000m1_371",
    "c000m1_372",
    "c000m1_373",
    "c000m1_374",
    "c000m1_375",
    "c000m1_376",
    "c000m1_377",
    "c000m1_378",
    "c000m1_379",
    "c000m1_380",
    "c000m1_381",
    "c000m1_382",
    "c000m1_383",
    "c000m1_384",
    "c000m1_385",
    "c000m1_386",
    "c000m1_387",
    "c000m1_388",
    "c000m1_389",
    "c000m1_390",
    "c000m1_391",
    "c000m1_392",
    "c000m1_393",
    "c000m1_394",
    "c000m1_395",
    "c000m1_396",
    "c000m1_397",
    "c000m1_398",
    "c000m1_399",
    "c000m1_400",
    "c000m1_401",
    "c000m1_402",
    "c000m1_403",
    "c000m1_404",
    "c000m1_405",
    "c000m1_406",
    "c000m1_407",
    "c000m1_408",
    "c000m1_409",
    "c000m1_410",
    "c000m1_411",
    "c000m1_412",
    "c000m1_413",
    "c000m1_414",
    "c000m1_415",
    "c000m1_416",
    "c000m1_417",
    "c000m1_418",
    "c000m1_419",
    "c000m1_420",
    "c000m1_421",
    "c000m1_422",
    "c000m1_423",
    "c000m1_424",
    "c000m1_425",
    "c000m1_426",
    "c000m1_427",
    "c000m1_428",
    "c000m1_429",
    "c000m1_430",
    "c000m1_431",
    "c000m1_432",
    "c000m1_433",
    "c000m1_434",
    "c000m1_435",
    "c000m1_436",
    "c000m1_437",
    "c000m1_438",
    "c000m1_439",
    "c000m1_440",
    "c000m1_441",
    "c000m1_442",
    "c000m1_443",
    "c000m1_444",
    "c000m1_445",
    "c000m1_446",
    "c000m1_447",
    "c000m1_448",
    "c000m1_449",
    "c000m1_450",
    "c000m1_451",
    "c000m1_452",
    "c000m1_453",
    "c000m1_454",
    "c000m1_455",
    "c000m1_456",
    "c000m1_457",
    "c000m1_458",
    "c000m1_459",
    "c000m1_460",
    "c000m1_461",
    "c000m1_462",
    "c000m1_463",
    "c000m1_464",
    "c000m1_465",
    "c000m1_466",
    "c000m1_467",
    "c000m1_468",
    "c000m1_469",
    "c000m1_470",
    "c000m1_471",
    "c000m1_472",
    "c000m1_473",
    "c000m1_474",
    "c000m1_475",
    "c000m1_476",
    "c000m1_477",
    "c000m1_478",
    "c000m1_479",
    "c000m1_480",
    "c000m1_481",
    "c000m1_482",
    "c000m1_483",
    "c000m1_484",
    "c000m1_485",
    "c000m1_486",
    "c000m1_487",
    "c000m1_488",
    "c000m1_489",
    "c000m1_490",
    "c000m1_491",
    "c000m1_493",
    "c000m1_494",
    "c000m1_495",
    "c000m1_496",
    "c000m1_497",
    "c000m1_498",
    "c000m1_499",
    "c000m1_500",
    "c000m1_501",
    "c000m1_502",
    "c000m1_503",
    "c000m1_504",
    "c000m1_505",
    "c000m1_506",
    "c000m1_507",
    "c000m1_508",
    "c000m1_509",
    "c000m1_510",
    "c000m1_511",
    "c000m1_512",
    "c000m1_513",
    "c000m1_514",
    "c000m1_515",
    "c000m1_516",
    "c000m1_517",
    "c000m1_518",
    "c000m1_519",
    "c000m1_520",
    "c000m1_521",
    "c000m1_522",
    "c000m1_523",
    "c000m1_524",
    "c000m1_526",
    "c000m1_eye",
};

static s32 lodNo;
static s32 motNo;
static s32 charNo;
static s32 motchkMotIdOld[4];
static s32 motchkMotId[4];
static s32 motchkMdlId[4];
static HUPROCESS *objman;
s32 lbl_1_bss_40;
s32 motchkLoopMode;
u8 lbl_1_bss_48[0x2DC];
// ORIGINAL BUG: never initialized; DebugCamUpdate calls HuPrcKill() on this zeroed block (address is never NULL).
static u8 dummyProc[0x20];
OMOBJ *outViewObj;
OMOBJ *debugCamUpdateObj;

s32 _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    HU3DLIGHTID light;

    OSReport("******* Motion Check ObjectSetup *********\n");
    objman = omInitObjMan(0x32, 0x2000);
    CRot.x = -20.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 100.0f;
    Center.z = 0.0f;
    CZoom = 400.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    outViewObj = omAddObjEx(objman, 0x7FDA, 0, 0, -1, omOutView);
    debugCamUpdateObj = omAddObjEx(objman, 0, 0x40, 0, -1, DebugCamUpdate);
    HuPrcChildCreate(MotChkMain, 0x64, 0x3000, 0, objman);
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightInfinitytSet(light);
}

static void MotChkMain(void)
{
    HU3DMODELID modelId;
    s32 flag; // set when HuPadBtnDown == 8, never read (original dead code)
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF camUp;

    WipeCreate(1, 0, 20);
    WipeWait();
    modelId = Hu3DModelCreateData(0xBA0007);
    Hu3DModelPosSet(modelId, 0.0f, 200.0f, 0.0f);
    Hu3DModelShadowMapSet(modelId);
    HuDataDirClose(0xBA0000);
    Hu3DShadowCreate(30.0f, 20.0f, 2000.0f);
    camPos.x = 200.0f;
    camPos.y = 1000.0f;
    camPos.z = 200.0f;
    camUp.y = 1.0f;
    camUp.x = camUp.z = 0.0f;
    camTarget.x = camTarget.y = camTarget.z = 0.0f;
    Hu3DShadowPosSet(&camPos, &camUp, &camTarget);
    Hu3DShadowTPLvlSet(0.6f);
    motNo = 0;
    charNo = GwPlayerConf[0].charNo;
    lodNo = 1;
    flag = 0;
    MotChkModelInit(charNo, motNo, lodNo);
    while (1) {
        if (HuPadBtnRep[0] & 0x100) {
            motNo++;
            if (motNo >= 0xDC) {
                motNo = 0;
            }
            MotChkMotionSet(charNo, motNo, lodNo);
        } else if (HuPadBtnRep[0] & 0x200) {
            motNo--;
            if (motNo < 0) {
                motNo = 0xDB;
            }
            MotChkMotionSet(charNo, motNo, lodNo);
        } else if (HuPadBtnDown[0] & 0x10) {
            lodNo++;
            if (lodNo >= 4) {
                lodNo = 0;
            }
            for (modelId = 0; modelId < 4; modelId++) {
                Hu3DModelAttrSet(motchkMdlId[modelId], 1);
            }
            Hu3DModelAttrReset(motchkMdlId[lodNo], 1);
        } else if (HuPadBtnRep[0] & 0x400) {
            MotChkMotionKill(charNo);
            charNo++;
            if (charNo >= 10) {
                charNo = 0;
            }
            MotChkModelInit(charNo, motNo, lodNo);
        } else if (HuPadBtnRep[0] & 0x800) {
            MotChkMotionKill(charNo);
            charNo--;
            if (charNo < 0) {
                charNo = 9;
            }
            MotChkModelInit(charNo, motNo, lodNo);
        }
        if (HuPadBtnDown[0] == 8) {
            flag = 1;
        }
        fontcolor = 0xF;
        print8(0x10, 0x18, 2.0f, "%03d:%s", motNo, motNameTbl[motNo]);
        print8(0x10, 0x28, 2.0f, "MODEL%d", lodNo);
        if (motchkLoopMode == 1) {
            print8(0x260, 0x1A0, 2.0f, "*");
        } else if (motchkLoopMode == 2) {
            print8(0x260, 0x1A0, 2.0f, "-");
        }
        motchkLoopMode = 0;
        HuPrcVSleep();
    }
}

static s32 dataDirTbl[10] = {
    0x870000, 0x2E0000, 0xB20000, 0xE80000, 0xE10000,
    0x120000, 0xDB0000, 0x280000, 0xC40000, 0x9C0000,
};

static void MotChkModelInit(s16 charNo, s16 motNo, s16 lodNo)
{
    s16 i;

    motchkMdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(dataDirTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(dataDirTbl[charNo] | 1, HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(dataDirTbl[charNo] | 2, HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(dataDirTbl[charNo] | 3, HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotId[0] = Hu3DJointMotion(motchkMdlId[0], HuDataSelHeapReadNum((u16)((s16)motNo + 0x870004) | dataDirTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotId[1] = Hu3DJointMotion(motchkMdlId[1], HuDataSelHeapReadNum((u16)((s16)motNo + 0x870004) | dataDirTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotId[2] = Hu3DJointMotion(motchkMdlId[2], HuDataSelHeapReadNum((u16)((s16)motNo + 0x870004) | dataDirTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotId[3] = Hu3DJointMotion(motchkMdlId[3], HuDataSelHeapReadNum((u16)((s16)motNo + 0x870004) | dataDirTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotIdOld[0] = Hu3DJointMotion(motchkMdlId[0], HuDataSelHeapReadNum(dataDirTbl[charNo] | 4, HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotIdOld[1] = Hu3DJointMotion(motchkMdlId[1], HuDataSelHeapReadNum(dataDirTbl[charNo] | 4, HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotIdOld[2] = Hu3DJointMotion(motchkMdlId[2], HuDataSelHeapReadNum(dataDirTbl[charNo] | 4, HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotIdOld[3] = Hu3DJointMotion(motchkMdlId[3], HuDataSelHeapReadNum(dataDirTbl[charNo] | 4, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(motchkMdlId[0], motchkMotId[0]);
    Hu3DMotionSet(motchkMdlId[1], motchkMotId[1]);
    Hu3DMotionSet(motchkMdlId[2], motchkMotId[2]);
    Hu3DMotionSet(motchkMdlId[3], motchkMotId[3]);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(motchkMdlId[i], 1);
        Hu3DModelAttrSet(motchkMdlId[i], 0x40000001);
        Hu3DMotionAttrSet(motchkMotId[i], 1);
        Hu3DModelShadowSet(motchkMdlId[i]);
        Hu3DMotionTimingHookSet(motchkMdlId[i], MotChkTimingHook);
    }
    Hu3DModelAttrReset(motchkMdlId[lodNo], 1);
    motchkLoopMode = 0;
}

static void MotChkTimingHook(s16 modelId, s16 motId, int lagF)
{
    s32 mode;

    if (lagF != 0) {
        mode = 1;
    } else {
        mode = 2;
    }
    motchkLoopMode = mode;
}

static void MotChkMotionSet(s16 charNo, s16 motNo, s16 lodNo)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        Hu3DMotionSet(motchkMdlId[i], motchkMotIdOld[i]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DMotionKill(motchkMotId[i]);
    }
    motchkMotId[0] = Hu3DJointMotion(motchkMdlId[0], HuDataSelHeapReadNum((u16)((s16)motNo + 0x870004) | dataDirTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotId[1] = Hu3DJointMotion(motchkMdlId[1], HuDataSelHeapReadNum((u16)((s16)motNo + 0x870004) | dataDirTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotId[2] = Hu3DJointMotion(motchkMdlId[2], HuDataSelHeapReadNum((u16)((s16)motNo + 0x870004) | dataDirTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    motchkMotId[3] = Hu3DJointMotion(motchkMdlId[3], HuDataSelHeapReadNum((u16)((s16)motNo + 0x870004) | dataDirTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(motchkMdlId[0], motchkMotId[0]);
    Hu3DMotionSet(motchkMdlId[1], motchkMotId[1]);
    Hu3DMotionSet(motchkMdlId[2], motchkMotId[2]);
    Hu3DMotionSet(motchkMdlId[3], motchkMotId[3]);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(motchkMdlId[i], 1);
        Hu3DModelAttrSet(motchkMdlId[i], 0x40000001);
        Hu3DMotionAttrSet(motchkMotId[i], 1);
    }
    Hu3DModelAttrReset(motchkMdlId[lodNo], 1);
}

static void MotChkMotionKill(s16 charNo)
{
    s16 i;

    HuDataDirClose(dataDirTbl[charNo]);
    for (i = 0; i < 4; i++) {
        Hu3DModelKill(motchkMdlId[i]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DMotionKill(motchkMotId[i]);
        Hu3DMotionKill(motchkMotIdOld[i]);
    }
}

static void DebugCamUpdate(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF offset;
    HuVecF dir;
    HuVecF yOfs;
    float rotZ;
    s8 stickPos;

    if (HuPadBtnDown[0] & 0x1000) {
        if ((HUPROCESS *)dummyProc != 0) {
            HuPrcKill((HUPROCESS *)dummyProc);
        }
        omOvlReturnEx(1, 1);
        return;
    }
    CRot.x += HuPadStkY[0] / 20;
    CRot.y += HuPadStkX[0] / 20;
    CZoom += HuPadTrigL[0] / 2;
    CZoom -= HuPadTrigR[0] / 2;
    pos.x = Center.x + (CZoom * (HuSin(CRot.y) * HuCos(CRot.x)));
    pos.y = Center.y + (CZoom * -HuSin(CRot.x));
    pos.z = Center.z + (CZoom * (HuCos(CRot.y) * HuCos(CRot.x)));
    offset.x = Center.x - pos.x;
    offset.y = Center.y - pos.y;
    offset.z = Center.z - pos.z;
    dir.x = HuSin(CRot.y) * HuSin(CRot.x);
    dir.y = HuCos(CRot.x);
    dir.z = HuCos(CRot.y) * HuSin(CRot.x);
    rotZ = CRot.z;
    yOfs.x = dir.x * (offset.x * offset.x + (1.0f - offset.x * offset.x) * HuCos(rotZ))
        + dir.y * (offset.x * offset.y * (1.0f - HuCos(rotZ)) - offset.z * HuSin(rotZ))
        + dir.z * (offset.x * offset.z * (1.0f - HuCos(rotZ)) + offset.y * HuSin(rotZ));
    yOfs.y = dir.y * (offset.y * offset.y + (1.0f - offset.y * offset.y) * HuCos(rotZ))
        + dir.x * (offset.x * offset.y * (1.0f - HuCos(rotZ)) + offset.z * HuSin(rotZ))
        + dir.z * (offset.y * offset.z * (1.0f - HuCos(rotZ)) - offset.x * HuSin(rotZ));
    yOfs.z = dir.z * (offset.z * offset.z + (1.0f - offset.z * offset.z) * HuCos(rotZ))
        + (dir.x * (offset.x * offset.z * (1.0 - HuCos(rotZ)) - offset.y * HuSin(rotZ))
            + dir.y * (offset.y * offset.z * (1.0 - HuCos(rotZ)) + offset.x * HuSin(rotZ)));
    PSVECCrossProduct(&dir, &offset, &offset);
    PSVECNormalize(&offset, &offset);
    stickPos = HuPadSubStkX[0] & 0xF8;
    if (stickPos != 0) {
        Center.x += 0.05f * (offset.x * stickPos);
        Center.y += 0.05f * (offset.y * stickPos);
        Center.z += 0.05f * (offset.z * stickPos);
    }
    PSVECNormalize(&yOfs, &offset);
    stickPos = -(HuPadSubStkY[0] & 0xF8);
    if (stickPos != 0) {
        Center.x += 0.05f * (offset.x * stickPos);
        Center.y += 0.05f * (offset.y * stickPos);
        Center.z += 0.05f * (offset.z * stickPos);
    }
}
