#include "../game/match_record.h"

extern void DwcMatch_SetState(int);
extern void func_0204a478(int);
extern int GsBrowser_GetServerCount(void *);
extern void *GsBrowser_GetServer(void *, int);
extern void GsBrowser_RemoveServer(void *, void *);
extern int func_0204b130(void *);
extern int GsServer_GetAddress(void *);
extern unsigned short GsServer_GetPort(unsigned short *);
extern int func_0204a278(int);
extern void func_0204a100(void);
extern int func_0204d210(int,int);
extern int DwcMatch_CheckCommandResult(int);
extern int func_0204c9fc(void);
extern void *func_0204cdc8(int);
extern int func_0204cf08(int,int,int);
extern int func_0204ecdc(int,unsigned int,void *);
extern int func_0204a93c(int);
extern int DwcMatch_CheckBrowserResult(int);
extern int func_0204f034(int);
extern int GsServer_GetIntField(void *,void *,int);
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
  for (i=0; i<GsBrowser_GetServerCount(self); i++) {
   item=GsBrowser_GetServer(self,i);
   if (!func_0204b130(item)) { GsBrowser_RemoveServer(self,item); i--; }
  }
  switch (DwcMatch_GetWork()->state) {
  case 2:
   for (i=0; i<GsBrowser_GetServerCount(self); i++) {
    item=GsBrowser_GetServer(self,i);
    if (DwcMatch_GetWork()->unk1c && DwcMatch_GetWork()->unk1c==GsServer_GetAddress(item) && DwcMatch_GetWork()->unk1a && DwcMatch_GetWork()->unk1a==GsServer_GetPort(item)) break;
   }
   if (i<GsBrowser_GetServerCount(self)) {
    DwcMatch_SetState(3); DwcMatch_GetWork()->unk1fc=0;
    if (DwcMatch_CheckBrowserResult(func_0204f034(DwcMatch_GetWork()->unk1fc))) return; return;
   }
   DwcMatch_GetWork()->unke8=2; p=DwcMatch_GetWork(); Q(p,0xec)=OS_GetTick(); return;
  case 3:
   func_0204a278(1); func_0204a100();
   if (GsBrowser_GetServerCount(self)) {
    if (DwcMatch_CheckCommandResult(func_0204d210(0,0))) return;
    DwcMatch_SetState(4); DwcMatch_GetWork()->unke8=0; return;
   }
   DwcMatch_GetWork()->unke8=2; p=DwcMatch_GetWork(); Q(p,0xec)=OS_GetTick(); return;
  case 5:
   if (GsBrowser_GetServerCount(self)) {
    do {
     item=GsBrowser_GetServer(self,0);
     v=GsServer_GetAddress(item);
     if (v==DwcMatch_GetWork()->unk1b0) {
      v=GsServer_GetPort(item);
      if (v==DwcMatch_GetWork()->unk1ac) break;
     }
     GsBrowser_RemoveServer(self,item);
    } while (GsBrowser_GetServerCount(self));
   }
   if (GsBrowser_GetServerCount(self)) {
    v=GsServer_GetIntField(GsBrowser_GetServer(self,0),data_020ff8a0,0);
    if (DwcMatch_GetWork()->mode==1 && v==DwcMatch_GetWork()->unkf4[0]) {
     if (func_0204a278(0)) {
      if (DwcMatch_GetWork()->count && DwcMatch_CheckCommandResult(func_0204c9fc())) return;
     } else {
      if (DwcMatch_CheckCommandResult((int)func_0204cdc8(DwcMatch_GetWork()->unkf4[0]))) return;
      DwcMatch_SetState(4);
      if (DwcMatch_CheckCommandResult(func_0204cf08(0,0,DwcMatch_GetWork()->unkf4[0]))) return; return;
     }
    }
    DwcMatch_SetState(6); if (func_0204a93c(func_0204ecdc(0,0,GsBrowser_GetServer(self,0)))) return; return;
   }
   DwcMatch_GetWork()->unke8=2; p=DwcMatch_GetWork(); Q(p,0xec)=OS_GetTick(); return;
  }
 }
 case 5: return;
 }
}
