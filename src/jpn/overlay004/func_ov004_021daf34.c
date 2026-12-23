#include "../game/ov004_core.h"
#include <nitro/os_format.h>
#include <runtime/string.h>

typedef struct { int f0, f4; short next, f0a; } Node;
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
extern struct { unsigned first; unsigned lang:3; unsigned rest:29; } data_02104e6c;
extern signed char data_ov004_02209ff0[], data_ov004_0220a010[];
extern void func_02001d48(int);
extern Node *func_02005d90(int,int);
extern int func_02006af4(void *);
extern void *func_02006bf0(signed char *,int,int);
extern void Task_Invoke(void *);
extern int func_0201d428(Obj *);
extern int func_0201e564(Obj *);
extern void func_ov004_021c9fc4(Ov004SpriteSheet *,int,int,int,int,int);
extern void func_ov004_021d9cdc(int,int,int,int);
extern void func_ov004_021d9db0(int,void *,int);
extern void func_ov004_021d9eec(int,int,int,int,int);
extern void func_ov004_021d9fa8(int,int);
extern void func_ov004_021da0b4(int);

static inline void copyEntry(Ov004ListEntry *dst, Ov004ListEntry *src) {
 dst->kind=src->kind;
 dst->word=src->word;
 dst->lang=src->lang;
 dst->name=src->name;
}

void func_ov004_021daf34(int idx) {
 int slot=idx%5;
 Ov004Scene *b=&data_ov004_0220b2a0;
 Ov004ListEntry *e;
 unsigned kind=data_ov004_0220b2a0.list[slot].kind;
 signed char path[32];
 Obj draw;
 Sprite sprite;
 e=&data_ov004_0220b2a0.list[slot];
 if(kind) {
  if(memcmp((unsigned char *)&b->drawn[slot],(unsigned char *)e,32)) {
   int type;
   void *file;
   if(kind>=4000) {
    func_02001d48(e->lang);
    func_ov004_021d9db0(slot+1,e->name.chars,128);
   } else if(kind==1) {
    func_02001d48(e->word.s.lang);
    func_ov004_021d9db0(slot+1,e->word.s.text,128);
   } else {
    func_02001d48(e->lang);
    func_ov004_021d9db0(slot+1,e->name.chars,128);
   }
   type=2;
   if(e->kind==5) type=0;
   if(e->kind==6) type=1;
   func_ov004_021d9fa8(idx,type+4);
   OS_SPrintf(path,data_ov004_02209ff0,(((e->word.packed&0x3e0)>>5)-1)*10+(e->word.packed&31));
   if(!func_02006af4(path)) OS_SPrintf(path,data_ov004_0220a010);
   file=func_02006bf0(path,4,0);
   func_0201d428(&draw);
   draw.resource=file;
   draw.kind=9;
   draw.offset=slot*4096+0x3480;
   draw.enabled=1;
   draw.size=-1;
   func_0201e564(&draw);
   Task_Invoke(file);
  }
  func_02001d48(data_02104e6c.lang);
  {
   int y=idx*48+36;
   int pos=(slot<<12)+0x3480;
   sprite.attr=((y-b->scroll)&255)|0xc0002000|((unsigned)(b->slide+9)<<23>>7);
   sprite.tile=(pos/128)|0x2800;
   *(Sprite *)func_02005d90(2,0)=sprite;
   func_ov004_021d9eec(b->slide+64,y-b->scroll,slot+1,2,128);
   func_ov004_021c9fc4(&b->sprites,2,b->slide+196,idx*48+45-b->scroll,2,(e->kind!=6 && e->kind!=5)+32);
   {
    func_ov004_021d9eec(b->slide+64,idx*48+59-b->scroll,(e->kind==5)+6+(e->kind==3)*2+((e->kind==2)?1:0)*3,3,128);
   }
   {
    int tile; if(e->kind!=6) tile=21; else tile=(idx==b->unka8)+12;
    func_ov004_021c9fc4(&b->sprites,2,b->slide+61,(y=idx*48+53)-b->scroll,3,tile);
   }
   if(b->slide==0 && b->busy==0 && idx==b->selection) func_ov004_021d9cdc(b->slide+61,y-b->scroll,133,24);
  }
  copyEntry(&b->drawn[slot],e);
 } else {
  if(!b->drawn[slot].kind) return;
  b->drawn[slot].kind=0;
  func_ov004_021da0b4(idx);
 }
}
