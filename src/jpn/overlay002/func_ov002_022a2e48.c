#include <nitro/g2.h>
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int f0; char pad[8]; int fc,f10; } Self0229f354;
typedef struct { int x,y; } Pair0229f354;
typedef struct { int f0,f4,kind,x,y,offset,state,pad; } Obj;
typedef struct { char pad[4]; int f4; char pad8[0x2c]; int f34; } ObjA16;
typedef struct { int f0,mode; u32 bits; int fc,f10,f14,f18,f1c,index,count,f28,f2c,row,f34,timer,f3c,f40,f44,f48; char pad4c[0xc8]; u16 a,b,c,d; char pad11c[0x78]; int n; Obj button[1]; } Menu;
typedef struct { int f0,mode; u32 bits,mask; int f10,kind,pad18[2],index,pad24[3],count; char pad34[0x184]; int f1b8; char pad1bc[0x14]; int f1d0; int pad1d4; int f1d8; char pad1dc[0x14]; int f1f0; char pad1f4[0x40]; int f234; } Self;
typedef struct { int keys[0x35],vals[0x35]; } Tbl;
typedef struct { u32 attr; u16 tile,pad; } Sprite;
typedef struct { char pad[4]; unsigned lo:3; unsigned b2:2; } Glob;
extern Glob data_02104e6c;
extern struct { unsigned short key:13; unsigned short rest:3; u16 pad; } data_ov002_022d0170[];
extern Tbl data_ov002_022d0f34;
extern char data_ov002_022d0eb8[];
extern struct { int f0,f4; } data_ov002_022d0f2c;
extern void *func_ov002_022476f0(void);
extern unsigned short func_ov002_0226b300(void);
extern int func_ov002_0229cfa0(Tbl *,int);
extern void func_ov002_0229f244(Pair0229f354 *,Self0229f354 *);
extern void func_ov002_0229f30c(Obj *);
extern void func_ov002_022a0fec(Self *,int);
extern int func_ov002_022a15a0(ObjA16 *);
extern void func_ov002_022a2a1c(Menu *);
extern void func_ov002_022ad6a8(Menu *);
extern void func_ov002_022b25b8(Menu *);
static inline int active(Obj *p) { if(p->f0 && p->state) return 1; return 0; }

