#include "REL/m554dll.h"

            /* size 0x0C, 2 entries */

typedef struct M554Counter {
    s32 unk0;
    s32 unk4;
} M554Counter;

typedef struct M554Pair {
    f32 unk0;
    f32 unk4;
} M554Pair;

void fn_1_62F0(M554Work *work, M554Obj *objs, s32 *dataNums);
void fn_1_653C(s32 arg0);
void fn_1_6C20(M554Entry *dst, M554Entry *src);
void fn_1_6C44(s16 *dst, s16 *src);
void fn_1_6C68(void);
void fn_1_733C(void);
void fn_1_7490(OMOBJ *obj);
void fn_1_7880(OMOBJ *obj);
void fn_1_53B0(OMOBJ *obj);
void fn_1_6E80(OMOBJ *obj);
void fn_1_EB4(OMOBJ *obj);
void fn_1_2804(void);
void fn_1_31C8(void);
void fn_1_1F00(void *arg0, s32 arg1);
void fn_1_2118(void *arg0, s32 arg1);
void fn_1_22CC(void *arg0, s32 arg1);
void fn_1_240C(void *arg0, s32 arg1);
void fn_1_2654(void *arg0, s32 arg1);
void fn_1_2800(void *arg0, s32 arg1);
void fn_1_2870(void *arg0, s32 arg1);
void fn_1_2C74(void *arg0, s32 arg1);

void ObjectSetup(void);
void fn_1_1C0(s16 arg0, s16 frameNo);
void fn_1_808(s16 mode, s16 frameNo);
void fn_1_84C(s16 arg0, s16 frameNo);
void fn_1_914(s16 mode, s16 frameNo);
void fn_1_958(s16 arg0, s16 frameNo);
void fn_1_990(s16 mode, s16 frameNo);
void fn_1_9D4(s16 mode, s16 frameNo);
void fn_1_9F8(s16 mode, s16 frameNo);
void fn_1_A2C(s16 mode, s16 frameNo);
void fn_1_A30(OMOBJ *obj);
void fn_1_A34(void);
s32 fn_1_A54(void);
void fn_1_A64(void);
void fn_1_12A4(s32 arg0, f32 farg0);
void fn_1_1320(M554Obj *obj);
void fn_1_144C(void);

extern void (*_ctors[])(void);
extern void (*_dtors[])(void);

