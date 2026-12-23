typedef struct { unsigned char chars[21]; } Name;
typedef union { unsigned packed; struct { signed char lang; signed char pad; unsigned char text[2]; } s; } Word;
typedef struct { unsigned kind; Word word; signed char lang; Name name; } Entry;
typedef struct { int f0, f4; short next, f0a; } Node;
typedef struct { int scale, mode, unused[2]; void *entry; } Record;
typedef struct {
    void *resource;
    int unused;
    void *dest;
    int offset;
    short size, pad;
    unsigned short kind:4, enabled:1, rest:11;
    char tail[18];
} Obj;
typedef struct { unsigned attr; unsigned short tile; } Sprite;
typedef struct {
    unsigned char pad[0x60];
    int busy;
    char gap64[0x28];
    int x, selection;
    char gap94[0x10];
    int scroll, active;
    int gapac[3];
    Entry list[5];
    Entry cache[5];
    char gap1f8[0x5d98];
    Record frame;
} State;
extern State data_ov004_0220b500;
extern struct { unsigned first; unsigned lang:3; unsigned rest:29; } data_02104f4c;
extern signed char data_ov004_0220a250[], data_ov004_0220a270[];
extern void func_02001d68(int);
extern Node *func_02005dac(int,int);
extern int func_02006b10(void *);
extern void *func_02006c0c(signed char *,int,int);
extern void Task_Invoke(void *);
extern int func_0201d47c(Obj *);
extern int func_0201e5b8(Obj *);
extern signed long OS_SPrintf(signed char *,const signed char *,...);
extern int func_020a7440(unsigned char *,unsigned char *,int);
extern void func_ov004_021ca0a4(Record *,int,int,int,void *,int);
extern void func_ov004_021d9ef0(int,int,int,int);
extern void func_ov004_021d9fc4(int,void *,int);
extern void func_ov004_021da100(int,int,int,int,int);
extern void func_ov004_021da1bc(int,int);
extern void func_ov004_021da2c8(int);

static inline void copyEntry(Entry *dst, Entry *src) {
 dst->kind=src->kind;
 dst->word=src->word;
 dst->lang=src->lang;
 dst->name=src->name;
}

void func_ov004_021db148(int idx) {
 int slot=idx%5;
 State *b=&data_ov004_0220b500;
 Entry *e;
 unsigned kind=data_ov004_0220b500.list[slot].kind;
 signed char path[32];
 Obj draw;
 Sprite sprite;
 e=&data_ov004_0220b500.list[slot];
 if(kind) {
  if(func_020a7440((unsigned char *)&b->cache[slot],(unsigned char *)e,32)) {
   int type;
   void *file;
   if(kind>=4000) {
    func_02001d68(e->lang);
    func_ov004_021d9fc4(slot+1,e->name.chars,128);
   } else if(kind==1) {
    func_02001d68(e->word.s.lang);
    func_ov004_021d9fc4(slot+1,e->word.s.text,128);
   } else {
    func_02001d68(e->lang);
    func_ov004_021d9fc4(slot+1,e->name.chars,128);
   }
   type=2;
   if(e->kind==5) type=0;
   if(e->kind==6) type=1;
   func_ov004_021da1bc(idx,type+4);
   OS_SPrintf(path,data_ov004_0220a250,(((e->word.packed&0x3e0)>>5)-1)*10+(e->word.packed&31));
   if(!func_02006b10(path)) OS_SPrintf(path,data_ov004_0220a270);
   file=func_02006c0c(path,4,0);
   func_0201d47c(&draw);
   draw.resource=file;
   draw.kind=9;
   draw.offset=slot*4096+0x3480;
   draw.enabled=1;
   draw.size=-1;
   func_0201e5b8(&draw);
   Task_Invoke(file);
  }
  func_02001d68(data_02104f4c.lang);
  {
   int y=idx*48+36;
   int pos=(slot<<12)+0x3480;
   sprite.attr=((y-b->scroll)&255)|0xc0002000|((unsigned)(b->x+9)<<23>>7);
   sprite.tile=(pos/128)|0x2800;
   *(Sprite *)func_02005dac(2,0)=sprite;
   func_ov004_021da100(b->x+64,y-b->scroll,slot+1,2,128);
   func_ov004_021ca0a4(&b->frame,2,b->x+196,idx*48+45-b->scroll,(void *)2,(e->kind!=6 && e->kind!=5)+32);
   {
    func_ov004_021da100(b->x+64,idx*48+59-b->scroll,(e->kind==5)+6+(e->kind==3)*2+((e->kind==2)?1:0)*3,3,128);
   }
   {
    int tile; if(e->kind!=6) tile=21; else tile=(idx==b->active)+12;
    func_ov004_021ca0a4(&b->frame,2,b->x+61,(y=idx*48+53)-b->scroll,(void *)3,tile);
   }
   if(b->x==0 && b->busy==0 && idx==b->selection) func_ov004_021d9ef0(b->x+61,y-b->scroll,133,24);
  }
  copyEntry(&b->cache[slot],e);
 } else {
  if(!b->cache[slot].kind) return;
  b->cache[slot].kind=0;
  func_ov004_021da2c8(idx);
 }
}
