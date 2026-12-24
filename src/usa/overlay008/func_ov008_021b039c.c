typedef struct { unsigned short top, pos, choice; char pad[0xa2]; unsigned short count, timer; int active, cursor, complete, autoOpen, detail; } State;
typedef struct { char pad[0x55c]; int cancel; char pad560[0xd4]; unsigned int flags; } Context;
typedef struct { char pad[0x58]; unsigned short repeat; } Input;
extern State gOv008_OpeningPage;
extern Context gOv008_Shop;
extern Input data_ov008_021b2b60;
extern unsigned int data_ov008_021b269c[][13];
extern void Touch_GetPoint(int *, int *);
extern unsigned int Touch_IsPressed(void);
extern int Ov008_IsTouched(int,int,int,int);
extern int Ov008_GetBoughtPack(int thr);
extern int Ov008_GetBoughtCopy(int thr);
extern void Ov008_LoadScrolledPacksAndCards(int count, int direction);
extern void Ov008_ScrollOpeningPage(int x);
/* The original supplies no argument and consumes the thunk's forwarded return. */
extern int Ov008_HasMoreCardText();
#define S gOv008_OpeningPage
#define C gOv008_Shop
#define I data_ov008_021b2b60
#define SUM (S.top + S.pos)
void Ov008_TouchOpeningPage(void) {
 int x,y;
 Touch_GetPoint(&x,&y);
 if (S.count > 3) {
  if (Ov008_IsTouched(0xdc,0x19,0xf4,0x2e)) {
   C.flags |= 0x40;
   if (I.repeat == 0) {
    if (S.top != 0) {
     int bit,row,word;
     S.top--;
     Ov008_LoadScrolledPacksAndCards(1,0);
     bit = Ov008_GetBoughtCopy(SUM);
     row = Ov008_GetBoughtPack(SUM);
     word = Ov008_GetBoughtCopy(SUM);
     if (!(data_ov008_021b269c[row][word / 32] & (1 << (bit % 32)))) S.choice = 0;
     I.repeat = 8;
    }
   } else I.repeat--;
  }
  if (Ov008_IsTouched(0xc,0xc,0xd4,0x14)) {
   if (I.repeat == 0) {
    if (S.top != 0) {
     int bit,row,word;
     S.top--;
     Ov008_LoadScrolledPacksAndCards(1,0);
     bit = Ov008_GetBoughtCopy(SUM);
     row = Ov008_GetBoughtPack(SUM);
     word = Ov008_GetBoughtCopy(SUM);
     if (!(data_ov008_021b269c[row][word / 32] & (1 << (bit % 32)))) S.choice = 0;
     I.repeat = 8;
    }
   } else I.repeat--;
  }
  if (Ov008_IsTouched(0xdc,0x85,0xf4,0x9a)) {
   C.flags |= 0x80;
   if (I.repeat == 0) {
    if (S.top < S.count - 3) {
     int bit,row,word;
     S.top++;
     Ov008_LoadScrolledPacksAndCards(1,1);
     bit = Ov008_GetBoughtCopy(SUM);
     row = Ov008_GetBoughtPack(SUM);
     word = Ov008_GetBoughtCopy(SUM);
     if (!(data_ov008_021b269c[row][word / 32] & (1 << (bit % 32)))) S.choice = 0;
     I.repeat = 8;
    }
   } else I.repeat--;
  }
  if (Ov008_IsTouched(0xc,0x9c,0xd4,0xa4)) {
   if (I.repeat == 0) {
    if (S.top < S.count - 3) {
     int bit,row,word;
     S.top++;
     Ov008_LoadScrolledPacksAndCards(1,1);
     bit = Ov008_GetBoughtCopy(SUM);
     row = Ov008_GetBoughtPack(SUM);
     word = Ov008_GetBoughtCopy(SUM);
     if (!(data_ov008_021b269c[row][word / 32] & (1 << (bit % 32)))) S.choice = 0;
     I.repeat = 8;
    }
   } else I.repeat--;
  }
  if (Ov008_IsTouched(0xdc,0x2e,0xf4,0x85)) {
   Ov008_ScrollOpeningPage(y);
   C.flags |= 0x100;
  }
 }
 if (S.complete) {
  if (Ov008_IsTouched(0xe3,0xa4,0xfd,0xbe)) {
   if (Touch_IsPressed()) C.cancel = 1;
   C.flags |= 1;
  } else C.cancel = 0;
 } else if (S.active == 0) {
  if (Ov008_IsTouched(0x56,0xa4,0xaa,0xbf)) {
   if (Touch_IsPressed()) S.autoOpen = 1;
   C.flags |= 0x200;
  } else S.autoOpen = 0;
 }
 if (Ov008_HasMoreCardText()) {
  if (Ov008_IsTouched(0xe3,0,0x100,0x14)) {
   if (Touch_IsPressed()) S.detail = 1;
   C.flags |= 0x400;
  }
 }
}
