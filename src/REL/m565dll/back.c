#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"
#include "humath.h"
#include "string.h"

#include "REL/m565dll.h"

#define M565_WRAP(v) ((v) > 180.0f ? (v) - 360.0f : (((v) <= -180.0f) ? 360.0f + (v) : (v)))

void fn_1_3690(M565Back *back, M565Game *volatile game)
{
    s16 mdl;

    memset(back, 0, 0x2C);
    back->game = game;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x780000, 0x10000000, HEAP_MODEL));
    back->mdl8 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    back->mot12 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x780074, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, back->mot12);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x780001, 0x10000000, HEAP_MODEL));
    back->mdlA = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    back->mot14 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x780075, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, back->mot14);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x780002, 0x10000000, HEAP_MODEL));
    back->mdlC = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    back->mot16 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x780076, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, back->mot16);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x78006D, 0x10000000, HEAP_MODEL));
    back->mdlE = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    back->mot18 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x78007E, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, back->mot18);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x78006E, 0x10000000, HEAP_MODEL));
    back->mdl10 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    back->mot1A = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x78007F, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, back->mot1A);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x78006F, 0x10000000, HEAP_MODEL));
    back->mdl1C = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    back->mot24 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x78007A, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, back->mot24);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x780070, 0x10000000, HEAP_MODEL));
    back->mdl1E = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    back->mot26 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x78007B, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, back->mot26);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x780071, 0x10000000, HEAP_MODEL));
    back->mdl20 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    back->mot28 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x78007C, 0x10000000, HEAP_MODEL));
    Hu3DMotionShapeSet(mdl, back->mot28);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x780072, 0x10000000, HEAP_MODEL));
    back->mdl22 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
}

void fn_1_3E54(M565Back *back)
{
    Hu3DModelKill(back->mdl22);
    Hu3DMotionKill(back->mot28);
    Hu3DModelKill(back->mdl20);
    Hu3DMotionKill(back->mot26);
    Hu3DModelKill(back->mdl1E);
    Hu3DMotionKill(back->mot24);
    Hu3DModelKill(back->mdl1C);
    Hu3DMotionKill(back->mot1A);
    Hu3DModelKill(back->mdl10);
    Hu3DMotionKill(back->mot18);
    Hu3DModelKill(back->mdlE);
    Hu3DMotionKill(back->mot16);
    Hu3DModelKill(back->mdlC);
    Hu3DMotionKill(back->mot14);
    Hu3DModelKill(back->mdlA);
    Hu3DMotionKill(back->mot12);
    Hu3DModelKill(back->mdl8);
    memset(back, 0, 0x2C);
}

void fn_1_3F14(M565Back *back)
{
    Vec v;
    float t;

    t = (float)(back->frame % 600) / 600.0f;
    v.x = HuSin(360.0f * t);
    v.y = 0.0f;
    v.z = HuCos(360.0f * t);
    VECScale(&v, &v, 950.0f);
    Hu3DModelPosSet(back->mdlC, v.x, -650.0f, v.z);
    Hu3DModelRotSet(back->mdlC, 0.0f, M565_WRAP(90.0f + (360.0f * t)), 0.0f);
    Hu3DModelPosSet(back->mdlE, v.x, -650.0f, v.z);
    Hu3DModelRotSet(back->mdlE, 0.0f, M565_WRAP(180.0f + (360.0f * t)), 0.0f);
    t = (float)((back->frame + 0x12C) % 600) / 600.0f;
    v.x = HuSin(360.0f * t);
    v.y = 0.0f;
    v.z = HuCos(360.0f * t);
    VECScale(&v, &v, 950.0f);
    Hu3DModelPosSet(back->mdl10, v.x, -650.0f, v.z);
    Hu3DModelRotSet(back->mdl10, 0.0f, M565_WRAP(90.0f + (360.0f * t)), 0.0f);
    back->frame++;
}
