typedef struct MathBBox_s {
    HuVec2f min;
    HuVec2f max;
} MathBBox;

typedef struct MathCircle_s {
    HuVec2f center;
    float radius;
} MathCircle;

typedef struct MathSphere_s {
    HuVecF center;
    float radius;
} MathSphere;

typedef struct MathPolygon_s {
    int pointNum;
    HuVec2f *point;
} MathPolygon;

static float fn_1_5D20(HuVec2f *a, HuVec2f *b)
{
    return (a->x*b->x)+(a->y*b->y);
}

static float fn_1_5D40(HuVec2f *a, HuVec2f *b)
{
    return (a->x*b->y)-(a->y*b->x);
}

static float fn_1_5D60(HuVec2f *a)
{
    return sqrt(HuSquare(a->x)+HuSquare(a->y));
}

static void fn_1_5EE0(HuVec2f *a, HuVec2f *b)
{
    float scale = 1/fn_1_5D60(b);
    a->x = b->x*scale;
    a->y = b->y*scale;
}

static BOOL fn_1_60A8(HuVec2f *point, MathCircle *circle)
{
    float dx = point->x-circle->center.x;
    float dy = point->y-circle->center.y;
    float r = circle->radius;
    return ((dx*dx)+(dy*dy) > (r*r)) ? FALSE : TRUE;
}

static BOOL fn_1_6130(MathCircle *a, MathCircle *b)
{
    float dx = a->center.x-b->center.x;
    float dy = a->center.y-b->center.y;
    float r = a->radius+b->radius;
    return ((dx*dx)+(dy*dy) < (r*r)) ? TRUE : FALSE;
}

static BOOL fn_1_61C0(MathBBox *a, MathBBox *b)
{
    if(a->min.x > b->max.x) {
        return FALSE;
    }
    if(a->max.x < b->min.x) {
        return FALSE;
    }
    if(a->min.y > b->max.y) {
        return FALSE;
    }
    if(a->max.y < b->min.y) {
        return FALSE;
    }
    return TRUE;
}

static BOOL fn_1_6228(HuVec2f *point, MathPolygon *poly)
{
    int outNum;
    int pointNum;
    int dir;
    int i;
    
    outNum = 0;
    dir = 0;
    pointNum = poly->pointNum-1;
    for(i=0; i<pointNum; i++) {
        HuVec2f *a = &poly->point[i];
        HuVec2f *b = &poly->point[i+1];
        dir = ((point->x-a->x)*(point->y-b->y))-((point->y-a->y)*(point->x-b->x));
        if(dir < 0) {
            outNum++;
        }
    }
    return (outNum == 0 || outNum == pointNum) ? TRUE : FALSE;
}

static BOOL fn_1_6318(MathCircle *circle, MathBBox *bbox)
{
    static HuVec2f size;
    static HuVec2f centerOfs;
    static HuVec2f dir;
    static HuVec2f dirNorm;
    static HuVec2f offset;
    static HuVec2f result;
    static float cross;
    static float radius;
    
    if(fn_1_60A8(&bbox->min, circle)) {
        return TRUE;
    }
    if(fn_1_60A8(&bbox->max, circle)) {
        return TRUE;
    }
    size.x = bbox->max.x-bbox->min.x;
    size.y = bbox->max.y-bbox->min.y;
    centerOfs.x = circle->center.x-bbox->min.x;
    centerOfs.y = circle->center.y-bbox->min.y;
    cross = fn_1_5D40(&size, &centerOfs);
    if(cross == 0) {
        result = circle->center;
    } else {
        dir.x = size.y*cross;
        dir.y = -(size.x*cross);
        fn_1_5EE0(&dirNorm, &dir);
        offset.x = bbox->min.x-circle->center.x;
        offset.y = bbox->min.y-circle->center.y;
        radius = fn_1_5D20(&dirNorm, &offset);
        if(radius > circle->radius) {
            return FALSE;
        }
        result.x = circle->center.x+(dirNorm.x*radius);
        result.y = circle->center.y+(dirNorm.y*radius);
    }
    if(bbox->min.x < result.x && result.x < bbox->max.x) {
        return TRUE;
    }
    if(bbox->max.x < result.x && result.x < bbox->min.x) {
        return TRUE;
    }
    if(bbox->min.y < result.y && result.y < bbox->max.y) {
        return TRUE;
    }
    if(bbox->max.y < result.y && result.y < bbox->min.y) {
        return TRUE;
    }
    return FALSE;
}

