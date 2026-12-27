#define M511_REAL_MATH
#include <math.h>
#include "REL/m579Dll.h"

// singleton pointers (bss A28..A30)
MG_SPEC m579::CFishLine *CSingleton<m579::CFishLine>::ms_pointer MG_SPEC_INIT;
MG_SPEC m579::CScore *CSingleton<m579::CScore>::ms_pointer MG_SPEC_INIT;
MG_SPEC m579::CStage *CSingleton<m579::CStage>::ms_pointer MG_SPEC_INIT;

extern "C" {
void fn_1_7B4C(m579::CFishMan *self);
int fn_1_7CD8(m579::CFishMan *self, HuVecF *pull);
void fn_1_805C(m579::CFishMan *self, int idx, HuVecF *force, float weight);
void fn_1_8180(m579::CFishMan *self);
void fn_1_826C(m579::CFishMan *self);
void fn_1_8358(m579::CFishMan *self);
void fn_1_84EC(m579::CFishMan *self, HuVecF *force, u8 hooked);
}

// NONMATCHING (fn_1_7B4C, fn_1_84EC): identical logic; the original computes the .y/.z element offsets of m_node /
// m_nodeVel unfolded ("addi r4,r4,0x484; addi r0,r4,4") while ours folds them into one addi (4 bytes more per access).
// fn_1_84EC additionally has fn_1_805C inlined (it has no other caller): the original hoists (float)inv of the inlined
// body into a float register (f24) before the VECScale call; ours converts it after loading the address arguments.
// initLine: line hangs straight down from the origin, all velocities zero
extern "C" void fn_1_7B4C(m579::CFishMan *self)
{
    double tipY;
    double nodeY;
    self->m_tipVel.x = 0.0f;
    self->m_tipVel.y = 0.0f;
    self->m_tipVel.z = 0.0f;
    tipY = -self->m_len;
    self->m_tip.x = 0.0f;
    self->m_tip.y = tipY;
    self->m_tip.z = 0.0f;
    for (int i = 0; i < 30; i++) {
        self->m_flag[i] = 0;
        self->m_nodeVel[i].x = 0.0f;
        (&self->m_nodeVel[i].x)[1] = 0.0f;
        (&self->m_nodeVel[i].x)[2] = 0.0f;
        nodeY = (float)(-i) * (self->m_len / 30.0f);
        self->m_node[i].x = 0.0f;
        (&self->m_node[i].x)[1] = nodeY;
        (&self->m_node[i].x)[2] = 0.0f;
    }
}

// moveTip: returns 1 when the tip was pulled back onto the sphere of radius m_len
extern "C" int fn_1_7CD8(m579::CFishMan *self, HuVecF *pull)
{
    HuVecF prev;
    int clamped = 0;
    VECSubtract(&self->m_tip, pull, &self->m_tip);
    prev.x = self->m_tip.x;
    prev.y = self->m_tip.y;
    prev.z = self->m_tip.z;
    self->m_tipVel.y = self->m_tipVel.y - 0.27240694444444447;
    VECAdd(&self->m_tipVel, &self->m_tip, &self->m_tip);
    float x = self->m_tip.x;
    float y = self->m_tip.y;
    float z = self->m_tip.z;
    float mag = sqrt(x * x + y * y + z * z);
    float len = self->m_len;
    if (mag > len) {
        x = len * (x / mag);
        y = len * (y / mag);
        z = len * (z / mag);
        self->m_tip.x = x;
        self->m_tip.y = y;
        self->m_tip.z = z;
        clamped = 1;
    }
    VECSubtract(&self->m_tip, &prev, &self->m_tipVel);
    VECScale(&self->m_tipVel, &self->m_tipVel, 0.99f);
    if (self->m_flag[29] != 0) {
        VECScale(&self->m_tipVel, &self->m_tipVel, 0.9f);
    } else {
        VECScale(&self->m_tipVel, &self->m_tipVel, 0.99f);
    }
    return clamped;
}

