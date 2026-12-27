#include "REL/m509Dll.h"
#include "game/audio.h"
#include "game/gamework.h"
#include <dolphin/gx.h>

extern u8 lbl_1_data_210[]; // maze_data.cpp: 64 layouts of 0xC0 bytes

MG_SPEC m509::CMaze *CSingleton<m509::CMaze>::ms_pointer MG_SPEC_INIT;
MG_SPEC m509::CMazeGen *CSingleton<m509::CMazeGen>::ms_pointer MG_SPEC_INIT;

static void fn_1_785C(HU3DMODEL *model, Mtx *mtx);
static void fn_1_78AC(HU3DMODEL *model, Mtx *mtx);

m509::CMaze::CMaze()
{
    int i;
    int j;
    int k;
    m_seed = m_seedSaved = 0x368B9170ULL;
    m_step = 0;
    m_alpha = 0;
    m_frame = 0;
    m_timer = 0;
    m_reachFlag = 0;
    m_changed = 0;
    m_hookBg = Hu3DHookFuncCreate(fn_1_785C);
    Hu3DModelLayerSet(m_hookBg, 3);
    Hu3DModelCameraSet(m_hookBg, 1);
    m_hookFg = Hu3DHookFuncCreate(fn_1_78AC);
    Hu3DModelLayerSet(m_hookFg, 4);
    Hu3DModelCameraSet(m_hookFg, 1);
    for (j = 0; j < 12; j++) {
        for (i = 0; i < 16; i++) {
            m_cell[i][j].m_wall = 0;
            m_cell[i][j].m_flag = 0;
            m_cell[i][j].m_riseI = 0;
            m_cell[i][j].m_riseJ = 0;
            m_cell[i][j].m_bright = 0;
        }
    }
    for (k = 0; k < 3; k++) {
        m_walker[k].m_done = 1;
    }
    m_seHandle = HuAudFXPlay(0x690);
}

m509::CMaze::~CMaze()
{
    Hu3DModelKill(m_hookBg);
    Hu3DModelKill(m_hookFg);
}

void m509::CMaze::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 3:
        HuAudFXStop(m_seHandle);
        m_seHandle = -1;
        break;
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    }
}

void m509::CMaze::on_update()
{
    int i;
    int j;
    int b;
    int dec;
    m_seHandle >= 0;
    if ((m_frame & 1) == 0) {
        m_seedSaved = m_seed;
    }
    if (m_reachFlag != 0) {
        updateReach();
    }
    for (j = 0; j < 12; j++) {
        for (i = 0; i < 16; i++) {
            m_cell[i][j].m_flag &= 0xEF;
            if (m_cell[i][j].m_flag & 0x80) {
                b = (u8)m_cell[i][j].m_bright + 0x10;
                if (b > 0xFF) {
                    m_cell[i][j].m_flag &= 0x7F;
                    b = 0xFF;
                }
                m_cell[i][j].m_bright = b;
            } else {
                b = m_cell[i][j].m_bright;
                if (b != 0) {
                    if (m_reachFlag != 0) {
                        dec = 8;
                    } else {
                        dec = 2;
                    }
                    b = b - dec;
                    if (b < 0) {
                        b = 0;
                    }
                    m_cell[i][j].m_bright = b;
                }
            }
        }
    }
    switch (m_step) {
    case 0:
        if ((float)m_frame > 150.0f) {
            m_step++;
            HuAudFXPlayVol(0x68F, 0x48);
        }
        m_alpha = 0xC0;
        break;
    case 1:
        if ((float)m_frame > 156.0f) {
            m_step++;
            HuAudFXPlayVol(0x68F, 0x48);
        }
        m_alpha = (192.0f * ((float)m_frame - 150.0f)) / 6.0;
        break;
    case 2:
        if ((float)m_frame > 162.0f) {
            m_step++;
        }
        m_alpha = (192.0f * ((float)m_frame - 156.0f)) / 6.0;
        break;
    case 3:
        if ((float)m_frame > 174.0f) {
            m_step++;
            HuAudFXPlayVol(0x68F, 0x48);
        }
        m_alpha = 0xC0;
        break;
    case 4:
        if ((float)m_frame > 180.0f) {
            m_step++;
        }
        m_alpha = (192.0f * ((float)m_frame - 174.0f)) / 6.0;
        break;
    case 5:
        m_alpha = 0;
        resetGrid();
        m_step++;
        break;
    case 6:
        break;
    }
    if (m_step < 5) {
        updateWalls(m_step);
    }
    m_frame++;
    if (m_timer > 0) {
        m_timer--;
    }
}

