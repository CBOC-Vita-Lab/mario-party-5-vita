#define M511_REAL_MATH
#include <math.h>
#include "REL/m579Dll.h"
#include "game/data.h"

extern "C" void fn_1_9668(HuVecF *pos, int seId); // camera.cpp (extern "C": otherwise unresolved C++-mangled name)

void fn_1_E9BC(m579::CPlayer *p, Mtx mtx); // player.cpp

extern "C" {
// fishman.cpp
void fn_1_7B4C(m579::CFishMan *self);
int fn_1_7CD8(m579::CFishMan *self, HuVecF *pull);
void fn_1_84EC(m579::CFishMan *self, HuVecF *force, int hooked);
}

void fn_1_112C4(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_11678(void);
void fn_1_11748(void);
void fn_1_12CDC(m579::CFishMan *line);
void fn_1_13678(m579::CFishMan *line, Mtx mtx);
static void fn_1_14098(CLinkList<m579::CFishMan> *list, void (*func)(m579::CFishMan *));
static void fn_1_140F8(m579::CFishMan *begin, CLinkNodeBase *end, void (*func)(m579::CFishMan *));

static HuVecF lbl_1_bss_AE0[20][8];
static ANIMDATA *lbl_1_bss_1260[4];
static u8 lbl_1_bss_1270;
static CLinkList<m579::CFishMan> lbl_1_bss_1280;

static s32 lbl_1_data_554[12] = { 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3 };
static float lbl_1_data_584[9] = {
    -0.15f, -0.025000006f, 0.099999994f, 0.225f, 0.35f, 0.475f, 0.6f, 0.725f, 0.85f,
};

static const HuVecF lbl_1_rodata_658 = { 0.0f, 1.0f, 0.0f };
static const HuVecF lbl_1_rodata_6A8 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_6B4 = { 0.0f, 1.0f, 0.0f };
static const HuVecF lbl_1_rodata_6E8 = { 0.0f, 0.0f, 0.0f };

// VARS OK: fn_1_10C84/110B4/11140 (CFishLine ctor, dtor, singleton helper) and fn_1_11E2C/13168/13678 differ from the
// target only by cross-unit symbol names (ms_pointer, vtable, fn_1_9668 / fn_1_E9BC C++-mangled names); fn_1_11E2C
// additionally has the fmuls operand order of "randomMantissa() * 120.0f" swapped (same value).
// fn_1_12CDC differs only in the stack offsets of its four HuVecF locals (STRUCT OK).
m579::CFishLine::CFishLine()
{
    int j;
    int i;
    int k;
    int n;
    lbl_1_bss_1270 = 0;
    lbl_1_bss_1260[0] = HuSprAnimRead(HuDataSelHeapReadNum(0x85000E, 0x10000000, HEAP_MODEL));
    lbl_1_bss_1260[1] = HuSprAnimRead(HuDataSelHeapReadNum(0x85000F, 0x10000000, HEAP_MODEL));
    lbl_1_bss_1260[2] = HuSprAnimRead(HuDataSelHeapReadNum(0x850010, 0x10000000, HEAP_MODEL));
    lbl_1_bss_1260[3] = HuSprAnimRead(HuDataSelHeapReadNum(0x850011, 0x10000000, HEAP_MODEL));
    for (n = 0; n < 4; n++) {
        HuSprAnimLock(lbl_1_bss_1260[n]);
    }
    for (i = 0; i < 20; i++) {
        float radius = 0.25f * (float)(24 - i);
        for (j = 0; j < 8; j++) {
            lbl_1_bss_AE0[i][j].x = radius * cos((M_PI * (double)(j * 45)) / 180.0);
            lbl_1_bss_AE0[i][j].y = 0.0f;
            lbl_1_bss_AE0[i][j].z = radius * sin((M_PI * (double)(j * 45)) / 180.0);
        }
    }
    for (k = 0; k < 12; k++) {
        HuVecF pos;
        float ang = 15.0f + 30.0f * (float)k;
        pos.x = 540.0 * cos((M_PI * (double)ang) / 180.0);
        pos.y = 0.0f;
        pos.z = 540.0 * sin((M_PI * (double)ang) / 180.0);
        new CFishMan(&pos, k, -ang - 90.0f);
    }
}

m579::CFishLine::~CFishLine()
{
    int i;
    fn_1_11678();
    for (i = 0; i < 4; i++) {
        HuSprAnimKill(lbl_1_bss_1260[i]);
    }
}

void m579::CFishLine::on_update()
{
    fn_1_11748();
}

// NONMATCHING: same logic as fn_1_11264 (clear phase bit; phase 2 sets lbl_1_bss_1270, phase 3 clears it); the
// original's empty cases compile to a bare "cmpwi 5; b end" tail, ours emits one extra beq (0x64 vs 0x60 bytes).
void m579::CFishLine::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 2:
        lbl_1_bss_1270 = 1;
        break;
    case 3:
        lbl_1_bss_1270 = 0;
        break;
    case 0:
    case 1:
        break;
    case 5:
        break;
    }
}

