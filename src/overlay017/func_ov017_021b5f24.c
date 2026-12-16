typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
 void *resource;
 int f4;
 int dest;
 int size;
 short f10;
 short f12;
 unsigned short mode:4, flag:1, rest14:11;
 unsigned short rest16:14, flag14:1, flag15:1;
 unsigned int x:7, y:7, type:3, palette:3, rest18:12;
 unsigned int a:8, b:8, rest1c:16;
 int f20;
 unsigned short left:8, top:8;
 unsigned short width:8, height:8;
} Obj;
typedef struct { int unused[3]; int a; int b; } Menu;
extern int func_0201d47c(Obj *o);
extern void *func_02006c0c(char *name, int heap, int flags);
extern int func_0201e5b8(Obj *o);
extern int func_0208e120(void);
extern u16 *func_0208e1cc(void);
extern void Task_Invoke(void *p);
extern void func_ov017_021b61dc(Menu *p);
extern char data_ov017_021b820c[];
void func_ov017_021b5f24(Menu *p) {
 Obj o;
 func_0201d47c(&o);
 o.resource = func_02006c0c(data_ov017_021b820c,4,0);
 o.mode=2;
 o.size=0x40;
 o.flag15=1;
 o.flag=1;
 o.f10=0x400;
 o.flag14=1;
 o.type=7;
 o.x=0;
 o.y=15;
 o.left=20;
 o.top=0;
 o.width=32;
 o.height=9;
 func_0201e5b8(&o);
 o.dest=func_0208e120()+0x800;
 o.x=12;
 o.y=15;
 o.left=0;
 o.top=0;
 o.width=20;
 o.height=9;
 func_0201e5b8(&o);
 Task_Invoke(o.resource);
 u16 *dst;
 u16 tile;
 int row;
 int col;
 dst=func_0208e1cc()+0x240;
 tile=0xa8;
 for(row=0;row<5;row++) {
  for(col=0;col<10;col++) dst[col]=(tile+col)|0x3000;
  dst+=32;
  tile+=0x1c;
 }
 {
 int row;
 int col;
 dst=func_0208e1cc()+0x64e;
 tile=0x96;
 for(row=0;row<5;row++) {
  for(col=0;col<18;col++) dst[col]=(tile+col)|0x3000;
  dst+=32;
  tile+=0x1c;
 }
 }
 func_ov017_021b61dc(p);
}
