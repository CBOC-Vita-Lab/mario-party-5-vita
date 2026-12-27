// The original calls Hu3DFogSet with plain int colour args (no u8 clrlwi), unlike the shared header.
#define Hu3DFogSet Hu3DFogSet_hdr
#include "game/hu3d.h"
#undef Hu3DFogSet
extern "C" void Hu3DFogSet(float start, float end, int r, int g, int b);
#include "game/pad.h"
#include "REL/m539Dll.h"

using namespace m539;

MG_SPEC CCameraObj *CSingleton<CCameraObj>::ms_pointer MG_SPEC_INIT;

// Sets up one camera's perspective, viewport and scissor from a corner rectangle.
// An empty rectangle disables the camera (negative fov).
void setViewport(int cam, float x, float y, float x2, float y2)
{
    float w = x2 - x;
    float h = y2 - y;
    if (w < 0.0f || h < 0.0f) {
        Hu3DCameraPerspectiveSet(1 << cam, -1.0f, 100.0f, 35000.0f, 1.2f);
        return;
    }
    Hu3DCameraPerspectiveSet(1 << cam, 35.0f, 100.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(1 << cam, x, y, w, h, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1 << cam, (u32)x, (u32)y, (u32)w, (u32)h);
}

// Splits the screen into four views around the point (320 * scale, 240 * scale).
void setQuadViewports(float scale)
{
    float cx = 320.0f * scale;
    float cy = 240.0f * scale;
    setViewport(0, 0.0f, 0.0f, cx - 0.5f, cy - 0.5f);
    setViewport(1, 0.5f + cx, 0.0f, 640.0f, cy - 0.5f);
    setViewport(2, 0.0f, 0.5f + cy, cx - 0.5f, 480.0f);
    setViewport(3, 0.5f + cx, 0.5f + cy, 639.0f, 480.0f);
}

static int lbl_1_bss_A30;
static s8 lbl_1_bss_A34;

static const CCameraView lbl_1_rodata_178[2] = {
    { { -230.16944885253906f, 269.49237060546875f, 1100.0f }, { -0.0f, 0.0f, -0.0f, 1.0f } },
    { { -230.16944885253906f, 203.05111694335938f, 1100.0f }, { -0.0f, 0.0f, -0.0f, 1.0f } },
};

static const float lbl_1_data_384[5] = { 1024.0f, 18939.0f, 37.0f, 40.0f, 57.0f };

// VARS OK (fn_1_AB68, B2DC, BDF0): structdiff DIFFs are only data/bss symbol names (vtable, ms_pointer, s_objectList)
// that this source does not place at the original section offsets; the code is identical.
m539::CCameraObj::CCameraObj()
{
    m_proc = 0;
    Hu3DCameraCreate(0xF);
    // only the first camera is visible at the start (the others get an empty rectangle)
    float cy = 480.0f;
    float cx = 640.0f;
    setViewport(0, 0.0f, 0.0f, cx - 0.5f, cy - 0.5f);
    setViewport(1, 0.5f + cx, 0.0f, 640.0f, cy - 0.5f);
    setViewport(2, 0.0f, 0.5f + cy, cx - 0.5f, 480.0f);
    setViewport(3, 0.5f + cx, 0.5f + cy, 639.0f, 480.0f);
    Hu3DBGColorSet(0, 0, 0);
    m_camera0.setView((CCameraView &)lbl_1_rodata_178[0]);
    m_camera1.setView((CCameraView &)lbl_1_rodata_178[1]);
    Hu3DBGColorSet(0, 0, 0);
}

void m539::CCameraObj::proc_B3C0()
{
}

void m539::CCameraObj::proc_B3C4()
{
    register int start = 300;
    if (m_frame > start) {
        float t = (float)(m_frame - start) / 60.0f;
        float cy;
        float cx;
        if (t > 1.0f) {
            t = 1.0f;
            m_phaseBit &= ~1;
        }
        cx = 320.0f * (t + 2.0f * (1.0f - t));
        cy = 240.0f * (t + 2.0f * (1.0f - t));
        setViewport(0, 0.0f, 0.0f, cx - 0.5f, cy - 0.5f);
        setViewport(1, 0.5f + cx, 0.0f, 640.0f, cy - 0.5f);
        setViewport(2, 0.0f, 0.5f + cy, cx - 0.5f, 480.0f);
        setViewport(3, 0.5f + cx, 0.5f + cy, 639.0f, 480.0f);
    }
}

void m539::CCameraObj::set_phase(int phase)
{
    m_frame = 0;
    switch (phase) {
    case 0:
        {
            CameraProc p = &proc_B3C4;
            m_proc = p;
        }
        break;
    case 1: {
        CameraProc p = &proc_B3C0;
        m_proc = p;
        m_phaseBit &= ~(1 << phase);
        break;
    }
    case 2:
        m_phaseBit &= ~(1 << phase);
        break;
    case 3:
        m_phaseBit &= ~(1 << phase);
        break;
    case 4:
        m_phaseBit &= ~(1 << phase);
        break;
    }
}

// VARS OK: only the lbl_1_data_384 label differs (same table values).
void m539::CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_frame++;
    m_camera0.writePos(3);
    m_camera1.writePos(0xC);
    if (!lbl_1_bss_A34) {
        lbl_1_bss_A30 = 0;
        lbl_1_bss_A34 = 1;
    }
    lbl_1_bss_A30 -= (u8)((HuPadBtnDown[0] & 8) != 0);
    lbl_1_bss_A30 += (u8)((HuPadBtnDown[0] & 4) != 0);
    if (lbl_1_bss_A30 < 0) {
        lbl_1_bss_A30 = 4;
    } else if (lbl_1_bss_A30 > 4) {
        lbl_1_bss_A30 = 0;
    }
    Hu3DFogSet(lbl_1_data_384[0], lbl_1_data_384[1], (int)lbl_1_data_384[2], (int)lbl_1_data_384[3],
        (int)lbl_1_data_384[4]);
}

m539::CCameraObj::~CCameraObj()
{
}
