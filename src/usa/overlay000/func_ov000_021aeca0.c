typedef struct { char pad[0x1c]; unsigned int f_1c; } state_1c_t;
typedef struct { char pad[0x20]; unsigned low:22, bit_22:1, high:9; } state_t;
typedef union { unsigned raw; struct { unsigned timer:8, idle:1, bit9:1, bit10:1, bit11:1, rest:20; } b; } Control;
typedef struct { unsigned low:1, enable:1, mid:4, lock:1, level:3, more:12, wave:8, high:2; } Display;
typedef struct { char pad[0x2a4]; unsigned low:23, phase:8, high:1; } Initial;
typedef struct { unsigned low:7, mode:2, mid:14, phase:8, high:1; } Flags;
typedef struct { unsigned dec:8, scale:8, high:16; } Wave;
typedef struct Obj Obj;
struct Obj {
 int f0, f4, f8, fc;
 char pad[12];
 unsigned int delay:8, timer:8, size:9, rest:7;
 unsigned int remaining:9, other:9, mode:4, rest20:10;
 int f24;
 signed char *data;
 void *buffer;
 void (*callback)(Obj *, signed char *, int, unsigned int, int, unsigned int);
};
typedef struct { char pad[8]; void *objects[3]; char pad2[0x198]; Obj sub; char pad5[0x8c]; Flags flags; Control control; Display display; Wave wave; } State;
extern Initial data_ov000_021c74ac;
extern State data_ov000_021c74e4;
extern short data_020bee8c[];
typedef struct { unsigned low:3, high:29; } GlobalFlags; extern GlobalFlags data_02104e6c[];
extern void func_02001da4(state_1c_t *, unsigned int);
extern int func_02001e3c(void *);
extern unsigned int func_02001e64(state_t *);
extern int func_02005598(Obj *);
extern void *func_0201ea4c(int,void *,void *,int,int,int,int,int,int,int,int,int);
extern int NNS_G2dTickCellAnimation(void *,int);
extern void func_02094410(int,void *,unsigned);
extern void func_ov000_021ab3dc(int,int);
extern void func_ov000_021ab40c(int,int);
extern void func_ov000_021ab4f8(int,int,int);
extern void func_ov000_021ab5a8(int,int,int);
extern void func_ov000_021ae10c(void);
extern void func_ov000_021ae870(void);
static inline void fade(int value) {
 int x, y;
 func_ov000_021ab5a8(1,14,2);
 func_ov000_021ab4f8(1,4,51);
 func_ov000_021ab3dc(1,4);
 x=value>>1;
 y=((x*128-x*x/2)*64)/8192-64;
 *(volatile unsigned *)0x04001018=((unsigned)y<<16)&0x01ff0000;
 *(volatile unsigned *)0x0400101c=((unsigned)y<<16)&0x01ff0000;
}
void func_ov000_021aeca0(void) {
 State *s=&data_ov000_021c74e4;
 int phase=data_ov000_021c74ac.phase;
 int v;
 func_ov000_021ae870();
 switch(phase) {
 case 1:
  v=s->control.b.timer+16;
  if(v>255) v=255; else if(v<0) v=0;
  fade(v);
  s->control.b.timer=(unsigned char)v;
  if(v==255) { s->control.b.timer=0; phase++; }
  else if(v==0) { func_ov000_021ab40c(1,12); phase=0; }
  break;
 case 2:
  v=s->control.b.timer+32;
  if(v>255) { phase++; v=255; }
  if(!s->display.lock) s->display.level=v*4/255;
  s->control.b.timer=(unsigned char)v;
  break;
 case 4:
  phase++; s->control.b.timer=0;
 case 5:
  v=s->control.b.timer+32;
  if(v>255) { phase++; v=255; }
  if(!s->display.lock) s->display.level=4-v*4/255;
  s->control.b.timer=(unsigned char)v;
  break;
 case 6:
  v=s->control.b.timer-16;
  if(v<0) v=0;
  fade(v);
  s->control.b.timer=(unsigned char)v;
  if(v==0) { func_ov000_021ab40c(1,12); phase=0; }
  break;
 case 3:
  {
   int n=s->display.wave;
   if(n) {
    unsigned offset;
    n-=s->wave.dec;
    if(n<0) n=0;
    offset=(s->wave.scale*n/255U * data_020bee8c[((unsigned short)(n*0x7fff8/255)>>4)*2])>>12;
    *(volatile unsigned *)0x04001018=offset&0x1ff;
    *(volatile unsigned *)0x0400101c=offset&0x1ff;
    s->display.wave=n;
   }
  }
  if(s->display.enable) func_ov000_021ab3dc(1,12);
  else func_ov000_021ab40c(1,12);
  func_02005598(&s->sub);
  if(!func_02001e64((state_t *)&s->sub) && !func_02001e3c(&s->sub)) s->control.raw|=0x100;
  else s->control.raw&=~0x100;
  v=!func_02001e64((state_t *)&s->sub) && !func_02001e3c(&s->sub);
  if(!v) {
   s->control.raw&=~0x200;
   func_02001da4((state_1c_t *)&s->sub,data_02104e6c[1].low==0 ? 5:2);
  }
  func_ov000_021ae10c();
  if(s->control.b.bit9) {
   if(v) func_02001da4((state_1c_t *)&s->sub,0);
   else if(!func_02001e3c(&s->sub)) {
    func_02094410(0,s->sub.buffer,0x1880);
    s->sub.remaining=0;
    s->sub.fc=s->sub.other;
   }
  } else if(s->sub.delay) func_02001da4((state_1c_t *)&s->sub,5);
  if(s->flags.mode!=1) {
   if((s->control.b.bit11 && (func_02001e64((state_t *)&s->sub)||func_02001e3c(&s->sub))) || s->control.b.bit10) {
    void *obj=s->objects[s->control.b.bit10 ? 2:1];
    int pos[2]; pos[0]=0xe7000; pos[1]=0xa8000;
    NNS_G2dTickCellAnimation(obj,0x1000);
    func_0201ea4c(2,obj,pos,0,0,0,17,0,0x1c000,0x600,0,0);
   }
  }
  break;
 }
 s->flags.phase=(unsigned char)phase;
}