static BOOL fn_1_6964(MathCircle *circle, MathPolygon *poly)
{
    int i;
    int max;
    if(fn_1_6228(&circle->center, poly)) {
        return TRUE;
    }
    max = poly->pointNum-1;
    for(i=0; i<max; i++) {
        MathBBox bbox;
        bbox.min.x = poly->point[i].x;
        bbox.min.y = poly->point[i].y;
        bbox.max.x = poly->point[i+1].x;
        bbox.max.x = poly->point[i+1].y;
        if(fn_1_6318(circle, &bbox)) {
            return TRUE;
        }
    }
    return FALSE;
}

static BOOL fn_1_6AF4(MathBBox *bbox, MathCircle *circle)
{
    static HuVec2f point[5];
    static MathPolygon poly;
    
    point[0].x = bbox->min.x;
    point[0].y = bbox->min.y;
    point[1].x = bbox->max.x;
    point[1].y = bbox->min.y;
    point[2].x = bbox->max.x;
    point[2].y = bbox->max.y;
    point[3].x = bbox->min.x;
    point[3].y = bbox->max.y;
    point[4].x = bbox->min.x;
    point[4].y = bbox->min.y;
    poly.pointNum = 5;
    poly.point = point;
    return fn_1_6964(circle, &poly);
}

static BOOL fn_1_6D8C(MathSphere *a, MathSphere *b)
{
    float dx = a->center.x-b->center.x;
    float dy = a->center.y-b->center.y;
    float dz = a->center.z-b->center.z;
    float r = a->radius+b->radius;
    return ((dx*dx)+(dy*dy)+(dz*dz) < (r*r)) ? TRUE : FALSE;
}

static BOOL fn_1_6E40(MathCircle *a, MathCircle *b)
{
    static float dx;
    static float dy;
    static float r;
    static float mag;
    dx = a->center.x-b->center.x;
    dy = a->center.y-b->center.y;
    r = a->radius+b->radius;
    mag = sqrtf((dx*dx)+(dy*dy));
    if(mag < r) {
        if(0.0f == mag) {
            dx = 0;
            dy = -1;
        } else {
            dx /= mag;
            dy /= mag;
        }
        a->center.x = b->center.x+(dx*r);
        a->center.y = b->center.y+(dy*r);
        return TRUE;
    }
    return FALSE;
}

static BOOL fn_1_70E0(MathCircle *circle, MathBBox *bbox)
{
    static HuVec2f size;
    static HuVec2f centerOfs;
    static HuVec2f dir;
    static HuVec2f dirNorm;
    static HuVec2f offset;
    static HuVec2f result;
    static float cross;
    static float radius;
    static MathCircle outCircle;
    
    size.x = bbox->max.x-bbox->min.x;
    size.y = bbox->max.y-bbox->min.y;
    centerOfs.x = circle->center.x-bbox->min.x;
    centerOfs.y = circle->center.y-bbox->min.y;
    cross = fn_1_5D40(&size, &centerOfs);
    if(cross == 0) {
        result = circle->center;
    } else {
        dir.x = size.y*cross;
        dir.y = -(size.x*cross);
        fn_1_5EE0(&dirNorm, &dir);
        offset.x = bbox->min.x-circle->center.x;
        offset.y = bbox->min.y-circle->center.y;
        radius = fn_1_5D20(&dirNorm, &offset);
        if(radius > circle->radius) {
            return FALSE;
        }
        result.x = circle->center.x+(dirNorm.x*radius);
        result.y = circle->center.y+(dirNorm.y*radius);
    }
    outCircle.center.x = result.x;
    outCircle.center.y = result.y;
    outCircle.radius = 1;
    return fn_1_6E40(circle, &outCircle);
    
}



