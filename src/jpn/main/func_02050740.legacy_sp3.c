#include "../game/match_record.h"

typedef unsigned long long u64;
extern int func_02045230(void);
extern int func_02046948(void);
extern void func_02067594(char *);
extern void func_02062734(int);
extern u64 OS_GetTick(void);
extern u64 _ll_udiv(u64,u64);
extern void func_0204ffe0(int,int);
extern int func_0204d210(int,int);
/* The assembly consumes the dispatcher's r0 result, although its C definition returns void. */
extern int func_0204d3c4(int);
extern int func_0204ce1c(void *);
extern int func_0204f034(int);
extern int func_0204aa80(int);
extern int func_0204cae0(int);
extern int func_0204cbac(int);
extern void func_020500a4(void);
extern int func_0204ea5c(unsigned char,void *,int,int,const int *,int);
extern void func_0204be8c(void);
extern void func_0204991c(int,int,void *,void *);
extern int func_02068c98(char *);
extern void func_020510f4(void *);
extern void func_020654c8(void);
extern int func_0204bdcc(void);
extern int func_0204b85c(void);
extern int func_0204b39c(void);
extern void func_0204ab88(void);
extern int func_0204f7ac(void);
#define W(p,o) (*(int *)((char *)(p)+(o)))
#define U(p,o) (*(unsigned int *)((char *)(p)+(o)))
#define P(p,o) (*(void **)((char *)(p)+(o)))
void func_02050740(int active) {
 u64 now;
 unsigned int delay;
 MatchRecord *a, *b, *c, *e;
 void *d;
 int result;
 if (!func_0204987c()) return;
 if (func_02045230()) return;
 if (active == 0) {
  if (func_0204987c()->unk10) func_02067594(func_0204987c()->unk10);
  if (!func_0204987c()->unk4) return;
  func_02062734(*(int *)func_0204987c()->unk4);
  return;
 }
 if (func_0204987c()->state==0) return;
 switch (func_0204987c()->state) {
 case 4:
  if (func_0204987c()->unk1c0) {
   now=OS_GetTick();
   a=func_0204987c(); b=func_0204987c();
   if (_ll_udiv((now-a->unk1c4)<<6,0x82ea)>U(b,0x1c0)) {
    func_0204987c()->unk1c0=0;
    if (func_0204987c()->mode==3) {
     func_0204987c()->unk1a2++;
     if (func_0204987c()->unk1a2>5) { func_0204ffe0(6,0xfffec5d2); return; }
     if (func_0204d3c4(func_0204d210(func_0204987c()->unkf4[0],0))) return;
    } else {
     if (func_0204ce1c(0)==0) return;
    }
   }
  }
  if (func_0204987c()->unk1b4) {
   delay=func_0204987c()->count*3000+3000;
   now=OS_GetTick();
   if (_ll_udiv((now-func_0204987c()->unk1b8)<<6,0x82ea)>=delay) {
    if (func_0204d3c4(func_0204d210(func_0204987c()->unkf4[0],0))) return;
   }
  }
  break;
 case 2: case 3: case 5:
  if (func_0204987c()->unke8>0) {
   if (func_0204987c()->state==3) delay=func_0204987c()->count*3000+3000;
   else { if (func_0204987c()->unke8==1) delay=1000; else delay=3000; }
   now=OS_GetTick();
   if (_ll_udiv((now-func_0204987c()->unkec)<<6,0x82ea)>delay) {
    if (func_0204aa80(func_0204f034(func_0204987c()->unk1fc))) return;
    func_0204987c()->unke8=0;
   }
  }
  break;
 case 7:
  if (func_0204987c()->unk184!=0) {
   now=OS_GetTick();
   if (_ll_udiv((now-func_0204987c()->unk184)<<6,0x82ea)>25000) {
    func_0204987c()->unk184=0;
    if (func_0204cae0(func_0204987c()->unkf4[0])==0) return;
   }
  } else if (func_0204987c()->unk3c4==6) {
   now=OS_GetTick();
   if (_ll_udiv((now-func_0204987c()->unk454)<<6,0x82ea)>6000) {
    func_0204987c()->unk3c5++;
    if (func_0204987c()->unk3c5>5) {
     func_020500a4();
     if (func_0204cae0(func_0204987c()->unkf4[0])==0) return;
    } else {
     a=func_0204987c(); b=func_0204987c(); c=func_0204987c(); d=func_0204987c(); e=func_0204987c();
     if (func_0204d3c4(func_0204ea5c(6,a->unk44c,b->unk3c8,c->unk3c6,(int *)((char *)d+0x3cc),e->unk450))) return;
    }
   }
  }
  break;
 case 11:
  if (func_0204987c()->unk3c4==2) {
   if ((func_0204987c()->mode==0 && (now=OS_GetTick(),_ll_udiv((now-func_0204987c()->unk454)<<6,0x82ea)>6000)) ||
       (func_0204987c()->mode!=0 && (now=OS_GetTick(),_ll_udiv((now-func_0204987c()->unk454)<<6,0x82ea)>19000))) {
    func_020500a4();
    a=func_0204987c();
    if (func_0204cbac(W((char *)a+(func_0204987c()->count+1)*4,0xf4))==0) return;
   }
  }
  break;
 case 13:
  if (func_0204987c()->unk3c4==8) {
   now=OS_GetTick();
   if (_ll_udiv((now-func_0204987c()->unk454)<<6,0x82ea)>30000) {
    func_0204987c()->unk3c5++;
    if (func_0204987c()->unk3c5!=0) {
     func_020500a4();
     if (func_0204987c()->mode==2) {
      a=func_0204987c();
      if (func_0204cbac(W((char *)a+func_0204987c()->count*4,0xf4))==0) return;
     } else func_0204be8c();
    } else {
     a=func_0204987c(); b=func_0204987c(); c=func_0204987c(); d=func_0204987c(); e=func_0204987c();
     if (func_0204d3c4(func_0204ea5c(8,a->unk44c,b->unk3c8,c->unk3c6,(int *)((char *)d+0x3cc),e->unk450))) return;
    }
   }
  }
  break;
 case 1:
  if (func_02046948()==5) {
   now=OS_GetTick();
   if (_ll_udiv((now-func_0204987c()->unk1f0)<<6,0x82ea)>30000) {
    if (func_0204987c()->unk1a5>=5) {
     if (func_0204cae0(func_0204987c()->unkf4[0])==0) return;
    } else {
     a=func_0204987c(); b=func_0204987c(); c=func_0204987c();
     if (func_0204d3c4(func_0204ea5c(0x40,P(a,0xf4),b->unk24[0],c->unka4[0],0,0))) return;
     func_0204987c()->unk1a5++;
     a=func_0204987c();
     a->unk1f0=OS_GetTick()-0xbfc4c6;
    }
   }
  }
  break;
 }
 if (func_0204987c()->state==11 || func_0204987c()->state==6) {
  if (func_0204987c()->unk17c!=0) {
   now=OS_GetTick();
   if (_ll_udiv((now-func_0204987c()->unk17c)<<6,0x82ea)>10000)
    func_0204991c(1,0,0,(char *)func_0204987c()+0x18c);
  }
 }
 if (P(func_0204987c(),0xe4)) func_02068c98(P(func_0204987c(),0xe4));
 func_020510f4(func_0204987c()->unk10);
 func_020654c8();
 if (func_0204987c()->unk4) func_02062734(*(int *)func_0204987c()->unk4);
 if (func_0204987c()->state==18) {
  now=OS_GetTick();
  if (_ll_udiv((now-func_0204987c()->unk1e8)<<6,0x82ea)>3000) {
   if (func_0204bdcc()) return;
  }
 }
 if (!func_0204b85c()) return;
 if (!func_0204b39c()) return;
 func_0204ab88();
 if (!func_0204987c()->unk1a6) return;
 if (func_0204987c()->state!=10) return;
 a=func_0204987c(); a->unk16=func_0204987c()->count;
 func_0204f7ac();
 func_0204987c()->unk1a6=0;
 if (!func_0204987c()->unk474) return;
 a=func_0204987c();
 ((void (*)(void *))a->unk474)(P(func_0204987c(),0x478));
}
