typedef unsigned short u16;
typedef unsigned int u32;
struct Card { u16 id; u16 side:1,slot:5,kind:6,mode:2,flag14:1,disabled:1; u16 blocked:1,lo:5,index:9,hi:1; u16 pad; u32 a,b,c,extra; };
struct Word { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned value:8; unsigned rest:2; };
struct Entry { struct Word info; u32 pad; u16 active; u16 x; u32 y; u32 flags; };
struct Player { char pad[48]; struct Entry cards[11]; char tail[1884]; };
struct State { char pad[0x480]; int count,current,scan; struct Card *card; char p1[0x108]; int f598,state,f5a0,f5a4; char p2[12]; int f5b4,f5b8,f5bc; char p3[20]; int f5d4,f5d8; char p4[160]; int f67c,f680,f684,f688,f68c; };
extern struct State data_ov002_022ce1a8;
extern struct Card data_ov002_022ce4a8[];
struct Scan { u16 side:1,slot:5,rest:10; u16 pad[11]; };
extern struct Scan data_ov002_022ce4aa[];
extern struct Player data_ov002_022cf08c[];
extern char data_ov002_022cf0cc[];
struct Flags { char pad[0x300]; union { u32 bits; struct { u32 pad0:11,b11:1,pad1:1,b13:1,pad2:18; } f; } u; }; extern struct Flags data_ov002_022cd888; extern char data_ov002_022d008c[];
struct Events { int side[2]; char pad[20]; int slot[2]; char rest[160]; struct Entry cards[2]; };
extern struct Events data_ov002_022cd314;
typedef struct { unsigned int id:13; unsigned int rest:19; } Obj;
struct Ov002Self2 { u16 f0; u16 b0:1,pad:13,bit14:1,pad2:1; };
struct Arg1 { u16 f0; u16 bit0:1,pad:13,bit14:1,pad2:1; };
extern Obj data_ov002_022cd3d8, data_ov002_022cd3ec;
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern int func_0202e1e0(int x);
extern int func_020311b4(int x);
extern int func_ov002_021b03e8(void);
extern void func_ov002_021b1490(int a,int b,void *c,int n);
extern int func_ov002_021b3dec(int a,int b,int c);
extern int func_ov002_021b9dec(int a,int b);
extern int func_ov002_021b9fd0(Obj *p);
extern void func_ov002_021d46ac(u16 a,u16 b,u16 c,u16 d);
extern int func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021df53c(int a,int b,int c);
extern int func_ov002_021e2d48(struct Ov002Self2 *p);
extern void func_ov002_021e2d90(int mode,u32 packed,int index,u32 value);
extern int func_ov002_021e34bc(struct Card *p);
extern int func_ov002_021e35c8(struct Card *p);
extern int func_ov002_021e3878(struct Arg1 *p,int side);
extern int func_ov002_021fd72c(u32 packed,u16 value,int extra);
extern void func_ov002_02245018(int flag);
extern int func_ov002_0225406c(void);
extern int func_ov002_02256f44(void);
extern int func_ov002_02257b6c(void *p,int q);
/* Original supplies a card pointer although these definitions have void parameter lists. */
extern int func_ov002_02257ba0(struct Card *p);
extern int func_ov002_02257bf4(struct Card *p);
extern int func_ov002_02257bc0(void *p,int q);
extern int func_ov002_02257ccc(struct Card *p);
extern int func_ov002_0229cc60(int a,int b,int c);
#define S data_ov002_022ce1a8
#define D(off) (*(int *)(data_ov002_022d008c+(off)))
#define F data_ov002_022cd888.u.bits
int func_ov002_021e3cbc(void) {
 int current=S.current;
 struct Card *p=&data_ov002_022ce4a8[current];
 struct Card *prev=current>0?p-1:0;
 int count=S.count;
 struct Card *last=&data_ov002_022ce4a8[count-1];
 int side,slot,id,yes,result,i;
 switch(S.state) {
 case 0:
  if(func_ov002_021b03e8()) return 1;
  if(func_ov002_0225406c()) return 1;
  S.f5d8=1; S.current=0; S.scan=0;
  func_ov002_02245018(0); S.state++; return 1;
 case 1:
  if(func_ov002_021e34bc(p)) {
   if(func_ov002_02257ccc(p)) {
    if(p->slot!=16) func_ov002_021d46ac((u16)((p->side?0x8000:0)|0x28),p->slot,p->index,0);
   } else func_ov002_021df53c(p->side,p->slot,p->index);
  }
  if(p->mode==0) {
   for(side=0;side<2;side++) {
    for(slot=0;slot<=10;slot++) {
     if(!data_ov002_022cf08c[side&1].cards[slot].active) continue;
     id=func_ov002_021b9dec(side,slot); yes=0;
     if(func_0202e1e0(id)) { if(slot<5) { /* monster slot */ } else continue; }
     else if(slot<=4) continue;
     if(func_0202b824(p->id)==0x16) {
      if(func_020311b4(id)) yes=1;
      switch(id) {
      case 0x1520: result=func_0202b86c(p->id); if(result==0 || result==5) yes=1; break;
      case 0x15fe: case 0x171d: yes=1; break;
      case 0x16bb: yes=p->id==0x12ec; break;
      case 0x1964: case 0x1982: yes=func_0202b86c(p->id)==0; break;
      }
     } else if(func_0202b824(p->id)==0x17) {
      switch(id) {
      case 0x184f: yes=1; break;
      case 0x1a22: case 0x1a26: case 0x1a37: yes=func_0202b86c(p->id)==1; break;
      }
     }
     if(yes) func_ov002_021d58dc(side,slot,0x161a,2,p->index);
    }
   }
  }
  F &= ~0x800; F &= ~0x2000; S.f5b4=0; S.f5b8=0; S.state++; return 1;
 case 2:
  S.card=p;
  if(p->disabled || !func_ov002_02257ba0(p)) { p->disabled=1; S.state+=2; return 1; }
  if(func_ov002_021e2d48((struct Ov002Self2 *)p)) func_ov002_021b1490(0x1c,S.current,p,24);
  S.state++; S.f5bc=0;
 case 3:
  if(!func_ov002_021e2d48((struct Ov002Self2 *)p)) {
   result=func_ov002_02257b6c(p,(int)prev);
   if(result) { p->disabled=(u16)(result>0); F |= 0x2000; }
  }
  if(data_ov002_022cd888.u.f.b13) { if(p->disabled) S.state++; else S.state=6; }
  return 1;
 case 4:
  S.card=p;
  if(p->blocked || !func_ov002_02257bf4(p)) { p->blocked=1; S.state+=2; return 1; }
  if(func_ov002_021e2d48((struct Ov002Self2 *)p)) func_ov002_021b1490(0x1a,S.current,p,24);
  S.state++; S.f5bc=0;
 case 5:
  if(!func_ov002_021e2d48((struct Ov002Self2 *)p)) {
   result=func_ov002_02257bc0(p,(int)prev);
   if(result) { p->blocked=(u16)(result>0); F |= 0x800; }
  }
  if(data_ov002_022cd888.u.f.b11) { if(p->blocked) S.state++; else S.state=6; }
  return 1;
 case 6:
  if(p->disabled && p->blocked) {
   if(D(0xd0c)) func_ov002_021b1490(0x12,S.current,p,24);
   S.current++;
   if(S.current>=2) {
    int side,slot,id;
    for(side=0;side<2;side++) {
     for(slot=0;slot<5;slot++) {
      if(!data_ov002_022cf08c[side&1].cards[slot].info.id || !data_ov002_022cf08c[side&1].cards[slot].active) continue;
      if(((data_ov002_022cf08c[side&1].cards[slot].flags>>1)|(data_ov002_022cf08c[side&1].cards[slot].flags>>2))&1) continue;
      id=func_ov002_021b9dec(side,slot);
      switch(id) { case 0x1ae0: {
       if(func_0202e1e0(p->id) || p->mode || func_ov002_021b3dec(side,slot,0x1ae0)) continue;
       func_ov002_021d58dc(side,slot,0x1ae0,3,0);
      break; } case 0x1aec: case 0x1aed: {
       if(side==D(0xcec) && D(0xcf8)==2 && !func_ov002_021b3dec(side,slot,id)) func_ov002_021d58dc(side,slot,(u16)id,2,0);
      } }
     }
    }
   }
  } else {
   if(p->slot<=10) {
    side=p->side;
    if((*(u32 *)(data_ov002_022cf0cc+(side&1)*0x868+p->slot*20)>>1)&1) func_ov002_021d46ac((u16)((side?0x8000:0)|0x39),p->slot,0,0);
   }
   if(--S.count==0) {
    if(S.f5d4) { S.f688=1; S.f68c=0; }
    S.f598=0; S.f5a0=0; S.f5d8=0; return 1;
   }
   for(i=S.current;i<S.count;i++) func_ov002_0229cc60((int)&data_ov002_022ce4a8[i],(int)&data_ov002_022ce4a8[i+1],24);
  }
  if(S.current<S.count) { S.state=1; return 1; }
  S.state++;
 case 7:
  if(func_ov002_02256f44()) return 1;
  if(func_ov002_021b03e8()) return 1;
  if(S.count<2) { S.state=11; return 1; }
  S.state++; return 1;
 case 8:
  while(S.scan<count) {
   struct Scan *bits=&data_ov002_022ce4aa[S.scan];
   int pos=bits->slot;
   func_ov002_021d46ac((u16)((bits->side?0x8000:0)|0x12),(u16)pos,(u16)(S.scan+1),0);
   S.scan++;
   count=S.count;
  }
  S.state+=3; return 1;
 case 11:
  if(count>=16 || !func_ov002_021e35c8(last)) break;
  if(func_0202e1e0(last->id)) {
   int side,slot,n;
   u32 packed;
   int value;
   n=0;
   for(i=0;i<2;i++) {
    side=D(0xcec)^i;
    for(slot=0;slot<5;slot++) {
     if(func_ov002_021b9dec(side,slot)!=0x1771 || !data_ov002_022cf08c[side&1].cards[slot].active || (((data_ov002_022cf08c[side&1].cards[slot].flags>>1)|(data_ov002_022cf08c[side&1].cards[slot].flags>>2))&1)) continue;
     packed=(((u32)side<<31)&0x80000000)|0x200000|(((u32)slot<<16)&0x1f0000)|0x1771;
     value=data_ov002_022cf08c[side&1].cards[slot].info.value*2+data_ov002_022cf08c[side&1].cards[slot].info.flag;
     if(func_ov002_021fd72c(packed,(u16)value,n)) { func_ov002_021e2d90(1,packed,(u16)value,n); n++; }
    }
    if(side==data_ov002_022cd314.side[0] && func_ov002_021b9fd0(&data_ov002_022cd3d8)==0x1771) {
     packed=(((u32)side<<31)&0x80000000)|0x200000|(((u32)data_ov002_022cd314.slot[0]<<16)&0x1f0000)|0x1771;
     value=data_ov002_022cd314.cards[0].info.value*2+data_ov002_022cd314.cards[0].info.flag;
     if(func_ov002_021fd72c(packed,(u16)value,n)) { func_ov002_021e2d90(1,packed,(u16)value,n); n++; }
    }
    if(side==data_ov002_022cd314.side[1] && func_ov002_021b9fd0(&data_ov002_022cd3ec)==0x1771) {
     packed=(((u32)side<<31)&0x80000000)|0x200000|(((u32)data_ov002_022cd314.slot[1]<<16)&0x1f0000)|0x1771;
     value=data_ov002_022cd314.cards[1].info.value*2+data_ov002_022cd314.cards[1].info.flag;
     if(func_ov002_021fd72c(packed,(u16)value,n)) { func_ov002_021e2d90(1,packed,(u16)value,n); n++; }
    }
   }
   if(n) { S.state=1; return 1; }
  }
  S.f67c=0; S.f68c=0; S.state++;
 case 12:
  if(func_ov002_021e3878((struct Arg1 *)last,1-last->side)) {
   if(S.f68c) S.state=1; else S.state++;
  }
  return 1;
 case 13:
  S.f67c=0; S.f68c=0; S.state++;
 case 14:
  if(func_ov002_021e3878((struct Arg1 *)last,last->side)) { if(S.f68c) S.state=1; else S.state++; }
  return 1;
 }
 S.f598=0; S.f5a0=1; S.f5a4=0; S.scan=S.count; S.f5d8=0; S.f5d4=0; S.f688=0; return 1;
}