void m509::CMaze::resetGrid()
{
    int i;
    int j;
    for (j = 0; j < 12; j++) {
        for (i = 0; i < 16; i++) {
            m_cell[i][j].m_wall = 0;
            m_cell[i][j].m_flag = 0;
            m_cell[i][j].m_riseI = 0;
            m_cell[i][j].m_riseJ = 0;
            m_cell[i][j].m_bright = 0;
        }
    }
    for (i = 0; i < 15; i++) {
        m_cell[i][0].m_wall |= 0x40;
        m_cell[i][11].m_wall |= 0x40;
    }
    for (j = 0; j < 11; j++) {
        m_cell[0][j].m_wall |= 0x80;
        m_cell[15][j].m_wall |= 0x80;
    }
    m_timer = 0x14;
}

bool m509::CMaze::blockedJm(int dir, int i, int j)
{
    if (j <= 0) {
        return true;
    }
    switch (dir) {
    case 0:
        if (m_cell[i][j].m_wall & 0x40) {
            return true;
        }
        if (i > 0 && (m_cell[i - 1][j].m_wall & 0x40)) {
            return true;
        }
        break;
    case 2:
        if (m_cell[i][j].m_wall & 0x80) {
            return true;
        }
        if (m_cell[i][j - 1].m_wall & 0x80) {
            return true;
        }
        break;
    case 3:
        if (m_cell[i + 1][j].m_wall & 0x80) {
            return true;
        }
        if (m_cell[i + 1][j - 1].m_wall & 0x80) {
            return true;
        }
        break;
    }
    return false;
}

bool m509::CMaze::blockedJp(int dir, int i, int j)
{
    if (j >= 10) {
        return true;
    }
    switch (dir) {
    case 1:
        if (m_cell[i][j + 1].m_wall & 0x40) {
            return true;
        }
        if (i > 0 && (m_cell[i - 1][j + 1].m_wall & 0x40)) {
            return true;
        }
        break;
    case 2:
        if (m_cell[i][j].m_wall & 0x80) {
            return true;
        }
        if (m_cell[i][j - 1].m_wall & 0x80) {
            return true;
        }
        break;
    case 3:
        if (m_cell[i + 1][j].m_wall & 0x80) {
            return true;
        }
        if (m_cell[i + 1][j - 1].m_wall & 0x80) {
            return true;
        }
        break;
    }
    return false;
}

bool m509::CMaze::blockedIm(int dir, int i, int j)
{
    if (i <= 0) {
        return true;
    }
    switch (dir) {
    case 2:
        if (m_cell[i][j].m_wall & 0x80) {
            return true;
        }
        if (j > 0 && (m_cell[i][j - 1].m_wall & 0x80)) {
            return true;
        }
        break;
    case 0:
        if (m_cell[i][j].m_wall & 0x40) {
            return true;
        }
        if (m_cell[i - 1][j].m_wall & 0x40) {
            return true;
        }
        break;
    case 1:
        if (m_cell[i][j + 1].m_wall & 0x40) {
            return true;
        }
        if (m_cell[i - 1][j + 1].m_wall & 0x40) {
            return true;
        }
        break;
    }
    return false;
}

