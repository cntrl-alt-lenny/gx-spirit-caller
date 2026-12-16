typedef unsigned int u32;
typedef struct { unsigned int bit0:1; } Ov000Flags;
typedef struct { u32 f_0; char pad[4]; u32 f_8; } state_2bit_t;
extern unsigned int func_ov000_021ac550(Ov000Flags *p);
extern unsigned int func_ov000_021ac760(void *p);
extern void func_ov000_021ac770(state_2bit_t *p);
extern void func_ov000_021ac78c(unsigned int *p, unsigned int arg);
extern void func_ov000_021ac7c4(void *p, unsigned val);
extern char *GetSystemWork(void);
extern int func_02006264(void);
extern int func_02037208(int,int,int,int);
extern int func_ov011_021d1d18(void), func_ov011_021cf2dc(void), func_ov011_021c9e2c(void), func_ov011_021ca4d8(void);
extern unsigned func_ov011_021ca6ac(void), func_ov011_021ca694(void);
extern void func_ov011_021ca630(void), func_ov011_021ca67c(void), func_ov011_021ce4d4(void);
extern void *func_ov011_021cc374(void);
extern int func_ov011_021ce3a4(void), func_ov011_021ccad8(void);
extern void func_ov011_021cada4(int);
typedef struct { unsigned char v[5][4]; } Table;
extern Table data_ov011_021d3020;
extern unsigned char data_ov011_021d2fc8[],data_ov011_021d2fc9[];
struct Input { char pad[0x52]; unsigned short held; unsigned short pressed; }; /* held is re-read between axes in the original. */
extern struct Input data_02104bac;
struct Global { char pad[0x29c]; u32 low:20, disabled:1, high:11; };
extern struct Global data_ov011_021d4000;
struct State {
 char pad[0x164]; struct Entry { u32 flags, data[4]; } entries[5]; char pad2[0x68];
 int x,y,vx,vy; char pad3[0x18];
 u32 rest258:26; u32 tx:6;
 u32 ty:6; u32 moving:1; u32 rest25c:25;
 u32 f260; int mode;
 u32 menu:4; u32 busy:1; u32 area:4; u32 next:4; u32 rest268:19;
 u32 f26c,f270;
 u32 rest274a:9; u32 phase:4; u32 transition:8; u32 rest274b:11;
 u32 low278:4, blocked:1, high278:27;
 u32 f27c;
 u32 low280:9, changed:1, mid280:12, locked:1, delay:8, high280:1;
};
extern struct State data_ov011_021d403c;
#define ENTRY(n) (&s->entries[(n)].flags)
#define SOUND(n) func_02037208(n,-1,0,1)
void func_ov011_021ce50c(void) {
 struct State *s=&data_ov011_021d403c;

 if (data_ov011_021d4000.disabled) return;
 if (s->phase!=1) return;
 if(s->transition) return;
 if(func_ov011_021d1d18()) return;
 if(!func_ov011_021cf2dc()) return;
 if(s->blocked) return;
 if(func_ov011_021ca6ac()) return;
 if(func_ov011_021c9e2c()) {
  s->menu=0; s->vy=0; s->vx=0;
 } else {
  int tx,ty;
  Table table=data_ov011_021d3020;
  if(s->menu) {
   int count=5-(s->mode==0);
   if(data_02104bac.pressed&1) {
    func_ov000_021ac78c(ENTRY(s->menu-1),1);
   } else if(data_02104bac.pressed&2) {
    s->menu=0; SOUND(0x43);
   } else if(data_02104bac.pressed&0x60) {
    do {
     unsigned current=s->menu; if(current<=1) s->menu=5; else s->menu=current-1;
    } while(!func_ov000_021ac550((Ov000Flags *)ENTRY(s->menu-1)));
    SOUND(0x38);
   } else if(data_02104bac.pressed&0x90) {
    do {
     unsigned current=s->menu; if(current>=count) s->menu=1; else s->menu=current+1;
    } while(!func_ov000_021ac550((Ov000Flags *)ENTRY(s->menu-1)));
    SOUND(0x38);
   }
   {int i; for(i=0;i<count;i++) { tx=0; if(i==s->menu-1)tx=1; func_ov000_021ac7c4(ENTRY(i),tx); }}
  } else {
   if(data_02104bac.pressed&1) {
    if(!s->locked) { s->menu=1; SOUND(0x3a); }
   } else if(data_02104bac.pressed&2) {
    if(!s->locked) {
     if(func_ov000_021ac550((Ov000Flags *)ENTRY(4))) {
      func_ov000_021ac7c4(ENTRY(4),1);
      func_ov000_021ac78c(ENTRY(4),1);
      func_ov011_021ce4d4();
     }
     SOUND(0x43);
    }
   } else { switch(s->mode) { case 0: {
    tx=s->area;
    if(!tx && (data_02104bac.pressed&0xf0)) {
     s->area=1; s->changed=1; SOUND(0x38);
    } else if(data_02104bac.pressed&0x40) {
     s->area=((unsigned char *)((unsigned)&table-4))[tx*4]; s->changed=1; SOUND(0x38);
    } else if(data_02104bac.pressed&0x80) {
     s->area=((unsigned char *)((unsigned)&table-3))[tx*4]; s->changed=1; SOUND(0x38);
    } else if(data_02104bac.pressed&0x10) {
     s->area=((unsigned char *)((unsigned)&table-2))[tx*4]; s->changed=1; SOUND(0x38);
    } else if(data_02104bac.pressed&0x20) {
     s->area=((unsigned char *)((unsigned)&table-1))[tx*4]; s->changed=1; SOUND(0x38);
    }
   break; } case 1: {
    int tx=s->tx, ty=s->ty; tx--;
    if(tx<0)tx=0;
    ty--; if(ty<0)ty=0;
    { unsigned keys=data_02104bac.held; if(keys&0x40) {s->y-=0x3000;s->vy=-0x3000;ty=10;}
    else if(keys&0x80) {s->y+=0x3000;s->vy=0x3000;ty=10;}
    else {s->y+=s->vy*ty/10;if(ty==0)s->vy=0;}
    } { unsigned keys=data_02104bac.held; if(keys&0x10) {s->x+=0x3000;s->vx=0x3000;tx=10;}
    else if(keys&0x20) {s->x-=0x3000;s->vx=-0x3000;tx=10;}
    else {s->x+=s->vx*tx/10;if(tx==0)s->vx=0;}
    } if(tx==0 && ty==0) {
     func_ov011_021ccad8();
     if(s->moving) {func_ov011_021cada4(1);s->moving=0;}
    } else s->moving=1;
    s->tx=tx;s->ty=ty;
    {
     unsigned area=s->area;
     int xmax,ymax,xmin,ymin;
     xmax=data_ov011_021d2fc8[area*2]<<15;
     ymax=data_ov011_021d2fc9[area*2]<<15;
     xmin=0;ymin=xmin;
     switch(s->mode) { case 1: if(area==5) {
      if(!((*(u32 *)(GetSystemWork()+0x8f8)<<19)>>31)) {xmin=0;ymin=0xe8000;}
     } break; }
     if(s->x<xmin)s->x=xmin;else if(s->x>xmax-0x1000)s->x=xmax-0x1000;
     if(s->y<ymin)s->y=ymin;else if(s->y>ymax-0x1000)s->y=ymax-0x1000;
     s->f270&=~0x10000000;
    }
   } break; } }
  }
 }
 if(func_02006264()) {
  if(!func_ov011_021ca4d8())return;
  if(func_ov011_021cc374())return;
  if(func_ov011_021ca6ac())return;
  if(!func_ov011_021ce3a4())return;
  SOUND(0x3a);
 } else {
  if(s->busy)return;
  if(func_ov000_021ac760(ENTRY(0))) {
   s->busy=1;
   if(!func_ov011_021ce3a4()) {func_ov000_021ac770((state_2bit_t *)ENTRY(0));s->busy=0;SOUND(0x43);}
   else SOUND(0x3a);
  } else if(func_ov000_021ac760(ENTRY(4))) {
   func_ov011_021ce4d4(); SOUND(0x43);
  } else if(func_ov000_021ac760(ENTRY(2))) {
   s->busy=1;
   s->delay=30;
   s->transition=12;
   if(s->mode==1 && func_ov011_021ca694())func_ov011_021ca630();
   func_ov011_021ca67c(); SOUND(0x3a);
  } else if(func_ov000_021ac760(ENTRY(1))) {
   s->busy=1;
   if(s->mode==1 && func_ov011_021ca694())func_ov011_021ca630();
   SOUND(0x3a);s->transition=6;
  } else if(func_ov000_021ac760(ENTRY(3))) {
   s->busy=1;
   if(s->mode==1 && func_ov011_021ca694())func_ov011_021ca630();
   SOUND(0x3a);s->transition=6;
  }
 }
}
