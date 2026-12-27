// structdiff triage (m532r, 2026-12-19): fn_1_96EC, fn_1_9824, fn_1_98B0 DIFF = only DATA/CONST symbol-name noise
// (vtable / singleton / s_objectList labels); instruction streams are otherwise identical.
// NONMATCHING: (cross-unit symbol names only, see above)
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/m532Dll.h"

static const CCameraView lbl_1_rodata_218 = {
    { 0.0f, 104.54084f, 1265.4016f },
    { 0.10995659f, 0.0f, 0.0f, 0.9939365f }
};

m532::CCameraObj::CCameraObj()
{
    m_proc = &proc_idle;
    m_motionMdl = -1;
    m_timer = 0;
    m_debugOn = 0;
    m_debugFlag = 0;
    Hu3DCameraCreate(1);
#ifdef TARGET_PC
    /* WS5: the pavilion platform ends short of the widened bottom corners; indigo clear colour instead of black */
    Hu3DBGColorSet(0x40, 0x3E, 0x96);
#else
    Hu3DBGColorSet(0, 0, 0);
#endif
    m_debugCam.setView(*(CCameraView *)&lbl_1_rodata_218);
}

m532::CCameraObj::~CCameraObj()
{
}

void m532::CCameraObj::set_phase(int phase)
{
    switch (phase) {
        case 0:
            motion_start();
            setProc(&proc_motion);
            break;

        case 1:
            motion_kill();
            m_phaseBit &= ~(1 << phase);
            break;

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

void m532::CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_timer++;
}

void m532::CCameraObj::proc_motion()
{
    if (m_motionMdl != -1) {
        m_camera.readPos(1);
        if (Hu3DMotionEndCheck(m_motionMdl)) {
            m_phaseBit &= ~1;
            setProc(&proc_idle);
        }
    }
}

void m532::CCameraObj::proc_idle()
{
    m_camera.writePos(1);
}