s32 lbl_1_data_0 = 0x700003;
s32 lbl_1_data_4[0x14] = {
    0x700000, 0x700001, 0x700002, 0x700004, 0x700005,
    0x700006, 0x700007, 0x700008, 0x700009, 0x70000A,
    0x70000B, 0x70000C, 0x70000D, 0x70000E, 0x70000F,
    0x700010, 0x700011, 0x700012, 0x700013, 0x700014,
};
M554Entry lbl_1_data_54[0xD] = {
    { 0x008700AF, 0x008700B0, 0x008C007E, 0x008C002F, 0x008C002B },
    { 0x002E00AF, 0x002E00B0, 0x0033007E, 0x0033002F, 0x0033002B },
    { 0x00B200AF, 0x00B200B0, 0x00B7007E, 0x00B7002F, 0x00B7002B },
    { 0x00E800AF, 0x00E800B0, 0x00ED007E, 0x00ED002F, 0x00ED002B },
    { 0x00E100AF, 0x00E100B0, 0x00E6007E, 0x00E6002F, 0x00E6002B },
    { 0x001200AF, 0x001200B0, 0x0017007E, 0x0017002F, 0x0017002B },
    { 0x00DB00AF, 0x00DB00B0, 0x00E0007E, 0x00E0002F, 0x00E0002B },
    { 0x002800AF, 0x002800B0, 0x002D007E, 0x002D002F, 0x002D002B },
    { 0x00C400AF, 0x00C400B0, 0x00C9007E, 0x00C9002F, 0x00C9002B },
    { 0x009C00AF, 0x009C00B0, 0x00B0007E, 0x00B0002F, 0x00B0002B },
    { 0x009C00AF, 0x009C00B0, 0x00B0007E, 0x00B0002F, 0x00B0002B },
    { 0x009C00AF, 0x009C00B0, 0x00B0007E, 0x00B0002F, 0x00B0002B },
    { 0x009C00AF, 0x009C00B0, 0x00B0007E, 0x00B0002F, 0x00B0002B },
};
MGSEQ_PARAM lbl_1_data_158 = {
    0,
    0,
    fn_1_1C0,
    fn_1_808,
    fn_1_84C,
    fn_1_914,
    fn_1_958,
    fn_1_990,
    fn_1_9D4,
    fn_1_9F8,
    fn_1_A2C,
};
void (*lbl_1_data_180[3])(void) = { (void (*)(void))fn_1_1F00, (void (*)(void))fn_1_2118, (void (*)(void))fn_1_22CC };
void (*lbl_1_data_18C[3])(void) = { (void (*)(void))fn_1_240C, (void (*)(void))fn_1_2654, (void (*)(void))fn_1_2800 };
void *lbl_1_data_198[4] = { fn_1_2870, fn_1_2C74, fn_1_31C8, (void *)0x3F800000 };
M554Counter lbl_1_data_1A8 = { 0, 0 };
M554Pair lbl_1_data_1B0 = { 0.5f, 0.2f };
M554Pair lbl_1_data_1B8 = { 0.0f, 2.0f };
s32 lbl_1_data_1C0 = 0x12;
M554Pair lbl_1_data_1C4[0xD] = {
    { 0.0f, 0.0f },
    { 0.25f, 0.0f },
    { 0.5f, 0.0f },
    { 0.75f, 0.0f },
    { 0.0f, 0.25f },
    { 0.25f, 0.25f },
    { 0.5f, 0.25f },
    { 0.75f, 0.25f },
    { 0.0f, 0.5f },
    { 0.25f, 0.5f },
    { 0.25f, 0.5f },
    { 0.25f, 0.5f },
    { 0.25f, 0.5f },
};
char lbl_1_data_22C[0xC] = { 0x43, 0x49, 0x38, 0x6D, 0x35, 0x35, 0x34, 0, 0, 0, 0, 0 };

// Declared in reverse address order: the compiler lays uninitialised globals out last-declared first.
M554Work lbl_1_bss_B1C;
M554Obj lbl_1_bss_10C[0x5C];
s16 lbl_1_bss_108[2];
OMCAMERAVIEW lbl_1_bss_98[4];
s16 lbl_1_bss_84[10];
M554Ctl6C lbl_1_bss_6C[2];
s32 lbl_1_bss_14_tail; // the original symbol is 0x58 bytes: 7 entries plus 4 bytes that no code touches
M554Ctl14 lbl_1_bss_14[7];
Vec lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

s32 _prolog(void) {
    void (**var_r31)(void);

    var_r31 = _ctors;
    while ((u32) *var_r31 != 0) {
        (*var_r31)();
        var_r31++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    void (**var_r31)(void);

    var_r31 = _dtors;
    while ((u32) *var_r31 != 0) {
        (*var_r31)();
        var_r31++;
    }
}

void ObjectSetup(void) {
    s16 var_r31;

    var_r31 = 0;
    while (var_r31 < 0x5C) {
        lbl_1_bss_10C[var_r31].mdl = -1;
        var_r31++;
    }
    fn_1_62F0(&lbl_1_bss_B1C, lbl_1_bss_10C, lbl_1_data_4);
    lbl_1_bss_B1C.objMan = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_B1C.objMan);
    omAddObjEx(lbl_1_bss_B1C.objMan, 0x7FDA, 0U, 0U, -1, omOutView);
    omAddObjEx(lbl_1_bss_B1C.objMan, 0x7FDA, 0U, 0U, -1, fn_1_6E80);
    omAddObjEx(lbl_1_bss_B1C.objMan, 0x7FDA, 0U, 0U, -1, fn_1_A30);
    MgSeqCreate(&lbl_1_data_158);
}

