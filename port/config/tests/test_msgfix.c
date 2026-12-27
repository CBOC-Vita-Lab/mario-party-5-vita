#include "mp5_msgfix.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static uint32_t be(const unsigned char*p){return p[0]<<24|p[1]<<16|p[2]<<8|p[3];}
static void show(const unsigned char*m,FILE*f){for(;*m;m++){unsigned c=*m;
 if(c==14||c==28||c==30||c==31){fprintf(f,"{%u:%u}",c,m[1]);m++;continue;}
 if(c==16)fputc(' ',f);else if(c==10)fputs(" | ",f);else if(c==130)fputc(',',f);else if(c==133)fputc('.',f);else if(c==194)fputc('!',f);else if(c==195)fputc('?',f);else if(c==92)fputc('\'',f);else if(c==61)fputc('-',f);
 else if(c>=32&&c<127)fputc(c,f);else fprintf(f,"{%u}",c);}}
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"rb");fseek(f,0,SEEK_END);long n=ftell(f);fseek(f,0,SEEK_SET);unsigned char*d=malloc(n);fread(d,1,n,f);
 uint32_t nd=be(d);int changed=0,total=0;
 for(uint32_t k=0;k<nd;k++){const unsigned char*dir=d+4+be(d+4+k*4);uint32_t cnt=be(dir);
  for(uint32_t m=0;m<cnt;m++){const unsigned char*msg=dir+4+be(dir+4+m*4)+4;total++;
   const unsigned char*r=mp5_msgfix(msg,(k<<16)|m);
   if(argc>2){ if(r){printf("%04x%04x\n  - ",k,m);show(msg,stdout);printf("\n  + ");show(r,stdout);printf("\n");} }
   if(r)changed++;
   const unsigned char*q=r?r:msg; /* leftovers */
   char buf[4000];FILE*t=fmemopen(buf,sizeof buf,"w");show(q,t);fclose(t);
   const char*bad[]={"Memory Card","GameCube","Controller","Socket","POWER","Rumble Feature","Control Stick","Slot "};
   for(int b=0;b<8;b++)if(strstr(buf,bad[b])&&argc>3)printf("LEFT %04x%04x %s: %s\n",k,m,bad[b],buf);
  }}
 fprintf(stderr,"%d of %d messages changed, rules %d\n",changed,total,mp5_msgfix_rule_count());
 return 0;}
