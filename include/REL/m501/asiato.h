#ifndef M501_ASIATO_H
#define M501_ASIATO_H

#include "REL/mg_cpp/linknode.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m501 {

struct CAsiatoDrawData {
    Mtx mtx; //0x00
    HU3DMODELID mdlId; //0x30
};

class CAsiato : public CLinkNode<CAsiato> {
public:
    CAsiato(HuVecF *pos, float angle);
    
    static void update(CAsiato *asiato);
    static void drawHook(HU3DMODEL *modelP, Mtx *mtx);
    static void drawAsiato(CAsiato *asiato, CAsiatoDrawData *drawData);
    static void execAsiatoList(CLinkNodeBase *list, void (*func)(CAsiato *));
    static void drawAsiatoList(CLinkNodeBase *list, CAsiatoDrawData *drawData);
    static void execAsiatoList(CAsiato *begin, CAsiato *end, void (*func)(CAsiato *));
    
public:
    HuVecF m_pos; //0x08
    float m_angle; //0x14
    int m_time; //0x18
};

class CAsiatoMan {
public:
    static void init();
    static void update();
    static void close();
    
private:
    static CLinkList<CAsiato> s_objectList;
    friend class CAsiato;
};

};

#endif
