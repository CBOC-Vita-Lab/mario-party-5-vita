#ifndef M536_KILLER_H
#define M536_KILLER_H

#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/linknode.h"
#include "REL/mg_cpp/model.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m536 {
    // One Bullet Bill. Eight of them are pooled; Start() launches an idle one.
    class CKillerBill : public CLinkNode<CKillerBill> {
    public:
        typedef void (CKillerBill::*BillProc)();

        CKillerBill(CModel *model, int index);

        void Start(int owner, HuVecF *pos, float rotY);
        void setProc(BillProc proc)
        {
            m_proc = proc;
        }

        void proc_fly();
        void proc_explode();
        void proc_hide();

        static bool HitCheck(int owner, HuVecF *pos);
        static void UpdateAll();
        static bool Spawn(int owner, HuVecF *pos, float rotY);
        static void Update(CKillerBill *bill);
        static void ExecList(CLinkNodeBase *list, void (*func)(CKillerBill *));
        static void ExecList(CKillerBill *begin, CKillerBill *end, void (*func)(CKillerBill *));

    public:
        BillProc m_proc; //0x8
        CModel m_model; //0x14
        u8 m_active; //0x16
        int m_index; //0x18
        int m_owner; //0x1C
        int m_count; //0x20
        HuVecF m_pos; //0x24
        HuVecF m_vel; //0x30
        float m_rotY; //0x3C
        static CLinkList<CKillerBill> s_list;
    };

    class CKiller : private CGameObject, public CSingleton<CKiller> {
    public:
        CKiller();
        ~CKiller();
        bool Fire(int slot, HuVecF *pos, float rotY);
        static void Close();
        virtual void set_phase(int phase);
        virtual void on_update();

    private:
        struct Slot {
            u8 m_active; //0x0
            int m_timer; //0x4
        };

    private:
        CModel m_model; //0x10
        Slot m_slot[4]; //0x14
    };
};

#endif