bool m509::CMaze::blockedIp(int dir, int i, int j)
{
    if (i >= 14) {
        return true;
    }
    switch (dir) {
    case 3:
        if (m_cell[i + 1][j].m_wall & 0x80) {
            return true;
        }
        if (j > 0 && (m_cell[i + 1][j - 1].m_wall & 0x80)) {
            return true;
        }
        break;
    case 2:
        break;
    case 0:
        if (m_cell[i][j].m_wall & 0x40) {
            return true;
        }
#ifdef TARGET_PC /* row -1 lies in front of the maze: column 7 of it was the low byte of m_alpha on the console (0xC0 while the maze is made: a wall) */
        if ((i > 0 ? m_cell[i - 1][j].m_wall : j == 7 ? (u8)m_alpha : 0) & 0x40) {
#else
        if (m_cell[i - 1][j].m_wall & 0x40) {
#endif
            return true;
        }
        break;
    case 1:
        if (m_cell[i][j + 1].m_wall & 0x40) {
            return true;
        }
#ifdef TARGET_PC /* the same */
        if ((i > 0 ? m_cell[i - 1][j + 1].m_wall : j + 1 == 7 ? (u8)m_alpha : 0) & 0x40) {
#else
        if (m_cell[i - 1][j + 1].m_wall & 0x40) {
#endif
            return true;
        }
        break;
    }
    return false;
}

// walker direction table (emitted after the on_update jump table)
static u8 lbl_1_data_3258[4][4] = {
    { 0, 0, 2, 3 },
    { 1, 1, 2, 3 },
    { 0, 1, 2, 2 },
    { 0, 1, 3, 3 },
};

void m509::CMaze::stepWalkers()
{
    int i;
    int j;
    int k;
    int prev;
    int heading;
    for (k = 0; k < 3; k++) {
        if (m_walker[k].m_done == 1) {
            m_walker[k].m_done = 0;
            m_walker[k].m_dir = CRandom::irandom() & 3;
            m_walker[k].m_i = CRandom::irandom() % 15;
            m_walker[k].m_j = CRandom::irandom() % 11;
        }
    }
    for (k = 0; k < 3; k++) {
        prev = m_walker[k].m_dir;
        heading = m_walker[k].m_dir = lbl_1_data_3258[prev][CRandom::irandom() & 3];
        i = m_walker[k].m_i;
        j = m_walker[k].m_j;
        switch (heading) {
        case 0:
            if (blockedJm(prev, i, j)) {
                m_walker[k].m_done = 1;
            } else {
                j -= 1;
                if (prev == 3) {
                    i += 1;
                }
            }
            break;
        case 1:
            if (blockedJp(prev, i, j)) {
                m_walker[k].m_done = 1;
            } else {
                if (prev == 1) {
                    j += 1;
                }
                if (prev == 3) {
                    i += 1;
                }
            }
            break;
        case 2:
            if (blockedIm(prev, i, j)) {
                m_walker[k].m_done = 1;
            } else {
                i -= 1;
                if (prev == 1) {
                    j += 1;
                }
            }
            break;
        case 3:
            if (blockedIp(prev, i, j)) {
                m_walker[k].m_done = 1;
            } else {
                if (prev == 1) {
                    j += 1;
                }
                if (prev == 3) {
                    i += 1;
                }
            }
            break;
        }
        m_walker[k].m_i = i;
        m_walker[k].m_j = j;
        if (m_walker[k].m_done == 0) {
            if (heading < 2) {
                m_cell[i][j].m_riseI = 8;
            } else {
                m_cell[i][j].m_riseJ = 8;
            }
        }
    }
}

void m509::CMaze::updateWalls(int phase)
{
    int i;
    int j;
    if (phase == 0) {
        stepWalkers();
    }
    m_changed = 0;
    for (j = 0; j <= 0xB; j++) {
        for (i = 0; i <= 0xF; i++) {
            m_cell[i][j].m_wall &= 0x3F;
            if (m_cell[i][j].m_riseJ != 0) {
                m_cell[i][j].m_riseJ--;
                m_cell[i][j].m_wall |= 0x40;
                m_changed = 1;
            }
            if (m_cell[i][j].m_riseI != 0) {
                m_cell[i][j].m_riseI--;
                m_cell[i][j].m_wall |= 0x80;
                m_changed = 1;
            }
        }
    }
}

void m509::CMaze::startReach(u8 charNo)
{
    if (m_reachFlag == 0) {
        m_reachFlag = 1;
        m_reachCnt = 0;
        m_reachChar = charNo;
    }
}

void m509::CMaze::setReachCell(int val, int i, int j)
{
    if (i < 0 || i >= 15 || j < 0 || j >= 11) {
        return;
    }
    m_cell[i][j].m_wall = 5;
    m_cell[i + 1][j].m_wall &= ~0x80;
    m_cell[i][j + 1].m_wall &= ~0x40;
    m_cell[i][j].m_flag = val | 0x80;
    m_cell[i][j].m_bright = 0;
}

void m509::CMaze::updateReach()
{
    if ((m_reachCnt & 7) == 0) {
        int r = m_reachCnt >> 3;
        int ci = 7;
        int cj = 5;
        int i;
        int j;
        for (i = ci - r; i <= ci + r; i++) {
            setReachCell(m_reachChar, i, cj - r);
            setReachCell(m_reachChar, i, cj + r);
        }
        for (j = cj - r; j <= cj + r; j++) {
            setReachCell(m_reachChar, ci - r, j);
            setReachCell(m_reachChar, ci + r, j);
        }
    }
    m_reachCnt++;
}

static void fn_1_785C(HU3DMODEL *model, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    m509::CMaze *maze = m509::CMaze::GetSingletonPtrRaw();
    maze->drawBg(mtx);
}

static void fn_1_78AC(HU3DMODEL *model, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    m509::CMaze *maze = m509::CMaze::GetSingletonPtrRaw();
    maze->drawFg(mtx);
}

static inline void SetupGX()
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
    GXSetLineWidth(6, GX_TO_ZERO);
}

static inline void Vtx(float x, float y, float z, u8 r, u8 g, u8 b, u8 a)
{
    GXPosition3f32(x, y, z);
    GXColor4u8(r, g, b, a);
}

void m509::CMaze::drawBottom(int i, int j)
{
    int k;
    HuVecF v[5];
    HuVecF base;
    base.x = 220.0f * (float)i - 1650.0f;
    base.y = 100.0f * (2.0f + frand());
    base.z = 220.0f * (float)j - 1210.0f;
    float depth = 0.8f + ((float)m_timer / 10.0f);
    float half = depth / 2.0f;
    for (k = 0; k < 3; k++) {
        v[k].x = 100.0f * (0.6f * frand() - 0.3f);
        v[k].y = 100.0f * (0.6f * frand() - 0.3f);
        v[k].z = 100.0f * (depth * frand() - half);
    }
    v[3].x = 0.6f * v[0].x;
    v[3].y = 0.6f * v[0].y;
    v[3].z = 0.6f * v[0].z;
    v[4].x = 0.6f * v[2].x;
    v[4].y = 0.6f * v[2].y;
    v[4].z = 0.6f * v[2].z;
    for (k = 0; k < 5; k++) {
        v[k].y += base.y;
        v[k].z += base.z;
    }
    v[0].x += 55.0f + base.x;
    v[1].x += 110.0f + base.x;
    v[2].x += 165.0f + base.x;
    v[3].x += 55.0f + base.x;
    v[4].x += 165.0f + base.x;
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 4);
    Vtx(v[0].x, v[0].y, v[0].z, 0, 0xFF, 0xFF, 0xFF);
    Vtx(base.x, base.y, base.z, 0, 0, 0xFF, 0xFF);
    Vtx(v[3].x, v[3].y, v[3].z, 0, 0, 0xFF, 0xFF);
    Vtx(v[1].x, v[1].y, v[1].z, 0xFF, 0xFF, 0xFF, 0xFF);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 4);
    Vtx(v[2].x, v[2].y, v[2].z, 0, 0xFF, 0xFF, 0xFF);
    Vtx(v[1].x, v[1].y, v[1].z, 0xFF, 0xFF, 0xFF, 0xFF);
    Vtx(v[4].x, v[4].y, v[4].z, 0, 0, 0xFF, 0xFF);
    Vtx(220.0f + base.x, base.y, base.z, 0, 0, 0xFF, 0xFF);
}

