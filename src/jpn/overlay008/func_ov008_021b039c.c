typedef struct { unsigned short top, pos, choice; char pad[0xa2]; unsigned short count, timer; int active, cursor, complete, autoOpen, detail; } State;
typedef struct { char pad[0x55c]; int cancel; char pad560[0xd4]; unsigned int flags; } Context;
typedef struct { char pad[0x58]; unsigned short repeat; } Input;
extern State data_ov008_021b2cc4;
extern Context data_ov008_021b2660;
extern Input data_ov008_021b2b60;
extern unsigned int data_ov008_021b269c[][13];
extern void func_020060f4(int *, int *);
extern unsigned int func_02006148(void);
extern int func_ov008_021aa498(int,int,int,int);
extern int func_ov008_021aecd8(int thr);
extern int func_ov008_021aed30(int thr);
extern void func_ov008_021af030(int count, int direction);
extern void func_ov008_021b0294(int x);
/* The original supplies no argument and consumes the thunk's forwarded return. */
extern int func_ov008_021b2288();
#define S data_ov008_021b2cc4
#define C data_ov008_021b2660
#define I data_ov008_021b2b60
#define SUM (S.top + S.pos)
void func_ov008_021b039c(void) {
 int x,y;
 func_020060f4(&x,&y);
 if (S.count > 3) {
  if (func_ov008_021aa498(0xdc,0x19,0xf4,0x2e)) {
   C.flags |= 0x40;
   if (I.repeat == 0) {
    if (S.top != 0) {
     int bit,row,word;
     S.top--;
     func_ov008_021af030(1,0);
     bit = func_ov008_021aed30(SUM);
     row = func_ov008_021aecd8(SUM);
     word = func_ov008_021aed30(SUM);
     if (!(data_ov008_021b269c[row][word / 32] & (1 << (bit % 32)))) S.choice = 0;
     I.repeat = 8;
    }
   } else I.repeat--;
  }
  if (func_ov008_021aa498(0xc,0xc,0xd4,0x14)) {
   if (I.repeat == 0) {
    if (S.top != 0) {
     int bit,row,word;
     S.top--;
     func_ov008_021af030(1,0);
     bit = func_ov008_021aed30(SUM);
     row = func_ov008_021aecd8(SUM);
     word = func_ov008_021aed30(SUM);
     if (!(data_ov008_021b269c[row][word / 32] & (1 << (bit % 32)))) S.choice = 0;
     I.repeat = 8;
    }
   } else I.repeat--;
  }
  if (func_ov008_021aa498(0xdc,0x85,0xf4,0x9a)) {
   C.flags |= 0x80;
   if (I.repeat == 0) {
    if (S.top < S.count - 3) {
     int bit,row,word;
     S.top++;
     func_ov008_021af030(1,1);
     bit = func_ov008_021aed30(SUM);
     row = func_ov008_021aecd8(SUM);
     word = func_ov008_021aed30(SUM);
     if (!(data_ov008_021b269c[row][word / 32] & (1 << (bit % 32)))) S.choice = 0;
     I.repeat = 8;
    }
   } else I.repeat--;
  }
  if (func_ov008_021aa498(0xc,0x9c,0xd4,0xa4)) {
   if (I.repeat == 0) {
    if (S.top < S.count - 3) {
     int bit,row,word;
     S.top++;
     func_ov008_021af030(1,1);
     bit = func_ov008_021aed30(SUM);
     row = func_ov008_021aecd8(SUM);
     word = func_ov008_021aed30(SUM);
     if (!(data_ov008_021b269c[row][word / 32] & (1 << (bit % 32)))) S.choice = 0;
     I.repeat = 8;
    }
   } else I.repeat--;
  }
  if (func_ov008_021aa498(0xdc,0x2e,0xf4,0x85)) {
   func_ov008_021b0294(y);
   C.flags |= 0x100;
  }
 }
 if (S.complete) {
  if (func_ov008_021aa498(0xe3,0xa4,0xfd,0xbe)) {
   if (func_02006148()) C.cancel = 1;
   C.flags |= 1;
  } else C.cancel = 0;
 } else if (S.active == 0) {
  if (func_ov008_021aa498(0x56,0xa4,0xaa,0xbf)) {
   if (func_02006148()) S.autoOpen = 1;
   C.flags |= 0x200;
  } else S.autoOpen = 0;
 }
 if (func_ov008_021b2288()) {
  if (func_ov008_021aa498(0xe3,0,0x100,0x14)) {
   if (func_02006148()) S.detail = 1;
   C.flags |= 0x400;
  }
 }
}
