#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { char pad[0x18]; u8 type, f19, channels, f1b; u16 rate, f1e; int f20, f24, f28, f2c, f30; int f34; int f38, f3c; } Info;
typedef struct { int id; u8 value; } Entry;
typedef struct { int value; u16 a,b; int pad; } Point;
 typedef struct { int value; u8 pad[3]; u8 flag; } Trail;
typedef struct { char pad[0x68]; unsigned int f68; int f6c,f70; Info *info; u8 *buffer; void *data; int f80,f84; int f88,f8c; u16 f90,f92; int f94,f98; u16 f9c,f9e; int fa0,fa4; u16 fa8,faa,fac,fae,fb0,fb2,fb4,fb6,fb8,fba; u8 fbc,fbd,fbe,fbf,fc0,fc1,fc2; } Obj;
typedef struct { char _0[4]; char f4[0xaa]; u8 slots[2]; char _b0[8]; u16 count; } obj_0203bad0_t;
typedef struct { char _pad0[0xae]; u8 f_ae,f_af; } state_0203baa0_t;
typedef struct { char pad[0x48]; int count; u8 bytes[1]; } T_0208822c;
struct Obj { char pad0[8]; char sub8[0xc]; char sub14[0x10]; int f24; char pad28[0x18]; int f40,f44; };
typedef struct { char pad[0xba]; short count; } CallbackObj;
typedef struct { CallbackObj *owner; } OwnerArg;
extern int Mod(int,int);
extern void *func_0203a7fc(int a0);
extern void *NNS_SndArcGetStrmInfo(int idx);
extern unsigned int NNS_SndArcGetFileOffset(unsigned int idx);
extern int func_0203ba80(obj_0203bad0_t *o);
extern void func_0203ba50(state_0203baa0_t *p);
struct S88350;
extern int NNS_SndStrmSetup(struct S88350 *p, int mode, int buf, int total, int a4, int a5, int a6, int a7);
extern void func_0203b9d4(int active,int unused,int *pos,int value,int arg4,OwnerArg ownerArg);
extern void NNS_SndStrmSetChannelPan(T_0208822c *p,int index,int a1);
extern int NNS_SndStrmStart(struct Obj *o);
/* This caller passes two extra arguments absent from the current callee C definition. */
extern int func_0203c5d0(char *p, int volume, int frames);
int func_0203bd9c(Obj *o) {
 Entry *e;
 int result=0;
 void *raw;
 u8 *p;
 unsigned int time;
 int i,j; Point *q; int base;
 Info *info; int mode; int n,step;
 e=NNS_SndArcGetStrmInfo(o->fac);
 if(e != 0) {
  raw=func_0203a7fc(e->id);
  if(raw != 0) {
   o->info=(Info *)((char *)raw+0x20);
   time=(o->info->rate*o->f68)/1000;
   p=o->buffer;
   base=time-Mod(time,0x3f8);
   for(i=0;i<2;i++,p+=0x20) {
    
    ((Point *)p)->value=base; ((Point *)p)->a=0; j=0; q=(Point *)p; ((Point *)p)->b=0;
    for(;j<2;j++) { q[1].value=base; q[1].a=0; q[1].b=0xffff; q++; }
   }
   ((Point *)o->buffer)->a=3;
   o->f88=o->f8c=0x7f00;
   o->f92=0; o->f94=0; o->f98=0x7f00;
   o->f9e=0; o->fa0=o->fa4=0x4000; o->faa=0;
   for(i=0;i<16;i++) { ((Trail *)(o->buffer+0x40))[i].value=0; ((Trail *)(o->buffer+0x40))[i].flag=0xff; }
   o->fc0=0; o->fb4=0;
   o->f68=NNS_SndArcGetFileOffset(e->id);
   o->fbd=e->value;
   o->fb8=o->info->channels;
   o->fba=0; o->fbf=o->fc2=0; o->fbe=2; o->fb6=0x100;
   switch(o->info->type) {
    case 0: o->fb6=0x200; mode=0; o->fbe=1; o->fb2=0x200; o->f6c=o->info->f38; o->f70=o->info->f24; break;
    case 1: o->fb2=0x100; mode=1; o->f6c=o->info->f38; o->f70=o->info->f24; break;
    case 2: mode=1; o->fbf=1; o->fb2=o->info->f34; o->f6c=o->info->f30; info=o->info; n=info->f2c; step=info->f34*(n-1); o->f70=step+info->f3c; break;
    case 16: mode=1; o->fb2=o->info->f34; o->f6c=o->info->f30; info=o->info; n=info->f2c; step=info->f34*(n-1); o->f70=step+info->f3c; break;
    default: goto done;
   }
   if(func_0203ba80((obj_0203bad0_t *)o)) {
    MIi_CpuClearFast(0,o->data,o->fb8<<11);
    result=NNS_SndStrmSetup((struct S88350 *)((char *)o+4),mode,(int)o->data,o->fb8<<11,o->info->f1e,4,(int)func_0203b9d4,(int)o);
    if(result == 0) func_0203ba50((state_0203baa0_t *)o);
    else {
     NNS_SndStrmSetChannelPan((T_0208822c *)((char *)o+4),0,0x40);
     if(o->info->channels==2) {
      NNS_SndStrmSetChannelPan((T_0208822c *)((char *)o+4),0,0);
      NNS_SndStrmSetChannelPan((T_0208822c *)((char *)o+4),1,0x7f);
     }
     o->fb0 &= ~0x2000;
     NNS_SndStrmStart((struct Obj *)((char *)o+4));
     func_0203c5d0((char *)o,0x7f,0);
    }
   }
  }
 }
done:
 return result;
}
