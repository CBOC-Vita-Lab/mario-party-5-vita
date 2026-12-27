#ifndef M517_PAPER_EFF_H
#define M517_PAPER_EFF_H

#include "REL/m517Dll/gameobj.h"
#include "REL/m517Dll/autoptr.h"
#include "REL/m501/m501_singleton.h"
#include "humath.h"
#include "game/hu3d.h"
#include "game/sprite.h"

namespace m517 {
    // Glittering particles that follow a paper object (size 0x34)
    class CPaperSparkle : private CGameObject {
    public:
        CPaperSparkle(HuVecF *pos);
        ~CPaperSparkle();
        virtual void set_phase(int phase);
        void initParticle(HU3DPARTICLEDATA *p);
        void update(Mtx mtx);
        void setPos(HuVecF *pos);
        void setVel(HuVecF *vel);
        friend class CPaper;

    private:
        HU3DMODELID m_mdl;          //0x10
        ANIMDATA *m_anim;           //0x14
        HU3DPARTICLE *m_particle;   //0x18
        HuVecF m_pos;               //0x1C
        HuVecF m_vel;               //0x28
    };

    // Textures of the paper effects, one pair per player character (size 0x20)
    class CPaperImages : public CSingleton<CPaperImages> {
    public:
        CPaperImages();
        ~CPaperImages();
        ANIMDATA *getFront(int no);
        ANIMDATA *getBack(int no);

    private:
        ANIMDATA *m_front[4]; //0x0
        ANIMDATA *m_back[4];  //0x10
    };

    // Paper sheet that flutters up to a point, drawn as a grid mesh through a hook model (size 0x474)
    class CPaper : private CGameObject {
    public:
        CPaper(HuVecF *pos, HuVecF *target, HuVecF *rot, int no);
        ~CPaper();
        virtual void set_phase(int phase);
        virtual void on_update();
        void draw(Mtx *camMtx);
        void initGrid();
        void wave(int state);
        void drawGrid(u8 back);
        u8 getDone() { return m_unk5C; }

    private:
        HU3DMODELID m_mdl;                  //0x10
        ANIMDATA *m_front;                  //0x14
        ANIMDATA *m_back;                   //0x18
        float m_time;                       //0x1C
        HuVecF m_pos;                       //0x20
        HuVecF m_target;                    //0x2C
        HuVecF m_unk38;                     //0x38 (unused)
        HuVecF m_zero;                      //0x44
        HuVecF m_rot;                       //0x50
        u8 m_unk5C;                         //0x5C
        HuVecF m_grid[9][9];                //0x60
        u8 m_pad[0x30];                     //0x42C
        int m_state;                        //0x45C
        float m_width;                      //0x460
        int m_unk464;                       //0x464
        float m_height;                     //0x468
        int m_se;                           //0x46C
        CAutoPtr<CPaperSparkle> m_sparkle;  //0x470
    };
};

#endif
