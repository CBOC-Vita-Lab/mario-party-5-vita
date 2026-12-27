#ifndef _M508DLL_H
#define _M508DLL_H

#include "dolphin.h"
#include "REL/m508Dll/object.h"

// m508Dll shared declarations. Structs with exact offsets live in REL/m508Dll/object.h:
// M508_STEP (step runner), M508_MODEL, M508_CHAR, M508_CAMERA, M508_WINDOW.
//
// A step object has a process that calls funcs[step](obj) in a loop (fn_1_79BC).
// A step function runs until `step` changes and then returns (see M508_SLEEP).

typedef M508_STEP M508Task;
typedef M508_MODEL M508Model;
typedef M508_CHAR M508Chara;
typedef M508_STEP_FUNC M508TaskFunc;

// Sleep one frame per tick; leave the step function as soon as the step was changed meanwhile.
#define M508_SLEEP(type, tick) \
do { \
    int i; \
    int num; \
    int stepNow; \
    num = tick; \
    for (i = 0; i < num; i++) { \
        HuPrcVSleep(); \
        stepNow = ((type *)HuPrcCurrentGet()->property)->step; \
        if (stepNow != ((type *)HuPrcCurrentGet()->property)->stepOld) { \
            stepNow = ((type *)HuPrcCurrentGet()->property)->step; \
            ((type *)HuPrcCurrentGet()->property)->stepOld = stepNow; \
            return; \
        } \
        stepNow = ((type *)HuPrcCurrentGet()->property)->step; \
        ((type *)HuPrcCurrentGet()->property)->stepOld = stepNow; \
    } \
} while (0)

#endif
