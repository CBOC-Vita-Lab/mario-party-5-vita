#ifndef M536_GUN_H
#define M536_GUN_H

#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/linknode.h"
#include "REL/mg_cpp/model.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m536 {
    // One cannon/gun actor (body, wheel and shadow models are shared copies of CGun's models)
    class CGunAnim : public CLinkNode<CGunAnim> {
    public:
        typedef void (CGunAnim::*AnimProc)();

        CGunAnim(CModel *mdlA, CModel *mdlB, CModel *mdlC, int id);
        void proc_none();
        void proc_idle();

        static void Close();
        static void UpdateAll();
        static void Update(CGunAnim *anim);
        static void SetRotY(int id, float rotY);
        static void SetPos(int id, HuVecF *pos);
        static void StartShadow(int id);
        static void StartBody(int id);
        static void StartWheel(int id, int mode);
        static void ExecList(CLinkNodeBase *list, void (*func)(CGunAnim *));
        static void ExecList(CGunAnim *begin, CGunAnim *end, void (*func)(CGunAnim *));

    public:
        AnimProc m_proc; //0x8
        CModel m_mdlA; //0x14
        CModel m_mdlB; //0x16
        CModel m_mdlC; //0x18
        int m_id; //0x1C
        float m_pos[3]; //0x20
        float m_rotY; //0x2C
        int m_count; //0x30
        static CLinkList<CGunAnim> s_list;
    };

    class CGun : private CGameObject, public CSingleton<CGun> {
    public:
        CGun();
        ~CGun();
        virtual void set_phase(int phase);
        virtual void on_update();

    private:
        CModel m_mdlA; //0x10
        CModel m_mdlB; //0x12
        CModel m_mdlC; //0x14
        u8 m_unused[0x42]; //0x16 - never accessed, but the original allocates 0x58 bytes
    };
};

#endif
