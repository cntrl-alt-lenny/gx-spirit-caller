typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 id:13; u32 bit13:1; u32 pad:8; u32 kind:8; u32 rest:2; u32 unused[4]; } Entry;
typedef struct { u32 id:13; u32 bit13:1; u32 pad:8; u32 kind:8; u32 rest:2; u16 f4,f6,f8,next; } Obj;
struct Input { u16 index:16; u16 kind:4; u16 rest:12; };
typedef struct { struct Input input; u16 unused; u16 next; } Link;
extern char data_ov002_022cf16c[], data_ov002_022cf1a4[], data_ov002_022cf1ac[];
extern Link data_ov002_022d0650[];
extern struct { char pad[0xcec]; int player; } data_ov002_022d016c;
extern int func_0202e310(int unused0);
extern int func_0202e328(int unused0);
extern int func_ov002_021b9ecc(int player,int idx);
extern int func_ov002_021ba0b0(Obj *p);
/* The original tests r0 although the existing C definition declares void, and passes c unnarrowed. */
extern int func_ov002_021c229c(int a,int b,int c,int d,int e);
extern int func_ov002_021b3ecc(int arg0,int arg1,int arg2);
extern int func_ov002_021b34f4(int row_sel,int col_idx,int lo_want,int hi_want);
extern int func_ov002_021b3618(int player,int idx);
extern int func_ov002_021b3fd8(int arg0,int arg1,int arg2,int arg3);
extern int func_ov002_021b43a4(struct Input *p,int arg1,int arg2);
extern int func_ov002_021d96ec(int player,int val);
extern int func_ov002_021dd950(int a,int b,int c,int d,int e);
#define MASK(a,b) (*(u16 *)(data_ov002_022cf1a4+(a&1)*0x868+b*20))
#define FLAGS(a,b) (*(u32 *)(data_ov002_022cf1ac+(a&1)*0x868+b*20))
#define CARD(a,b) ((Entry *)(data_ov002_022cf16c+(a&1)*0x868+0x30+b*20))
#define ACTIVE(a,b) (MASK(a,b)&~((FLAGS(a,b)>>6)&1)&~(((FLAGS(a,b)>>1)|(FLAGS(a,b)>>2))&1))
void func_ov002_021dcc48(Obj *self,int a,int b,int mode)
{
 int turn,turn2,turn3,turn4;
 int id=func_ov002_021ba0b0(self);
 int allow=(mode&8)==0;
 int enabled=(mode&2)!=0;
 int extra=(mode&4)!=0;
 int special=(mode&0x1000000)!=0;
 Link *p;
 int inherited;
 u16 next;
 switch(id) {
 case 0x12be:
  if(allow && enabled) {
   for(turn=0;turn<2;turn++) {
    int side=data_ov002_022d016c.player^turn;
    int j;
    char *p=data_ov002_022cf16c+(side&1)*0x868;
    for(j=0;j<5;p+=20,j++) {
     u32 f=*(u32 *)(p+0x40); u16 h=*(u16 *)(p+0x38);
     if(h&~((f>>6)&1)&~(((f>>1)|(f>>2))&1)) {
      if(func_0202e310(func_ov002_021b9ecc(side,j))!=0)
       func_ov002_021dd950(side,j,14,(side!=a?1:0)+2,id);
     }
    }
   }
  }
  break;
 case 0x137d: case 0x16a2: case 0x1768: case 0x17b7: case 0x1a36: case 0x1a42: case 0x1a7e: case 0x1a9b: case 0x1b65:
  if(CARD(a,b)->id!=0 && ACTIVE(a,b)) {
   Entry *p;
   int i,j;
   for(i=0;i<2;i++) {
    for(j=0,p=CARD(i,0);j<=10;p++,j++) {
     if(func_ov002_021b34f4(i,j,a,b)!=0 && p->id!=0 && func_ov002_021c229c(i,j,id,b,1)!=0)
      func_ov002_021dd950(i,j,14,(i!=a?1:0)+2,id);
    }
   }
  }
  break;
 case 0x17bf:
  if(CARD(a,b)->id!=0 && ACTIVE(a,b)) {
   char *p=data_ov002_022cf16c+(a&1)*0x868;
   int j;
   for(j=0;j<5;j++,p+=20) {
    int v=func_ov002_021b9ecc(a,j);
    if((v==0x17c7 || (u32)v==0x17c8) && *(u16 *)(p+0x38)!=0)
     func_ov002_021dd950(a,j,15,2,id);
   }
  }
  break;
 case 0x1366: case 0x1880: case 0x1881: case 0x19d7:
  if(!enabled) break;
 case 0x12d3: case 0x15e6: case 0x1625:
  if(CARD(a,b)->id!=0 && ACTIVE(a,b)) {
   int pair=func_ov002_021b3618(a,b);
   if(pair!=0xffff) {
    int x=(u8)pair, y=(u8)(pair>>8);
    if(CARD(x,y)->id!=0 && MASK(x,y)!=0) {
     if(id==0x1625 || id==0x1880 || (u32)id==0x1881)
      func_ov002_021dd950(x,y,15,x!=a?1:0,id);
     else if(func_ov002_021c229c(x,y,id,b,1)!=0)
      func_ov002_021dd950(x,y,14,(x!=a?1:0)+2,id);
    }
   }
  }
  break;
 case 0x1468: case 0x1497: case 0x1498: case 0x1499: case 0x149a:
  if(b>=5 && MASK(a,b)!=0 && func_ov002_021d96ec(a,0x1468)!=0) {
   char *base=data_ov002_022cf16c+(a&1)*0x868;
   Entry *p=(Entry *)(base+0x94); char *q=base+0x64;
   int i;
   for(i=5;i<10;p++,q+=20,i++) {
    if(i!=b && p->id!=0 && *(u16 *)(q+0x38)!=0) {
     switch(p->id) {
      case 0x1468: case 0x1497: case 0x1498: case 0x1499: case 0x149a:
       func_ov002_021dd950(a,i,14,0,0x1468); break;
     }
    }
   }
  }
  break;
 case 0x17ad: case 0x17ae: case 0x17af:
  if(b>=5 && MASK(a,b)!=0 && func_ov002_021d96ec(a,0x17af)!=0) {
   char *base=data_ov002_022cf16c+(a&1)*0x868;
   Entry *p=(Entry *)(base+0x94); char *q=base+0x64;
   int i;
   for(i=5;i<10;p++,q+=20,i++) {
    if(i!=b && p->id!=0 && *(u16 *)(q+0x38)!=0) {
     if(p->id==0x17ad || (int)p->id==0x17ae || p->id==0x17af)
      func_ov002_021dd950(a,i,14,0,0x17af);
    }
   }
  }
  break;
 case 0x150e:
  if(b>=5 && ACTIVE(a,b)) {
   char *p; Entry *q;
   int side,j;
   for(turn4=0;turn4<2;turn4++) {
    side=data_ov002_022d016c.player^turn4;
    p=data_ov002_022cf16c+(side&1)*0x868; q=(Entry *)(p+0x30);
    for(j=0;j<5;p+=20,q++,j++) {
     if(*(u16 *)(p+0x38)!=0 && func_0202e328(q->id)!=0)
      func_ov002_021dd950(side,j,11,side!=a?1:0,0x150e);
    }
   }
  }
  break;
 case 0x1a2b: case 0x1a2c: case 0x1a2d: case 0x1a2e:
  if(self->f8!=0) {
   int side,j,i;
   for(i=0;i<2;i++) {
    side=data_ov002_022d016c.player^i;
    for(j=0;j<5;j++) {
     if(func_ov002_021b3ecc(side,j,id)!=0)
      func_ov002_021dd950(side,j,14,(side!=a?1:0)+2,id);
    }
   }
  }
  break;
 case 0x1a7c:
  if(b>=5 && ACTIVE(a,b)) {
   Entry *p=CARD(a,0);
   int side,j;
   for(turn3=0;turn3<2;turn3++) {
    side=data_ov002_022d016c.player^turn3;
    for(j=0;j<5;j++) {
     if(func_ov002_021b3fd8(side,j,id,p[b].kind*2+p[b].bit13)!=0)
      func_ov002_021dd950(side,j,11,side!=a?1:0,id);
    }
   }
  }
  break;
 case 0x1a95: {
  Entry *p;
  int side,j;
  for(turn2=0;turn2<2;turn2++) {
   side=data_ov002_022d016c.player^turn2;
   p=CARD(side,0);
   for(j=0;j<=10;p++,j++) {
    if((func_ov002_021b34f4(side,j,a,b)!=0 || func_ov002_021b3fd8(side,j,id,self->kind*2+self->bit13)!=0) && p->id!=0 && func_ov002_021c229c(side,j,id,b,0)!=0)
     func_ov002_021dd950(side,j,14,(side!=a?1:0)+2,id);
   }
  }
  break; }
 }
 next=self->next;
 if(next==0) return;
 inherited=mode&0x400000;
 do {
  p=&data_ov002_022d0650[next];
  int result=func_ov002_021b43a4(&p->input,enabled,special);
  next=p->next;
  if(result!=0) {
   int pair=p->input.index;
   int x=(u8)pair, y=(u8)(pair>>8);
   int recurseMode=result==1?2:0;
   func_ov002_021dd950(x,y,14,recurseMode+(enabled<<20)+(extra<<21)+inherited,0);
  }
 } while(next!=0);
}
