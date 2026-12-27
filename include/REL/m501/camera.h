#ifndef M501_CAMERA_H
#define M501_CAMERA_H

#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/camera.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m501 {
    class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
    private:
        typedef void (CCameraObj::*CameraProc)();
        
    public:
        CCameraObj();
        ~CCameraObj();
        
        void set_focus_player(HuVecF *pos);
        virtual void set_phase(int phase);
        virtual void on_update();
        
    private:
        void proc_focus_player();
        void proc_null();
        void proc_move_up();
        void proc_idle();
        
    private:
        void setProc(CameraProc proc)
        {
            m_proc = proc;
        }
        
    private:
        CCamera m_camera; //0x10
        CCameraView m_viewCur; //0x34
        CCameraView m_viewTo; //0x50
        int m_timer; //0x6C
        CameraProc m_proc; //0x70
        HU3DMODELID m_motionMdl; //0x7C
    };
};

#endif