void fn_1_112C4(HU3DMODEL *modelP, Mtx *mtx)
{
    m579::CFishMan *line = (m579::CFishMan *)modelP->hookData;
    fn_1_13678(line, *mtx);
}

// NONMATCHING: logic identical to fn_1_11308 (STRUCT-equivalent); the original keeps the model id in r30 without
// sign extension and re-extends it (extsh) at every use, ours (s16 local) is 4 bytes shorter (0x2AC vs 0x2B0).
m579::CFishMan::CFishMan(HuVecF *pos, int idx, float angle)
    : m_pos(*pos)
{
    int i;
    m_idx = idx;
    m_angle = angle;
    m_active = 0;
    m_hold = 0;
    m_flag1E = 0;
    m_flag1F = 0;
    m_flag20 = 0;
    m_flag444 = 0;
    m_flag445 = 0;
    m_len = 600.0f;
    m_kind = 8;
    m_timer = 0;
    m_count = 0xF0;
    m_swing = 0.0f;
    m_swingTarget = 2.0f;
    m_x788 = 0.0f;
    m_x78C = 40.0f;
    m_player = 0;
    m_fish = 0;
    lbl_1_bss_1280.InsertBack(this);
    s16 id = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_112C4);
    m_hook = id;
    HU3DMODEL *modelP = &Hu3DData[id];
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    modelP->hookData = this;
    m_rand = CRandom::irandom();
    fn_1_7B4C(this);
    for (i = 0; i < 20; i++) {
        m_swayAng[i] = 0.0f;
        PSMTXIdentity(m_mtx[i]);
    }
    m_axis.x = 1.0f;
    m_axis.y = 0.0f;
    m_axis.z = 0.0f;
    m_base.x = 0.0f;
    m_base.y = 0.0f;
    m_base.z = 0.0f;
    m_basePrev.x = 0.0f;
    m_basePrev.y = 0.0f;
    m_basePrev.z = 0.0f;
}

m579::CFishMan::~CFishMan()
{
    Hu3DModelKill(m_hook);
}

void fn_1_11678(void)
{
    while (!lbl_1_bss_1280.IsEmpty()) {
        m579::CFishMan *line = lbl_1_bss_1280.Last();
        delete line;
    }
}

void fn_1_11748(void)
{
    fn_1_14098(&lbl_1_bss_1280, fn_1_12CDC);
}

// nearest free line within 70 units of pos (the last match wins)
m579::CFishMan *fn_1_11778(HuVecF *pos)
{
    m579::CFishMan *found = 0;
    m579::CFishMan *p = lbl_1_bss_1280.Begin();
    m579::CFishMan *end = lbl_1_bss_1280.End();
    for (; p != end; p = p->next()) {
        float dx = p->m_pos.x - pos->x;
        float dz = p->m_pos.z - pos->z;
        if (p->m_active == 0 && dx * dx + dz * dz < 4900.0f) {
            found = p;
        }
    }
    return found;
}

