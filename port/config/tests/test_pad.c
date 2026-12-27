#include "pad_map_core.h"
#include "ui/controls_layout.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 mp5_hw_sample h; mp5_gcpad o;
 memset(&h,0,sizeof h); h.lx=h.ly=h.rx=h.ry=128;
 mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==0&&o.sx==0&&o.sy==0);
 h.buttons=MPB_CROSS; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_A&&o.ax==255);
 mp5_pad_map(&h,1,0,100,&o); assert(o.buttons==MPG_B);        /* Nintendo-style: Cross = B */
 h.buttons=MPB_TRIANGLE; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_Y);
 mp5_pad_map(&h,1,0,100,&o); assert(o.buttons==MPG_X);
 h.buttons=MPB_L2; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_L&&o.tl==255);   /* handheld L */
 h.buttons=MPB_R2; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_R&&o.tr==255);
 h.pstv=1; h.buttons=MPB_R2; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_Z);       /* PS TV: R2 = Z */
 h.buttons=MPB_R1; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_R);
 h.pstv=0; h.buttons=MPB_SELECT; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_Z);
 h.buttons=0; h.rear=1; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==0);
 mp5_pad_map(&h,0,1,100,&o); assert(o.buttons==MPG_Z);
 mp5_pad_map(&h,0,2,100,&o); assert(o.buttons==MPG_L&&o.tl==255);
 h.rear=2; mp5_pad_map(&h,0,2,100,&o); assert(o.buttons==MPG_R);
 h.rear=0;
 h.buttons=MPB_UP|MPB_START; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==(MPG_UP|MPG_START));
 /* sticks: full right, full up, centre dead zone, scale */
 h.buttons=0; h.lx=255; h.ly=128; mp5_pad_map(&h,0,0,100,&o); printf("full right %d %d\n",o.sx,o.sy); assert(o.sx==56&&o.sy==0);   /* the GameCube's circle limit */
 h.lx=128; h.ly=0; mp5_pad_map(&h,0,0,100,&o); assert(o.sy==56&&o.sx==0);
 h.ly=128; h.lx=255; mp5_pad_map(&h,0,0,60,&o); assert(o.sx==56);   /* the lowest sensitivity still reaches full speed */
 h.lx=140;h.ly=128; mp5_pad_map(&h,0,0,100,&o); assert(o.sx==0);
 h.lx=128+70;h.ly=128; mp5_pad_map(&h,0,0,100,&o); int a=o.sx; mp5_pad_map(&h,0,0,150,&o); printf("half %d -> sens10 %d\n",a,o.sx); assert(o.sx>a);
 mp5_pad_map(&h,0,0,60,&o); assert(o.sx<a);
 h.lx=255;h.ly=0; mp5_pad_map(&h,0,0,100,&o); printf("diag %d %d\n",o.sx,o.sy); assert(o.sx==o.sy&&o.sx>35&&o.sx<=39);
 h.rx=255;h.ry=128; mp5_pad_map(&h,0,0,100,&o); assert(o.cx==44);
 /* glyph sources follow the layout */
 assert(mp5_layout_source(0,0,GCB_A)==VS_CROSS&&mp5_layout_source(1,0,GCB_A)==VS_CIRCLE&&mp5_layout_source(0,1,GCB_Z)==VS_REAR&&mp5_layout_source(0,0,GCB_Z)==VS_SELECT);
 /* touch zones */
 assert(mp5_touch_zones(100,100,1920,1080)==MP5_TOUCH_TL&&mp5_touch_zones(1900,50,1920,1080)==MP5_TOUCH_TR&&mp5_touch_zones(960,50,1920,1080)==0&&mp5_touch_zones(100,900,1920,1080)==0);
 memset(&h,0,sizeof h); h.lx=h.ly=h.rx=h.ry=128; h.touch=MP5_TOUCH_TL|MP5_TOUCH_TR; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==(MPG_START|MPG_B));
 /* D-pad drives the stick only while the stick rests, and only with the setting; diagonals stay on the circle */
 { mp5_map_opts op = { 0, 0, 100, 1 };
   memset(&h,0,sizeof h); h.lx=h.ly=h.rx=h.ry=128; h.buttons=MPB_RIGHT; mp5_pad_map_ex(&h,&op,&o); assert(o.sx==56&&o.sy==0&&(o.buttons&MPG_RIGHT));
   h.buttons=MPB_UP|MPB_LEFT; mp5_pad_map_ex(&h,&op,&o); assert(o.sx==-39&&o.sy==39);
   h.buttons=MPB_DOWN; mp5_pad_map_ex(&h,&op,&o); assert(o.sy==-56);
   h.lx=0; h.buttons=MPB_UP; mp5_pad_map_ex(&h,&op,&o); assert(o.sx==-56&&o.sy==0);   /* stick wins */
   { mp5_tap_state t={0,0,0}; uint32_t one=1,tap[2]={1,0},again[2]={0,1},zero=0;
     assert(mp5_tap_latch(&t,tap,2)==1&&mp5_tap_latch(&t,&zero,1)==0);                  /* a tap between two steps is seen once */
     assert(mp5_tap_latch(&t,&one,1)==1&&mp5_tap_latch(&t,again,2)==0&&mp5_tap_latch(&t,&one,1)==1); }   /* re-press while held: a new press */
   op.dpad_stick=0; h.lx=128; mp5_pad_map_ex(&h,&op,&o); assert(o.sx==0&&o.sy==0&&(o.buttons&MPG_UP)); }
 /* handheld: L1 / R1 (a merged pad) count as the shoulders; PS TV: L1 and L2 are L, analog L2 keeps its travel, R1 is R, R2 is Z */
 memset(&h,0,sizeof h); h.lx=h.ly=h.rx=h.ry=128; h.buttons=MPB_L1; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_L&&o.tl==255);
 h.buttons=MPB_R1; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_R&&o.tr==255);
 h.pstv=1; h.buttons=0; h.lt=60; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==0&&o.tl==60);  /* half travel: analog only, no click */
 h.lt=200; mp5_pad_map(&h,0,0,100,&o); assert(o.buttons==MPG_L&&o.tl==255);
 /* Nintendo-style on a PS TV pad: Circle = A, Cross = B, Triangle = X, Square = Y, R2 still Z */
 h.lt=0; h.buttons=MPB_CIRCLE|MPB_R2; mp5_pad_map(&h,1,0,100,&o); assert(o.buttons==(MPG_A|MPG_Z)&&o.ax==255);
 puts("pad ok");return 0;}
