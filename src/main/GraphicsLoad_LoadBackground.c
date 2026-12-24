#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
 char pad[8]; int dest; int offset; short palette; short pad12;
 unsigned short kind:4, flag4:1, type:2, subtype:2, mode:1, rest14:6;
 unsigned short width:7, height:7, fixed:1, inhibit:1;
 unsigned int x:7, y:7, rest18:18;
 unsigned int stride:8, rows:8, rest1c:16;
 int field20;
 unsigned short left:8, top:8;
 unsigned short right:8, bottom:8;
} Obj;
typedef struct { char pad[8]; u8 type; u8 subtype; char padA[2]; int size; u16 width; u16 height; int pad14; int count; u16 data[1]; } Data;
extern void GraphicsLoad_WriteMap(Obj *o, Data *d);
extern int func_0201ddac(Obj *o, int x, int y);
extern void func_0208f6b0(void *a,int b,u32 c);
extern void GX_LoadBG3Char(void *a,int b,u32 c);
extern void func_0208f780(void *a,int b,u32 c);
extern void GX_LoadBG2Char(void *a,int b,u32 c);
extern void GXS_LoadBG1Char(void *a,int b,u32 c);
extern void GX_LoadBG1Char(void *a,int b,u32 c);
extern void func_0208f920(void *a,int b,u32 c);
extern void func_0208f988(void *a,int b,u32 c);
extern void func_0208f9f0(void *a,int b,u32 c);
extern void func_0208fac0(void *a,int b,u32 c);
extern void GX_LoadBG2Scr(void *a,int b,u32 c);
int GraphicsLoad_LoadBackground(Obj *o, Data *d) {
 int size;
 u16 *data;
 data = d->data;
 size = (d->size+3)&~3;
 o->type=d->type;
 o->subtype=d->subtype;
 o->width=(u8)d->width;
 o->height=(u8)d->height;
 if(d->type != 0) o->mode=1; else o->mode=0;
 if(o->dest != -1) {
  if((o->x<32 && o->x+(o->right-o->left)>=32) || (o->y<32 && o->y+(o->bottom-o->top)>=32)) {
   Obj t=*o;
   int right=0, bottom=0;
   int x=o->right-o->left+o->x;
   int y=o->bottom-o->top+o->y;
   if(x>=32) {t.right=(u16)(o->left+32-o->x);right=t.right;}
   if(y>=32) {t.bottom=(u16)(o->top+32-o->y);bottom=t.bottom;}
   GraphicsLoad_WriteMap(&t,d);
   if(x>=32) {
    t=*o;
    t.left=(u16)right;
    t.x=0;
    if(y>=32) t.bottom=(u16)(o->top+32-o->y);
    t.dest=func_0201ddac(o,32,t.y);
    GraphicsLoad_WriteMap(&t,d);
   }
   if(y>=32) {
    t=*o;
    t.top=(u16)bottom;
    t.x=0;
    if(x>=32) t.right=(u16)(o->left+32-o->x);
    t.dest=func_0201ddac(o,t.x,32);
    GraphicsLoad_WriteMap(&t,d);
    if(x>=32) {
     t=*o;
     t.left=(u16)right;
     t.top=(u16)bottom;
     t.x=0;
     t.y=0;
     t.dest=func_0201ddac(o,32,32);
     GraphicsLoad_WriteMap(&t,d);
    }
   }
  } else {
   Obj t=*o;
   if(!(t.dest & 0xfff00000)) {
    t.dest=func_0201ddac(o,t.x,t.y);
    if(t.x>=32) t.x=t.x-32;
    if(t.y>=32) t.y=t.y-32;
   }
   GraphicsLoad_WriteMap(&t,d);
  }
 }
 if(o->offset != -1 && !o->inhibit && d->count != 0) {
  DC_FlushRange((char *)data+size,d->count);
  if(d->type>=10) {
   switch(o->kind) {
   case 2:GX_LoadBG2Scr((char *)data+size,o->offset,d->count);break;
   case 3:GX_LoadBG3Scr((char *)data+size,o->offset,d->count);break;
   case 7:func_0208fac0((char *)data+size,o->offset,d->count);break;
   case 8:func_0208f9f0((char *)data+size,o->offset,d->count);break;
   }
  } else {
   switch(o->kind) {
   case 0:func_0208f988((char *)data+size,o->offset,d->count);break;
   case 1:GX_LoadBG1Char((char *)data+size,o->offset,d->count);break;
   case 2:GX_LoadBG2Char((char *)data+size,o->offset,d->count);break;
   case 3:GX_LoadBG3Char((char *)data+size,o->offset,d->count);break;
   case 5:func_0208f920((char *)data+size,o->offset,d->count);break;
   case 6:GXS_LoadBG1Char((char *)data+size,o->offset,d->count);break;
   case 7:func_0208f780((char *)data+size,o->offset,d->count);break;
   case 8:func_0208f6b0((char *)data+size,o->offset,d->count);break;
   }
  }
 }
 return 0;
}