// is a line with something on it (kind < 8) free within 70 units of pos
bool fn_1_11844(HuVecF *pos)
{
    m579::CFishMan *p = lbl_1_bss_1280.Begin();
    m579::CFishMan *end = lbl_1_bss_1280.End();
    for (; p != end; p = p->next()) {
        if (p->m_kind < 8 && p->m_active == 0) {
            float dx = p->m_pos.x - pos->x;
            float dz = p->m_pos.z - pos->z;
            if (dx * dx + dz * dz < 4900.0f) {
                return true;
            }
        }
    }
    return false;
}

// is there a line with the big fish on it
bool fn_1_1191C(void)
{
    m579::CFishMan *p = lbl_1_bss_1280.Begin();
    m579::CFishMan *end = lbl_1_bss_1280.End();
    for (; p != end; p = p->next()) {
        if (p->m_kind == 7) {
            return true;
        }
    }
    return false;
}

// nearest free line that has something on it
m579::CFishMan *fn_1_11990(HuVecF *pos)
{
    m579::CFishMan *found = 0;
    m579::CFishMan *p = lbl_1_bss_1280.Begin();
    m579::CFishMan *end = lbl_1_bss_1280.End();
    float best = 2000.0f;
    for (; p != end; p = p->next()) {
        if (p->m_kind < 8 && p->m_active == 0) {
            float dx = p->m_pos.x - pos->x;
            float dz = p->m_pos.z - pos->z;
            float dist = sqrt(dx * dx + dz * dz);
            if (dist < best) {
                best = dist;
                found = p;
            }
        }
    }
    return found;
}

float fn_1_11C34(m579::CFishMan *line, HuVecF *pos)
{
    float dx = line->m_pos.x - pos->x;
    float dz = line->m_pos.z - pos->z;
    return sqrt(dx * dx + dz * dz);
}

static inline bool fn_hasKind7()
{
    m579::CFishMan *p;
    m579::CFishMan *end;
    for (p = lbl_1_bss_1280.Begin(), end = lbl_1_bss_1280.End(); p != end; p = p->next()) {
        if (p->m_kind == 7) {
            return true;
        }
    }
    return false;
}

// bite logic: picks the swing target of the rod and (when idle) makes a fish bite
void fn_1_11E2C(m579::CFishMan *line)
{
    if (line->m_hold != 0) {
        if (line->m_flag1E == 0) {
            line->m_flag1E = 1;
            line->m_swingTarget = 15.0f;
        } else {
            line->m_swingTarget = line->m_swingTarget + 0.2f * (1.0f - line->m_swingTarget);
        }
        line->m_tick++;
        return;
    }
    if (--line->m_timer < 0) {
        line->m_kind = 8;
    }
    switch (line->m_kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        if ((CRandom::irandom() & 7) == 0) {
            line->m_swingTarget = 4.0f;
            break;
        }
        line->m_swingTarget = line->m_swingTarget + 0.1f * (3.2f - line->m_swingTarget);
        break;
    case 7:
        if ((CRandom::irandom() & 7) == 0) {
            line->m_swingTarget = 5.0f;
            break;
        }
        line->m_swingTarget = line->m_swingTarget + 0.1f * (4.0f - line->m_swingTarget);
        break;
    default:
        if (line->m_flag[29] != 0) {
            line->m_swingTarget = 2.0 + 0.5 * sin((3.141592653589793 * (double)(360.0f * ((float)(line->m_rand & 0xFF) / 255.0f))) / 180.0);
        } else {
            line->m_swingTarget = line->m_swingTarget + 0.1f * (2.0f - line->m_swingTarget);
        }
        if (lbl_1_bss_1270 != 0 && line->m_active == 0 && line->m_flag[29] != 0) {
            if ((float)line->m_count++ > 300.0f && (CRandom::irandom() & 0x1FF) == 0) {
                int kind = CRandom::irandom() & 7;
                if (kind == 7) {
                    if (fn_hasKind7()) {
                        kind = 0;
                    }
                }
                line->m_kind = kind;
                line->m_timer = 300.0f + CRandom::randomMantissa() * 120.0f;
                line->m_count = 0;
                fn_1_9668(&line->m_pos, 0x95C);
            }
        }
        break;
    }
}

