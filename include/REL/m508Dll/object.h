#ifndef M508DLL_OBJECT_H
#define M508DLL_OBJECT_H

// Shared helper library of m508Dll (src/REL/m508Dll/object.c): step-process runner,
// model/character object wrappers, 3-view camera and window wrapper.
#include "game/process.h"
#include "game/hu3d.h"
#include "game/window.h"
#include "humath.h"

struct M508Step_s;
typedef void (*M508_STEP_FUNC)(struct M508Step_s *step);

// Step runner: a child process that calls funcs[step] in a loop until step >= funcNum
typedef struct M508Step_s {
    HUPROCESS *process; //0x00
    int step; //0x04
    int stepOld; //0x08
    int unk0C;
    M508_STEP_FUNC *funcs; //0x10
    int funcNum; //0x14
    u8 pad18[0x158-0x18]; //0x18
} M508_STEP; //size 0x158

// Model object (step runner + model + motion table)
typedef struct M508Model_s {
    HUPROCESS *process; //0x00
    int step; //0x04
    int stepOld; //0x08
    int unk0C;
    M508_STEP_FUNC *funcs; //0x10
    int funcNum; //0x14
    u8 pad18[0x158-0x18]; //0x18
    int dispF; //0x158
    int unk15C;
    HuVecF pos; //0x160
    HuVecF rot; //0x16C
    HuVecF scale; //0x178
    HU3DMODELID mdlId; //0x184
    int motNo; //0x188
    int motNum; //0x18C
    HU3DMOTID *motId; //0x190
    u8 pad194[0x1B0-0x194]; //0x194
    float tpLvl; //0x1B0
    float motSpeed; //0x1B4
} M508_MODEL; //size 0x1B8

// Character model object
typedef struct M508Char_s {
    HUPROCESS *process; //0x00
    int step; //0x04
    int stepOld; //0x08
    int unk0C;
    M508_STEP_FUNC *funcs; //0x10
    int funcNum; //0x14
    u8 pad18[0x158-0x18]; //0x18
    int dispF; //0x158
    int unk15C;
    HuVecF pos; //0x160
    HuVecF rot; //0x16C
    HuVecF scale; //0x178
    HU3DMODELID mdlId; //0x184
    int motNo; //0x188
    int motNum; //0x18C
    HU3DMOTID *motId; //0x190
    u8 pad194[0x1B0-0x194]; //0x194
    float tpLvl; //0x1B0
    float motSpeed; //0x1B4
    int comF; //0x1B8
    int charNo; //0x1BC
    int padNo; //0x1C0
    int dif; //0x1C4
    int playerNo; //0x1C8
} M508_CHAR; //size 0x1CC

typedef struct M508CameraView_s {
    HuVecF eye; //0x00
    HuVecF up; //0x0C
    HuVecF center; //0x18
    HuVecF rot; //0x24
    float zoom; //0x30
} M508_CAMERAVIEW; //size 0x34

typedef struct M508Camera_s {
    int mode; //0x00
    int moveSpeed; //0x04
    s16 cameraBit; //0x08
    HUPROCESS *process; //0x0C
    M508_CAMERAVIEW view[3]; //0x10
    int debugF; //0xAC
} M508_CAMERA; //size 0xB0

typedef struct M508Window_s {
    HUWINID winId; //0x00
    float posX; //0x04
    float posY; //0x08
    int dispF; //0x0C
    HUPROCESS *process; //0x10
} M508_WINDOW; //size 0x14

#endif
