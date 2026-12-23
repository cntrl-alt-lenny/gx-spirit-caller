#include "../game/match_record.h"

extern void func_02049868(int);
extern void func_0204a478(int);
extern int func_02068c44(void *);
extern void *func_02068c54(void *, int);
extern void func_02068cb0(void *, void *);
extern int func_0204b130(void *);
extern int func_02068968(void *);
extern unsigned short func_02068944(unsigned short *);
extern int func_0204a278(int);
extern void func_0204a100(void);
extern int func_0204d210(int,int);
extern int func_0204d3c4(int);
extern int func_0204c9fc(void);
extern void *func_0204cdc8(int);
extern int func_0204cf08(int,int,int);
extern int func_0204ecdc(int,unsigned int,void *);
extern int func_0204a93c(int);
extern int func_0204aa80(int);
extern int func_0204f034(int);
extern int func_020689ac(void *,void *,int);
extern long long OS_GetTick(void);
extern char data_020ff8a0[];
#define Q(p,o) (*(long long *)((char *)(p)+(o)))
void func_0204a47c(void *self, int event, int arg) {
 int i, v;
 void *item, *p;
 switch (event) {
 case 0: func_0204a478(arg); return;
 case 4:
 {
  for (i=0; i<func_02068c44(self); i++) {
   item=func_02068c54(self,i);
   if (!func_0204b130(item)) { func_02068cb0(self,item); i--; }
  }
  switch (func_0204987c()->state) {
  case 2:
   for (i=0; i<func_02068c44(self); i++) {
    item=func_02068c54(self,i);
    if (func_0204987c()->unk1c && func_0204987c()->unk1c==func_02068968(item) && func_0204987c()->unk1a && func_0204987c()->unk1a==func_02068944(item)) break;
   }
   if (i<func_02068c44(self)) {
    func_02049868(3); func_0204987c()->unk1fc=0;
    if (func_0204aa80(func_0204f034(func_0204987c()->unk1fc))) return; return;
   }
   func_0204987c()->unke8=2; p=func_0204987c(); Q(p,0xec)=OS_GetTick(); return;
  case 3:
   func_0204a278(1); func_0204a100();
   if (func_02068c44(self)) {
    if (func_0204d3c4(func_0204d210(0,0))) return;
    func_02049868(4); func_0204987c()->unke8=0; return;
   }
   func_0204987c()->unke8=2; p=func_0204987c(); Q(p,0xec)=OS_GetTick(); return;
  case 5:
   if (func_02068c44(self)) {
    do {
     item=func_02068c54(self,0);
     v=func_02068968(item);
     if (v==func_0204987c()->unk1b0) {
      v=func_02068944(item);
      if (v==func_0204987c()->unk1ac) break;
     }
     func_02068cb0(self,item);
    } while (func_02068c44(self));
   }
   if (func_02068c44(self)) {
    v=func_020689ac(func_02068c54(self,0),data_020ff8a0,0);
    if (func_0204987c()->mode==1 && v==func_0204987c()->unkf4[0]) {
     if (func_0204a278(0)) {
      if (func_0204987c()->count && func_0204d3c4(func_0204c9fc())) return;
     } else {
      if (func_0204d3c4((int)func_0204cdc8(func_0204987c()->unkf4[0]))) return;
      func_02049868(4);
      if (func_0204d3c4(func_0204cf08(0,0,func_0204987c()->unkf4[0]))) return; return;
     }
    }
    func_02049868(6); if (func_0204a93c(func_0204ecdc(0,0,func_02068c54(self,0)))) return; return;
   }
   func_0204987c()->unke8=2; p=func_0204987c(); Q(p,0xec)=OS_GetTick(); return;
  }
 }
 case 5: return;
 }
}
