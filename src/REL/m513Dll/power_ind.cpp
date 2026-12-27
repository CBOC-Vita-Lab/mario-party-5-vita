#include "game/hu3d.h"
#include "game/data.h"
extern "C" {
#include "game/sprite.h"
}
#include "dolphin/gx.h"
#include "REL/m513Dll.h"
#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
#endif
#ifdef TARGET_PC
#include "port/pass_reuse.h"
#endif

extern "C" void fn_1_B2AC(m513::CPowerInd *self);
extern "C" void fn_1_B458(m513::CPowerInd *self, Mtx mtx);

extern "C" void fn_1_AE0C(HU3DMODEL *modelP, Mtx *mtx)
{
    m513::CPowerInd *self = m513::CPowerInd::GetSingletonPtrRaw();
    fn_1_B458(self, *mtx);
}

// VARS OK: only the ext of the model id differs (orig mr after Hu3DModelCreate, ours extsh at the assignment); same logic
m513::CPowerInd::CPowerInd()
{
    int hook = Hu3DHookFuncCreate(fn_1_AE0C);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_AE0C); /* copies the screen, touches no vertices */
#endif
    Hu3DModelLayerSet(hook, 4);
    Hu3DModelCameraSet(hook, 1);
    fn_1_B2AC(this);
    m_scroll[0] = 0;
    m_scroll[1] = 0;
    m_scroll[2] = 0;
    m_anim_960EC = HuSprAnimRead(HuDataSelHeapReadNum(0x470015, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim_960EC);
    m_anim_960F0 = HuSprAnimRead(HuDataSelHeapReadNum(0x470016, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim_960F0);
    m_anim_960F4 = HuSprAnimRead(HuDataSelHeapReadNum(0x470017, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim_960F4);
    m_anim_960F8 = HuSprAnimRead(HuDataSelHeapReadNum(0x470018, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim_960F8);
    for (int i = 0; i < 32; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(i + 0x470019, HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(m_anim[i]);
    }
}

m513::CPowerInd::~CPowerInd()
{
    HuSprAnimKill(m_anim_960EC);
    HuSprAnimKill(m_anim_960F0);
    HuSprAnimKill(m_anim_960F4);
    HuSprAnimKill(m_anim_960F8);
    for (int i = 0; i < 32; i++) {
        HuSprAnimKill(m_anim[i]);
    }
}

void m513::CPowerInd::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m513::CPowerInd::on_update()
{
    m_scroll[0] += 0.003f;
    m_scroll[1] += 0.003f;
    m_scroll[2] += 0.003f;
}

extern "C" void fn_1_B2AC(m513::CPowerInd *self)
{
    GXInitTexObj(&self->m_texObj, self->m_image, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&self->m_texObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

extern "C" void fn_1_B338(m513::CPowerInd *self)
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(self->m_image, GX_FALSE);
}

extern "C" void fn_1_B390(m513::CPowerInd *self, Mtx mtx)
{
    HU3DCAMERA *cam = &Hu3DCamera[Hu3DCameraNo];
    Mtx concat;
    Mtx proj;
    GXSetNumTexGens(1);
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, mtx, concat);
    GXLoadTexMtxImm(concat, GX_TEXMTX0 + 0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, 0x1E, GX_FALSE, GX_PTIDENTITY);
}

extern "C" void fn_1_B458(m513::CPowerInd *self, Mtx mtx)
{
    HU3DCAMERA *cam;
    Mtx proj;
    Mtx concat;
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    cam = &Hu3DCamera[Hu3DCameraNo];
    GXSetNumTexGens(1);
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
#ifdef TARGET_PC
    static PortPassKeep keep;
    static Mtx kept;
    Mtx seen;
    PSMTXCopy(mtx, seen);
    const int reuse = PortCopyReuse(&keep, seen, kept); /* every second picture: the copy of the last one, where it was seen then */
    PSMTXConcat(proj, seen, concat);
#else
    PSMTXConcat(proj, mtx, concat);
#endif
    GXLoadTexMtxImm(concat, GX_TEXMTX0 + 0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, 0x1E, GX_FALSE, GX_PTIDENTITY);
#ifdef TARGET_PC
    if (reuse) {
        return;
    }
#endif
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(self->m_image, GX_FALSE);
}
