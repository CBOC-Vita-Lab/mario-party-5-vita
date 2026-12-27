#define _MATH_H
#include "game/hu3d.h"
#include "string.h"

#include "REL/m575dll.h"


void fn_1_9320(M575Rigid *rb, u16 type, f32 mass, f32 arg1, f32 arg2)
{
    Vec v;

    memset(rb, 0, 0xEC);
    rb->mass = mass;
    rb->type = type;
    switch (type) {
    case 0:
        rb->inertia.x = ((rb->mass * (arg1 * arg1)) / 4.0f) + ((rb->mass * (arg2 * arg2)) / 12.0f);
        rb->inertia.y = (rb->mass * (arg1 * arg1)) / 2.0f;
        rb->inertia.z = ((rb->mass * (arg1 * arg1)) / 4.0f) + ((rb->mass * (arg2 * arg2)) / 12.0f);
        break;
    default:
        v.x = v.y = v.z = arg1;
        rb->inertia.x = (v.y * (v.z * (rb->mass * v.x)) * ((v.y * v.y) + (v.x * v.x))) / 12.0f;
        rb->inertia.y = (v.y * (v.z * (rb->mass * v.x)) * ((v.x * v.x) + (v.z * v.z))) / 12.0f;
        rb->inertia.z = (v.y * (v.z * (rb->mass * v.x)) * ((v.y * v.y) + (v.z * v.z))) / 12.0f;
        break;
    }
    rb->unkE4 = arg1;
    rb->unkE8 = arg2;
    PSMTXIdentity(rb->invInertia);
    rb->invInertia[0][0] = 1.0f / rb->inertia.x;
    rb->invInertia[1][1] = 1.0f / rb->inertia.y;
    rb->invInertia[2][2] = 1.0f / rb->inertia.z;
    PSMTXIdentity(rb->rot);
    rb->rot[0][0] = -1.0f;
    rb->rot[2][2] = -1.0f;
    rb->pos = (Vec){ 0.0f, 0.0f, 0.0f };
    rb->angMom = (Vec){ 0.0f, 0.0f, 0.0f };
    rb->force = (Vec){ 0.0f, 0.0f, 0.0f };
    rb->torque = (Vec){ 0.0f, 0.0f, 0.0f };
    rb->unkC0 = (Vec){ 0.0f, 0.0f, 0.0f };
}

void fn_1_96F8(M575Rigid *volatile rb)
{
    memset(rb, 0, 0xEC);
}


void fn_1_9728(M575Rigid *rb)
{
    Mtx worldInv;
    Mtx skew;
    Mtx dRot;
    Mtx rotT;
    Vec vel;
    Vec w;

    PSMTXTranspose(rb->rot, rotT);
    PSMTXConcat(rb->rot, rb->invInertia, worldInv);
    PSMTXConcat(worldInv, rotT, worldInv);
    PSMTXMultVec(worldInv, &rb->angMom, &w);
    PSVECScale(&rb->pos, &vel, 1.0f / rb->mass);
    rb->unkC0.x = rb->unkC0.x + (16.666666f * vel.x);
    rb->unkC0.y = rb->unkC0.y + (16.666666f * vel.y);
    rb->unkC0.z = rb->unkC0.z + (16.666666f * vel.z);
    rb->pos.x = rb->pos.x + (16.666666f * rb->force.x);
    rb->pos.y = rb->pos.y + (16.666666f * rb->force.y);
    rb->pos.z = rb->pos.z + (16.666666f * rb->force.z);
    rb->angMom.x = rb->angMom.x + (16.666666f * rb->torque.x);
    rb->angMom.y = rb->angMom.y + (16.666666f * rb->torque.y);
    rb->angMom.z = rb->angMom.z + (16.666666f * rb->torque.z);
    PSMTXIdentity(skew);
    skew[0][0] = 0.0f;
    skew[0][1] = -w.z;
    skew[0][2] = w.y;
    skew[1][0] = w.z;
    skew[1][1] = 0.0f;
    skew[1][2] = -w.x;
    skew[2][0] = -w.y;
    skew[2][1] = w.x;
    skew[2][2] = 0.0f;
    PSMTXConcat(skew, rb->rot, dRot);
    rb->rot[0][0] = rb->rot[0][0] + (16.666666f * dRot[0][0]);
    rb->rot[0][1] = rb->rot[0][1] + (16.666666f * dRot[0][1]);
    rb->rot[0][2] = rb->rot[0][2] + (16.666666f * dRot[0][2]);
    rb->rot[1][0] = rb->rot[1][0] + (16.666666f * dRot[1][0]);
    rb->rot[1][1] = rb->rot[1][1] + (16.666666f * dRot[1][1]);
    rb->rot[1][2] = rb->rot[1][2] + (16.666666f * dRot[1][2]);
    rb->rot[2][0] = rb->rot[2][0] + (16.666666f * dRot[2][0]);
    rb->rot[2][1] = rb->rot[2][1] + (16.666666f * dRot[2][1]);
    rb->rot[2][2] = rb->rot[2][2] + (16.666666f * dRot[2][2]);
    PSVECNormalize((Vec *)&rb->rot[0][0], (Vec *)&rb->rot[0][0]);
    PSVECNormalize((Vec *)&rb->rot[1][0], (Vec *)&rb->rot[1][0]);
    PSVECNormalize((Vec *)&rb->rot[2][0], (Vec *)&rb->rot[2][0]);
    PSMTXInverse(rb->rot, rb->rotInv);
    rb->force = (Vec){ 0.0f, 0.0f, 0.0f };
    rb->torque = (Vec){ 0.0f, 0.0f, 0.0f };
    PSVECScale(&rb->pos, &rb->pos, 0.9999f);
    PSVECScale(&rb->angMom, &rb->angMom, 0.9999f);
}

void fn_1_9B58(M575Rigid *rb, Vec *volatile arg1, Vec *volatile arg2)
{
    Vec cross;
    Vec diff;

    PSVECSubtract(&rb->unkC0, arg2, &diff);
    PSVECAdd(&rb->force, &diff, &rb->force);
    PSVECCrossProduct(arg1, &diff, &cross);
    PSVECAdd(&rb->torque, &cross, &rb->torque);
}
