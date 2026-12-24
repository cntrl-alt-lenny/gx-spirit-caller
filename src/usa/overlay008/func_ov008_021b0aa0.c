typedef struct {
 unsigned short top, pos, choice, mode;
 char pad[0xa0];
 unsigned short count, timer;
 int active, cursor, complete, autoOpen, detail;
} State;
typedef struct { char pad[4]; unsigned short busy; char pad6[0x556]; int cancel; } Context;
typedef struct { char pad[0x54]; unsigned short held, pressed; } Input;
extern State gOv008_OpeningPage;
extern Context gOv008_Shop;
extern Input data_02104acc;
extern char data_ov008_021b269c[];
extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern int func_020221e0(unsigned int idx, unsigned int v);
extern int func_020221f8(int idx);
extern int func_020371b8(int,int,int,int);
extern int Ov008_GetBoughtPack(int thr);
extern int Ov008_GetBoughtCopy(int thr);
extern void Ov008_StartOpeningScript(void);
extern void Ov008_EndOpeningScript(void);
extern void Ov008_LoadScrolledPacksAndCards(int,int);
extern void Ov008_OpenPack(int);
extern void Ov008_UpdateInfoForCard(void);
extern void Ov008_TouchOpeningPage(void);
#define S gOv008_OpeningPage
#define SUM (S.top + S.pos)
int Ov008_UpdateOpeningPage(void) {
 if (S.timer == 0 && gOv008_Shop.busy == 0) {
  if (func_02006160()) {
   if (gOv008_Shop.cancel && S.active == 0) {
    gOv008_Shop.cancel = 0;
    func_020371b8(0x42,-1,0,1);
    return 1;
   }
   if (S.autoOpen && S.complete == 0 && S.active == 0) {
    S.active = 1;
    func_020371b8(0x3a,-1,0,1);
   }
  } else if (func_02006178()) {
   Ov008_TouchOpeningPage();
  } else if (data_02104acc.pressed & 0x80) {
   if (S.pos < (S.count > 3 ? 2 : S.count - 1)) {
    S.pos++;
    func_020371b8(0x38,-1,0,1);
   } else if (S.top < S.count - 3) {
    S.top++;
    Ov008_LoadScrolledPacksAndCards(1,1);
    func_020371b8(0x38,-1,0,1);
   }
   { int a = Ov008_GetBoughtCopy(SUM); int b = Ov008_GetBoughtPack(SUM); int c = Ov008_GetBoughtCopy(SUM); if (!(((int *)(data_ov008_021b269c + b * 52))[c / 32] & (1 << (a % 32)))) S.choice = 0; }
  } else if (data_02104acc.pressed & 0x40) {
   if (S.pos != 0) {
    S.pos--;
    func_020371b8(0x38,-1,0,1);
   } else if (S.top != 0) {
    S.top--;
    Ov008_LoadScrolledPacksAndCards(1,0);
    func_020371b8(0x38,-1,0,1);
   }
   { int a = Ov008_GetBoughtCopy(SUM); int b = Ov008_GetBoughtPack(SUM); int c = Ov008_GetBoughtCopy(SUM); if (!(((int *)(data_ov008_021b269c + b * 52))[c / 32] & (1 << (a % 32)))) S.choice = 0; }
  } else if (data_02104acc.pressed & 0x10) {
   int a = Ov008_GetBoughtCopy(SUM); int b = Ov008_GetBoughtPack(SUM); int c = Ov008_GetBoughtCopy(SUM);
   if (((int *)(data_ov008_021b269c + b * 52))[c / 32] & (1 << (a % 32))) {
    if (S.choice == 5) S.choice = 0; else S.choice++;
    func_020371b8(0x38,-1,0,1);
   }
  } else if (data_02104acc.pressed & 0x20) {
   int a = Ov008_GetBoughtCopy(SUM); int b = Ov008_GetBoughtPack(SUM); int c = Ov008_GetBoughtCopy(SUM);
   if (((int *)(data_ov008_021b269c + b * 52))[c / 32] & (1 << (a % 32))) {
    if (S.choice == 0) S.choice = 5; else S.choice--;
    func_020371b8(0x38,-1,0,1);
   }
  } else if (data_02104acc.pressed & 1) {
   if (S.choice == 0) {
    int a = Ov008_GetBoughtCopy(SUM); int b = Ov008_GetBoughtPack(SUM); int c = Ov008_GetBoughtCopy(SUM);
    if (!(((int *)(data_ov008_021b269c + b * 52))[c / 32] & (1 << (a % 32))) && S.active == 0) {
     Ov008_StartOpeningScript();
     Ov008_OpenPack(SUM);
     func_020371b8(0x3a,-1,0,1);
    }
   }
  } else if (data_02104acc.pressed & 2) {
   if (S.complete) {
    func_020371b8(0x42,-1,0,1);
    return 1;
   }
  } else if (data_02104acc.pressed & 0x400) {
   if (S.complete == 0 && S.active == 0) {
    S.autoOpen = 1;
    S.active = 1;
    func_020371b8(0x3a,-1,0,1);
   }
  } else if (data_02104acc.pressed & 0x100) {
   if (S.top < S.count - 3) {
    int step = S.count - 3 - S.top;
    if (step > 3) step = 3;
    S.top += step;
    Ov008_LoadScrolledPacksAndCards(step,1);
    func_020371b8(0x38,-1,0,1);
   }
   { int a = Ov008_GetBoughtCopy(SUM); int b = Ov008_GetBoughtPack(SUM); int c = Ov008_GetBoughtCopy(SUM); if (!(((int *)(data_ov008_021b269c + b * 52))[c / 32] & (1 << (a % 32)))) S.choice = 0; }
  } else if (data_02104acc.pressed & 0x200) {
   if (S.top != 0) {
    int step = S.top;
    if (step > 3) step = 3;
    S.top -= step;
    Ov008_LoadScrolledPacksAndCards(step,0);
    func_020371b8(0x38,-1,0,1);
   }
   { int a = Ov008_GetBoughtCopy(SUM); int b = Ov008_GetBoughtPack(SUM); int c = Ov008_GetBoughtCopy(SUM); if (!(((int *)(data_ov008_021b269c + b * 52))[c / 32] & (1 << (a % 32)))) S.choice = 0; }
  } else if (data_02104acc.held & 0x800) {
   S.detail = 1;
  }
 }
 if (S.active) {
  int cursor = S.cursor;
  if (cursor >= S.count) S.active = 0;
  else {
   int a = Ov008_GetBoughtCopy(cursor);
   int b = Ov008_GetBoughtPack(S.cursor);
   int c = Ov008_GetBoughtCopy(cursor);
   if (!(((int *)(data_ov008_021b269c + b * 52))[c / 32] & (1 << (a % 32)))) {
    int row, index;
    Ov008_OpenPack(S.cursor);
    row = Ov008_GetBoughtPack(S.cursor);
    index = Ov008_GetBoughtCopy(S.cursor);
    ((int *)(data_ov008_021b269c + row * 52))[index / 32] |= 1 << (Ov008_GetBoughtCopy(S.cursor) % 32);
   }
   S.cursor++;
  }
 }
 if (S.timer != 0) {
  S.timer--;
  switch (S.mode) {
  case 1:
   if (S.timer == 0x15f || S.timer == 0x12c || S.timer == 0xf8 || S.timer == 0xc4 || S.timer == 0x90)
    func_020371b8(0x35,-1,0,1);
   if (S.timer == 0x72) func_020371b8(0x4a,-1,0,1);
   break;
  case 2:
   if (S.timer == 0x19b || S.timer == 0x168 || S.timer == 0x134 || S.timer == 0x100 || S.timer == 0xcc)
    func_020371b8(0x35,-1,0,1);
   if (S.timer == 0xae) func_020371b8(0x3e,-1,0,1);
   break;
  case 3:
   if (S.timer == 0x19b || S.timer == 0x168 || S.timer == 0x134 || S.timer == 0x100 || S.timer == 0xcc)
    func_020371b8(0x35,-1,0,1);
   if (S.timer == 0xae) func_020371b8(0x57,-1,0,1);
   break;
  default:
   if (S.timer == 0x19b || S.timer == 0x168 || S.timer == 0x134 || S.timer == 0x100 || S.timer == 0xcc)
    func_020371b8(0x35,-1,0,1);
   break;
  }
  switch (S.timer) {
  case 0x1da:
   func_020221e0(0,func_020221f8(0) | 2);
   func_020371b8(0x33,-1,0,1);
   break;
  case 0x19e:
   if (S.mode == 1) {
    func_020221e0(0,func_020221f8(0) | 2);
    func_020371b8(0x33,-1,0,1);
   }
   break;
  case 45: {
   int row = Ov008_GetBoughtPack(SUM);
   int index = Ov008_GetBoughtCopy(SUM);
   ((int *)(data_ov008_021b269c + row * 52))[index / 32] |= 1 << (Ov008_GetBoughtCopy(SUM) % 32);
   func_020371b8(0x33,-1,0,1);
   S.choice = 1;
   break;
  }
  case 0: Ov008_EndOpeningScript(); break;
  }
  if (data_02104acc.held & 2) {
   Ov008_EndOpeningScript();
   func_020371b8(0x43,-1,0,1);
  }
 }
 Ov008_UpdateInfoForCard();
 return 0;
}