void m509::CMaze::drawRight(int i, int j)
{
    int k;
    HuVecF v[5];
    HuVecF base;
    base.x = 220.0f * (float)i - 1650.0f;
    base.y = 100.0f * (2.0f + frand());
    base.z = 220.0f * (float)j - 1210.0f;
    float depth = 0.8f + ((float)m_timer / 10.0f);
    float half = depth / 2.0f;
    for (k = 0; k < 3; k++) {
        v[k].z = 100.0f * (depth * frand() - half);
        v[k].y = 100.0f * (0.6f * frand() - 0.3f);
        v[k].x = 100.0f * (0.6f * frand() - 0.3f);
    }
    v[3].x = 0.6f * v[0].x;
    v[3].y = 0.6f * v[0].y;
    v[3].z = 0.6f * v[0].z;
    v[4].x = 0.6f * v[2].x;
    v[4].y = 0.6f * v[2].y;
    v[4].z = 0.6f * v[2].z;
    for (k = 0; k < 5; k++) {
        v[k].x += base.x;
        v[k].y += base.y;
    }
    v[0].z += 55.0f + base.z;
    v[1].z += 110.0f + base.z;
    v[2].z += 165.0f + base.z;
    v[3].z += 55.0f + base.z;
    v[4].z += 165.0f + base.z;
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 4);
    Vtx(v[0].x, v[0].y, v[0].z, 0xFF, 0xFF, 0xFF, 0xFF);
    Vtx(base.x, base.y, base.z, 0, 0, 0xFF, 0xFF);
    Vtx(v[3].x, v[3].y, v[3].z, 0, 0, 0xFF, 0xFF);
    Vtx(v[1].x, v[1].y, v[1].z, 0xFF, 0xFF, 0xFF, 0xFF);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 4);
    Vtx(v[2].x, v[2].y, v[2].z, 0xFF, 0xFF, 0xFF, 0xFF);
    Vtx(v[1].x, v[1].y, v[1].z, 0xFF, 0xFF, 0xFF, 0xFF);
    Vtx(v[4].x, v[4].y, v[4].z, 0, 0, 0xFF, 0xFF);
    Vtx(base.x, base.y, 220.0f + base.z, 0, 0, 0xFF, 0xFF);
}

