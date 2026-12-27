#include "REL/mg_cpp/camera.h"
#include "game/pad.h"

void CCamera::printView()
{
    CCameraView view;
    getView(view);
    //TODO: Find a less hacky way to pass these to printf as int
    printf("{{0x%08x,0x%08x,0x%08x},{0x%08x,0x%08x,0x%08x,0x%08x}},\n",
        ASINT(view.pos.x), ASINT(view.pos.y), ASINT(view.pos.z),
        ASINT(view.rot.x), ASINT(view.rot.y), ASINT(view.rot.z), ASINT(view.rot.w));
}
#undef ASINT

float CCamera::GetStickX(int padNo)
{
    return HuPadStkX[padNo]*(1.0f/56.0f);
}

float CCamera::GetStickY(int padNo)
{
    return HuPadStkY[padNo]*(1.0f/56.0f);
}

float CCamera::GetSubStickX(int padNo)
{
    return HuPadSubStkX[padNo]*(1.0f/59.0f);
}

float CCamera::GetSubStickY(int padNo)
{
    return HuPadSubStkY[padNo]*(1.0f/59.0f);
}

void CCamera::debugView(int padNo)
{
    u32 btn = HuPadBtn[padNo];
    if(btn & PAD_BUTTON_Y) {
        m_up.x = 0;
        m_up.y = 1;
        m_up.z = 0;
    }
    float rx = -4*CCamera::GetStickX(padNo);
    float ry = -4*CCamera::GetStickY(padNo);
    rotate(ry, rx);
    bool fast = (u8)((btn & PAD_BUTTON_B) != 0);
    float speed = (fast) ? 70.0f : 20.0f;
    Mtx lookAtInv;
    getLookAtMtxInverse(lookAtInv);
    HuVecF ofs1;
    ofs1.x = (speed*((btn & PAD_BUTTON_RIGHT) != 0))-(speed*((btn & PAD_BUTTON_LEFT) != 0));
    ofs1.y = (speed*((btn & PAD_BUTTON_UP) != 0))-(speed*((btn & PAD_BUTTON_DOWN) != 0));
    ofs1.x += speed*GetSubStickX(padNo);
    ofs1.z = 0;
    MTXMultVecSR(lookAtInv, &ofs1, &ofs1);
    ofs1.y += speed*GetSubStickY(padNo);
    applyOffset(ofs1);
    HuVecF ofs2;
    ofs2.x = 0;
    ofs2.y = 0;
    ofs2.z = ((btn & PAD_BUTTON_X) != 0)-((btn & PAD_BUTTON_A) != 0);
    MTXMultVecSR(lookAtInv, &ofs2, &ofs2);
    ofs2.y = 0;
    float mag = VECMag(&ofs2);
    if(mag > 1e-10f) {
        VECScale(&ofs2, &ofs2, speed/mag);
        applyOffset(ofs2);
    }
    if(HuPadBtnDown[padNo] & PAD_BUTTON_B) {
        printView();
    }
    
}