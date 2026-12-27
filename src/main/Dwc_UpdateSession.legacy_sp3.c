typedef struct Owner Owner;
typedef struct { char pad[4]; int field_4; } Obj;
typedef struct { int id; } Request2;
typedef struct { int key; int f4; int source; } Request;
typedef struct {
 int f0;
 char pad4[0x18];
 Owner *owner;
 int f20;
 unsigned int state;
 char pad28[0x78];
 int a0;
 char pada4[0x2c0];
 void *cleanup;
 char f368;
 volatile unsigned char mode;
 char pad36a[2];
 unsigned char pending;
} State;
extern State *gDwcControl;
extern int Dwc_HasError(void);
extern int func_0204550c(void);
extern void func_02046094(int, Request *request, int);
extern void func_020461fc(int, Obj *);
extern int Dwc_CheckGpResult(int code);
extern void Dwc_SetSessionState(int);
extern void func_02046714(void);
extern void DwcLogin_FailLogin(int, int);
extern void DwcLogin_UpdateLogin(void);
extern void func_0204823c(void);
extern void func_020491ec(int, Request *req);
extern void func_020492d0(int, Request2 *req);
extern void DwcFriends_UpdateFriends(void);
extern void DwcMatch_UpdateMatch(int active);
extern void func_02052424(void);
extern int func_02053774(void);
extern int Gp_SetCallback(Owner **pp, int index, void *, int);
extern int func_02056068(Owner **out, int a, int b);
extern void func_02067354(void *);
void Dwc_UpdateSession(void) {
 if (func_0204550c() != 0) func_02046714();
 if (gDwcControl == 0) return;
 if (gDwcControl->state == 0) return;
 if (Dwc_HasError() != 0) return;
 switch (gDwcControl->state) {
 case 1:
  switch (func_02053774()) {
  case 1:
   if (Dwc_CheckGpResult(func_02056068(&gDwcControl->owner, gDwcControl->a0, 0)) != 0) return;
   if (Dwc_CheckGpResult(Gp_SetCallback(&gDwcControl->owner, 0, func_020461fc, 0)) != 0) return;
   if (Dwc_CheckGpResult(Gp_SetCallback(&gDwcControl->owner, 3, func_02046094, 0)) != 0) return;
   if (Dwc_CheckGpResult(Gp_SetCallback(&gDwcControl->owner, 1, func_020492d0, 0)) != 0) return;
   if (Dwc_CheckGpResult(Gp_SetCallback(&gDwcControl->owner, 2, func_020491ec, 0)) != 0) return;
   Dwc_SetSessionState(2);
   func_0204823c();
   break;
  case 2: DwcLogin_FailLogin(3, -20110); return;
  case 3: DwcLogin_FailLogin(4, -20101); return;
  }
  break;
 case 2: DwcLogin_UpdateLogin(); break;
 case 3:
 case 4: DwcFriends_UpdateFriends(); DwcMatch_UpdateMatch(0); break;
 case 5: DwcMatch_UpdateMatch(1); DwcFriends_UpdateFriends(); break;
 case 6:
  func_02052424();
  DwcFriends_UpdateFriends();
  if (gDwcControl->mode == 2 || gDwcControl->mode == 3) DwcMatch_UpdateMatch(1);
  else if (gDwcControl->f0 != 0) DwcMatch_UpdateMatch(0);
  break;
 }
 if (gDwcControl->pending != 1) return;
 if (gDwcControl->cleanup != 0) {
  func_02067354(gDwcControl->cleanup);
  gDwcControl->cleanup = 0;
 }
 gDwcControl->pending = 0;
}