void m509::CMaze::drawWalls()
{
    int i;
    int j;
    SetupGX();
    for (j = 0; j <= 0xB; j++) {
        for (i = 0; i <= 0xF; i++) {
            u8 wall = m_cell[i][j].m_wall;
            if (i < 0xF && (wall & 0x40)) {
                drawBottom(i, j);
            }
            if (j < 0xB && (wall & 0x80)) {
                drawRight(i, j);
            }
        }
    }
}

void m509::CMaze::drawTopJ(int i, int j)
{
    float x0 = 220.0f * (float)i - 1650.0f;
    float z0 = 220.0f * (float)j - 1210.0f;
    float t = (float)(0x14 - m_timer) / 20.0f;
    if (j <= 0 || j >= 0xB) {
        t = 1.0f;
    }
    float xa = x0;
    float xb = x0 + 220.0f * t;
    float yhi = 280.0f;
    float ylo = 170.0f;
    float za = z0;
    float zb = z0;
    float d = 7.0f;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xa, yhi, za + d, 0, 0xFF, 0xFF, 0x80);
    Vtx(xb, yhi, za + d, 0, 0xFF, 0xFF, 0x80);
    Vtx(xb, ylo, zb + d, 0, 0, 0xFF, 0);
    Vtx(xa, ylo, zb + d, 0, 0, 0xFF, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xa, yhi, za - d, 0, 0xFF, 0xFF, 0x80);
    Vtx(xb, yhi, za - d, 0, 0xFF, 0xFF, 0x80);
    Vtx(xb, yhi, zb + d, 0, 0xFF, 0xFF, 0x80);
    Vtx(xa, yhi, zb + d, 0, 0xFF, 0xFF, 0x80);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xb, yhi, za - d, 0, 0xFF, 0xFF, 0x80);
    Vtx(xa, yhi, za - d, 0, 0xFF, 0xFF, 0x80);
    Vtx(xa, ylo, zb - d, 0, 0, 0xFF, 0);
    Vtx(xb, ylo, zb - d, 0, 0, 0xFF, 0);
}

void m509::CMaze::drawTopI(int i, int j)
{
    float x0 = 220.0f * (float)i - 1650.0f;
    float z0 = 220.0f * (float)j - 1210.0f;
    float xa = x0;
    float xb = x0;
    float t = (float)(0x14 - m_timer) / 20.0f;
    if (i <= 0 || i >= 0xF) {
        t = 1.0f;
    }
    float yhi = 280.0f;
    float ylo = 170.0f;
    float za = z0;
    float zb = z0 + 220.0f * t;
    float d = 7.0f;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xa - d, yhi, za, 0, 0xFF, 0xFF, 0x80);
    Vtx(xb - d, yhi, zb, 0, 0xFF, 0xFF, 0x80);
    Vtx(xb - d, ylo, zb, 0, 0, 0xFF, 0);
    Vtx(xa - d, ylo, za, 0, 0, 0xFF, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xa - d, yhi, za, 0, 0xFF, 0xFF, 0x80);
    Vtx(xb + d, yhi, za, 0, 0xFF, 0xFF, 0x80);
    Vtx(xb + d, yhi, zb, 0, 0xFF, 0xFF, 0x80);
    Vtx(xa - d, yhi, zb, 0, 0xFF, 0xFF, 0x80);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xb + d, yhi, zb, 0, 0xFF, 0xFF, 0x80);
    Vtx(xa + d, yhi, za, 0, 0xFF, 0xFF, 0x80);
    Vtx(xa + d, ylo, za, 0, 0, 0xFF, 0);
    Vtx(xb + d, ylo, zb, 0, 0, 0xFF, 0);
}

void m509::CMaze::drawTops()
{
    int i;
    int j;
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetLineWidth(6, GX_TO_ZERO);
    for (j = 0; j <= 0xB; j++) {
        for (i = 0; i <= 0xF; i++) {
            u8 wall = m_cell[i][j].m_wall;
            if (i < 0xF && (wall & 0x40)) {
                drawTopJ(i, j);
            }
            if (j < 0xB && (wall & 0x80)) {
                drawTopI(i, j);
            }
        }
    }
}

