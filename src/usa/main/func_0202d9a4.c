typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 a,b; char pad8[0x14]; unsigned int low8:8; unsigned int:24; char pad20[4]; unsigned int:17; unsigned int mid4:4; unsigned int:11; } state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct {
 int active,id,width,start,end,phase,done;
 char pad1c[8]; int enabled; char pad28[0x14]; unsigned int speed;
 char pad40[0x10]; unsigned int flags; int w54; signed char *text;
 char pad5c[0xc]; int bg,fg;
} State;
extern State data_0219ac68;
extern state_t data_0219ac98;
extern char data_020c6c8c[], data_020c6c90[];
extern void func_02001cec(state_t *p,int a,int b);
extern int func_02001e3c(void *p);
extern void func_02001e74(Dims02001e94 *p,u16 *dst,int val,int shift);
extern void func_0200506c(int a0,char *a1,int a2,int a3,int a4,int a5);
extern int func_0201d460(int sel);
extern int func_0201d4dc(int sel);
extern void *func_0202b240(int cardId);
extern char *func_0202b778(int idx);
extern char *func_0202b798(int idx);
extern char *func_0202b7b8(int idx);
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b884(int id);
extern int func_0202c6dc(int x);
extern int func_0202c71c(int sel);
extern void func_0202d184(int x);
extern int func_0202e1e0(int x);
extern int func_02034734(void);
extern int func_020347c0(void);
extern int func_020a9698(char *dst,const char *fmt,...);
int func_0202d9a4(void) {
 char buf[0x40];
 int base;
 if(data_0219ac68.active==0) return 0;
 if(func_02034734()!=0) {
  u16 *p=(u16 *)func_0201d460(data_0219ac68.bg);
  int tile=((func_020347c0()<<2)+1)|0x5000;
  p[0x1e]=tile; p[0x1f]=tile+1; p[0x3e]=tile+2; p[0x3f]=tile+3;
 }
 if(data_0219ac68.enabled==0) {
  if(func_0202c6dc(data_0219ac68.bg)!=0) {
   u32 old=*(volatile u32 *)0x04001000 & 0x1f00;
   int a=func_0202c71c(data_0219ac68.bg);
   int b=func_0202c71c(data_0219ac68.fg);
   a |= ~b & (old>>8);
   *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00)|(a<<8);
  } else {
   u32 old=*(volatile u32 *)0x04000000 & 0x1f00;
   int a=func_0202c71c(data_0219ac68.bg);
   int b=func_0202c71c(data_0219ac68.fg);
   a |= ~b & (old>>8);
   *(volatile u32 *)0x04000000=(*(volatile u32 *)0x04000000 & ~0x1f00)|(a<<8);
  }
  return 0;
 }
 if(func_0202c6dc(data_0219ac68.bg)!=0) {
  u32 old=*(volatile u32 *)0x04001000 & 0x1f00;
  int a=func_0202c71c(data_0219ac68.bg);
  int b=func_0202c71c(data_0219ac68.fg);
  a = a | b; a |= old>>8;
  *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00)|(a<<8);
 } else {
  u32 old=*(volatile u32 *)0x04000000 & 0x1f00;
  int a=func_0202c71c(data_0219ac68.bg);
  int b=func_0202c71c(data_0219ac68.fg);
  a = a | b; a |= old>>8;
  *(volatile u32 *)0x04000000=(*(volatile u32 *)0x04000000 & ~0x1f00)|(a<<8);
 }
 if(data_0219ac68.width>data_0219ac68.start) {
  int end=data_0219ac68.width;
  int y,x,tile,offset;
  if(data_0219ac68.end<=end) end=data_0219ac68.end;
  end=end-data_0219ac68.start+7;
  if(end<0) end=0;
  tile=end/8+0x11;
  
  for(y=0,offset=0;y<3;y++) {
   for(x=0;x<data_0219ac68.start/8;x++) {
    ((u16 *)func_0201d460(data_0219ac68.bg)+offset)[x]=x+tile;
   }
   tile+=0x40; offset+=0x20;
  }
 }
 base=func_0201d4dc(data_0219ac68.fg)+0x4e0;
 switch(data_0219ac68.phase) {
 case 1: data_0219ac68.phase++; break;
 case 2: {
  signed char *text;
  if(data_0219ac68.done!=0 && *(text=data_0219ac68.text)!=0) {
   func_02001cec(&data_0219ac98,0x13,0x13);
   data_0219ac68.speed=4;
   data_0219ac68.flags|=0x800000;
   data_0219ac68.text=text;
  } else {
   func_02001cec(&data_0219ac98,0x13,0x13);
   data_0219ac68.speed=4;
   if(func_0202e1e0(data_0219ac68.id)!=0) {
    unsigned int a=func_0202b824(data_0219ac68.id);
    unsigned int b=func_0202b884(data_0219ac68.id);
    char *s,*t,*u;
    if(a==0) s=data_020c6c8c; else s=func_0202b798(a);
    t=func_0202b778(0x20d);
    u=func_0202b7b8(b);
    func_020a9698(buf,data_020c6c90,t,s,u,func_0202b778(0x20e));
    func_0200506c((int)&data_0219ac98,buf,base+0x2000,2,4,12);
   }
   data_0219ac68.flags|=0x800000;
   data_0219ac68.text=func_0202b240(data_0219ac68.id);
  }
  func_02001e74((Dims02001e94 *)&data_0219ac98,(u16 *)(func_0201d460(data_0219ac68.fg)+0xd8),0x127,1);
  data_0219ac68.phase++;
  break;
 }
 case 3:
  func_0200506c((int)&data_0219ac98,data_0219ac68.text,base+0x2000,2,data_0219ac68.speed,12);
  if(func_02001e3c(&data_0219ac98)!=0) data_0219ac68.phase=0;
  else if(data_0219ac68.speed>0x8c) { data_0219ac68.done=1; data_0219ac68.phase=0; }
  break;
 }
 func_0202d184(data_0219ac68.done);
 return 1;
}





