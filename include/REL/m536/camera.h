#ifndef M536_CAMERA_H
#define M536_CAMERA_H

#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/camera.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m536 {
    class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
    private:
        typedef void (CCameraObj::*CameraProc)();

    public:
        CCameraObj();
        ~CCameraObj();

        void start_end_view();
        virtual void set_phase(int phase);
        virtual void on_update();

        static s16 CalcPan(HuVecF *pos);
        static s16 CalcVolume(HuVecF *pos);

    private:
        void proc_idle();
        void proc_debug();
        void proc_intro();
        void proc_end_view();

    private:
        void setProc(CameraProc proc)
        {
            m_proc = proc;
        }

    private:
        CCamera m_camera; //0x10
        int m_timer; //0x34
        CameraProc m_proc; //0x38
        HU3DMODELID m_motionMdl; //0x44
        int m_introSe; //0x48
    };
};

#endif
