typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { char pad[0x10]; u16 *table_10; } state_hw_t;
typedef struct { int key,prev,next,used,f10,f14,f18; } Entry;
typedef struct { int f0; int *info; Entry *entries; } State;
typedef struct { void *f0; char pad[0x14]; u32 f18; } ov005_021aaf08_state_t;
typedef struct { char pad[0x5c]; u16 flags; } Obj;
typedef struct { u32 v[3]; } Ids;
typedef struct { short x,y; } Point;
typedef union { u16 v[4]; Point p[2]; } Rect;
extern char data_ov010_021b9890[],data_ov010_021b9884[],data_ov010_021b98a8[],data_ov010_021b8c2c[],data_ov010_021b98cc[],data_ov010_021b9a64[];
extern char data_ov005_021b1db4[],data_ov005_021b1ddc[],data_021040ac[];
/* First of four consecutive 8-byte rectangles. Declared as one Rect, not as an
 * array: the copy's load/store order only matches this way. */
extern const Rect data_ov010_021b8908;
extern Ids data_ov010_021b8928;
extern int data_020c3f4c[];
extern u32 data_021067f4[];
extern struct { int w0; unsigned chan:3, rest:29; char pad[0x18a8]; u32 bitmap[64]; } data_02104f4c;
extern void Fill32(int,void *,int);
extern void Copy32(const void *,void *,int);
extern void *Task_PostLocked(int size,int align,int flags);
extern void func_02001bc8(u16 *,u16,u16);
extern void func_02005bfc(int);
extern void func_0200a7a4(u32 *);
extern int func_0202adf8(int);
extern char *func_0202c0c0(int id);
extern void func_0207f138(void *,int,int,int);
extern void func_0207f420(void);
extern void func_0208d030(u16);
extern void func_0208d0bc(u16);
extern void func_0208d138(u16);
extern void func_02094504(int,int,int);
extern int Strlen(char *);
extern char *func_020a6afc(char *,signed char *);
extern void func_ov005_021aaf08(ov005_021aaf08_state_t *);
extern void func_ov005_021aaf6c(int *,int);
extern int func_ov005_021ab0fc(void *);
extern int func_ov005_021ab260(void *,int);
extern int func_ov005_021ab274(State *,int,Entry **);
extern int func_ov005_021ab2e0(int *,int *);
extern int func_ov005_021ab318(void *,int);
extern void func_ov005_021ab32c(int *,int,int);
extern void func_ov005_021ab354(int *,int,int);
extern u16 func_ov005_021ab384(state_hw_t *,int,u32);
extern int func_ov005_021ab3a0(void *,int);
extern int func_ov005_021ab3b4(void *,int);
extern void func_ov005_021ab3e8(Obj *,void *,short *,int,int,void *);
extern void func_ov005_021acacc(void *,int);
extern void func_ov005_021acad4(void *,int);
extern void func_ov010_021b235c(int *);
extern int func_ov010_021b2864(int);
extern int func_ov010_021b691c(int,int);
extern char *func_ov010_021b6a00(int,int *,int *);
typedef struct { short f0,f2,f4,f6; } Input;
extern void func_ov010_021b6b58(int,Input *);
extern int func_ov010_021b6c00(void);
#define MAN (*(int **)(d+0x84))
#define ROOT (*(int **)(data_ov010_021b9884+0x90))
int func_ov010_021b72c0(void) {
 u32 bits[2]; Entry *slot[3]; Ids ids;
 char *d=data_ov010_021b9890;

 int i,total;
 *(volatile u32 *)0x04001000 &= ~0x1f00;
 *(volatile u16 *)0x04001050=0;
 Fill32(0,d,0x35c);
 *(int *)(data_ov010_021b9884+0x1c)=-1;
 func_02094504(0x200,0x07000400,0x400);
 func_02094504(0,0x05000400,0x400);
 func_0208d138(4);func_0208d0bc(8);func_0208d030(0x80);
 *(volatile u16 *)0x04001008=(*(volatile u16 *)0x04001008&0x43)|0xd10;
 *(volatile u16 *)0x0400100a=(*(volatile u16 *)0x0400100a&0x43)|0xf00;
 *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c&0x43)|0x1f88;
 *(volatile u16 *)0x0400100e=(*(volatile u16 *)0x0400100e&0x43)|0x1f88;
 func_02001bc8((u16 *)0x05000420,0x1fff,0xff);
 func_02001bc8((u16 *)0x050005a0,0x1fff,0x100);
 func_0202adf8((int)data_ov010_021b9a64);
 *(int *)(data_ov010_021b9884+0x1e0)=data_02104f4c.chan;
 func_02005bfc(2);
 *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000&0xffcfffef)|0x200010;
 func_0207f420();func_0207f138(data_ov010_021b98a8,0,0x80,1);
 *(volatile u16 *)0x04001008 &= ~0x40;
 *(volatile unsigned char *)0x0400104c=0;
 *(volatile unsigned char *)0x0400104d=0;
 *(void **)(data_ov010_021b9884+0x40)=data_ov010_021b8c2c;
 func_ov010_021b235c((int *)data_ov010_021b8c2c);
 func_ov010_021b2864((int)data_ov010_021b98cc);
 ROOT=(int *)data_ov005_021b1db4;
 *(void **)(data_ov010_021b9884+0x94)=data_ov005_021b1ddc;
 {
 Rect rect=(&data_ov010_021b8908)[1];
 func_ov005_021aaf08((ov005_021aaf08_state_t *)data_ov005_021b1db4);
 func_ov005_021aaf6c(ROOT,data_020c3f4c[0]);
 func_0200a7a4(bits);Copy32(bits,data_021067f4,8);
 i=1; if(func_ov005_021ab0fc(ROOT)>=1) { do {
  int id;
  func_ov005_021ab3a0(MAN,i);func_ov005_021ab3b4(MAN,i);
  id=(u16)func_ov005_021ab3b4(ROOT,i);
  if(func_ov005_021ab260(MAN,i)==0) {
   int h;
   int yes=(bits[id>>5] & (1u<<(id&31))) ? 1 : 0;
   h=func_ov005_021ab318(MAN,i);
   if(yes==1) {
    func_ov005_021ab32c(MAN,i,1);
    while(h!=0) {func_ov005_021ab32c(MAN,h,1);h=func_ov005_021ab318(MAN,h);}
    { int found,j,n; int mark; n=func_ov005_021ab318(MAN,i);
    mark=(data_02104f4c.bitmap[id>>5] & (1u<<(id&31)))?1:0;
    if(mark==0)func_ov005_021ab32c(MAN,i,8);
    else func_ov005_021ab354(MAN,i,8);
    while(n!=0) {
     found=0;j=func_ov005_021ab274((State *)MAN,n,slot);
     while(j!=0) {
      if(func_ov005_021ab384((state_hw_t *)MAN,j,8)!=0) {
       if(func_ov005_021ab384((state_hw_t *)MAN,j,1)!=0) {found=1;break;}
      }
      j=func_ov005_021ab2e0(MAN,(int *)slot);
     }
     if(found==1)func_ov005_021ab32c(MAN,n,8);else func_ov005_021ab354(MAN,n,8);
     n=func_ov005_021ab318(MAN,n);
    }
   }
  }
  }
  if(func_ov005_021ab260(MAN,i)>0)func_ov005_021ab354(MAN,i,2);
 i++; } while(i<=func_ov005_021ab0fc(MAN)); }
 total=0;
 for(i=0;i<0x4d;i++) {((int *)(d+0x210))[i]=total;total=(total+Strlen(func_0202c0c0(i+0x7e4))+4)&~3;}
 *(void **)(d+0x344)=Task_PostLocked(total,4,0);
 Fill32(0,*(void **)(d+0x344),total);
 { int k; int total2; u32 *idp=ids.v;
 ids=data_ov010_021b8928;total2=0;
 for(k=0;k<3;k++) {((int *)(d+0x348))[k]=total2;total2=(total2+Strlen(func_0202c0c0(idp[k]))+4)&~3;}
 *(void **)(d+0x354)=Task_PostLocked(total2,4,0);
 Fill32(0,*(void **)(d+0x354),total2); }
 for(i=0;i<0x4d;i++) {char *s=func_0202c0c0(i+0x7e4);func_020a6afc(*(char **)(d+0x344)+((int *)(d+0x210))[i],(signed char *)s);}
 { int k; for(k=0;k<3;k++) {char *s=func_0202c0c0(ids.v[k]);func_020a6afc(*(char **)(d+0x354)+((int *)(d+0x348))[k],(signed char *)s);} }
 func_ov005_021ab3e8(*(Obj **)(d+0x88),MAN,(short *)&rect,0,15,func_ov010_021b6a00);
 (*(Obj **)(d+0x88))->flags=((*(Obj **)(d+0x88))->flags&~0x3c0)|0x80;
 func_ov005_021acacc(*(void **)(d+0x88),(int)func_ov010_021b6b58);
 func_ov005_021acad4(*(void **)(d+0x88),(int)func_ov010_021b6c00);
 if(*(int *)(data_021040ac+0xb9c)!=0) {
  int i,count,kind,id,h;
  count=0;
  for(i=1;i<=func_ov005_021ab0fc(MAN);i++) {
   kind=func_ov005_021ab3a0(MAN,i);func_ov005_021ab3b4(MAN,i);id=(u16)func_ov005_021ab3b4(ROOT,i);
   if(kind!=0 && id==*(int *)(data_021040ac+0xb8c)) {count+=func_ov010_021b691c((int)MAN,i);break;}
  }
  if(i<=func_ov005_021ab0fc(MAN)) {
   h=func_ov005_021ab318(MAN,i);
   while(h!=0) {func_ov005_021ab32c(MAN,h,2);count+=func_ov010_021b691c((int)MAN,h);h=func_ov005_021ab318(MAN,h);}
  }
  *(int *)(data_021040ac+0xb9c)=0;
 }
 *(int *)d=0;return 1;
 }
}
