typedef unsigned int u32;
typedef long long s64;
typedef struct { unsigned a:8; unsigned b:4; unsigned c:8; unsigned rest:12; } Entry;
extern char *GetSystemWork(void);
extern void *func_02018bc0(int);
extern void func_02019160(int);
extern int func_0201ac1c(int);
extern char *func_0201ac60(int);
extern Entry *func_0201af80(int);
extern void func_0201b5d0(void);
extern void func_0201b648(void);
extern int func_0201b6d4(int);
extern int func_0201b770(void);
extern int func_0208bf3c(int);
extern int func_ov011_021ca400(int,int);
extern void func_ov011_021cdbac(int);
extern int func_ov011_021cdbd8(int);
extern void func_ov011_021d0ed0(int,int);
extern int func_ov011_021d0f38(int,int);
extern void func_ov011_021d0fb0(int,int,int);
extern void func_ov011_021d0fd4(int,unsigned int);
extern void func_ov011_021d1058(int,unsigned int);
extern void func_ov011_021d1080(int,int *,int *);
extern void func_ov011_021d11a0(int,unsigned int);
extern void func_ov011_021d1230(int,int);
extern void func_ov011_021d2de4(int *,int *);
extern char data_ov011_021d4000[];
struct State {
 char pad[0x21c]; int x,y; char pad2[0x40]; int mode;
 struct { unsigned p:5; unsigned col:4; unsigned row:4; unsigned q:19; } sel;
 char pad3[0x18]; struct { unsigned p:20; unsigned field:8; unsigned q:4; } flags;
};
extern struct State data_ov011_021d403c;
struct Region { unsigned char count, ids[9]; struct { unsigned short x,y; } pos[26]; };
extern struct Region data_ov011_021d334a[];
struct Actor { int pad[2]; unsigned kind:8; unsigned flag:1; unsigned id:8; unsigned rest:15; };
struct SysFlag { unsigned p:12; unsigned bit:1; unsigned q:19; };
static inline int tooNear(int n, int x, int y) {
 int j,px,py,dx,dy;
 for(j=0;j<n;j++) {
  func_ov011_021d1080(j,&px,&py);
  dy=(((y<<4)+8)<<12)-py;
  dx=(((x<<4)+8)<<12)-px;
  if(func_0208bf3c((int)(((s64)dx*dx+0x800)>>12)+(int)(((s64)dy*dy+0x800)>>12))<0x1e000) return 1;
 }
 return 0;
}
void func_ov011_021cdc68(void) {
 struct State *state=&data_ov011_021d403c;
 int i, type, minY, tile1, tile2; unsigned int region; int count;
 int x,y,px,py;
 int slot,j,near;
 Entry *entry;
 struct Actor *actor;
 int mask,index,k,id;
 struct Region *table;
 char *rec;
 int dx,dy;
 switch (*(int *)(data_ov011_021d4000+0x2a0)) { case 1:
  region=state->sel.col;
  func_02019160(region);
  if(state->flags.field==0) { func_0201b648(); func_0201b5d0(); }
  count=1; slot=count;
  for(i=1;i<0x60;i++) {
   actor=func_02018bc0(i);
   if(region==actor->kind && i==actor->id) {
    entry=func_0201af80(i);
    type=0; minY=0x40;
    if(entry) type=(*(u32 *)entry<<8)>>28;
    if(state->mode==1) if(state->sel.col==5) {
     if(((struct SysFlag *)(GetSystemWork()+0x8f8))->bit==0) minY+=0xe8;
    }
    for(;;) {
     func_ov011_021d2de4(&x,&y);
     tile1=func_ov011_021ca400((x<<4)+8,(y<<4)+8)&15;
     tile2=func_ov011_021ca400((x<<4)+24,(y<<4)+8)&15;
     if((y<<4)+8<minY) continue;
     dy=(((y<<4)+8)<<12)-state->y;
     dx=(((x<<4)+8)<<12)-state->x;
     if(func_0208bf3c((int)(((s64)dx*dx+0x800)>>12)+(int)(((s64)dy*dy+0x800)>>12))<0x80000) continue;
     near=tooNear(slot,x,y);
     if(near) continue;
     if((tile1&0xf0)!=0 || tile1!=tile2) continue;
     if(type!=0 ? (tile1&15)!=type : 0) continue;
     break;
    }
    func_ov011_021d0fb0(slot,((x<<4)+8)<<12,((y<<4)+8)<<12);
    func_ov011_021d11a0(slot,1);
    func_ov011_021d0ed0(slot,i);
    func_ov011_021d0fd4(slot,0);
    func_ov011_021d1230(slot,0);
    slot++; count++;
   }
  }
  k=0;
  if(k<data_ov011_021d334a[region-1].count) {
   table=data_ov011_021d334a;
   table+=region-1;
   for(;k<table->count;k++) {
    id=table->ids[k];
    mask=func_0201b770();
    if(mask&func_0201b6d4(id)) {
     index=func_ov011_021cdbd8(id);
     if(index) {
      func_ov011_021d0fb0(count,table->pos[k].x<<12,table->pos[k].y<<12);
      func_ov011_021d11a0(count,1);
      func_ov011_021d0ed0(count,index);
      func_ov011_021d1058(count,id);
      func_ov011_021d0fd4(count,3);
      func_ov011_021d1230(count,1);
      count++;
     }
    }
   }
  }
  index=func_0201ac1c(1);
  while(index) {
   rec=func_0201ac60(index);
   if((unsigned char)rec[0]==region) {
    func_ov011_021d0fb0(count,*(short *)(rec+2)<<12,*(short *)(rec+4)<<12);
    func_ov011_021d11a0(count,1);
    func_ov011_021d0ed0(count,0x65);
    func_ov011_021d0f38(count,index);
    func_ov011_021d0fd4(count,2);
    func_ov011_021d1230(count,1);
    count++;
   }
   index=func_0201ac1c(index+1);
  }
  for(;count<10;count++) func_ov011_021cdbac(count);
  break;
 case 0:
  for(i=1;i<10;i++) func_ov011_021cdbac(i);
  break;
 }
}
