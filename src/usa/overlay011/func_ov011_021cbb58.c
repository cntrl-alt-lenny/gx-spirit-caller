typedef unsigned int u32;
typedef struct {
 char pad[0x230]; int x,y; int pad238[2];
 u32 mode:3; u32 rest240:3; u32 sound:1; u32 tail240:25;
 int f244;
 u32 angle:16; u32 tail248:16;
 int pad24c[3];
 u32 distance:10; u32 slot:8; u32 tail258:14;
 u32 low25c:7; u32 timer:8; u32 high25c:17;
 int pad260[4];
 u32 byte270:8; u32 tail270:24;
 int f274;
 u32 low278:4; u32 flag278:1; u32 tail278:27;
} State;
typedef struct { char pad[0x27c]; u32 low:6; u32 sound:1; u32 high:25; } Other;
typedef struct { int x,y; } Point;
extern State data_ov011_021d3f5c;
extern Other data_ov011_021d3f20;
extern Point data_ov011_021d418c;
extern int func_ov011_021d0be8(Point point,int *slot);
extern void func_ov011_021d0fbc(int id,int *x,int *y);
extern int func_0208c584(int y,int x);
extern unsigned int func_ov011_021d0f38(int arg0);
extern unsigned int func_ov011_021d11d8(int i);
extern void func_ov011_021d116c(int arg0,int arg1);
extern int func_02018b14(void);
extern int func_ov011_021cf218(void);
extern int func_02037b94(int id);
extern int func_020371b8(int a0,int r1,int r2,int r3);
extern int func_0203808c(int id,int target,int frames,int relative);
extern int func_02036540(unsigned int id,int arg);
static inline void stopSound(void) {
 State *s=&data_ov011_021d3f5c;
 if(data_ov011_021d3f20.sound) { func_02036540(0x86,0); s->sound=0; }
 s->f244=0;
}
void func_ov011_021cbb58(void) {
 int slot,x,y;
 int distance;
 State *s=&data_ov011_021d3f5c;
 distance=func_ov011_021d0be8(data_ov011_021d418c,&slot);
 if(slot!=0) {
  func_ov011_021d0fbc(slot,&x,&y);
  s->angle=func_0208c584(y-s->y,x-s->x);
  s->distance=distance>>12;
  s->slot=slot;
  if(func_ov011_021d0f38(slot)==1) {
   if(s->byte270==0) s->mode=0; else s->mode=3;
  } else if(func_ov011_021d11d8(slot)!=0) {
   if(s->distance>25) s->mode=0; else s->mode=3;
  } else {
   s->mode=3;
   if(s->distance>100) { s->mode=0; s->timer=0; }
   else if(s->distance>50) { s->mode=1; s->timer=0; }
   else if(s->distance>25) { s->mode=2; s->timer=0; }
   else {
    s->timer++;
    if(s->timer>=30) { func_ov011_021d116c(slot,1); s->timer=0; }
   }
  }
 }
 switch(s->mode) {
 case 1: case 2:
  if(s->flag278) return;
  if(func_02018b14()!=0) return;
  if(func_ov011_021cf218()==0) return;
  if(func_02037b94(0x86)!=0) return;
  func_020371b8(0x86,-1,0,1);
  func_0203808c(0x86,0x400-(s->distance<<10)/100,1,0);
  s->sound=1;
  break;
 case 0: case 3:
  stopSound();
  break;
 }
}