void fn_1_1C0(s16 arg0, s16 frameNo) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    s16 temp_r3;

    fn_1_653C(2);
    fn_1_6C20(&lbl_1_data_54[lbl_1_bss_B1C.rec[0].chr], &lbl_1_data_54[lbl_1_bss_B1C.rec[1].chr]);
    fn_1_6C44(&lbl_1_bss_84[0], &lbl_1_bss_84[5]);
    fn_1_6C68();
    fn_1_733C();
    omAddObjEx(lbl_1_bss_B1C.objMan, 0x7FDA, 0U, 0U, -1, fn_1_7490);
    fn_1_144C();
    omAddObjEx(lbl_1_bss_B1C.objMan, 0x7FDA, 0U, 0U, -1, fn_1_7880);
    Center.x = 0.0f;
    Center.y = 390.0f;
    Center.z = 200.0f;
    CRot.x = -20.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 220.0f;
    lbl_1_bss_98[0].center.x = 0.0f;
    lbl_1_bss_98[0].center.y = 400.0f;
    lbl_1_bss_98[0].center.z = 100.0f;
    lbl_1_bss_98[0].rot.x = -25.0f;
    lbl_1_bss_98[0].rot.y = 0.0f;
    lbl_1_bss_98[0].rot.z = 0.0f;
    lbl_1_bss_98[0].zoom = 1450.0f;
    lbl_1_bss_98[1].center.x = -40.0f;
    lbl_1_bss_98[1].center.y = 290.0f;
    lbl_1_bss_98[1].center.z = 200.0f;
    lbl_1_bss_98[1].rot.x = -14.0f;
    lbl_1_bss_98[1].rot.y = -26.0f;
    lbl_1_bss_98[1].rot.z = -8.0f;
    lbl_1_bss_98[1].zoom = 1560.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 50000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0U, 0U, 0x280U, 0x1E0U);
    temp_r3 = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFFU, 0xFFU, 0xFFU);
    Hu3DGLightInfinitytSet(temp_r3);
    Hu3DGLightStaticSet(temp_r3, 1);
    omAddObjEx(lbl_1_bss_B1C.objMan, 0x7FDA, 0U, 0U, -1, fn_1_EB4);
    Hu3DBGColorSet(0U, 0U, 0U);
    Hu3DShadowCreate(45.0f, 20.0f, 15000.0f);
    sp24 = 0.0f;
    sp28 = 1200.0f;
    sp2C = 10.0f;
    sp18 = 0.0f;
    sp1C = 1.0f;
    sp20 = 0.0f;
    spC = 0.0f;
    sp10 = 0.0f;
    sp14 = 0.0f;
    Hu3DShadowTPLvlSet(0.5f);
#ifdef TARGET_PC /* the original relies on the order of its locals on the stack; here the y and z were lost */
    {
        Point3d shadow[3] = { { sp24, sp28, sp2C }, { sp18, sp1C, sp20 }, { spC, sp10, sp14 } };
        Hu3DShadowPosSet(&shadow[0], &shadow[1], &shadow[2]);
    }
#else
    Hu3DShadowPosSet((Point3d *) &sp24, (Point3d *) &sp18, (Point3d *) &spC);
#endif
    Hu3DModelShadowSet(lbl_1_bss_B1C.objs[0x4E].mdl);
    Hu3DModelShadowSet(lbl_1_bss_B1C.objs[0x4F].mdl);
    lbl_1_bss_B1C.plr[0].mot = 0;
    lbl_1_bss_B1C.plr[0].speed = 1.0f;
    lbl_1_bss_B1C.plr[0].time = 0.0f;
    lbl_1_bss_B1C.plr[0].attrSet = 0x40000001;
    lbl_1_bss_B1C.plr[1].mot = 0;
    lbl_1_bss_B1C.plr[1].speed = 1.0f;
    lbl_1_bss_B1C.plr[1].time = 0.0f;
    lbl_1_bss_B1C.plr[1].attrSet = 0x40000001;
    lbl_1_bss_B1C.unk134[0][0] = 800.0f;
    lbl_1_bss_B1C.unk134[0][1] = -22.5f;
    lbl_1_bss_B1C.unk134[1][0] = 800.0f;
    lbl_1_bss_B1C.unk134[1][1] = 22.5f;
    MgSeqModeDelaySet(arg0 + 1, -1);
    MgSeqModeNext();
}

void fn_1_808(s16 mode, s16 frameNo) {
    lbl_1_data_180[lbl_1_bss_B1C.unk100]();
}

