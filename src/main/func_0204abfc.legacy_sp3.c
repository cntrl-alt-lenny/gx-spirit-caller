#include <nitro/os_time.h>

typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct {
 u8 active, participant, stage, pad;
 unsigned int delay;
 int mask, complete;
 u64 start, tick;
} Timer;
extern Timer *data_0219dc84;
extern void *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern void func_0204b034(int keep_start);
extern int func_0204b0d0(int);
extern void func_0204bd8c(void);
extern void func_0204bf44(int action);
extern void func_0204c40c(int action);
extern void *func_0204ce3c(int);
extern int func_0204cf7c(int,int,int);
extern int DwcMatch_CheckCommandResult(int);
extern int DwcMatch_SendMatchCommand(unsigned char type, void *, int, int, const int *values,
        int count);
extern u64 _ll_udiv(u64,u64);
typedef struct { char pad0[0xd]; u8 count; char pad1[7]; u8 mode, selected; char pad2[13]; int words[32]; unsigned short halves[34]; int state; u64 clock; void *objects[43]; int phase; u8 index; char pad3[0x12b]; u8 shifts[1]; } Context;
#define C() ((Context *)DwcMatch_GetWork())
#define B(p,o) (*(u8 *)((char *)(p)+(o)))
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define P(p,o) (*(void **)((char *)(p)+(o)))
#define H(p,o) (*(unsigned short *)((char *)(p)+(o)))
#define Q(p,o) (*(u64 *)((char *)(p)+(o)))
void func_0204abfc(void) {
 Timer *t;
 void *p;
 int mask;
 unsigned int stage;
 int i;
 if (data_0219dc84 == 0) return;
 if (data_0219dc84->active == 0) return;
 if (B(DwcMatch_GetWork(),0x15) == 2) return;
 if (B(DwcMatch_GetWork(),0x15) == 3) return;
 if (I(DwcMatch_GetWork(),0x1a0) == 0x13) {
  mask = func_0204b0d0(0);
  t = data_0219dc84;
  if (t->mask == mask) {
   if (t->complete == mask) {
    p = DwcMatch_GetWork(); B(p,0x16) = B(DwcMatch_GetWork(),0xd);
    p = DwcMatch_GetWork(); B(p,0x1a4) = B(DwcMatch_GetWork(),0xd)-1;
    func_0204c40c(0); return;
   }
   t->tick = OS_GetTick(); t->mask = 0;
   if (B(DwcMatch_GetWork(),0x15) == 0) {
    DwcMatch_SetState(3); I(DwcMatch_GetWork(),0xe8)=2;
    p=DwcMatch_GetWork(); Q(p,0xec)=OS_GetTick(); return;
   }
   DwcMatch_SetState(4); func_0204cf7c(1,0,0); return;
  }
  stage=t->stage;
  if (_ll_udiv((OS_GetTick()-t->tick)<<6,0x82ea) < (u64)(int)(stage*6000)) return;
  if (stage>5) {
   func_0204b034(1); func_0204bd8c(); func_0204bf44(1); return;
  }
  for (i=1;i<=B(DwcMatch_GetWork(),0xd);i++) {
   if (!(data_0219dc84->mask & (1<<C()->shifts[i]))) {
    void *a=DwcMatch_GetWork();
    void *b=DwcMatch_GetWork();
    int r=DwcMatch_SendMatchCommand(17,((Context *)a)->objects[i],((Context *)b)->words[i],C()->halves[i],0,0);
    if (DwcMatch_CheckCommandResult(r)) return;
   }
  }
  data_0219dc84->stage++; return;
 }
 if (I(DwcMatch_GetWork(),0x1a0) != 4 && I(DwcMatch_GetWork(),0x1a0) != 3) return;
 t=data_0219dc84;
 if (B(DwcMatch_GetWork(),0xd)<t->participant-1) return;
 if (t->stage == 0 && (t=*(Timer * *)&data_0219dc84, _ll_udiv((OS_GetTick()-t->start)<<6,0x82ea) >= t->delay)) {
 } else {
  if (t->stage==0) return;
  t=data_0219dc84;
  if (_ll_udiv((OS_GetTick()-t->tick)<<6,0x82ea)<(t->delay>>2)) return;
 }
 if (I(DwcMatch_GetWork(),0x204)!=0) {
  if (DwcMatch_CheckCommandResult((int)func_0204ce3c(I(DwcMatch_GetWork(),0x204)))) return;
 }
 DwcMatch_SetState(19);
 for(i=1;i<=B(DwcMatch_GetWork(),0xd);i++) {
  void *a=DwcMatch_GetWork();
  void *b=DwcMatch_GetWork();
  int r=DwcMatch_SendMatchCommand(17,((Context *)a)->objects[i],((Context *)b)->words[i],C()->halves[i],0,0);
  if (DwcMatch_CheckCommandResult(r)) return;
 }
 t=data_0219dc84; t->tick=OS_GetTick(); t->stage=1;
}


