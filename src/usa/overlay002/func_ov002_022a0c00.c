typedef struct { int pad0[12]; int row; char pad34[0x60]; int f94[16], fd4[16], f114[16]; } Self;
typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
 void *task; int f4; int f8; int fc;
 short f10; unsigned short f12;
 unsigned short f14;
 unsigned short f16;
 unsigned int f18;
 char tail[0xc];
} Desc;
extern char data_ov002_022cbc90[];
extern char data_ov002_022cbcac[];
extern void *func_02006bf0(void *, int, int);
extern int func_0201d428(Obj *o);
extern int func_0201e564(Desc *);
extern void Task_Invoke(void *p);
extern int func_0208deac(void);
extern void func_0209445c(int *src, int *dst, unsigned int count);
void func_ov002_022a0c00(Self *self, int count) {
 int i;
 int base;
 int screen;
 int dest;
 unsigned int d[10];
 func_0201d428((Obj *)&d);
 (*(void **)d)=func_02006bf0(data_ov002_022cbc90,4,0);
 d[2]=(int)self+0x94;
 screen=0xc440;
 d[3]=screen;
 (*(unsigned short *)((char *)d+0x14))=((*(unsigned short *)((char *)d+0x14)) & ~0xf)|8;
 d[6]=(d[6] & ~0x1c000)|0x1c000;
 (*(short *)((char *)d+0x10))=0x600;
 (*(unsigned short *)((char *)d+0x14))=(*(unsigned short *)((char *)d+0x14))|0x10;
 func_0201e564((Desc *)d);
 Task_Invoke((*(void **)d));
 func_0201d428((Obj *)&d);
 (*(void **)d)=func_02006bf0(data_ov002_022cbcac,4,0);
 (*(unsigned short *)((char *)d+0x14))=((*(unsigned short *)((char *)d+0x14)) & ~0xf)|9;
 screen+=0x540;
 d[3]=screen;
 (*(short *)((char *)d+0x10))=-1;
 func_0201e564((Desc *)d);
 Task_Invoke((*(void **)d));
 base=self->row+2;
 func_0209445c((int *)(self->f94),(int *)(func_0208deac()+(base<<6)),0x40);
 for(i=0;i<count;i++) {
  dest=func_0208deac()+((base+1+i)<<6);
  func_0209445c(self->fd4,(int *)dest,0x40);
 }
 dest=func_0208deac()+((base+1+i)<<6);
 func_0209445c(self->f114,(int *)dest,0x40);
}