static inline int frame(Obj *p) { int v; if(active(p)) v=!(p->state & 4); else v=p->f4; return v; }
static inline void pos(Sprite *p,int x,int y) { p->attr=(p->attr & 0xfe00ff00) | (y & 255) | ((x & 511)<<16); }
static inline void tile(Sprite *p,int t) { p->tile=(p->tile & ~0x3ff) | t; }
static inline void set(Sprite *p,int x,int y,int t) { pos(p,x,y); tile(p,t); }
static inline u32 pack(int x,int y) { u32 mask=511; return (mask & x)|((mask<<16)&(y<<16)); }
void func_ov002_022a2e48(Menu *s) {
 struct { Pair0229f354 p; Sprite o; } coords;
 Sprite o;
 int j,i,y,x;
 if(!s->f0) return;
 func_ov002_022a2a1c(s);
 switch(s->mode) {
 case 7:
  if(s->timer<8) break;
  { u16 flag=s->bits>>16;
    { u32 t=(u32)func_ov002_0229cfa0(&data_ov002_022d0f34,data_ov002_022d0170[(u16)s->bits].key)>>7; coords.o.attr=0x80002400; coords.o.tile=t; }
    { Pair0229f354 t; int enabled; func_ov002_0229f244(&t,(Self0229f354 *)&s->button[0]); x=t.x; y=t.y; enabled=active(&s->button[0]); coords.p.x=x; coords.p.y=y; if(enabled) j=!(s->button[0].state & 4); else j=s->button[0].f4; }
    y=coords.p.y+func_ov002_022a15a0((ObjA16 *)s)-16; y+=j;
    j=frame(&s->button[0]);
    x=coords.p.x-16+j;
    pos(&coords.o,x,y);
    NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&coords.o,1);
    { Pair0229f354 t; int y,x,enabled; func_ov002_0229f244(&t,(Self0229f354 *)&s->button[1]); x=t.x; y=t.y; enabled=active(&s->button[1]); coords.p.x=x; coords.p.y=y; if(enabled) j=!(s->button[1].state & 4); else j=s->button[1].f4; }
    y=coords.p.y+func_ov002_022a15a0((ObjA16 *)s)-17; y+=j;
    j=frame(&s->button[1]);
    x=coords.p.x-16+j;
    pos(&coords.o,x,y);
    coords.o.attr=((u32)data_ov002_022d0f2c.f4<<25) | (0x100 | (coords.o.attr & 0xc1fffcff));
    if(flag==0) tile(&coords.o,(u32)func_ov002_0229cfa0(&data_ov002_022d0f34,0)>>7);
    NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&coords.o,1);
  }
  break;
 case 3: {
  int i,loopx,spacing;
  if(s->timer<8) break;
  o.attr=0x80006400; o.tile=0x1000;
  spacing=s->count<4?64:42;
  x=spacing*s->index+32;
  y=func_ov002_022a15a0((ObjA16 *)s)+(s->row<<3);
  set(&o,x,y,0x19b);
  NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
  y=func_ov002_022a15a0((ObjA16 *)s)+(s->row<<3);
  pos(&o,x+32,y); tile(&o,0x19f);
  NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
  for(i=s->index+1;i<s->count;i++) {
   loopx=i*spacing+32;
   y=func_ov002_022a15a0((ObjA16 *)s)+(s->row<<3);
   pos(&o,loopx,y); tile(&o,0x193);
   NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
   y=func_ov002_022a15a0((ObjA16 *)s)+(s->row<<3);
   pos(&o,loopx+32,y); tile(&o,0x197);
   NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
  }
  { int k, loopx;
  for(k=s->index-1;k>=0;k--) {
   loopx=k*spacing+32;
   y=func_ov002_022a15a0((ObjA16 *)s)+(s->row<<3);
   pos(&o,loopx,y); tile(&o,0x193);
   NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
   y=func_ov002_022a15a0((ObjA16 *)s)+(s->row<<3);
   pos(&o,loopx+32,y); tile(&o,0x197);
   NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&o,1);
  }
  }
  break;
 }
 case 11: func_ov002_022b25b8(s); break;
 case 12:
  if(s->timer<8) break;
  if(s->index==func_ov002_0226b300()) break;
  s->index=func_ov002_0226b300();
  func_ov002_022a0fec((Self *)s,s->index); break;
 case 32: {
  u32 i;
  j=(int)func_ov002_022476f0();
  for(i=0;(u32)i<s->bits-j;i++) {
   ((u16 *)G2S_GetBG3ScrPtr()+i)[13]=s->c;
   ((u16 *)G2S_GetBG3ScrPtr()+i)[45]=s->d;
  }
  for(;(u32)i<s->bits;i++) {
   ((u16 *)G2S_GetBG3ScrPtr()+i)[13]=s->a;
   ((u16 *)G2S_GetBG3ScrPtr()+i)[45]=s->b;
  }
  break;
 }
 }
 if(s->mode<0) func_ov002_022ad6a8(s);
 for(i=0;i<s->n;i++) func_ov002_0229f30c(&s->button[i]);
 y=(!(data_02104e6c.b2 & 2)<<4)+0x58-(s->f34<<3)/2;
 if(s->mode==11) {
  if(s->f28>0) s->f3c=1;
  *(volatile u32 *)0x04001018=(((s->f28-17)<<16)&0x01ff0000)|0x1ef;
  G2x_SetBlendAlpha_((int *)0x04001050,8,63,s->timer,16-s->timer);
 } else {
  *(volatile u32 *)0x04001018=((-y<<16)&0x01ff0000);
  G2x_SetBlendAlpha_((int *)0x04001050,12,63,s->timer,16-s->timer);
 }
 if(s->mode==32) {
  *(volatile u32 *)0x0400101c=pack(((int)data_02104e6c.b2%2?24:0)-4,-y);
 } else if(s->mode==11) *(volatile u32 *)0x0400101c=0;
 else *(volatile u32 *)0x0400101c=(-y<<16)&0x01ff0000;
 { u32 f=(*(volatile u32 *)0x04001000 & 0x1f00)>>8;
 f &= ~12;
 if(s->timer<8) { *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00)|((f|8)<<8); }
 else { *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00)|((f|12)<<8); s->f48=0; }
 }
}