void m509::CMaze::drawFrame(float x, float z, u8 r, u8 g, u8 b, u8 a)
{
    float xs[8];
    float zs[8];
    xs[0] = x;
    xs[1] = 220.0f + x;
    xs[2] = xs[1];
    xs[3] = x;
    xs[4] = 11.0f + xs[0];
    xs[5] = xs[1] - 11.0f;
    xs[6] = xs[5];
    xs[7] = xs[4];
    zs[0] = z;
    zs[1] = zs[0];
    zs[2] = 220.0f + z;
    zs[3] = zs[2];
    zs[4] = 11.0f + zs[0];
    zs[5] = zs[4];
    zs[6] = zs[2] - 11.0f;
    zs[7] = zs[6];
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xs[4], 124.0f, zs[4], r, g, b, a);
    Vtx(xs[5], 124.0f, zs[5], r, g, b, a);
    Vtx(xs[6], 124.0f, zs[6], r, g, b, a);
    Vtx(xs[7], 124.0f, zs[7], r, g, b, a);
    float yl = 115.0f;
    int aa = a;
    int al = (aa * 6) / 8;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xs[0], yl, zs[0], r, g, b, al);
    Vtx(xs[1], yl, zs[1], r, g, b, al);
    Vtx(xs[5], 124.0f, zs[5], r, g, b, al);
    Vtx(xs[4], 124.0f, zs[4], r, g, b, al);
    al = (aa * 5) / 8;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xs[0], yl, zs[0], r, g, b, al);
    Vtx(xs[4], 124.0f, zs[4], r, g, b, al);
    Vtx(xs[7], 124.0f, zs[7], r, g, b, al);
    Vtx(xs[3], yl, zs[3], r, g, b, al);
    al = (aa * 4) / 8;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xs[5], 124.0f, zs[5], r, g, b, al);
    Vtx(xs[1], yl, zs[1], r, g, b, al);
    Vtx(xs[2], yl, zs[2], r, g, b, al);
    Vtx(xs[6], 124.0f, zs[6], r, g, b, al);
    al = (aa * 3) / 8;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    Vtx(xs[7], 124.0f, zs[7], r, g, b, al);
    Vtx(xs[6], 124.0f, zs[6], r, g, b, al);
    Vtx(xs[2], yl, zs[2], r, g, b, al);
    Vtx(xs[3], yl, zs[3], r, g, b, al);
}

struct MazeColor {
    u8 r, g, b, a;
};

static const MazeColor lbl_1_rodata_FC[14] = {
    { 0xFE, 0x00, 0x00, 0xFF }, { 0x00, 0x00, 0xFE, 0xFF }, { 0xFF, 0x7B, 0xDE, 0xFF }, { 0x00, 0xFF, 0x00, 0xFF },
    { 0x7D, 0x00, 0xBE, 0xFF }, { 0xFF, 0xFF, 0x00, 0xFF }, { 0x3F, 0x43, 0x8C, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x00, 0xFF, 0xFF, 0xFF }, { 0xFF, 0x60, 0x16, 0xFF }, { 0xFF, 0x50, 0x50, 0xFF }, { 0x50, 0xFF, 0x50, 0xFF },
    { 0x50, 0x50, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF },
};

static const HuVecF lbl_1_rodata_134[16] = {
    { 0.0f, 0.0f, -80.0f }, { -40.0f, 0.0f, 80.0f }, { 0.0f, 0.0f, 40.0f }, { 40.0f, 0.0f, 80.0f },
    { 0.0f, 0.0f, 80.0f }, { -40.0f, 0.0f, -80.0f }, { 0.0f, 0.0f, -40.0f }, { 40.0f, 0.0f, -80.0f },
    { -80.0f, 0.0f, 0.0f }, { 80.0f, 0.0f, 40.0f }, { 40.0f, 0.0f, 0.0f }, { 80.0f, 0.0f, -40.0f },
    { 80.0f, 0.0f, 0.0f }, { -80.0f, 0.0f, 40.0f }, { -40.0f, 0.0f, 0.0f }, { -80.0f, 0.0f, -40.0f },
};

static const u8 lbl_1_rodata_204[6] = { 0, 1, 2, 4, 3, 5 };
static const u8 lbl_1_rodata_20A[6] = { 0, 2, 1, 3, 4, 5 };