void fn_1_79BC(void);
void fn_1_7A24(void);
void fn_1_8918(void);
void fn_1_8C70(M508_CAMERA *camera);
void fn_1_8D30(M508_CAMERA *camera);
void fn_1_926C(M508_CAMERA *camera);
void fn_1_96BC(M508_CAMERA *camera);
void fn_1_9B38(M508_CAMERA *camera);
void fn_1_9EF8(void);
void fn_1_9578(M508_CAMERA *camera, float vpX, float vpY, float vpW, float vpH, float vpNearZ, float vpFarZ);
void fn_1_95D8(M508_CAMERA *camera, float fov, float near, float far, float aspect);
void fn_1_9628(M508_CAMERA *camera, float scissorX, float scissorY, float scissorW, float scissorH);

M508_STEP *fn_1_7848(int prio, u32 stackSize, int funcNum, M508_STEP_FUNC *funcs)
{
    M508_STEP *step;
    int i;
    step = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M508_STEP), HU_MEMNUM_OVL);
    step->step = 0;
    step->stepOld = 0;
    step->funcNum = funcNum;
    step->unk0C = 0;
    step->funcs = HuMemDirectMallocNum(HEAP_HEAP, funcNum*sizeof(M508_STEP_FUNC), HU_MEMNUM_OVL);
    for(i=0; i<funcNum; i++) {
        step->funcs[i] = (M508_STEP_FUNC)fn_1_7A24;
    }
    step->process = HuPrcChildCreate(fn_1_79BC, prio, stackSize, 0, HuPrcCurrentGet());
    step->process->property = step;
    if(funcs != NULL) {
        for(i=0; i<funcNum; i++) {
            if(funcs[i] != NULL) {
                step->funcs[i] = funcs[i];
            }
        }
    }
    return step;
}

void fn_1_797C(M508_STEP *step)
{
    HuMemDirectFree(step->funcs);
    HuPrcKill(step->process);
    HuMemDirectFree(step);
}

void fn_1_79BC(void)
{
    M508_STEP *step = HuPrcCurrentGet()->property;
    while(step->step < step->funcNum) {
        step->funcs[step->step](step);
        step->stepOld = step->step;
    }
    HuPrcEnd();
}

void fn_1_7A24(void)
{
    while(1) {
        HuPrcSleep(0);
    }
}