void fn_1_84C(s16 arg0, s16 frameNo) {
    lbl_1_bss_B1C.unk100 = 0;
    lbl_1_bss_B1C.unk104 = 0;
    MgSeqModeDelaySet(arg0 + 1, -1);
    if ((lbl_1_bss_0 == 0) && (omCameraViewCheck(1U) != 0)) {
        omAddObjEx(lbl_1_bss_B1C.objMan, 0x7FDA, 0U, 0U, -1, fn_1_53B0);
        Hu3DModelAttrReset(lbl_1_bss_B1C.objs[0x4D].mdl, 1U);
        lbl_1_bss_0 = 1;
    }
}

void fn_1_914(s16 mode, s16 frameNo) {
    lbl_1_data_18C[lbl_1_bss_B1C.unk100]();
}

void fn_1_958(s16 arg0, s16 frameNo) {
    MgSeqModeDelaySet(arg0 + 1, -1);
    fn_1_2804();
}

void fn_1_990(s16 mode, s16 frameNo) {
    ((void (*)(void)) lbl_1_data_198[lbl_1_bss_B1C.unk100])();
}

void fn_1_9D4(s16 mode, s16 frameNo) {
    fn_1_31C8();
    MgSeqModeNext();
}

void fn_1_9F8(s16 mode, s16 frameNo) {
    fn_1_31C8();
    if (WipeCheckEnd() == 0) {
        MgSeqModeNext();
    }
}

void fn_1_A2C(s16 mode, s16 frameNo) {

}

void fn_1_A30(OMOBJ *obj) {

}

void fn_1_A34(void) {
    lbl_1_data_1C0 -= 1;
}

s32 fn_1_A54(void) {
    return lbl_1_data_1C0;
}

void fn_1_A64(void) {
    s32 var_r30;
    M554Obj *temp_r31;

    lbl_1_data_1A8.unk4++;
    var_r30 = 0;
    while (var_r30 < 0x3C) {
        temp_r31 = &lbl_1_bss_10C[var_r30 + 0x11];
        if ((s32) (var_r30 % 3) == 0) {
            temp_r31->pos.x -= 6.0f;
            temp_r31->pos.z -= 4.0f;
            temp_r31->pos.y -= 1.0f;
        }
        if ((s32) (var_r30 % 3) == 1) {
            temp_r31->pos.y -= 1.0f;
            temp_r31->pos.z -= 2.0f;
        }
        if ((s32) (var_r30 % 3) == 2) {
            temp_r31->pos.x += 6.0f;
            temp_r31->pos.z -= 4.0f;
            temp_r31->pos.y -= 1.0f;
        }
        var_r30 += 1;
    }
    if (lbl_1_data_1A8.unk4++ > lbl_1_data_1C0) {
        var_r30 = 0;
        while (var_r30 < 3) {
            temp_r31 = &lbl_1_bss_10C[0x11 + lbl_1_bss_4 * 3 + var_r30];
            temp_r31->pos = lbl_1_bss_8;
            temp_r31->pos.x = (f32) ((f64) temp_r31->pos.x + (50.0 * sin((3.141592653589793 * (f64) (-0x2D + (var_r30 * 0x2D) + ((var_r30 - 5) * 2))) / 180.0)));
            temp_r31->pos.z = (f32) ((f64) temp_r31->pos.z + (40.0 * cos((3.141592653589793 * (f64) (-0x2D + (var_r30 * 0x2D) + ((var_r30 - 5) * 2))) / 180.0)));
            temp_r31->pos.y -= 25.0f;
            Hu3DMotionTimeSet(temp_r31->mdl, 0.0f);
            Hu3DMotionSpeedSet(temp_r31->mdl, 1.0f);
            Hu3DModelAttrReset(temp_r31->mdl, 1U);
            if (var_r30 == 1) {
                Hu3DModelScaleSet(temp_r31->mdl, 6.0f, 6.0f, 6.0f);
            } else {
                Hu3DModelScaleSet(temp_r31->mdl, 5.0f, 5.0f, 5.0f);
            }
            var_r30 += 1;
        }
        lbl_1_data_1A8.unk4 = 0;
        lbl_1_bss_4 = (lbl_1_bss_4 + 1) % 10;
        if ((lbl_1_bss_4 == 0) && (lbl_1_data_1C0 > 8)) {
            lbl_1_data_1C0 -= 1;
        }
    }
}