void m509::CMaze::drawMarks()
{
    int i;
    int j;
    SetupGX();
    for (j = 0; j < 0xB; j++) {
        for (i = 0; i < 0xF; i++) {
            u8 bright = m_cell[i][j].m_bright;
            u8 col = m_cell[i][j].m_flag & 0xF;
            if (bright != 0) {
                float x = 220.0f * (float)i - 1650.0f;
                float z = 220.0f * (float)j - 1210.0f;
                if (col != 0xF) {
                    drawFrame(x, z, lbl_1_rodata_FC[col].r, lbl_1_rodata_FC[col].g, lbl_1_rodata_FC[col].b, (u8)(bright >> 1));
                } else {
                    u8 blue = (m_frame & 0xF) * 0x10;
                    drawFrame(x, z, 0xFF, 0xFF, blue, (u8)(bright >> 1));
                }
            }
        }
    }
}

void m509::CMaze::drawArrow(float x, float z, u8 a)
{
    int dir = a & 7;
    if (dir > 4 || dir == 0) {
        return;
    }
    dir--;
    dir *= 4;
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 4);
    Vtx(x + lbl_1_rodata_134[dir].x, 300.0f, z + lbl_1_rodata_134[dir].z, 0xFF, 0xFF, 0, 0x80);
    Vtx(x + lbl_1_rodata_134[dir + 1].x, 300.0f, z + lbl_1_rodata_134[dir + 1].z, 0xFF, 0, 0, 0x80);
    Vtx(x + lbl_1_rodata_134[dir + 2].x, 300.0f, z + lbl_1_rodata_134[dir + 2].z, 0xFF, 0, 0, 0x80);
    Vtx(x + lbl_1_rodata_134[dir + 3].x, 300.0f, z + lbl_1_rodata_134[dir + 3].z, 0xFF, 0, 0, 0x80);
}

void m509::CMaze::drawArrows()
{
    int i;
    int j;
    SetupGX();
    for (j = 0; j < 0xB; j++) {
        for (i = 0; i < 0xF; i++) {
            float x = 110.0f + (220.0f * (float)i - 1650.0f);
            float z = 110.0f + (220.0f * (float)j - 1210.0f);
            u8 a = m_cell[i][j].m_wall;
            drawArrow(x, z, a);
        }
    }
}

void m509::CMaze::drawFade(int alpha)
{
    if (alpha > 0) {
        GXSetNumTevStages(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        GXSetCullMode(GX_CULL_NONE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZMode(GX_TRUE, GX_GREATER, GX_FALSE);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetLineWidth(6, GX_TO_ZERO);
        int zero = 0;
        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 4);
        GXPosition3f32(-3000.0f, -200.0f, -3000.0f);
        GXColor4u8(zero, zero, zero, alpha);
        GXPosition3f32(3000.0f, -200.0f, -3000.0f);
        GXColor4u8(zero, zero, zero, alpha);
        GXPosition3f32(3000.0f, -200.0f, 3000.0f);
        GXColor4u8(zero, zero, zero, alpha);
        GXPosition3f32(-3000.0f, -200.0f, 3000.0f);
        GXColor4u8(zero, zero, zero, alpha);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    }
}

#pragma dont_inline on
void m509::CMaze::drawBg(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, 0);
    if (m_changed == 0) {
        drawMarks();
    }
}
#pragma dont_inline off

void m509::CMaze::drawFg(Mtx *mtx)
{
    m_seed = m_seedSaved;
    GXLoadPosMtxImm(*mtx, 0);
    drawFade(m_alpha);
    if (m_changed != 0) {
        drawWalls();
    } else {
        drawWalls();
        drawTops();
    }
}

void m509::CMaze::mirrorI()
{
    int i;
    int j;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    for (j = 0; j < 0xB; j++) {
        for (i = 0; i < 8; i++) {
            a = m_cell[i][j].m_wall;
            b = m_cell[14 - i][j].m_wall;
            c = (a & 0xB0) | (lbl_1_rodata_204[b & 0xF] | (b & 0x40));
            d = (b & 0xB0) | (lbl_1_rodata_204[a & 0xF] | (a & 0x40));
            m_cell[i][j].m_wall = c;
            m_cell[14 - i][j].m_wall = d;
        }
    }
    for (j = 0; j < 0xB; j++) {
        for (i = 0; i < 8; i++) {
            a = m_cell[i][j].m_wall;
            b = m_cell[15 - i][j].m_wall;
            c = (b & 0x80) | (a & ~0x80);
            d = (a & 0x80) | (b & ~0x80);
            m_cell[i][j].m_wall = c;
            m_cell[15 - i][j].m_wall = d;
        }
    }
}

