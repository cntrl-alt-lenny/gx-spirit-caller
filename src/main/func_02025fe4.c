typedef struct { int w[26]; } Saved;
typedef struct { int x,y,z; } Vec;
typedef struct { int file; char *model,*a,*b,*c,*d,*e; Vec pos; int extra; } Input;
typedef struct { short id; unsigned char pad; unsigned char on:1,rest:7; int w[3]; } Slot;
typedef struct {
 Saved saved; Input input; char pad94[12]; int a0,a4; short a8;
 unsigned char loaded:1,unused:7; unsigned char flags;
 Vec pos,rot,scale; int alpha,d4,d8; char paddc[36]; Slot slots[6];
 short h160,h162; int w164; short h168;
 unsigned short b0:1,b1:1,b2:1,b3:1,b4:1,b5:1,mid:6,top:4;
} Obj;
typedef struct { unsigned int magic; unsigned short ver,n; unsigned int size; unsigned short offset,count; } Header;
typedef struct { unsigned int magic; int size; } Block;
typedef struct { char pad[0x5c]; Header *file; Block *fat; char *image; } Archive;
typedef struct { int key,val,pad; } Ent;
typedef struct { char pad[0x14]; int n; Ent ents[1]; } Lookup;
typedef struct { void *f00,*f04,*f08,*f0c,*f10,*f14,*f18,*f1c; int f20,f24,f28,f2c,f30; } Result;
typedef struct { char pad[0x20]; int f20,f24,f28,f2c,f30,f34,f38,f3c,f40,f44,f48,f4c,f50,f54,f58,f5c; } Source;
typedef struct { char pad[0x18]; int count,offset; } Header2;
typedef struct { int value; unsigned short a,b; void *items; } Entry2;
typedef struct { int count; Entry2 **entries; } Result2;
typedef struct { int count; void *entries; } List;
typedef struct { char pad[0x18]; int f18,p1,f20,p2,f28,p3,f30,f34,f38; } Src13;
typedef struct { int f0; char *f4,*f8,*fc; int f10; char *f14; } Dst13;
typedef struct Obj_0200f044 Obj_0200f044;
typedef struct Obj13 Obj13;
typedef struct Obj2ac Obj2ac;
extern void Fill32(int,void *,int); /* Assembly consumes three registers. */
extern void Task_InvokeLocked(void *);
extern int func_0200adbc(int);
extern int func_0200add8(); /* Target passes only r0, fewer than the C thunk's four parameters. */
extern Result *func_0200b384(Source *);
extern Dst13 *func_0200b59c(Src13 *);
extern Result2 *func_0200b614(Header2 *);
extern List *func_0200b7fc(Header2 *);
extern List *func_0200ba00(Header2 *);
extern List *func_0200bb5c(Header2 *);
extern void *func_0200bca8(int),*func_0200bce4(int),*func_0200bd20(int),*func_0200bd58(int);
extern int func_0200eea8(void *),func_0200eef0(void *,void *,int),func_0200ef60(void *,int);
extern int func_0200efe0(void *,void *,int,int);
extern int func_0200f044(Obj_0200f044 *,int,unsigned int,int);
extern int func_0200f13c(Obj13 *,unsigned int,unsigned int,int);
extern int func_0200f2ac(Obj2ac *,unsigned int,int,int);
typedef struct Obj4b4 Obj4b4;
typedef struct Obj684 Obj684;
extern int func_0200f4b4(Obj4b4 *,unsigned int,int,int);
extern int func_0200f684(Obj684 *,unsigned int,int,int);
extern char *func_0202162c(void);
extern int func_02021660(Lookup *,int,int);
extern int func_02022234(unsigned int,unsigned int);
extern int func_020258bc(void *);
extern int func_0207dca8(int),func_0207dcf8(void *),func_0207dd20(Archive *,const char *,Header *);
extern int func_020a978c(char *,const char *,...);
extern char data_020c68ec[],data_020c68f0[];
extern int data_02186af0,data_02186af8;