void fn_1_EB4(OMOBJ *obj) {
    Vec pos;
    Vec rot;
    s32 var_r30;
    M554Obj *var_r31;

    var_r31 = lbl_1_bss_10C;
    var_r30 = 0;
    while (var_r30 < 0x5C) {
        if (var_r31->mdl >= 0) {
            if (var_r30 == 2) {
                pos = var_r31->pos;
                rot = var_r31->rot;
                if (var_r31->rot.y == 0.0f) {
                    lbl_1_data_1A8.unk0 += 1;
                    if (lbl_1_data_1A8.unk0 > 0x1E) {
                        lbl_1_data_1A8.unk0 = 0;
                        if (lbl_1_data_1B0.unk0 < 25.0f) {
                            lbl_1_data_1B0.unk0 = (f32) (lbl_1_data_1B0.unk0 + 1.25f);
                        }
                        if (lbl_1_data_1B8.unk4 < 25.0f) {
                            lbl_1_data_1B8.unk4 += 0.5f;
                        }
                        if (lbl_1_data_1B0.unk4 < 2.0f) {
                            lbl_1_data_1B0.unk4 += 0.1f;
                        }
                    }
                    lbl_1_data_1B8.unk0 = (f32) (lbl_1_data_1B8.unk0 - lbl_1_data_1B8.unk4);
                    if (lbl_1_data_1B8.unk0 > 360.0f) {
                        lbl_1_data_1B8.unk0 = (f32) (lbl_1_data_1B8.unk0 - 360.0f);
                    }
                    if (lbl_1_data_1B8.unk0 < 0.0f) {
                        lbl_1_data_1B8.unk0 = (f32) (lbl_1_data_1B8.unk0 + 360.0f);
                    }
                    pos.z = (f32) ((f64) pos.z + ((f64) lbl_1_data_1B0.unk0 * cos((3.141592653589793 * (f64) lbl_1_data_1B8.unk0) / 180.0)));
                    pos.x = (f32) ((f64) pos.x + ((f64) lbl_1_data_1B0.unk0 * sin((3.141592653589793 * (f64) lbl_1_data_1B8.unk0) / 180.0)));
                    rot.z = (f32) ((f64) lbl_1_data_1B0.unk4 * cos((3.141592653589793 * (f64) lbl_1_data_1B8.unk0) / 180.0));
                    rot.x = (f32) ((f64) lbl_1_data_1B0.unk4 * sin((3.141592653589793 * (f64) lbl_1_data_1B8.unk0) / 180.0));
                }
                lbl_1_bss_8 = pos;
                Hu3DModelPosSetV(var_r31->mdl, &pos);
                Hu3DModelRotSetV(var_r31->mdl, &rot);
                fn_1_A64();
            } else {
                Hu3DModelPosSetV(var_r31->mdl, &var_r31->pos);
                Hu3DModelRotSetV(var_r31->mdl, &var_r31->rot);
            }
        }
        var_r30 += 1;
        var_r31++;
    }
}

void fn_1_12A4(s32 arg0, f32 farg0) {
    HU3DMODEL *temp_r31;
    HSFDATA *temp_r28;
    HSFMATERIAL *var_r30;
    s32 var_r29;

    temp_r31 = &Hu3DData[lbl_1_bss_B1C.objs[arg0].mdl];
    temp_r28 = temp_r31->hsf;
    var_r30 = temp_r28->material;
    var_r29 = 0;
    while (var_r29 < temp_r31->hsf->materialNum) {
        var_r30->invAlpha = farg0;
        var_r29 += 1;
        var_r30++;
    }
}

void fn_1_1320(M554Obj *obj) {
    Hu3DModelAttrSet(obj->mdl, 1U);
    Hu3DModelPosSet(obj->mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->mdl, 0.0f, 0.0f, 0.0f);
    obj->pos.x = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.z = 0.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    Hu3DModelCameraSet(obj->mdl, 1U);
    Hu3DMotionTimeSet(obj->mdl, 0.0f);
    Hu3DMotionSpeedSet(obj->mdl, 0.0f);
    Hu3DModelAttrReset(obj->mdl, 1U);
}

