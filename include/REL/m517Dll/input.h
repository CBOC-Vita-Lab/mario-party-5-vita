#ifndef M517_INPUT_H
#define M517_INPUT_H

#include "humath.h"
#include "game/hu3d.h"

// Controller front-ends: a pad (human) and two kinds of CPU controller.
// update() fills out->x / out->y with the stick direction and out->z with its strength.
class CInput {
public:
    CInput();
    virtual ~CInput() {}
    virtual void update(HuVecF *out) = 0;

    void poll();
    // last polled stick state: x, y, strength
    HuVecF m_vec; //0x04

protected:
    int m_level;  //0x10 (CPU difficulty index 0..3)
};

class CInputPad : public CInput {
public:
    CInputPad(int idx);
    ~CInputPad() {}
    virtual void update(HuVecF *out);

private:
    int m_idx;   //0x14
    int m_padNo; //0x18
};

// CPU controller 1: steers a ball around the opponent
class CInputAI : public CInput {
public:
    CInputAI(int target, int level);
    ~CInputAI();
    virtual void update(HuVecF *out);

private:
    bool calcTarget(float dist);
    HuVecF calcCircle(float dist, float angle, bool useDir);
    HuVecF calcFlee(float dist);
    float orient(HuVecF a, HuVecF b, HuVecF c);
    bool straddle(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d);
    bool segIntersect(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d);
    void scanPlayers();

    HuVecF m_selfPos;   //0x14
    HuVecF m_targetPos; //0x20
    HuVecF m_targetDir; //0x2C
    float m_targetSpeed;//0x38
    int m_target;       //0x3C
    HuVecF m_move;      //0x40 (x, strength, z)
    HuVecF m_goal;      //0x4C
    HuVecF m_goalSmooth;//0x58
    float m_time;       //0x64
    bool m_active;      //0x68
};

// CPU controller 2: picks one of the three opponents
class CInputAI2 : public CInput {
public:
    CInputAI2(int level);
    ~CInputAI2() {}
    virtual void update(HuVecF *out);

private:
    void pickTarget();
    void scanPlayers();
    int getLevel() { return m_level; }

    HuVecF m_selfPos;      //0x14
    HuVecF m_oppPos[3];    //0x20
    HuVecF m_oppVel[3];    //0x44
    float m_selfSpeed;     //0x68
    u8 m_oppOut[3];        //0x6C
    u8 m_oppBall[3];       //0x6F
    float m_time;          //0x74
    int m_curOpp;          //0x78
    int m_mode;            //0x7C
    u32 m_count;           //0x80
};

#endif
