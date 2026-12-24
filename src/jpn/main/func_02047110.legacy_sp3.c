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
extern int func_02046670(void);
extern void func_02045fec(int, Request *, int);
extern void func_02046154(int, Obj *);
extern int func_02046494(int);
extern void func_0204664c(int);
extern void func_0204666c(void);
extern void func_02048040(int, int);
extern void func_020480b0(void);
extern void func_020481c8(void);
extern void func_02049178(int, Request *);
extern void func_0204925c(int, Request2 *);
extern void func_020493bc(void);
extern void func_02050740(int);
extern void func_020523b0(void);
extern int func_02053700(void);
extern int func_02055f10(Owner **, int, void *, int);
extern int func_02055ff4(Owner **out, int a, int b);
extern void func_020672e0(void *);
void func_02047110(void) {
 if (func_02046670() != 0) func_0204666c();
 if (gDwcControl == 0) return;
 if (gDwcControl->state == 0) return;
 if (Dwc_HasError() != 0) return;
 switch (gDwcControl->state) {
 case 1:
  switch (func_02053700()) {
  case 1:
   if (func_02046494(func_02055ff4(&gDwcControl->owner, gDwcControl->a0, 0)) != 0) return;
   if (func_02046494(func_02055f10(&gDwcControl->owner, 0, func_02046154, 0)) != 0) return;
   if (func_02046494(func_02055f10(&gDwcControl->owner, 3, func_02045fec, 0)) != 0) return;
   if (func_02046494(func_02055f10(&gDwcControl->owner, 1, func_0204925c, 0)) != 0) return;
   if (func_02046494(func_02055f10(&gDwcControl->owner, 2, func_02049178, 0)) != 0) return;
   func_0204664c(2);
   func_020481c8();
   break;
  case 2: func_02048040(3, -20110); return;
  case 3: func_02048040(4, -20101); return;
  }
  break;
 case 2: func_020480b0(); break;
 case 3:
 case 4: func_020493bc(); func_02050740(0); break;
 case 5: func_02050740(1); func_020493bc(); break;
 case 6:
  func_020523b0();
  func_020493bc();
  if (gDwcControl->mode == 2 || gDwcControl->mode == 3) func_02050740(1);
  else if (gDwcControl->f0 != 0) func_02050740(0);
  break;
 }
 if (gDwcControl->pending != 1) return;
 if (gDwcControl->cleanup != 0) {
  func_020672e0(gDwcControl->cleanup);
  gDwcControl->cleanup = 0;
 }
 gDwcControl->pending = 0;
}