void fn_1_144C(void) {
    M554Obj *temp_r31;
    s32 var_r30;
    s16 var_r29;

    temp_r31 = &lbl_1_bss_10C[2];

    temp_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_4[2], 0x10000000, HEAP_MODEL));
    var_r29 = Hu3DJointMotion(temp_r31->mdl, HuDataSelHeapReadNum(lbl_1_data_0, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(temp_r31->mdl, var_r29);
    Hu3DModelAttrSet(temp_r31->mdl, 1U);
    Hu3DModelPosSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
    temp_r31->pos.x = 0.0f;
    temp_r31->pos.y = 0.0f;
    temp_r31->pos.z = 0.0f;
    temp_r31->rot.x = 0.0f;
    temp_r31->rot.y = 0.0f;
    temp_r31->rot.z = 0.0f;
    Hu3DModelCameraSet(temp_r31->mdl, 1U);
    Hu3DMotionTimeSet(temp_r31->mdl, 0.0f);
    Hu3DMotionSpeedSet(temp_r31->mdl, 0.0f);
    Hu3DModelAttrReset(temp_r31->mdl, 1U);
    Hu3DMotionSpeedSet(temp_r31->mdl, 1.0f);
    Hu3DModelScaleSet(temp_r31->mdl, 5.0f, 5.0f, 5.0f);
    Hu3DModelAttrSet(temp_r31->mdl, 0x40000001U);
    temp_r31->pos.x = 0.0f;
    temp_r31->pos.y = -200.0f;
    temp_r31->pos.z = -600.0f;
    temp_r31->rot.x = 0.0f;
    temp_r31->rot.y = -180.0f;
    temp_r31->rot.z = 0.0f;
    Hu3DModelLayerSet(temp_r31->mdl, 3);
    var_r30 = 0;
    while (var_r30 < 2) {
        temp_r31 = &lbl_1_bss_10C[var_r30 + 3];
        temp_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_4[3], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(temp_r31->mdl, 1U);
        Hu3DModelPosSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
        temp_r31->pos.x = 0.0f;
        temp_r31->pos.y = 0.0f;
        temp_r31->pos.z = 0.0f;
        temp_r31->rot.x = 0.0f;
        temp_r31->rot.y = 0.0f;
        temp_r31->rot.z = 0.0f;
        Hu3DModelCameraSet(temp_r31->mdl, 1U);
        Hu3DMotionTimeSet(temp_r31->mdl, 0.0f);
        Hu3DMotionSpeedSet(temp_r31->mdl, 0.0f);
        Hu3DModelAttrReset(temp_r31->mdl, 1U);
        lbl_1_bss_108[var_r30] = Hu3DTexScrollCreate(temp_r31->mdl, lbl_1_data_22C);
        if (lbl_1_bss_108[var_r30] >= 0) {
            Hu3DTexScrollPosSet(lbl_1_bss_108[var_r30], lbl_1_data_1C4[*(s16 *) ((u8 *) &lbl_1_bss_B1C + var_r30 * 0x1C + 6)].unk0, lbl_1_data_1C4[*(s16 *) ((u8 *) &lbl_1_bss_B1C + var_r30 * 0x1C + 6)].unk4, 0.0f);
        }
        Hu3DModelHookSet(lbl_1_bss_10C[var_r30 + 0x4E].mdl, CharModelItemHookGet(*(s16 *) ((u8 *) &lbl_1_bss_B1C + var_r30 * 0x1C + 6), 1, 0), temp_r31->mdl);
        temp_r31 = &lbl_1_bss_10C[var_r30 + 5];
        temp_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_4[4], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(temp_r31->mdl, 1U);
        Hu3DModelPosSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
        temp_r31->pos.x = 0.0f;
        temp_r31->pos.y = 0.0f;
        temp_r31->pos.z = 0.0f;
        temp_r31->rot.x = 0.0f;
        temp_r31->rot.y = 0.0f;
        temp_r31->rot.z = 0.0f;
        Hu3DModelCameraSet(temp_r31->mdl, 1U);
        Hu3DMotionTimeSet(temp_r31->mdl, 0.0f);
        Hu3DMotionSpeedSet(temp_r31->mdl, 0.0f);
        Hu3DModelAttrReset(temp_r31->mdl, 1U);
        Hu3DMotionSpeedSet(temp_r31->mdl, 1.0f);
        Hu3DModelAttrSet(temp_r31->mdl, 0x40000001U);
        Hu3DModelShadowMapSet(temp_r31->mdl);
        Hu3DModelLayerSet(temp_r31->mdl, 4);
        var_r30 += 1;
    }
    var_r30 = 0;
    while (var_r30 < 7) {
        temp_r31 = &lbl_1_bss_10C[var_r30 + 7];
        temp_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_4[var_r30 + 5], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(temp_r31->mdl, 1U);
        Hu3DModelPosSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
        temp_r31->pos.x = 0.0f;
        temp_r31->pos.y = 0.0f;
        temp_r31->pos.z = 0.0f;
        temp_r31->rot.x = 0.0f;
        temp_r31->rot.y = 0.0f;
        temp_r31->rot.z = 0.0f;
        Hu3DModelCameraSet(temp_r31->mdl, 1U);
        Hu3DMotionTimeSet(temp_r31->mdl, 0.0f);
        Hu3DMotionSpeedSet(temp_r31->mdl, 0.0f);
        Hu3DModelAttrReset(temp_r31->mdl, 1U);
        Hu3DModelLayerSet(temp_r31->mdl, 4);
        Hu3DModelAttrSet(temp_r31->mdl, 1U);
        var_r30 += 1;
    }
    var_r30 = 0;
    while (var_r30 < 0x3C) {
        temp_r31 = &lbl_1_bss_10C[var_r30 + 0x11];
        if (var_r30 == 0) {
            temp_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_4[0xC], 0x10000000, HEAP_MODEL));
        } else {
            temp_r31->mdl = Hu3DModelLink(lbl_1_bss_B1C.objs[0x11].mdl);
        }
        Hu3DModelAttrSet(temp_r31->mdl, 1U);
        Hu3DModelPosSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
        temp_r31->pos.x = 0.0f;
        temp_r31->pos.y = 0.0f;
        temp_r31->pos.z = 0.0f;
        temp_r31->rot.x = 0.0f;
        temp_r31->rot.y = 0.0f;
        temp_r31->rot.z = 0.0f;
        Hu3DModelCameraSet(temp_r31->mdl, 1U);
        Hu3DMotionTimeSet(temp_r31->mdl, 0.0f);
        Hu3DMotionSpeedSet(temp_r31->mdl, 0.0f);
        Hu3DModelAttrReset(temp_r31->mdl, 1U);
        Hu3DModelLayerSet(temp_r31->mdl, 4);
        Hu3DModelAttrSet(temp_r31->mdl, 1U);
        Hu3DModelScaleSet(temp_r31->mdl, 6.0f, 6.0f, 6.0f);
        var_r30 += 1;
    }
    temp_r31 = &lbl_1_bss_10C[0x4D];
    temp_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_4[0xD], 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(temp_r31->mdl, 1U);
    Hu3DModelPosSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(temp_r31->mdl, 0.0f, 0.0f, 0.0f);
    temp_r31->pos.x = 0.0f;
    temp_r31->pos.y = 0.0f;
    temp_r31->pos.z = 0.0f;
    temp_r31->rot.x = 0.0f;
    temp_r31->rot.y = 0.0f;
    temp_r31->rot.z = 0.0f;
    Hu3DModelCameraSet(temp_r31->mdl, 1U);
    Hu3DMotionTimeSet(temp_r31->mdl, 0.0f);
    Hu3DMotionSpeedSet(temp_r31->mdl, 0.0f);
    Hu3DModelAttrReset(temp_r31->mdl, 1U);
    Hu3DModelLayerSet(temp_r31->mdl, 3);
    Hu3DMotionTimeSet(temp_r31->mdl, 0.0f);
    Hu3DMotionSpeedSet(temp_r31->mdl, 1.0f);
    Hu3DModelAttrSet(temp_r31->mdl, 1U);
}