M508_MODEL *fn_1_7A3C(int prio, u32 stackSize, int mdlData, int motNum, int *motData, int funcNum, M508_STEP_FUNC *funcs)
{
    M508_MODEL *model;
    int i;
    model = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M508_MODEL), HU_MEMNUM_OVL);
    model->step = 0;
    model->stepOld = 0;
    model->funcNum = funcNum;
    model->dispF = 1;
    model->pos.x = 0;
    model->pos.y = 0;
    model->pos.z = 0;
    model->rot.x = 0;
    model->rot.y = 0;
    model->rot.z = 0;
    model->scale.x = 1;
    model->scale.y = 1;
    model->scale.z = 1;
    model->mdlId = -1;
    model->unk0C = 0;
    model->motNum = motNum;
    model->motId = HuMemDirectMallocNum(HEAP_HEAP, motNum*sizeof(HU3DMOTID), HU_MEMNUM_OVL);
    for(i=0; i<motNum; i++) {
        model->motId[i] = -1;
    }
    model->funcs = HuMemDirectMallocNum(HEAP_HEAP, funcNum*sizeof(M508_STEP_FUNC), HU_MEMNUM_OVL);
    for(i=0; i<funcNum; i++) {
        model->funcs[i] = (M508_STEP_FUNC)fn_1_7A24;
    }
    model->process = HuPrcChildCreate(fn_1_79BC, prio, stackSize, 0, HuPrcCurrentGet());
    model->process->property = model;
    if((u32)(mdlData+0x10000) != 0xFFFF) {
        model->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(mdlData, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for(i=0; i<motNum; i++) {
        if((u32)(motData[i]+0x10000) != 0xFFFF) {
            model->motId[i] = Hu3DJointMotion(model->mdlId, HuDataSelHeapReadNum(motData[i], HU_MEMNUM_OVL, HEAP_MODEL));
        }
    }
    if(funcs != NULL) {
        for(i=0; i<funcNum; i++) {
            if(funcs[i] != NULL) {
                model->funcs[i] = funcs[i];
            }
        }
    }
    return model;
}

void fn_1_7CC0(M508_MODEL *model)
{
    int i;
    for(i=0; i<model->motNum; i++) {
        if(model->motId[i] != -1) {
            Hu3DMotionKill(model->motId[i]);
        }
    }
    HuMemDirectFree(model->motId);
    if(model->mdlId != -1) {
        Hu3DModelKill(model->mdlId);
    }
    HuMemDirectFree(model->funcs);
    HuPrcKill(model->process);
    HuMemDirectFree(model);
}

void fn_1_7D60(M508_MODEL *model, float x, float y, float z)
{
    Hu3DModelPosSet(model->mdlId, model->pos.x = x, model->pos.y = y, model->pos.z = z);
}

void fn_1_7DB4(M508_MODEL *model, float *x, float *y, float *z)
{
    if(x != NULL) {
        *x = model->pos.x;
    }
    if(y != NULL) {
        *y = model->pos.y;
    }
    if(z != NULL) {
        *z = model->pos.z;
    }
}

void fn_1_7DF4(M508_MODEL *model, float x, float y, float z)
{
    Hu3DModelRotSet(model->mdlId, model->rot.x = x, model->rot.y = y, model->rot.z = z);
}

void fn_1_7E48(M508_MODEL *model, float *x, float *y, float *z)
{
    if(x != NULL) {
        *x = model->rot.x;
    }
    if(y != NULL) {
        *y = model->rot.y;
    }
    if(z != NULL) {
        *z = model->rot.z;
    }
}

void fn_1_7E88(M508_MODEL *model, float x, float y, float z)
{
    Hu3DModelScaleSet(model->mdlId, model->scale.x = x, model->scale.y = y, model->scale.z = z);
}

void fn_1_7EDC(M508_MODEL *model, float *x, float *y, float *z)
{
    if(x != NULL) {
        *x = model->scale.x;
    }
    if(y != NULL) {
        *y = model->scale.y;
    }
    if(z != NULL) {
        *z = model->scale.z;
    }
}

void fn_1_7F1C(M508_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->mdlId, model->tpLvl = tpLvl);
}

float fn_1_7F58(M508_MODEL *model)
{
    return model->tpLvl;
}

