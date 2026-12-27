#ifndef M536_SCORE_H
#define M536_SCORE_H

#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "game/hu3d.h"
#include "game/sprite.h"

namespace m536 {
    class CScore : private CGameObject, public CSingleton<CScore> {
    public:
        CScore();
        ~CScore();

        void setScore(int no, int score);
        void setDigits(int no, int digits);
        virtual void set_phase(int phase);
        virtual void on_update();

    private:
        struct Entry {
            HUSPRGRPID m_grp; //0x0
            int m_score; //0x4
            int m_digits; //0x8
            int m_timer[3]; //0xC
            float m_x; //0x18
            float m_y; //0x1C
        };
        void updateTimer(Entry *entry);
        void updateSprite(Entry *entry);

    private:
        bool m_active; //0x10
        Entry m_entry[4]; //0x14
    };
};

#endif
