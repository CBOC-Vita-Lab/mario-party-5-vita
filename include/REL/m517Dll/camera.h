#ifndef M517_CAMERA_H
#define M517_CAMERA_H

// TODO(shared header): m517 reuses the corrected CGameObject/CSingleton copies made for m501.
#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/camera.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m517 {
    class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
    private:
        typedef void (CCameraObj::*CameraProc)();

    public:
        CCameraObj();
        ~CCameraObj();

        virtual void set_phase(int phase);
        virtual void on_update();

        void setCloseView(u8 closeView) { m_closeView = closeView; }

    private:
        void proc_idle();
        void proc_move_up();
        void proc_ease_view();

    private:
        void setProc(CameraProc proc)
        {
            m_proc = proc;
        }

    private:
        CCamera m_camera;      //0x10
        CCameraView m_viewCur; //0x34
        CCameraView m_viewTo;  //0x50
        int m_timer;           //0x6C
        CameraProc m_proc;     //0x70
        u8 m_closeView;        //0x7C
        HU3DMODELID m_motionMdl; //0x7E
    };
};

#endif
