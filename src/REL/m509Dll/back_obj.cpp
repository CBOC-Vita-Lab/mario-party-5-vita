#include "REL/m509Dll.h"

static inline int AngleToFix(float deg)
{
    return (int)(182.04444444444445 * deg);
}

static inline int WrapAngle(int a)
{
    return (u16)(a + 0x8000) - 0x8000;
}

static inline float FixToAngle(int fix)
{
    return 0.0054931640625 * fix;
}

static float lbl_1_data_3398[3] = { -2000.0f, -2700.0f, -3500.0f };

static void fn_1_D05C(m509::CInseki *self, m509::CInseki::Item *item);
static void fn_1_D704(m509::CInseki *self, m509::CInseki::Item *item);
static void fn_1_DA98(m509::CEisei *self);

m509::CInseki::CInseki()
    : m_model0(0x430002),
      m_model1(0x430003),
      m_model2(0x430004)
{
    Hu3DModelLayerSet(m_model0, 1);
    Hu3DModelLayerSet(m_model1, 1);
    Hu3DModelLayerSet(m_model2, 1);
    m_item[0].m_model = &m_model0;
    m_item[1].m_model = &m_model1;
    m_item[2].m_model = &m_model2;
    m_late = false;
    for (int i = 0; i < 3; i++) {
        m_item[i].m_id = i;
        fn_1_D05C(this, &m_item[i]);
    }
}

void m509::CInseki::on_update()
{
    for (int i = 0; i < 3; i++) {
        fn_1_D704(this, &m_item[i]);
    }
}

// NONMATCHING: the +/-3000.0f and +/-2500.0f constants are loaded with lfd (double) here, lfs in the original; the value in
// the FPR is identical (exactly representable), so behaviour is the same. Making x/z float changes the code size.
static void fn_1_D05C(m509::CInseki *self, m509::CInseki::Item *item)
{
    double x;
    double z, vx, vz;
    double y;
    double ry;
    double rvy, rvz;
    int side = CRandom::irandom();
    if (self->m_late) {
        side = (side & 1) + 2;
    } else {
        side = side & 3;
    }
    switch (side) {
        case 0:
            x = 100.0f * (15.0f * (CRandom::randomMantissa() - 0.5f));
            z = -2500.0f;
            vx = 20.0f * (CRandom::randomMantissa() - 0.5f);
            vz = 10.0f + (20.0f * CRandom::randomMantissa());
            break;
        case 1:
            x = 100.0f * (15.0f * (CRandom::randomMantissa() - 0.5f));
            z = 2500.0f;
            vx = 20.0f * (CRandom::randomMantissa() - 0.5f);
            vz = -(20.0f * CRandom::randomMantissa()) - 10.0f;
            break;
        case 2:
            x = -3000.0f;
            z = 100.0f * (12.0f * (CRandom::randomMantissa() - 0.5f));
            vx = 10.0f + (20.0f * CRandom::randomMantissa());
            vz = 20.0f * (CRandom::randomMantissa() - 0.5f);
            break;
        case 3:
            x = 3000.0f;
            z = 100.0f * (12.0f * (CRandom::randomMantissa() - 0.5f));
            vx = -(20.0f * CRandom::randomMantissa()) - 10.0f;
            vz = 20.0f * (CRandom::randomMantissa() - 0.5f);
            break;
    }
    item->m_scale = 0.0f;
    y = lbl_1_data_3398[item->m_id];
    item->m_pos.x = x;
    item->m_pos.y = y;
    item->m_pos.z = z;
    item->m_vel.x = vx;
    item->m_vel.y = 0.0f;
    item->m_vel.z = vz;
    ry = (float)((3.141592653589793 * (60.0f * CRandom::randomMantissa())) / 180.0);
    item->m_rot.x = 0.0f;
    item->m_rot.y = ry;
    item->m_rot.z = 0.0f;
    rvz = 5.0f * (CRandom::randomMantissa() - 0.5f);
    rvy = 180.0f * CRandom::randomMantissa();
    item->m_rotVel.x = 0.0f;
    item->m_rotVel.y = rvy;
    item->m_rotVel.z = rvz;
}

static void fn_1_D4B0(m509::CInseki *self, m509::CInseki::Item *item)
{
    bool out = false;
    if (item->m_vel.x > 0.0f) {
        if (item->m_pos.x > 3000.0f) {
            out = true;
        }
    } else if (item->m_pos.x < 3000.0f) { // ORIGINAL BUG: probably meant -3000
        out = true;
    }
    if (item->m_vel.z > 0.0f) {
        if (item->m_pos.z > 2500.0f) {
            out = true;
        }
    } else if (item->m_pos.z < 2500.0f) { // ORIGINAL BUG: probably meant -2500
        out = true;
    }
    if (out) {
        fn_1_D05C(self, item);
    }
}

static void fn_1_D5A8(m509::CInseki *self, m509::CInseki::Item *item)
{
    int w;
    int ix;
    float sum = item->m_rot.z + item->m_rotVel.z;
    ix = (int)(182.04444444444445 * sum);
    w = (u16)(ix + 0x8000) - 0x8000;
    float rz = 0.0054931640625 * w;
    item->m_rot.z = rz;
    item->m_model->setRot(item->m_rot);
    if ((item->m_scale += 0.1f) > 1.0f) {
        item->m_scale = 1.0f;
    }
    HuVecF scale;
    scale.x = scale.y = scale.z = item->m_scale;
    item->m_model->setScale(scale);
    item->m_pos.x += item->m_vel.x;
    item->m_pos.z += item->m_vel.z;
    item->m_model->setPos(item->m_pos);
}

static void fn_1_D704(m509::CInseki *self, m509::CInseki::Item *item)
{
    fn_1_D4B0(self, item);
    fn_1_D5A8(self, item);
}

void m509::CInseki::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
        case 3:
            m_late = true;
            break;
        case 0:
        case 1:
        case 2:
        case 4:
            break;
    }
}

m509::CEisei::CEisei()
    : m_model(0x430005)
{
    m_angPos = 0.0f;
    m_angRot = 0.0f;
    HU3DMODELID mdl = m_model;
    HU3DMOTID mot = Hu3DMotionIDGet(mdl);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DMotionSet(mdl, mot);
}

void m509::CEisei::on_update()
{
    fn_1_DA98(this);
}

static void fn_1_DA98(m509::CEisei *self)
{
    if ((self->m_angRot += 1.0f) > 180.0f) {
        self->m_angRot -= 360.0f;
    }
    double rotY = self->m_angRot;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = rotY;
    rot.z = 30.0f;
    self->m_model.setRot(rot);
    if ((self->m_angPos += 0.1f) > 180.0f) {
        self->m_angPos -= 360.0f;
    }
    float rad = (3.141592653589793 * self->m_angPos) / 180.0;
    self->m_pos.x = 500.0 + (100.0 * (12.0 * cos(rad)));
    self->m_pos.y = -1700.0f;
    self->m_pos.z = (100.0 * (12.0 * sin(rad))) - 200.0;
    self->m_model.setPos(self->m_pos);
}

void m509::CEisei::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

m509::CEisei::~CEisei()
{
}

m509::CInseki::~CInseki()
{
}