// sway angles of the rod joints from the bend of the rod
void fn_1_121CC(m579::CFishMan *line)
{
    HuVecF local;
    Mtx inv;
    int i;
    PSMTXTranspose(line->m_mtx[2], inv);
    PSMTXMultVec(inv, &line->m_tip, &local);
    PSVECCrossProduct(&lbl_1_rodata_658, &local, &line->m_axis);
    line->m_swing = line->m_swing + 0.1f * (line->m_swingTarget - line->m_swing);
    float len2 = local.x * local.x + local.z * local.z;
    float amp = line->m_swing * sqrt(len2);
    for (i = 1; i < 20; i++) {
        float val = 0.0003 * amp * (1.0f + 1.1f * (float)i);
        line->m_swayAng[i] = val;
    }
}

void fn_1_1246C(m579::CFishMan *line)
{
    HuVecF force;
    HuVecF local;
    Mtx inv;
    int i;
    int hooked;
    fn_1_11E2C(line);
    line->m_x78C = line->m_x78C + 0.2f * (30.0 - line->m_x78C);
    if (line->m_flag445 != 0) {
        float bx = line->m_base.x;
        float bz = line->m_base.z;
        float dist = sqrtf(bx * bx + bz * bz);
        if (dist > 370.0000047683716) {
            line->m_len = line->m_len - 16.666666f;
            if (line->m_len < 100.0f) {
                line->m_len = 100.0f;
            }
        } else {
            line->m_len += 50.0f;
            if (line->m_len > 600.0f) {
                line->m_len = 600.0f;
            }
        }
    }
    if (line->m_hold != 0) {
        line->m_x788 = 20.0f;
        line->m_flag1F = 0;
        line->m_flag20 = 0;
    } else {
        line->m_x788 *= 0.95;
        if (line->m_flag1F == 0) {
            line->m_flag20 = 1;
        } else {
            line->m_flag20 = 0;
        }
        line->m_flag1F = 1;
    }
    if (line->m_flag444 != 0) {
        if (line->m_flag445 == 0) {
            line->m_flag445 = 1;
            line->m_basePrev.x = line->m_base.x;
            line->m_basePrev.y = line->m_base.y;
            line->m_basePrev.z = line->m_base.z;
        }
        if (line->m_flag20 != 0) {
            force.x = 0.0f;
            force.y = 0.0f;
            force.z = 0.0f;
        } else {
            PSVECSubtract(&line->m_base, &line->m_basePrev, &force);
        }
        hooked = fn_1_7CD8(line, &force);
        fn_1_84EC(line, &force, hooked);
        line->m_basePrev.x = line->m_base.x;
        line->m_basePrev.y = line->m_base.y;
        line->m_basePrev.z = line->m_base.z;
        PSMTXTranspose(line->m_mtx[2], inv);
        PSMTXMultVec(inv, &line->m_tip, &local);
        PSVECCrossProduct(&lbl_1_rodata_658, &local, &line->m_axis);
        line->m_swing = line->m_swing + 0.1f * (line->m_swingTarget - line->m_swing);
        float val;
        float len2 = local.x * local.x + local.z * local.z;
        float amp = line->m_swing * sqrt(len2);
        for (i = 1; i < 20; i++) {
            val = 0.0003 * amp * (1.0f + 1.1f * (float)i);
            line->m_swayAng[i] = val;
        }
    }
}

