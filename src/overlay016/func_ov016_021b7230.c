typedef struct {
 void *ptr; int p4,p8; int dest; unsigned short p10,p12;
 unsigned short mode:4, flag:1, rest14:11;
 unsigned short rest16:14, flag2:1, rest17:1;
 unsigned int low:7, x:7, pal:3, rest18:15;
 int p1c,p20;
 unsigned short a:8,b:8;
 unsigned short c:8,d:8;
} Obj;
typedef struct { int a,b,c,d; } Quad;
typedef struct { int a, b, count, value; } Input;
/* 0x44-byte header followed by 0x54-byte rows. */
extern char data_ov016_021b9740[];
extern char data_ov016_021b93c8[],data_ov016_021b93ec[];
extern char data_ov016_021bab44[],data_ov016_021baca4[],data_ov016_021bac8c[];
extern Quad data_ov016_021b8e24;
extern int func_0201d47c(Obj *o);
extern void *func_02006c0c(void *a,int b,int c);
extern int func_0201e5b8(Obj *o);
extern void Task_Invoke(void *p);
extern void func_ov016_021b398c(void *a,void *b);
extern void func_ov016_021b7504(void *a0,void *a1,int a2,char *a3,char *a4);
extern void func_02001bc8(unsigned short *out,unsigned short c1,unsigned short c2);
extern void func_02094550(int *src,int *dst,unsigned int count);
void func_ov016_021b7230(Input *arg) {
 Obj o;
 Quad q;
 unsigned short colors[16];
 char *base=data_ov016_021b9740;
 /* j is the int column counter above, reused as the row-address cursor below:
  * a separate char * cursor swaps the i/j registers. */
 int i,j;
 func_0201d47c(&o);
 o.ptr=func_02006c0c(data_ov016_021b93c8,4,0);
 o.dest=0x5700; o.p10=0;
 o.mode=8; o.flag=1; o.pal=7; o.a=0; o.b=0; o.c=32; o.d=18; o.flag2=1; o.x=1;
 func_0201e5b8(&o); Task_Invoke(o.ptr);
 func_0201d47c(&o);
 o.ptr=func_02006c0c(data_ov016_021b93ec,4,0);
 o.mode=7; o.dest=0x5b80; o.p10=0; o.flag=1; o.pal=2; o.a=0; o.b=0; o.c=28; o.d=3; o.flag2=1;
 for(i=0,j=1;i<(arg->count>6?6:arg->count);j+=3,i++) {
  if(i>0) o.pal=7;
  o.x=j;
  func_0201e5b8(&o);
 }
 Task_Invoke(o.ptr);
 q=data_ov016_021b8e24;
 func_ov016_021b398c(data_ov016_021bab44,&q);
 if(arg->count>6) {
  char *canvas,*text;
  text=data_ov016_021bac8c;
  canvas=data_ov016_021baca4;
  for(i=0,j=(int)(base+0x44);i<(arg->count>6?6:arg->count)+1;j+=0x54,i++)
   func_ov016_021b7504(arg,(void *)j,i,canvas,text);
 } else {
  char *canvas,*text;
  text=data_ov016_021bac8c;
  canvas=data_ov016_021baca4;
  for(i=0,j=(int)(base+0x44);i<(arg->count>6?6:arg->count);j+=0x54,i++)
   func_ov016_021b7504(arg,(void *)j,i,canvas,text);
 }
 func_02001bc8(colors,0x2800,0x76f4);
 func_02094550((int *)colors,(int *)0x050006a0,32);
}
