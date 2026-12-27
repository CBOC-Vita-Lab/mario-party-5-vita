#ifndef REL_SYSTEMDLL_H
#define REL_SYSTEMDLL_H

// systemDll (Nel) shared module header. SYS and the Md* work structs live in systemDll/work.h.
// Owner: nel.c worker.

#include "REL/systemDll/work.h"


// Md* helpers defined in the other systemDll units (signatures from their definitions)
void MdSpriteCreate(SYS *sys);
HuVec2f *MdSpritePosGet(int grpNo, int memberNo);
void MdModelCreate(SYS *sys);
void MdToueiMdlInit(SYS *sys);
void MdToueiTexBufInit(SYS *sys);
void MdParticleCreate(SYS *sys);
void MdRingCreate(SYS *sys);
void MdFukiInit(SYS *sys);
void MdMathModel3Dto2D(int mdlNo, int cameraNo, HuVecF *out);
void MdMathCurveInit(int sampleNum, float *sampleT, float *sample, float *sampleSlope);
void MdMathCurveGet(float *out, int sampleNum, float *sampleT, float *sample, float *sampleSlope, float t);
void MdMathLerpScaleOfs(HuVecF *out, float a, float b, float t, float ofs);
void MdMathPoint3Dto2D(HuVecF *pos, int cameraNo, HuVecF *out);

#endif