int func_02025fe4(Obj *o,Input *in,int id,int parent) {
 Saved saved; Archive archive; char path[32];
 int old1,old2,i; Result *model; List *anim;
 saved=o->saved;
 old1=*(int *)((char *)o+0x154); old2=*(int *)((char *)o+0x158);
 Fill32(0,o,0x16c); o->saved=saved;
 *(int *)((char *)o+0x154)=old1; *(int *)((char *)o+0x158)=old2;
 o->input=*in; o->pos=in->pos;
 o->rot.x=0; o->rot.y=0; o->rot.z=0;
 o->scale.x=0x1000; o->scale.y=0x1000; o->scale.z=0x1000;
 o->alpha=0x1f0; o->d4=0; o->d8=0; o->h162=0;
 o->b2=0; o->b1=1; o->b0=1; o->b5=1; o->top=15;
 for(i=0;i<6;i++) { o->slots[i].id=-1; o->slots[i].on=0; }
 if(id>=0) {
  *(int *)((char *)o+0x94)=*(int *)(func_02021660((Lookup *)func_0202162c(),3,id)+0x94);
  o->a8=id; o->loaded=1;
 } else if(func_0200add8(in->file)) {
  *(int *)((char *)o+0x94)=func_0200adbc(in->file); o->loaded=0; func_02022234(28,0);
 } else { o->b0=0; func_02022234(28,1); return 0; }
 if(func_0207dd20(&archive,data_020c68ec,*(Header **)((char *)o+0x94))==0) return 0;
 data_02186af0=*(int *)((char *)o+0x154); data_02186af8=*(int *)((char *)o+0x158);
 {
 func_020a978c(path,data_020c68f0,in->model);
 o->a0=func_0207dca8((unsigned long)path); model=func_0200b384((Source *)o->a0); }
 if(in->d) {
  func_020a978c(path,data_020c68f0,in->d); anim=func_0200ba00((Header2 *)func_0207dca8((int)path)); o->flags|=8;
  if(parent>=0) o->a4=func_0200efe0(model,(void *)func_020258bc((void *)func_02021660((Lookup *)func_0202162c(),3,parent)),(int)anim,1);
  else o->a4=func_0200eef0(model,anim,1);
  *(void **)(o->a4+0xa0)=func_0200bd20(anim->count);
  func_0200f4b4((Obj4b4 *)o->a4,0,0,1); func_0200f4b4((Obj4b4 *)o->a4,1,0,1);
 } else if(parent>=0) o->a4=func_0200ef60(model,func_020258bc((void *)func_02021660((Lookup *)func_0202162c(),3,parent)));
 else o->a4=func_0200eea8(model);
 Task_InvokeLocked(model);
 if(in->a) {
  func_020a978c(path,data_020c68f0,in->a); *(Dst13 **)(o->a4+0x80)=func_0200b59c((Src13 *)func_0207dca8((int)path)); o->flags|=1;
  func_0200f044((Obj_0200f044 *)o->a4,0,0,1); func_0200f044((Obj_0200f044 *)o->a4,1,0,1);
 }
 if(in->b) {
  List *p;
  func_020a978c(path,data_020c68f0,in->b); p=func_0200b7fc((Header2 *)func_0207dca8((int)path)); *(List **)(o->a4+0x90)=p;
  *(void **)(o->a4+0x94)=func_0200bca8(p->count); o->flags|=2;
  func_0200f2ac((Obj2ac *)o->a4,0,0,1); func_0200f2ac((Obj2ac *)o->a4,1,0,1);
 }
 if(in->c) {
  Result2 *p;
  func_020a978c(path,data_020c68f0,in->c); p=func_0200b614((Header2 *)func_0207dca8((int)path)); *(Result2 **)(o->a4+0x88)=p;
  *(void **)(o->a4+0x8c)=func_0200bce4(p->count); o->flags|=4;
  func_0200f13c((Obj13 *)o->a4,0,0,1); func_0200f13c((Obj13 *)o->a4,1,0,1);
 }
 if(in->e) {
  List *p;
  func_020a978c(path,data_020c68f0,in->e); p=func_0200bb5c((Header2 *)func_0207dca8((int)path)); *(List **)(o->a4+0xa4)=p;
  *(void **)(o->a4+0xa8)=func_0200bd58(p->count); o->flags|=16;
  func_0200f684((Obj684 *)o->a4,0,0,1); func_0200f684((Obj684 *)o->a4,1,0,1);
 }
 func_0207dcf8(&archive); return 1;
}
