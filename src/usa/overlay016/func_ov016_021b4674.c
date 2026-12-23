typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { unsigned char pad[0x1c]; void *value; int unused; int arg; } Object;
struct Ov016State { int pad[6]; int value,kind; };
typedef struct { u16 x,y; unsigned char w,h; } Rect;
typedef struct { int a,b,c,d; } Init;
extern Init data_ov016_021b8c98;
extern char data_ov016_021ba9e4[],data_ov016_021baad8[],data_02105a90[];
extern u16 data_02104acc[];
extern Rect data_ov016_021b9024;
extern void func_ov016_021b388c(void *,void *);
extern unsigned long long DWC_CreateFriendKey(Object *);
extern int DWC_CheckValidConsole(char *);
extern char *func_0202c06c(int id);
extern void func_ov016_021b53f0(void *,int,char *);
extern int func_020371b8(int,int,int,int);
extern int func_ov016_021b4ac0(struct Ov016State *,int);
extern int func_ov016_021b523c(struct Ov016State *);
extern int func_ov016_021b52c0(int,int);
extern int func_ov016_021b5130(struct Ov016State *);
extern int func_ov016_021b27f4(Rect *);
/* This caller passes the state pointer although the current callee definition takes no arguments. */
extern int func_ov016_021b50f0(struct Ov016State *);
int func_ov016_021b4674(struct Ov016State *s) {
 int *p=(int *)s;
 Init init;
 u32 planes;
 switch(p[0]) {
 case 0:
  init=data_ov016_021b8c98;
  func_ov016_021b388c(data_ov016_021ba9e4,&init);
  planes=(*(volatile u32 *)0x04001000 & 0x1f00)>>8;
  *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00)|((planes|0x14)<<8);
  p[0]=1;
  if(DWC_CreateFriendKey((Object *)data_02105a90)==0) {
   func_ov016_021b53f0(data_ov016_021baad8,0x11,func_0202c06c(0x678));
  } else if(DWC_CheckValidConsole(data_02105a90)==0) {
   func_ov016_021b53f0(data_ov016_021baad8,0x11,func_0202c06c(0x6bd));
  }
  break;
 case 1:
  if(p[8]) {
   planes=(*(volatile u32 *)0x04000000 & 0x1f00)>>8;
   *(volatile u32 *)0x04000000=(*(volatile u32 *)0x04000000 & ~0x1f00)|((planes & ~2)<<8);
   planes=(*(volatile u32 *)0x04001000 & 0x1f00)>>8;
   *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00)|((planes & ~0x10)<<8);
   func_020371b8(0x42,-1,0,1);
   p[0]=2;
   return 0;
  }
  if(data_02104acc[0x29]) {
   u16 key=data_02104acc[0x2a];
   if(key & 1) return func_ov016_021b4ac0(s,func_ov016_021b52c0((int)s,func_ov016_021b523c(s)));
   else if(key & 2) {
    if(p[5]==0) return func_ov016_021b4ac0(s,0);
    p[5]--;
    func_020371b8(0x43,-1,0,1);
   } else if(key & 0x100) return func_ov016_021b4ac0(s,2);
   else if(key & 0x200) return func_ov016_021b4ac0(s,1);
   else if(key & 0x40) {
    if(p[6]<3) { if(--p[7]<0) p[7]=3; }
    else { if(--p[7]<1) p[7]=2; }
    func_020371b8(0x38,-1,0,1);
   } else if(key & 0x80) {
    if(p[6]<3) { if(++p[7]>3) p[7]=0; }
    else { if(++p[7]>2) p[7]=1; }
    func_020371b8(0x38,-1,0,1);
   } else if(key & 0x10) {
    if(p[7]==0) { if(++p[6]>2) p[6]=0; }
    else if(p[7]==3) { if(++p[6]>2) {p[6]=3;p[7]=2;} }
    else { if(++p[6]>3) p[6]=0; }
    func_020371b8(0x38,-1,0,1);
   } else if(key & 0x20) {
    if(p[7]==0) { if(--p[6]<0) p[6]=2; }
    else if(p[7]==3) { if(--p[6]<0) {p[6]=3;p[7]=2;} }
    else { if(--p[6]<0) p[6]=3; }
    func_020371b8(0x38,-1,0,1);
   }
  } else {
   func_ov016_021b5130(s);
   if(func_ov016_021b27f4(&data_ov016_021b9024)) return func_ov016_021b4ac0(s,0);
   if(func_ov016_021b50f0(s)) return func_ov016_021b4ac0(s,func_ov016_021b52c0((int)s,func_ov016_021b523c(s)));
  }
  break;
 case 2: return 1;
 }
 return 0;
}

