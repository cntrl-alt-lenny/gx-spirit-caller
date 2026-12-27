#include "../game/match_record.h"

typedef unsigned long long u64;
extern int Dwc_HasError(void);
extern int func_02046948(void);
extern void func_02067594(char *);
extern void func_02062734(int);
extern u64 OS_GetTick(void);
extern u64 _ll_udiv(u64,u64);
extern void DwcMatch_Fail(int,int);
extern int func_0204d210(int,int);
/* The assembly consumes the dispatcher's r0 result, although its C definition returns void. */
extern int DwcMatch_CheckCommandResult(int);
extern int func_0204ce1c(void *);
extern int func_0204f034(int);
extern int DwcMatch_CheckBrowserResult(int);
extern int func_0204cae0(int);
extern int func_0204cbac(int);
extern void func_020500a4(void);
extern int func_0204ea5c(unsigned char,void *,int,int,const int *,int);
extern void func_0204be8c(void);
extern void DwcMatch_HandleNatResult(int,int,void *,void *);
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
void DwcMatch_UpdateMatch(int active) {
 u64 now;
 unsigned int delay;
 MatchRecord *a, *b, *c, *e;
 void *d;
 int result;
 if (!DwcMatch_GetWork()) return;
 if (Dwc_HasError()) return;
 if (active == 0) {
  if (DwcMatch_GetWork()->unk10) func_02067594(DwcMatch_GetWork()->unk10);
  if (!DwcMatch_GetWork()->unk4) return;
  func_02062734(*(int *)DwcMatch_GetWork()->unk4);
  return;
 }
 if (DwcMatch_GetWork()->state==0) return;
 switch (DwcMatch_GetWork()->state) {
 case 4:
  if (DwcMatch_GetWork()->unk1c0) {
   now=OS_GetTick();
   a=DwcMatch_GetWork(); b=DwcMatch_GetWork();
   if (_ll_udiv((now-a->unk1c4)<<6,0x82ea)>U(b,0x1c0)) {
    DwcMatch_GetWork()->unk1c0=0;
    if (DwcMatch_GetWork()->mode==3) {
     DwcMatch_GetWork()->unk1a2++;
     if (DwcMatch_GetWork()->unk1a2>5) { DwcMatch_Fail(6,0xfffec5d2); return; }
     if (DwcMatch_CheckCommandResult(func_0204d210(DwcMatch_GetWork()->unkf4[0],0))) return;
    } else {
     if (func_0204ce1c(0)==0) return;
    }
   }
  }
  if (DwcMatch_GetWork()->unk1b4) {
   delay=DwcMatch_GetWork()->count*3000+3000;
   now=OS_GetTick();
   if (_ll_udiv((now-DwcMatch_GetWork()->unk1b8)<<6,0x82ea)>=delay) {
    if (DwcMatch_CheckCommandResult(func_0204d210(DwcMatch_GetWork()->unkf4[0],0))) return;
   }
  }
  break;
 case 2: case 3: case 5:
  if (DwcMatch_GetWork()->unke8>0) {
   if (DwcMatch_GetWork()->state==3) delay=DwcMatch_GetWork()->count*3000+3000;
   else { if (DwcMatch_GetWork()->unke8==1) delay=1000; else delay=3000; }
   now=OS_GetTick();
   if (_ll_udiv((now-DwcMatch_GetWork()->unkec)<<6,0x82ea)>delay) {
    if (DwcMatch_CheckBrowserResult(func_0204f034(DwcMatch_GetWork()->unk1fc))) return;
    DwcMatch_GetWork()->unke8=0;
   }
  }
  break;
 case 7:
  if (DwcMatch_GetWork()->unk184!=0) {
   now=OS_GetTick();
   if (_ll_udiv((now-DwcMatch_GetWork()->unk184)<<6,0x82ea)>25000) {
    DwcMatch_GetWork()->unk184=0;
    if (func_0204cae0(DwcMatch_GetWork()->unkf4[0])==0) return;
   }
  } else if (DwcMatch_GetWork()->unk3c4==6) {
   now=OS_GetTick();
   if (_ll_udiv((now-DwcMatch_GetWork()->unk454)<<6,0x82ea)>6000) {
    DwcMatch_GetWork()->unk3c5++;
    if (DwcMatch_GetWork()->unk3c5>5) {
     func_020500a4();
     if (func_0204cae0(DwcMatch_GetWork()->unkf4[0])==0) return;
    } else {
     a=DwcMatch_GetWork(); b=DwcMatch_GetWork(); c=DwcMatch_GetWork(); d=DwcMatch_GetWork(); e=DwcMatch_GetWork();
     if (DwcMatch_CheckCommandResult(func_0204ea5c(6,a->unk44c,b->unk3c8,c->unk3c6,(int *)((char *)d+0x3cc),e->unk450))) return;
    }
   }
  }
  break;
 case 11:
  if (DwcMatch_GetWork()->unk3c4==2) {
   if ((DwcMatch_GetWork()->mode==0 && (now=OS_GetTick(),_ll_udiv((now-DwcMatch_GetWork()->unk454)<<6,0x82ea)>6000)) ||
       (DwcMatch_GetWork()->mode!=0 && (now=OS_GetTick(),_ll_udiv((now-DwcMatch_GetWork()->unk454)<<6,0x82ea)>19000))) {
    func_020500a4();
    a=DwcMatch_GetWork();
    if (func_0204cbac(W((char *)a+(DwcMatch_GetWork()->count+1)*4,0xf4))==0) return;
   }
  }
  break;
 case 13:
  if (DwcMatch_GetWork()->unk3c4==8) {
   now=OS_GetTick();
   if (_ll_udiv((now-DwcMatch_GetWork()->unk454)<<6,0x82ea)>30000) {
    DwcMatch_GetWork()->unk3c5++;
    if (DwcMatch_GetWork()->unk3c5!=0) {
     func_020500a4();
     if (DwcMatch_GetWork()->mode==2) {
      a=DwcMatch_GetWork();
      if (func_0204cbac(W((char *)a+DwcMatch_GetWork()->count*4,0xf4))==0) return;
     } else func_0204be8c();
    } else {
     a=DwcMatch_GetWork(); b=DwcMatch_GetWork(); c=DwcMatch_GetWork(); d=DwcMatch_GetWork(); e=DwcMatch_GetWork();
     if (DwcMatch_CheckCommandResult(func_0204ea5c(8,a->unk44c,b->unk3c8,c->unk3c6,(int *)((char *)d+0x3cc),e->unk450))) return;
    }
   }
  }
  break;
 case 1:
  if (func_02046948()==5) {
   now=OS_GetTick();
   if (_ll_udiv((now-DwcMatch_GetWork()->unk1f0)<<6,0x82ea)>30000) {
    if (DwcMatch_GetWork()->unk1a5>=5) {
     if (func_0204cae0(DwcMatch_GetWork()->unkf4[0])==0) return;
    } else {
     a=DwcMatch_GetWork(); b=DwcMatch_GetWork(); c=DwcMatch_GetWork();
     if (DwcMatch_CheckCommandResult(func_0204ea5c(0x40,P(a,0xf4),b->unk24[0],c->unka4[0],0,0))) return;
     DwcMatch_GetWork()->unk1a5++;
     a=DwcMatch_GetWork();
     a->unk1f0=OS_GetTick()-0xbfc4c6;
    }
   }
  }
  break;
 }
 if (DwcMatch_GetWork()->state==11 || DwcMatch_GetWork()->state==6) {
  if (DwcMatch_GetWork()->unk17c!=0) {
   now=OS_GetTick();
   if (_ll_udiv((now-DwcMatch_GetWork()->unk17c)<<6,0x82ea)>10000)
    DwcMatch_HandleNatResult(1,0,0,(char *)DwcMatch_GetWork()+0x18c);
  }
 }
 if (P(DwcMatch_GetWork(),0xe4)) func_02068c98(P(DwcMatch_GetWork(),0xe4));
 func_020510f4(DwcMatch_GetWork()->unk10);
 func_020654c8();
 if (DwcMatch_GetWork()->unk4) func_02062734(*(int *)DwcMatch_GetWork()->unk4);
 if (DwcMatch_GetWork()->state==18) {
  now=OS_GetTick();
  if (_ll_udiv((now-DwcMatch_GetWork()->unk1e8)<<6,0x82ea)>3000) {
   if (func_0204bdcc()) return;
  }
 }
 if (!func_0204b85c()) return;
 if (!func_0204b39c()) return;
 func_0204ab88();
 if (!DwcMatch_GetWork()->unk1a6) return;
 if (DwcMatch_GetWork()->state!=10) return;
 a=DwcMatch_GetWork(); a->unk16=DwcMatch_GetWork()->count;
 func_0204f7ac();
 DwcMatch_GetWork()->unk1a6=0;
 if (!DwcMatch_GetWork()->unk474) return;
 a=DwcMatch_GetWork();
 ((void (*)(void *))a->unk474)(P(DwcMatch_GetWork(),0x478));
}
