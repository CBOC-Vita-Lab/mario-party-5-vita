#ifndef M536_STAGE_H
#define M536_STAGE_H

#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/linknode.h"
#include "REL/mg_cpp/model.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m536 {
    // Animated background character; the stage creates 8 of them (two per player slot)
    class CStageAnim : public CLinkNode<CStageAnim> {
    public:
        CStageAnim(CModel *model, int id, float rotY);
        static void Close();
        static void UpdateAll();
        static void Update(CStageAnim *anim);
        static void Start(int id);
        static void ExecList(CLinkNodeBase *list, void (*func)(CStageAnim *));
        static void ExecList(CStageAnim *begin, CStageAnim *end, void (*func)(CStageAnim *));

    public:
        CModel m_model; //0x8
        int m_id; //0xC
        static CLinkList<CStageAnim> s_list;
    };

    class CStage : private CGameObject, public CSingleton<CStage> {
    public:
        CStage();
        virtual ~CStage();
        virtual void set_phase(int phase);
        virtual void on_update();

    private:
        CModel m_stageModel; //0x10
        CModel m_model1; //0x12
        CModel m_model2; //0x14
        CModel m_animModelA; //0x16
        CModel m_animModelB; //0x18
        int m_timer[4]; //0x1C
    };
    class CStage2 : private CGameObject, public CSingleton<CStage2> {
    public:
        CStage2();
        virtual void set_phase(int phase);
        virtual void on_update();
        virtual ~CStage2();

    private:
        CModel m_model; //0x10
        HU3DMODELID m_mdl[4]; //0x12
        HuVecF m_pos[4]; //0x1C
    };
};

#endif