// keeps the jumping fish on the end of the line
void fn_1_12A88(m579::CFishMan *line)
{
    if (line->m_fish != 0) {
        HuVecF p;
        HuVecF rot = lbl_1_rodata_6A8;
        float nx;
        float nz;
        float v;
        float t;
        float dot;
        PSVECAdd(&line->m_base, &line->m_tip, &p);
        nx = -line->m_tip.x;
        nz = -line->m_tip.z;
        if (nx != 0.0f || nz != 0.0f) {
            HuVecF up = lbl_1_rodata_6B4;
            HuVecF dir = line->m_tip;
            PSVECNormalize(&up, &up);
            PSVECNormalize(&dir, &dir);
            dot = PSVECDotProduct(&up, &dir);
            t = -90.0 + 180.0 * (acos(dot) / 3.141592653589793);
            rot.x = -t;
            line->m_fishAngle = rot.y = (float)(180.0 * (atan2((double)nx, (double)nz) / 3.141592653589793));
        } else {
            if (nz > 0.0f) {
                v = 90.0f;
            } else {
                v = -90.0f;
            }
            rot.x = v;
            rot.y = line->m_fishAngle;
        }
        m579::CPuku *fish = line->m_fish;
        fish->m_pos.x = p.x;
        fish->m_pos.y = p.y;
        fish->m_pos.z = p.z;
        fish->m_rot.x = rot.x;
        fish->m_rot.y = rot.y;
        fish->m_rot.z = rot.z;
        fish->m_rot.z = 0.0f;
    }
}

void fn_1_12CDC(m579::CFishMan *line)
{
    fn_1_1246C(line);
    if (line->m_fish != 0) {
        HuVecF p;
        HuVecF rot = lbl_1_rodata_6A8;
        float nx;
        float nz;
        float v;
        float t;
        float dot;
        PSVECAdd(&line->m_base, &line->m_tip, &p);
        nx = -line->m_tip.x;
        nz = -line->m_tip.z;
        if (nx != 0.0f || nz != 0.0f) {
            HuVecF up = lbl_1_rodata_6B4;
            HuVecF dir = line->m_tip;
            PSVECNormalize(&up, &up);
            PSVECNormalize(&dir, &dir);
            dot = PSVECDotProduct(&up, &dir);
            t = -90.0 + 180.0 * (acos(dot) / 3.141592653589793);
            rot.x = -t;
            line->m_fishAngle = rot.y = (float)(180.0 * (atan2((double)nx, (double)nz) / 3.141592653589793));
        } else {
            if (nz > 0.0f) {
                v = 90.0f;
            } else {
                v = -90.0f;
            }
            rot.x = v;
            rot.y = line->m_fishAngle;
        }
        m579::CPuku *fish = line->m_fish;
        fish->m_pos.x = p.x;
        fish->m_pos.y = p.y;
        fish->m_pos.z = p.z;
        fish->m_rot.x = rot.x;
        fish->m_rot.y = rot.y;
        fish->m_rot.z = rot.z;
        fish->m_rot.z = 0.0f;
    }
}

// TEV setup for the line (vertex color only)
void fn_1_12F38(void)
{
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
}

