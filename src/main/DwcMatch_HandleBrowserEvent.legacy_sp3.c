#include <nitro/os_time.h>

extern void *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern void func_0204a4ec(int);
extern int GsBrowser_GetServerCount(void *);
extern void *GsBrowser_GetServer(void *, int);
extern void GsBrowser_RemoveServer(void *browser, void *server);
extern int func_0204b1a4(void *self);
extern int GsServer_GetAddress(void *);
extern unsigned short GsServer_GetPort(unsigned short *);
extern int func_0204a2ec(int);
extern void func_0204a174(void);
extern int func_0204d284(int,int);
extern int DwcMatch_CheckCommandResult(int);
extern int func_0204ca70(void);
extern void *func_0204ce3c(int);
extern int func_0204cf7c(int,int,int);
extern int func_0204ed50(int mode,unsigned int value,void *item);
extern int func_0204a9b0(int code);
extern int DwcMatch_CheckBrowserResult(int code);
extern int DwcMatch_QueryServers(int);
extern int GsServer_GetIntField(void *self,void *name,int fallback);
extern char data_020ff980[];
#define W(p,o) (*(int *)((char *)(p)+(o)))
#define H(p,o) (*(unsigned short *)((char *)(p)+(o)))
#define B(p,o) (*(unsigned char *)((char *)(p)+(o)))
#define Q(p,o) (*(long long *)((char *)(p)+(o)))
void DwcMatch_HandleBrowserEvent(void *self, int event, int arg) {
 int i, v;
 void *item, *p;
 switch (event) {
 case 0: func_0204a4ec(arg); return;
 case 4:
 {
  for (i=0; i<GsBrowser_GetServerCount(self); i++) {
   item=GsBrowser_GetServer(self,i);
   if (!func_0204b1a4(item)) { GsBrowser_RemoveServer(self,item); i--; }
  }
  switch (W(DwcMatch_GetWork(),0x1a0)) {
  case 2:
   for (i=0; i<GsBrowser_GetServerCount(self); i++) {
    item=GsBrowser_GetServer(self,i);
    if (W(DwcMatch_GetWork(),0x1c) && W(DwcMatch_GetWork(),0x1c)==GsServer_GetAddress(item) && H(DwcMatch_GetWork(),0x1a) && H(DwcMatch_GetWork(),0x1a)==GsServer_GetPort(item)) break;
   }
   if (i<GsBrowser_GetServerCount(self)) {
    DwcMatch_SetState(3); W(DwcMatch_GetWork(),0x204)=0;
    if (DwcMatch_CheckBrowserResult(DwcMatch_QueryServers(W(DwcMatch_GetWork(),0x204)))) return; return;
   }
   W(DwcMatch_GetWork(),0xe8)=2; p=DwcMatch_GetWork(); Q(p,0xec)=OS_GetTick(); return;
  case 3:
   func_0204a2ec(1); func_0204a174();
   if (GsBrowser_GetServerCount(self)) {
    if (DwcMatch_CheckCommandResult(func_0204d284(0,0))) return;
    DwcMatch_SetState(4); W(DwcMatch_GetWork(),0xe8)=0; return;
   }
   W(DwcMatch_GetWork(),0xe8)=2; p=DwcMatch_GetWork(); Q(p,0xec)=OS_GetTick(); return;
  case 5:
   if (GsBrowser_GetServerCount(self)) {
    do {
     item=GsBrowser_GetServer(self,0);
     v=GsServer_GetAddress(item);
     if (v==W(DwcMatch_GetWork(),0x1b8)) {
      v=GsServer_GetPort(item);
      if (v==H(DwcMatch_GetWork(),0x1b4)) break;
     }
     GsBrowser_RemoveServer(self,item);
    } while (GsBrowser_GetServerCount(self));
   }
   if (GsBrowser_GetServerCount(self)) {
    v=GsServer_GetIntField(GsBrowser_GetServer(self,0),data_020ff980,0);
    if (B(DwcMatch_GetWork(),0x15)==1 && v==W(DwcMatch_GetWork(),0xf4)) {
     if (func_0204a2ec(0)) {
      if (B(DwcMatch_GetWork(),0xd) && DwcMatch_CheckCommandResult(func_0204ca70())) return;
     } else {
      if (DwcMatch_CheckCommandResult((int)func_0204ce3c(W(DwcMatch_GetWork(),0xf4)))) return;
      DwcMatch_SetState(4);
      if (DwcMatch_CheckCommandResult(func_0204cf7c(0,0,W(DwcMatch_GetWork(),0xf4)))) return; return;
     }
    }
    DwcMatch_SetState(6); if (func_0204a9b0(func_0204ed50(0,0,GsBrowser_GetServer(self,0)))) return; return;
   }
   W(DwcMatch_GetWork(),0xe8)=2; p=DwcMatch_GetWork(); Q(p,0xec)=OS_GetTick(); return;
  }
 }
 case 5: return;
 }
}


