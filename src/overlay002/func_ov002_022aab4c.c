typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
 void *task; int f4; void *src; int dst;
 short size; unsigned short f12; unsigned short flags; unsigned short f16;
 unsigned int mode; char tail[0xc];
} Desc;
typedef struct { unsigned int pad; unsigned int x:3; unsigned int page:2; } State;
extern unsigned char data_021040ac[];
extern State data_02104f4c;
extern int data_ov002_022cc154[];
extern signed char data_ov002_022cc3d8[], data_ov002_022cc3f8[];
extern void *func_02006c0c(void *, int, int);
extern void Task_Invoke(void *);
extern int func_0201d47c(Obj *);
extern int func_0201e5b8(Desc *);
extern void *func_0208e200(void);
extern int OS_SPrintf(signed char *, const signed char *, ...);
void func_ov002_022aab4c(void *self, int value) {
 unsigned short buf[24][32];
 Desc d;
 signed char name[0x20];
 unsigned short *pixels;
 int page, dx, dy, row, col;
 pixels=func_0208e200();
 func_0201d47c((Obj *)&d);
 if (value==0) {
  value=*(unsigned int *)(data_021040ac+0xb84)%49;
  OS_SPrintf(name,data_ov002_022cc3d8,data_ov002_022cc154[value]);
 } else { OS_SPrintf(name,data_ov002_022cc3f8,value); }
 d.task=func_02006c0c(name,4,0);
 d.flags=(d.flags & ~15)|5;
 d.src=buf;
 d.dst=0x9fc0;
 d.flags|=0x10;
 d.mode &= ~0x1c000;
 d.size=0xe00;
 func_0201e5b8(&d);
 Task_Invoke(d.task);
 page=-(int)data_02104f4c.page;
 dx=(page%2)*3;
 dy=(page/2)*2;
 row=6;
 do {
  col=9;
  do {
   pixels[dx+col+((row+dy)<<5)]=buf[row][col];
  } while (++col<26);
 } while (++row<20);
}