void fn_1_7F60(M508_MODEL *model)
{
    model->dispF = 1;
    Hu3DModelAttrReset(model->mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_7F9C(M508_MODEL *model)
{
    model->dispF = 0;
    Hu3DModelAttrSet(model->mdlId, HU3D_ATTR_DISPOFF);
}

int fn_1_7FD8(M508_MODEL *model)
{
    return model->dispF;
}

void fn_1_7FE0(M508_MODEL *model, int time)
{
    Hu3DMotionTimeSet(model->mdlId, time);
}

void fn_1_803C(M508_MODEL *model, int loopF)
{
    HU3DMODELID mdlId = model->mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    if(loopF) {
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    } else {
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_80B4(M508_MODEL *model)
{
    Hu3DModelAttrSet(model->mdlId, HU3D_MOTATTR_PAUSE);
}

int fn_1_80EC(M508_MODEL *model)
{
    return (Hu3DMotionEndCheck(model->mdlId) == 0) ? 1 : 0;
}

void fn_1_813C(M508_MODEL *model, int motNo, float start, float end, u32 attr)
{
    model->motNo = motNo;
    if(motNo == -1) {
        Hu3DMotionSet(model->mdlId, -1);
    } else {
        Hu3DMotionShiftSet(model->mdlId, model->motId[motNo], start, end, attr);
    }
}

int fn_1_81B8(M508_MODEL *model)
{
    return model->motNo;
}

void fn_1_81C0(M508_MODEL *model, float speed)
{
    Hu3DMotionSpeedSet(model->mdlId, model->motSpeed = speed);
}

void fn_1_81FC(M508_MODEL *model)
{
    Hu3DModelShadowSet(model->mdlId);
}

void fn_1_822C(M508_MODEL *model)
{
    Hu3DModelShadowReset(model->mdlId);
}

void fn_1_825C(M508_MODEL *model)
{
    Hu3DModelShadowMapSet(model->mdlId);
}

void fn_1_828C(void)
{
}

void fn_1_8290(M508_MODEL *model, char *objName, M508_MODEL *hookModel)
{
    Hu3DModelHookSet(model->mdlId, objName, hookModel->mdlId);
}

void fn_1_82D8(M508_MODEL *model)
{
    Hu3DModelHookReset(model->mdlId);
}

M508_CHAR *fn_1_8308(int prio, u32 stackSize, int playerNo, int motNum, int *motData, int funcNum, M508_STEP_FUNC *funcs, s16 model)
{
    M508_CHAR *chr;
    int i;
    chr = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M508_CHAR), HU_MEMNUM_OVL);
    chr->step = 0;
    chr->stepOld = 0;
    chr->funcNum = funcNum;
    chr->dispF = 1;
    chr->pos.x = 0;
    chr->pos.y = 0;
    chr->pos.z = 0;
    chr->rot.x = 0;
    chr->rot.y = 0;
    chr->rot.z = 0;
    chr->scale.x = 1;
    chr->scale.y = 1;
    chr->scale.z = 1;
    chr->mdlId = -1;
    chr->comF = (GwPlayerConf[playerNo].type != 0) ? 1 : 0;
    chr->charNo = GwPlayerConf[playerNo].charNo;
    chr->padNo = GwPlayerConf[playerNo].padNo;
    chr->dif = GwPlayerConf[playerNo].dif;
    chr->playerNo = playerNo;
    chr->unk0C = 0;
    chr->motNum = motNum;
    chr->motId = HuMemDirectMallocNum(HEAP_HEAP, motNum*sizeof(HU3DMOTID), HU_MEMNUM_OVL);
    for(i=0; i<motNum; i++) {
        chr->motId[i] = -1;
    }
    chr->funcs = HuMemDirectMallocNum(HEAP_HEAP, funcNum*sizeof(M508_STEP_FUNC), HU_MEMNUM_OVL);
    for(i=0; i<funcNum; i++) {
        chr->funcs[i] = (M508_STEP_FUNC)fn_1_7A24;
    }
    chr->process = HuPrcChildCreate(fn_1_79BC, prio, stackSize, 0, HuPrcCurrentGet());
    chr->process->property = chr;
    chr->mdlId = CharModelCreate(chr->charNo, model);
    for(i=0; i<motNum; i++) {
        // ORIGINAL BUG?: the validity check indexes the table by charNo*13+i, but the motion is created from motData[i]
        int idx = i+chr->charNo*13;
#ifdef TARGET_PC
        idx = i; // ORIGINAL BUG guard: the original reads motData out of bounds for charNo > 0
#endif
        if((u32)(motData[idx]+0x10000) != 0xFFFF) {
            chr->motId[i] = CharMotionCreate(chr->charNo, motData[i]);
        }
    }
    CharMotionDataClose(chr->charNo);
    for(i=0; i<funcNum; i++) {
        if(funcs[i] != NULL) {
            chr->funcs[i] = funcs[i];
        }
    }
    return chr;
}

void fn_1_85F8(M508_CHAR *chr)
{
    int i;
    for(i=0; i<chr->motNum; i++) {
        if(chr->motId[i] != -1) {
            Hu3DMotionKill(chr->motId[i]);
        }
    }
    HuMemDirectFree(chr->motId);
    if(chr->mdlId != -1) {
        Hu3DModelKill(chr->mdlId);
    }
    HuMemDirectFree(chr->funcs);
    HuPrcKill(chr->process);
    HuMemDirectFree(chr);
}

void fn_1_8698(M508_CHAR *chr, char *objName)
{
    if((chr->charNo = 0) != 0) { // ORIGINAL BUG: charNo is overwritten with 0 just before this test
        CharModelHookDustCreate(chr->charNo, objName);
    } else {
        Hu3DModelHookReset(chr->mdlId);
    }
}

M508_CAMERA *fn_1_86F0(s16 cameraBit)
{
    M508_CAMERAVIEW *view;
    M508_CAMERA *camera;
    int i;
    camera = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M508_CAMERA), HU_MEMNUM_OVL);
    camera->cameraBit = cameraBit;
    for(i=0; i<3; i++) {
        view = &camera->view[i];
        view->center.x = 0;
        view->center.y = 0;
        view->center.z = 0;
        view->rot.x = 0;
        view->rot.y = 0;
        view->rot.z = 0;
        view->zoom = 0;
    }
    camera->process = HuPrcChildCreate(fn_1_8918, 0x1000, 0x2000, 0, HuPrcCurrentGet());
    camera->process->property = camera;
    camera->debugF = 0;
    Hu3DCameraCreate(cameraBit);
    fn_1_95D8(camera, 30, 10, 8000, 1.2f);
    fn_1_9578(camera, 0, 0, 640, 480, 0, 1);
    fn_1_9628(camera, 0, 0, 640, 480);
    camera->mode = 2;
    return camera;
}