void m509::CMaze::mirrorJ()
{
    int i;
    int j;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 0xF; i++) {
            a = m_cell[i][j].m_wall;
            b = m_cell[i][10 - j].m_wall;
            c = (a & 0x70) | (lbl_1_rodata_20A[b & 0xF] | (b & 0x80));
            d = (b & 0x70) | (lbl_1_rodata_20A[a & 0xF] | (a & 0x80));
            m_cell[i][j].m_wall = c;
            m_cell[i][10 - j].m_wall = d;
        }
    }
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 0xF; i++) {
            a = m_cell[i][j].m_wall;
            b = m_cell[i][11 - j].m_wall;
            c = (b & 0x40) | (a & ~0x40);
            d = (a & 0x40) | (b & ~0x40);
            m_cell[i][j].m_wall = c;
            m_cell[i][11 - j].m_wall = d;
        }
    }
}

void m509::CMaze::loadLayout(u8 *data, int flip)
{
    int i;
    int j;
    u8 *src;
    if (m_reachFlag == 0) {
        src = data;
        for (j = 0; j <= 0xB; j++) {
            for (i = 0; i <= 0xF; i++) {
                m_cell[i][j].m_wall = *src++;
            }
        }
        if (flip & 1) {
            mirrorI();
        }
        if (flip & 2) {
            mirrorJ();
        }
        for (i = 0; i < 0xF; i++) {
            m_cell[i][0].m_wall |= 0x40;
            m_cell[i][11].m_wall |= 0x40;
        }
        for (j = 0; j < 0xB; j++) {
            m_cell[0][j].m_wall |= 0x80;
            m_cell[15][j].m_wall |= 0x80;
        }
        m_timer = 0x14;
    }
}

float m509::CMaze::frand()
{
    m_seed = m_seed * 0x41C64E6D + 0x4D2;
    int v = ((u32)m_seed >> 16) & 0x7FFF;
    return (float)v / 32767.0f;
}

void m509::CMaze::markCell(u8 charNo, float x, float z)
{
    if (m_reachFlag == 0 && m_step >= 5) {
        int i = (int)((1650.0f + x) / 220.0f);
        int j = (int)((1210.0f + z) / 220.0f);
        if (i >= 0 && i < 15 && j >= 0 && j < 11) {
            if (m_cell[i][j].m_flag & 0x10) {
                charNo = 0xF;
            }
            m_cell[i][j].m_flag = charNo | 0x90;
        }
    }
}

u8 m509::CMaze::getWall(float x, float z)
{
    int i = (int)((1650.0f + x) / 220.0f);
    int j = (int)((1210.0f + z) / 220.0f);
    u8 ret = 0;
    if (i >= 0 && i < 15 && j >= 0 && j < 11) {
        ret = m_cell[i][j].m_wall;
    }
    return ret;
}

u8 m509::CMaze::getWallBits(float x, float z)
{
    int i = (int)((1650.0f + x) / 220.0f);
    int j = (int)((1210.0f + z) / 220.0f);
    u8 ret = 0;
    if (i >= 0 && i < 15 && j >= 0 && j < 11) {
        ret = m_cell[i][j].m_wall & 0xC0;
        if (m_cell[i + 1][j].m_wall & 0x80) {
            ret |= 8;
        }
        if (m_cell[i][j + 1].m_wall & 0x40) {
            ret |= 4;
        }
    }
    return ret;
}

bool m509::CMaze::checkHit(float x, float z)
{
    float fx = 1650.0f + x;
    float fz = 1210.0f + z;
    int i = (int)(fx / 220.0f);
    int j = (int)(fz / 220.0f);
    int hit = 0;
    if (i < 0 || i >= 15 || j < 0 || j >= 11) {
        return false;
    }
    fx = (fx - 220.0f * (float)i) / 220.0f;
    fz = (fz - 220.0f * (float)j) / 220.0f;
    if (fx < 0.1f) {
        hit = m_cell[i][j].m_wall & 0x80;
    }
    if (fz < 0.1f) {
        hit |= m_cell[i][j].m_wall & 0x40;
    }
    if (fx > 0.9f) {
        hit = m_cell[i + 1][j].m_wall & 0x80;
    }
    if (fz > 0.9f) {
        hit |= m_cell[i][j + 1].m_wall & 0x40;
    }
    return hit > 0;
}

void m509::CMazeGen::generate(int seed)
{
    seed = seed % 64;
    m509::CMaze::GetSingletonPtr()->loadLayout(lbl_1_data_210 + seed * 0xC0, CRandom::irandom() & 3);
}
