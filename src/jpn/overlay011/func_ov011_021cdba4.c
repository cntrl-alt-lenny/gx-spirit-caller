typedef unsigned int u32;
typedef long long s64;
typedef struct { unsigned a:8; unsigned b:4; unsigned c:8; unsigned rest:12; } Entry;
extern char *GetSystemWork(void);
extern void *func_02018b8c(int);
extern void func_0201912c(int);
extern int func_0201abdc(int);
extern char *func_0201ac20(int);
extern Entry *func_0201af40(int);
extern void func_0201b590(void);
extern void func_0201b608(void);
extern int func_0201b694(int);
extern int func_0201b730(void);
extern int func_0208be54(int);
extern int func_ov011_021ca320(int,int);
extern void func_ov011_021cdae8(int);
extern int func_ov011_021cdb14(int);
extern void func_ov011_021d0e0c(int,int);
extern int func_ov011_021d0e74(int,int);
extern void func_ov011_021d0eec(int,int,int);
extern void func_ov011_021d0f10(int,unsigned int);
extern void func_ov011_021d0f94(int,unsigned int);
extern void func_ov011_021d0fbc(int,int *,int *);
extern void func_ov011_021d10dc(int,unsigned int);
extern void func_ov011_021d116c(int,int);
extern void func_ov011_021d2cf4(int *,int *);
extern char data_ov011_021d3f20[];
struct State {
 char pad[0x21c]; int x,y; char pad2[0x40]; int mode;
 struct { unsigned p:5; unsigned col:4; unsigned row:4; unsigned q:19; } sel;
 char pad3[0x18]; struct { unsigned p:20; unsigned field:8; unsigned q:4; } flags;
};
extern struct State data_ov011_021d3f5c;
struct Region { unsigned char count, ids[9]; struct { unsigned short x,y; } pos[26]; };
extern struct Region data_ov011_021d325a[];
struct Actor { int pad[2]; unsigned kind:8; unsigned flag:1; unsigned id:8; unsigned rest:15; };
struct SysFlag { unsigned p:12; unsigned bit:1; unsigned q:19; };
static inline int tooNear(int n, int x, int y) {
 int j,px,py,dx,dy;
 for(j=0;j<n;j++) {
  func_ov011_021d0fbc(j,&px,&py);
  dy=(((y<<4)+8)<<12)-py;
  dx=(((x<<4)+8)<<12)-px;
  if(func_0208be54((int)(((s64)dx*dx+0x800)>>12)+(int)(((s64)dy*dy+0x800)>>12))<0x1e000) return 1;
 }
 return 0;
}
void func_ov011_021cdba4(void) {
 struct State *state=&data_ov011_021d3f5c;
 int i, type, minY, tile1, tile2; unsigned int region; int count;
 int x,y,px,py;
 int slot,j,near;
 Entry *entry;
 struct Actor *actor;
 int mask,index,k,id;
 struct Region *table;
 char *rec;
 int dx,dy;
 switch (*(int *)(data_ov011_021d3f20+0x2a0)) { case 1:
  region=state->sel.col;
  func_0201912c(region);
  if(state->flags.field==0) { func_0201b608(); func_0201b590(); }
  count=1; slot=count;
  for(i=1;i<0x60;i++) {
   actor=func_02018b8c(i);
   if(region==actor->kind && i==actor->id) {
    entry=func_0201af40(i);
    type=0; minY=0x40;
    if(entry) type=(*(u32 *)entry<<8)>>28;
    if(state->mode==1) if(state->sel.col==5) {
     if(((struct SysFlag *)(GetSystemWork()+0x8f8))->bit==0) minY+=0xe8;
    }
    for(;;) {
     func_ov011_021d2cf4(&x,&y);
     tile1=func_ov011_021ca320((x<<4)+8,(y<<4)+8)&15;
     tile2=func_ov011_021ca320((x<<4)+24,(y<<4)+8)&15;
     if((y<<4)+8<minY) continue;
     dy=(((y<<4)+8)<<12)-state->y;
     dx=(((x<<4)+8)<<12)-state->x;
     if(func_0208be54((int)(((s64)dx*dx+0x800)>>12)+(int)(((s64)dy*dy+0x800)>>12))<0x80000) continue;
     near=tooNear(slot,x,y);
     if(near) continue;
     if((tile1&0xf0)!=0 || tile1!=tile2) continue;
     if(type!=0 ? (tile1&15)!=type : 0) continue;
     break;
    }
    func_ov011_021d0eec(slot,((x<<4)+8)<<12,((y<<4)+8)<<12);
    func_ov011_021d10dc(slot,1);
    func_ov011_021d0e0c(slot,i);
    func_ov011_021d0f10(slot,0);
    func_ov011_021d116c(slot,0);
    slot++; count++;
   }
  }
  k=0;
  if(k<data_ov011_021d325a[region-1].count) {
   table=data_ov011_021d325a;
   table+=region-1;
   for(;k<table->count;k++) {
    id=table->ids[k];
    mask=func_0201b730();
    if(mask&func_0201b694(id)) {
     index=func_ov011_021cdb14(id);
     if(index) {
      func_ov011_021d0eec(count,table->pos[k].x<<12,table->pos[k].y<<12);
      func_ov011_021d10dc(count,1);
      func_ov011_021d0e0c(count,index);
      func_ov011_021d0f94(count,id);
      func_ov011_021d0f10(count,3);
      func_ov011_021d116c(count,1);
      count++;
     }
    }
   }
  }
  index=func_0201abdc(1);
  while(index) {
   rec=func_0201ac20(index);
   if((unsigned char)rec[0]==region) {
    func_ov011_021d0eec(count,*(short *)(rec+2)<<12,*(short *)(rec+4)<<12);
    func_ov011_021d10dc(count,1);
    func_ov011_021d0e0c(count,0x65);
    func_ov011_021d0e74(count,index);
    func_ov011_021d0f10(count,2);
    func_ov011_021d116c(count,1);
    count++;
   }
   index=func_0201abdc(index+1);
  }
  for(;count<10;count++) func_ov011_021cdae8(count);
  break;
 case 0:
  for(i=1;i<10;i++) func_ov011_021cdae8(i);
  break;
 }
}