void fn_1_88E0(M508_CAMERA *camera)
{
    HuPrcKill(camera->process);
    HuMemDirectFree(camera);
}

void fn_1_8918(void)
{
    M508_CAMERA *camera = HuPrcCurrentGet()->property;
    while(camera->mode != 3) {
        lbl_1_data_0[camera->mode](camera);
    }
    HuPrcEnd();
}

void fn_1_897C(M508_CAMERA *camera)
{
    M508_CAMERAVIEW *view;
    int i;
    for(i=0; i<3; i++) {
        view = &camera->view[i];
        view->eye.x = view->center.x+(view->zoom*(HuSin(view->rot.y)*HuCos(view->rot.x)));
        view->eye.y = view->center.y+(view->zoom*(-HuSin(view->rot.x)));
        view->eye.z = view->center.z+(view->zoom*(HuCos(view->rot.y)*HuCos(view->rot.x)));
        view->up.x = HuSin(view->rot.y)*HuSin(view->rot.x);
        view->up.y = HuCos(view->rot.x);
        view->up.z = HuCos(view->rot.y)*HuSin(view->rot.x);
    }
}

void fn_1_8BF4(M508_CAMERA *camera)
{
    M508_CAMERAVIEW *view;
    if(camera->mode != 2) {
        view = &camera->view[0];
        Hu3DCameraPosSet(camera->cameraBit,
            view->eye.x, view->eye.y, view->eye.z,
            view->up.x, view->up.y, view->up.z,
            view->center.x, view->center.y, view->center.z);
    }
}

#define M508_SLEEP_MODECHG(tick) \
do { \
    int mode; \
    int i; \
    int num; \
    num = tick; \
    for(i=0; i<num; i++) { \
        mode = ((M508_CAMERA *)HuPrcCurrentGet()->property)->mode; \
        fn_1_8BF4(HuPrcCurrentGet()->property); \
        HuPrcVSleep(); \
        if(mode != ((M508_CAMERA *)HuPrcCurrentGet()->property)->mode) { \
            return; \
        } \
    } \
} while(0)

void fn_1_8C64(M508_CAMERA *camera)
{
    camera->mode = 2;
}

void fn_1_8C70(M508_CAMERA *camera)
{
    while(1) {
        M508_SLEEP_MODECHG(1);
    }
}

void fn_1_8D24(M508_CAMERA *camera)
{
    camera->mode = 0;
}

void fn_1_8D30(M508_CAMERA *camera)
{
    while(1) {
        fn_1_96BC(camera);
        fn_1_9B38(camera);
        M508_SLEEP_MODECHG(1);
    }
}

int fn_1_8DF8(M508_CAMERA *camera)
{
    return (camera->mode != 0) ? 1 : 0;
}

