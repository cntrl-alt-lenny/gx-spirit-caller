#include "../game/match_record.h"

typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct {
 u8 active, participant, stage, pad;
 unsigned int delay;
 int mask, complete;
 u64 start, tick;
} Timer;
extern Timer *data_0219dba4;
extern void DwcMatch_SetState(int);
extern void func_0204afc0(int);
extern int func_0204b05c(int);
extern void func_0204bd18(void);
extern void func_0204bed0(int);
extern void func_0204c398(int);
extern void *func_0204cdc8(int);
extern void func_0204cf08(int,int,int);
/* The original consumes r0 from this dispatcher, despite its C definition returning void. */
extern int DwcMatch_CheckCommandResult(int);
extern int func_0204ea5c(unsigned char, void *, int, int, const int *, int);
extern u64 OS_GetTick(void);
extern u64 _ll_udiv(u64,u64);
typedef struct { char pad0[0xd]; u8 count; char pad1[7]; u8 mode, selected; char pad2[13]; int words[32]; unsigned short halves[34]; int state; u64 clock; void *objects[41]; int phase; u8 index; char pad3[0x12b]; u8 shifts[1]; } Context;
void func_0204ab88(void) {
 Timer *t;
 MatchRecord *p;
 int mask;
 unsigned int stage;
 int i;
 if (data_0219dba4 == 0) return;
 if (data_0219dba4->active == 0) return;
 if (DwcMatch_GetWork()->mode == 2) return;
 if (DwcMatch_GetWork()->mode == 3) return;
 if (DwcMatch_GetWork()->state == 0x13) {
  mask = func_0204b05c(0);
  t = data_0219dba4;
  if (t->mask == mask) {
   if (t->complete == mask) {
    p = DwcMatch_GetWork(); p->unk16 = DwcMatch_GetWork()->count;
    p = DwcMatch_GetWork(); p->unk19c = DwcMatch_GetWork()->count-1;
    func_0204c398(0); return;
   }
   t->tick = OS_GetTick(); t->mask = 0;
   if (DwcMatch_GetWork()->mode == 0) {
    DwcMatch_SetState(3); DwcMatch_GetWork()->unke8=2;
    p=DwcMatch_GetWork(); p->unkec=OS_GetTick(); return;
   }
   DwcMatch_SetState(4); func_0204cf08(1,0,0); return;
  }
  stage=t->stage;
  if (_ll_udiv((OS_GetTick()-t->tick)<<6,0x82ea) < (u64)(int)(stage*6000)) return;
  if (stage>5) {
   func_0204afc0(1); func_0204bd18(); func_0204bed0(1); return;
  }
  for (i=1;i<=DwcMatch_GetWork()->count;i++) {
   if (!(data_0219dba4->mask & (1<<DwcMatch_GetWork()->unk2c8[i]))) {
    void *a=DwcMatch_GetWork();
    void *b=DwcMatch_GetWork();
    int r=func_0204ea5c(17,((Context *)a)->objects[i],((Context *)b)->words[i],DwcMatch_GetWork()->unka4[i],0,0);
    if (DwcMatch_CheckCommandResult(r)) return;
   }
  }
  data_0219dba4->stage++; return;
 }
 if (DwcMatch_GetWork()->state != 4 && DwcMatch_GetWork()->state != 3) return;
 t=data_0219dba4;
 if (DwcMatch_GetWork()->count<t->participant-1) return;
 if (t->stage == 0 && (t=*(Timer * *)&data_0219dba4, _ll_udiv((OS_GetTick()-t->start)<<6,0x82ea) >= t->delay)) {
 } else {
  if (t->stage==0) return;
  t=data_0219dba4;
  if (_ll_udiv((OS_GetTick()-t->tick)<<6,0x82ea)<(t->delay>>2)) return;
 }
 if (DwcMatch_GetWork()->unk1fc!=0) {
  if (DwcMatch_CheckCommandResult((int)func_0204cdc8(DwcMatch_GetWork()->unk1fc))) return;
 }
 DwcMatch_SetState(19);
 for(i=1;i<=DwcMatch_GetWork()->count;i++) {
  void *a=DwcMatch_GetWork();
  void *b=DwcMatch_GetWork();
  int r=func_0204ea5c(17,((Context *)a)->objects[i],((Context *)b)->words[i],DwcMatch_GetWork()->unka4[i],0,0);
  if (DwcMatch_CheckCommandResult(r)) return;
 }
 t=data_0219dba4; t->tick=OS_GetTick(); t->stage=1;
}