// TEV setup for the rod (textured)
void fn_1_13014(m579::CFishMan *, int idx)
{
    Mtx m;
    HuSprTexLoad(lbl_1_bss_1260[idx], 0, 0, GX_REPEAT, GX_CLAMP, GX_LINEAR);
    PSMTXIdentity(m);
    GXLoadTexMtxImm(m, 0x1E, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x1E, GX_FALSE, 0x7D);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetChanCtrl(GX_COLOR_NULL, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
}

// joint matrices of the rod
void fn_1_13168(m579::CFishMan *line)
{
    Qtrn q;
    Mtx base;
    Mtx rotX;
    Mtx rotY;
    Mtx jm;
    int i;
    if (line->m_hold != 0) {
        fn_1_E9BC(line->m_player, base);
    } else {
        PSMTXRotRad(rotY, 'y', 0.017453292f * line->m_angle);
        PSMTXRotRad(rotX, 'x', 0.017453292f * (line->m_x78C + line->m_x788));
        PSMTXConcat(rotY, rotX, base);
        PSMTXTransApply(base, base, line->m_pos.x, line->m_pos.y, line->m_pos.z);
    }
    for (i = 0; i < 20; i++) {
        if (i == 0) {
            PSMTXCopy(base, line->m_mtx[i]);
        } else {
            C_QUATRotAxisRad(&q, &line->m_axis, (float)((3.141592653589793 * (double)line->m_swayAng[i]) / 180.0));
            PSMTXQuat(jm, &q);
            PSMTXTransApply(jm, jm, 0.0f, 20.0f, 0.0f);
            PSMTXConcat(line->m_mtx[i - 1], jm, line->m_mtx[i]);
        }
    }
}

// draws the line: 30 nodes, hits the water surface at y = -150
void fn_1_132F4(m579::CFishMan *line, HuVecF *off)
{
    int i;
    GXSetLineWidth(6, GX_TO_ZERO);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 30);
    for (i = 0; i < 30; i++) {
        float x = line->m_node[i].x + off->x;
        float y = line->m_node[i].y + off->y;
        float z = line->m_node[i].z + off->z;
        double dist = sqrt(x * x + z * z);
        if (dist > 500.0 && dist < 800.0 && y < 5.0f) {
            line->m_node[i].y -= 5.0f + off->y;
            y = 5.0f;
        }
        if (y < -150.0) {
            line->m_flag[i] = 1;
        } else {
            line->m_flag[i] = 0;
        }
        GXPosition3f32(x, y, z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    }
}

void fn_1_13678(m579::CFishMan *line, Mtx mtx)
{
    HuVecF pts[20][8];
    Mtx texMtx;
    int i;
    int j;
    GXLoadPosMtxImm(mtx, 0);
    fn_1_13168(line);
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 8; j++) {
            PSMTXMultVec(line->m_mtx[i], &lbl_1_bss_AE0[i][j], &pts[i][j]);
        }
    }
    fn_1_13014(line, lbl_1_data_554[line->m_idx]);
    for (i = 0; i < 19; i++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 18);
        for (j = 0; j < 9; j++) {
            int t = j & 7;
            GXPosition3f32(pts[i + 1][t].x, pts[i + 1][t].y, pts[i + 1][t].z);
            GXTexCoord2f32(lbl_1_data_584[j], (float)(20 - (i + 1)) / 20.0f);
            GXPosition3f32(pts[i][t].x, pts[i][t].y, pts[i][t].z);
            GXTexCoord2f32(lbl_1_data_584[j], (float)(20 - i) / 20.0f);
        }
    }
    PSMTXMultVec(line->m_mtx[19], &lbl_1_rodata_6E8, &line->m_base);
    fn_1_12F38();
    fn_1_132F4(line, &line->m_base);
    line->m_flag444 = 1;
}

// the player takes the line: attach a jumping fish of the right size
void fn_1_13FE0(m579::CFishMan *line)
{
    if (line->m_kind > 7) {
        line->m_fish = 0;
        return;
    }
    int big = 1;
    if (line->m_kind < 7) {
        big = 0;
    }
    line->m_fish = m579::fn_1_62B4(line, big);
}

// the player lets the line go: the fish jumps away
void fn_1_1404C(m579::CFishMan *line, u8 mode)
{
    if (line->m_fish != 0) {
        line->m_fish->setJump(mode);
        line->m_fish = 0;
    }
}

static void fn_1_14098(CLinkList<m579::CFishMan> *list, void (*func)(m579::CFishMan *))
{
    fn_1_140F8(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

static void fn_1_140F8(m579::CFishMan *begin, CLinkNodeBase *end, void (*func)(m579::CFishMan *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = begin->next();
    }
}