void fn_1_8E28(M508_CAMERA *camera, HuVecF *center, HuVecF *rot, float *zoom, int speed)
{
    M508_CAMERAVIEW *view = &camera->view[0];
    M508_CAMERAVIEW *view2 = &camera->view[1];
    M508_CAMERAVIEW *view3 = &camera->view[2];
    *view2 = *view;
    *view3 = *view;
    if(center != NULL) {
        view3->center = *center;
    }
    if(rot != NULL) {
        view3->rot = *rot;
    }
    if(zoom != NULL) {
        view3->zoom = *zoom;
    }
    fn_1_897C(camera);
    camera->moveSpeed = speed;
    if(speed > 0) {
        camera->mode = 1;
    } else {
        *view = *view3;
        camera->mode = 0;
    }
}

void fn_1_926C(M508_CAMERA *camera)
{
    M508_CAMERAVIEW *view = &camera->view[0];
    M508_CAMERAVIEW *view2 = &camera->view[1];
    M508_CAMERAVIEW *view3 = &camera->view[2];
    float step = 1.0f/camera->moveSpeed;
    float t = 0;
    while(1) {
        float s = HuSin(90*t);
        s = s*s;
        view->center.x = view2->center.x+(s*(view3->center.x-view2->center.x));
        view->center.y = view2->center.y+(s*(view3->center.y-view2->center.y));
        view->center.z = view2->center.z+(s*(view3->center.z-view2->center.z));
        view->eye.x = view2->eye.x+(s*(view3->eye.x-view2->eye.x));
        view->eye.y = view2->eye.y+(s*(view3->eye.y-view2->eye.y));
        view->eye.z = view2->eye.z+(s*(view3->eye.z-view2->eye.z));
        view->up.x = view2->up.x+(s*(view3->up.x-view2->up.x));
        view->up.y = view2->up.y+(s*(view3->up.y-view2->up.y));
        view->up.z = view2->up.z+(s*(view3->up.z-view2->up.z));
        fn_1_96BC(camera);
        fn_1_9B38(camera);
        t += step;
        if(t >= 1.0f) {
            break;
        }
        M508_SLEEP_MODECHG(1);
    }
    *view = *view3;
    camera->mode = 0;
}

void fn_1_9578(M508_CAMERA *camera, float vpX, float vpY, float vpW, float vpH, float vpNearZ, float vpFarZ)
{
    Hu3DCameraViewportSet(camera->cameraBit, vpX, vpY, vpW, vpH, vpNearZ, vpFarZ);
}

void fn_1_95D8(M508_CAMERA *camera, float fov, float near, float far, float aspect)
{
    Hu3DCameraPerspectiveSet(camera->cameraBit, fov, near, far, aspect);
}

void fn_1_9628(M508_CAMERA *camera, float scissorX, float scissorY, float scissorW, float scissorH)
{
    Hu3DCameraScissorSet(camera->cameraBit, scissorX, scissorY, scissorW, scissorH);
}

void fn_1_96BC(M508_CAMERA *camera)
{
    M508_CAMERAVIEW *view;
    M508_CAMERAVIEW *viewLoop;
    int i;
    if(camera->debugF != 0 && (HuPadBtn[0] & PAD_BUTTON_Y) != 0) {
        view = &camera->view[0];
        view->center.x += 0.1f*HuPadSubStkX[0];
        view->center.z -= 0.02f*HuPadSubStkY[0];
        view->rot.y -= 0.1f*HuPadStkX[0];
        view->rot.x += 0.1f*HuPadStkY[0];
        view->zoom += 0.1f*HuPadTrigL[0];
        view->zoom -= 0.1f*HuPadTrigR[0];
        for(i=0; i<3; i++) {
            viewLoop = &camera->view[i];
            viewLoop->eye.x = viewLoop->center.x+(viewLoop->zoom*(HuSin(viewLoop->rot.y)*HuCos(viewLoop->rot.x)));
            viewLoop->eye.y = viewLoop->center.y+(viewLoop->zoom*(-HuSin(viewLoop->rot.x)));
            viewLoop->eye.z = viewLoop->center.z+(viewLoop->zoom*(HuCos(viewLoop->rot.y)*HuCos(viewLoop->rot.x)));
            viewLoop->up.x = HuSin(viewLoop->rot.y)*HuSin(viewLoop->rot.x);
            viewLoop->up.y = HuCos(viewLoop->rot.x);
            viewLoop->up.z = HuCos(viewLoop->rot.y)*HuSin(viewLoop->rot.x);
        }
    }
}

