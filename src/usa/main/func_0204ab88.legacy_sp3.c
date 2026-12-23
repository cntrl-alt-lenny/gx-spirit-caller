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
extern void func_02049868(int);
extern void func_0204afc0(int);
extern int func_0204b05c(int);
extern void func_0204bd18(void);
extern void func_0204bed0(int);
extern void func_0204c398(int);
extern void *func_0204cdc8(int);
extern void func_0204cf08(int,int,int);
/* The original consumes r0 from this dispatcher, despite its C definition returning void. */
extern int func_0204d3c4(int);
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
 if (func_0204987c()->mode == 2) return;
 if (func_0204987c()->mode == 3) return;
 if (func_0204987c()->state == 0x13) {
  mask = func_0204b05c(0);
  t = data_0219dba4;
  if (t->mask == mask) {
   if (t->complete == mask) {
    p = func_0204987c(); p->unk16 = func_0204987c()->count;
    p = func_0204987c(); p->unk19c = func_0204987c()->count-1;
    func_0204c398(0); return;
   }
   t->tick = OS_GetTick(); t->mask = 0;
   if (func_0204987c()->mode == 0) {
    func_02049868(3); func_0204987c()->unke8=2;
    p=func_0204987c(); p->unkec=OS_GetTick(); return;
   }
   func_02049868(4); func_0204cf08(1,0,0); return;
  }
  stage=t->stage;
  if (_ll_udiv((OS_GetTick()-t->tick)<<6,0x82ea) < (u64)(int)(stage*6000)) return;
  if (stage>5) {
   func_0204afc0(1); func_0204bd18(); func_0204bed0(1); return;
  }
  for (i=1;i<=func_0204987c()->count;i++) {
   if (!(data_0219dba4->mask & (1<<func_0204987c()->unk2c8[i]))) {
    void *a=func_0204987c();
    void *b=func_0204987c();
    int r=func_0204ea5c(17,((Context *)a)->objects[i],((Context *)b)->words[i],func_0204987c()->unka4[i],0,0);
    if (func_0204d3c4(r)) return;
   }
  }
  data_0219dba4->stage++; return;
 }
 if (func_0204987c()->state != 4 && func_0204987c()->state != 3) return;
 t=data_0219dba4;
 if (func_0204987c()->count<t->participant-1) return;
 if (t->stage == 0 && (t=*(Timer * *)&data_0219dba4, _ll_udiv((OS_GetTick()-t->start)<<6,0x82ea) >= t->delay)) {
 } else {
  if (t->stage==0) return;
  t=data_0219dba4;
  if (_ll_udiv((OS_GetTick()-t->tick)<<6,0x82ea)<(t->delay>>2)) return;
 }
 if (func_0204987c()->unk1fc!=0) {
  if (func_0204d3c4((int)func_0204cdc8(func_0204987c()->unk1fc))) return;
 }
 func_02049868(19);
 for(i=1;i<=func_0204987c()->count;i++) {
  void *a=func_0204987c();
  void *b=func_0204987c();
  int r=func_0204ea5c(17,((Context *)a)->objects[i],((Context *)b)->words[i],func_0204987c()->unka4[i],0,0);
  if (func_0204d3c4(r)) return;
 }
 t=data_0219dba4; t->tick=OS_GetTick(); t->stage=1;
}