// stepNode: integrate one node with gravity and a blend of force and tip velocity
extern "C" void fn_1_805C(m579::CFishMan *self, int idx, HuVecF *force, float weight)
{
    HuVecF a;
    HuVecF b;
    HuVecF c;
    // ORIGINAL BUG (kept): (1.0 - weight) is truncated to an integer before use
    int inv = 1.0 - weight;
    VECScale(force, &a, weight);
    VECScale(&self->m_tipVel, &b, (float)inv);
    VECAdd(&a, &b, &c);
    c.y = c.y - 0.27240694444444447;
    VECAdd(&self->m_nodeVel[idx], &c, &self->m_nodeVel[idx]);
    VECAdd(&self->m_nodeVel[idx], &self->m_node[idx], &self->m_node[idx]);
}

// constrainFwd: keep neighbouring nodes within len/29 of each other (nodes 1..27, towards the tip)
extern "C" void fn_1_8180(m579::CFishMan *self)
{
    HuVecF d;
    float mag;
    float seg = self->m_len / 29.0f;
    for (int i = 1; i < 0x1C; i++) {
        HuVecF *p = &self->m_node[i];
        HuVecF *q = &self->m_node[i - 1];
        VECSubtract(p, q, &d);
        mag = VECMag(&d);
        if (mag > seg) {
            mag = seg / mag;
            VECScale(&d, p, mag);
            VECAdd(p, q, p);
        }
    }
}

// constrainBack: same, walking from node 28 back to node 1
extern "C" void fn_1_826C(m579::CFishMan *self)
{
    HuVecF d;
    float mag;
    float seg = self->m_len / 29.0f;
    for (int i = 0x1C; i > 0; i--) {
        HuVecF *p = &self->m_node[i];
        HuVecF *q = &self->m_node[i + 1];
        VECSubtract(p, q, &d);
        mag = VECMag(&d);
        if (mag > seg) {
            mag = seg / mag;
            VECScale(&d, p, mag);
            VECAdd(p, q, p);
        }
    }
}

// constrainEnds: pin node 0 to the origin and node 29 to the tip, keep every node inside both radii
extern "C" void fn_1_8358(m579::CFishMan *self)
{
    HuVecF d;
#ifdef TARGET_PC
    d.x = d.y = d.z = 0.0f; // ORIGINAL BUG: d is uninitialised when the first VECScale below runs
#endif
    self->m_node[0].x = 0.0f;
    self->m_node[0].y = 0.0f;
    self->m_node[0].z = 0.0f;
    self->m_node[29].x = self->m_tip.x;
    self->m_node[29].y = self->m_tip.y;
    self->m_node[29].z = self->m_tip.z;
    for (int i = 1; i < 0x1D; i++) {
        float mag;
        float lim;
        float t;
        HuVecF *p;
        t = (float)i / 29.0f;
        p = &self->m_node[i];
        lim = self->m_len * t;
        mag = VECMag(p);
        if (mag > lim) {
            // ORIGINAL BUG: scales the uninitialised d instead of p
            mag = lim / mag;
            VECScale(&d, &d, mag);
        }
        lim = self->m_len * (1.0f - t);
        VECSubtract(p, &self->m_tip, &d);
        mag = VECMag(&d);
        if (mag > lim) {
            mag = lim / mag;
            VECScale(&d, p, mag);
            VECAdd(p, &self->m_tip, p);
        }
    }
}

// updateLine: one physics step of the whole line; hooked != 0 pins the line along the tip direction
extern "C" void fn_1_84EC(m579::CFishMan *self, HuVecF *force, u8 hooked)
{
    for (int i = 0; i < 30; i++) {
        HuVecF prev;
        prev.x = self->m_node[i].x;
        prev.y = self->m_node[i].y;
        prev.z = self->m_node[i].z;
        // ORIGINAL BUG (kept): the weight is truncated to an integer (0, or 1 for the last node)
        int t = (float)i / 29.0f;
        if (hooked != 0) {
            VECScale(&self->m_tip, &self->m_node[i], t);
            VECSubtract(&self->m_node[i], &prev, &self->m_nodeVel[i]);
        } else {
            fn_1_805C(self, i, force, t);
        }
    }
    if (hooked == 0) {
        fn_1_8358(self);
        fn_1_826C(self);
        fn_1_8180(self);
    }
    for (int i = 0; i < 30; i++) {
        if (self->m_flag[i] != 0) {
            VECScale(&self->m_nodeVel[i], &self->m_nodeVel[i], 0.7f);
        } else {
            VECScale(&self->m_nodeVel[i], &self->m_nodeVel[i], 0.8f);
        }
    }
}