void fn_1_9B38(M508_CAMERA *camera)
{
}

void fn_1_9B3C(int time, int waitF)
{
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, time);
    while(waitF && WipeCheckEnd()) {
        HuPrcVSleep();
    }
}

void fn_1_9B98(int time, int waitF)
{
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, time);
    while(waitF && WipeCheckEnd()) {
        HuPrcVSleep();
    }
}

void fn_1_9BF4(int time)
{
    GAMEMESID mesId = GameMesCreate(GAMEMES_MES_MG, GAMEMES_MG_TYPE_START);
    int i;
    if(time == -1) {
        while(GameMesStatGet(mesId)) {
            HuPrcVSleep();
        }
    } else {
        for(i=0; i<time; i++) {
            HuPrcVSleep();
        }
    }
}

void fn_1_9C80(int time)
{
    GAMEMESID mesId = GameMesCreate(GAMEMES_MES_MG, GAMEMES_MG_TYPE_FINISH);
    int i;
    if(time == -1) {
        while(GameMesStatGet(mesId)) {
            HuPrcVSleep();
        }
    } else {
        for(i=0; i<time; i++) {
            HuPrcVSleep();
        }
    }
}

float fn_1_9D0C(float start, float end, float t)
{
    float angleDiff;
    float result;
    angleDiff = fmod(end-start, 360);
    if(angleDiff < 0) {
        angleDiff += 360;
    }
    if(angleDiff > 180) {
        angleDiff -= 360;
    }
    result = fmod(start+(angleDiff*t), 360);
    if(result < 0) {
        result += 360;
    }
    return result;
}

M508_WINDOW *fn_1_9E10(int w, int h)
{
    M508_WINDOW *win = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M508_WINDOW), HU_MEMNUM_OVL);
    win->process = HuPrcChildCreate(fn_1_9EF8, 0x1000, 0x2000, 0, HuPrcCurrentGet());
    win->process->property = win;
    win->winId = HuWinExCreateFrame(0, 0, w, h, -1, 1);
    return win;
}

void fn_1_9EB8(M508_WINDOW *win)
{
    HuWinKill(win->winId);
    HuPrcKill(win->process);
    HuMemDirectFree(win);
}

void fn_1_9EF8(void)
{
    while(1) {
        HuPrcVSleep();
    }
}

void fn_1_9F0C(M508_WINDOW *win, float x, float y)
{
    HuWinPosSet(win->winId, win->posX = x, win->posY = y);
}

void fn_1_9F54(M508_WINDOW *win, float *x, float *y)
{
    *x = win->posX;
    *y = win->posY;
}

void fn_1_9F68(M508_WINDOW *win, u32 mess)
{
    HuWinMesSet(win->winId, mess);
}

void fn_1_9FA0(M508_WINDOW *win)
{
    HuWinDispOn(win->winId);
    win->dispF = 1;
}

void fn_1_9FD8(M508_WINDOW *win)
{
    HuWinDispOff(win->winId);
    win->dispF = 0;
}

void fn_1_A010(M508_WINDOW *win, int col)
{
    HuWinMesColSet(win->winId, col);
}

void fn_1_A04C(M508_WINDOW *win, s16 speed)
{
    HuWinMesSpeedSet(win->winId, speed);
}

void fn_1_A084(M508_WINDOW *win)
{
    HuWinMesWait(win->winId);
}

void fn_1_A0B4(M508_WINDOW *win)
{
    HuWinExOpen(win->winId);
}

void fn_1_A0E4(M508_WINDOW *win)
{
    HuWinExClose(win->winId);
}

void fn_1_A114(M508_WINDOW *win, float x, float y)
{
    HuWinScaleSet(win->winId, x, y);
}
