#include <runtime/stdio.h>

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
extern State gCardText;
extern state_t data_0219ad78;
extern char data_020c6d6c[], data_020c6d70[];
extern void Text_InitArea(state_t *p,int a,int b);
extern int Text_IsFinished(void *p);
extern void Text_WriteMap(Dims02001e94 *p,u16 *dst,int val,int shift);
extern void Text_DrawWithOutline(int a0,char *a1,int a2,int a3,int a4,int a5);
extern int Layer_GetMap(int sel);
extern int Layer_GetTiles(int sel);
extern void *Card_ReadText(int cardId);
extern char *DialogText_Get(int idx);
extern char *Card_GetTypeName(int idx);
extern char *Card_GetKindName(int idx);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetKind(int id);
extern int Layer_IsOnSubEngine(int x);
extern int Layer_GetPlaneBit(int sel);
extern void func_0202d1d8(int x);
extern int Card_IsMonster(int x);
extern int Link_GetKind(void);
extern int Link_GetSignalStrength(void);
int CardText_Draw(void) {
 char buf[0x40];
 int base;
 if(gCardText.active==0) return 0;
 if(Link_GetKind()!=0) {
  u16 *p=(u16 *)Layer_GetMap(gCardText.bg);
  int tile=((Link_GetSignalStrength()<<2)+1)|0x5000;
  p[0x1e]=tile; p[0x1f]=tile+1; p[0x3e]=tile+2; p[0x3f]=tile+3;
 }
 if(gCardText.enabled==0) {
  if(Layer_IsOnSubEngine(gCardText.bg)!=0) {
   u32 old=*(volatile u32 *)0x04001000 & 0x1f00;
   int a=Layer_GetPlaneBit(gCardText.bg);
   int b=Layer_GetPlaneBit(gCardText.fg);
   a |= ~b & (old>>8);
   *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00)|(a<<8);
  } else {
   u32 old=*(volatile u32 *)0x04000000 & 0x1f00;
   int a=Layer_GetPlaneBit(gCardText.bg);
   int b=Layer_GetPlaneBit(gCardText.fg);
   a |= ~b & (old>>8);
   *(volatile u32 *)0x04000000=(*(volatile u32 *)0x04000000 & ~0x1f00)|(a<<8);
  }
  return 0;
 }
 if(Layer_IsOnSubEngine(gCardText.bg)!=0) {
  u32 old=*(volatile u32 *)0x04001000 & 0x1f00;
  int a=Layer_GetPlaneBit(gCardText.bg);
  int b=Layer_GetPlaneBit(gCardText.fg);
  a = a | b; a |= old>>8;
  *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00)|(a<<8);
 } else {
  u32 old=*(volatile u32 *)0x04000000 & 0x1f00;
  int a=Layer_GetPlaneBit(gCardText.bg);
  int b=Layer_GetPlaneBit(gCardText.fg);
  a = a | b; a |= old>>8;
  *(volatile u32 *)0x04000000=(*(volatile u32 *)0x04000000 & ~0x1f00)|(a<<8);
 }
 if(gCardText.width>gCardText.start) {
  int end=gCardText.width;
  int y,x,tile,offset;
  if(gCardText.end<=end) end=gCardText.end;
  end=end-gCardText.start+7;
  if(end<0) end=0;
  tile=end/8+0x11;
  
  for(y=0,offset=0;y<3;y++) {
   for(x=0;x<gCardText.start/8;x++) {
    ((u16 *)Layer_GetMap(gCardText.bg)+offset)[x]=x+tile;
   }
   tile+=0x40; offset+=0x20;
  }
 }
 base=Layer_GetTiles(gCardText.fg)+0x4e0;
 switch(gCardText.phase) {
 case 1: gCardText.phase++; break;
 case 2: {
  signed char *text;
  if(gCardText.done!=0 && *(text=gCardText.text)!=0) {
   Text_InitArea(&data_0219ad78,0x13,0x13);
   gCardText.speed=4;
   gCardText.flags|=0x800000;
   gCardText.text=text;
  } else {
   Text_InitArea(&data_0219ad78,0x13,0x13);
   gCardText.speed=4;
   if(Card_IsMonster(gCardText.id)!=0) {
    unsigned int a=Card_GetType(gCardText.id);
    unsigned int b=Card_GetKind(gCardText.id);
    char *s,*t,*u;
    if(a==0) s=data_020c6d6c; else s=Card_GetTypeName(a);
    t=DialogText_Get(0x20d);
    u=Card_GetKindName(b);
    sprintf(buf,data_020c6d70,t,s,u,DialogText_Get(0x20e));
    Text_DrawWithOutline((int)&data_0219ad78,buf,base+0x2000,2,4,12);
   }
   gCardText.flags|=0x800000;
   gCardText.text=Card_ReadText(gCardText.id);
  }
  Text_WriteMap((Dims02001e94 *)&data_0219ad78,(u16 *)(Layer_GetMap(gCardText.fg)+0xd8),0x127,1);
  gCardText.phase++;
  break;
 }
 case 3:
  Text_DrawWithOutline((int)&data_0219ad78,gCardText.text,base+0x2000,2,gCardText.speed,12);
  if(Text_IsFinished(&data_0219ad78)!=0) gCardText.phase=0;
  else if(gCardText.speed>0x8c) { gCardText.done=1; gCardText.phase=0; }
  break;
 }
 func_0202d1d8(gCardText.done);
 return 1;
}





