typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef struct { void *task; int a4,a8,dest; u16 size,pad12; unsigned short mode:4; unsigned short flag:1; unsigned short rest:11; unsigned short f16:14; unsigned short f30:1; unsigned short f31:1; unsigned int low:7; unsigned int pos:7; unsigned int bank:3; unsigned int high:15; int a1c,a20; unsigned short x:8; unsigned short y:8; unsigned short w:8; unsigned short h:8; } Obj;
typedef struct { unsigned int a,b; char pad[0x14]; unsigned int low8:8; unsigned int :24; unsigned int spare; unsigned int :17; unsigned int mid4:4; unsigned int :11; } state_t;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
typedef struct { char pad[0x1c]; void *value; int unused,arg; } Object;
extern void func_02001bc8(u16 *,u16,u16);
extern void func_02001d0c(state_t *,int,int);
extern void func_02004f58(int,int,int,int,int,int);
extern void func_02005088(int,int,int,int,int,int);
extern int func_020054a4(int,int);
extern void *func_02006c0c(void *,int,int);
extern void Task_Invoke(void *);
extern int func_0201d47c(Obj *);
extern int func_0201e5b8(Obj *);
extern void func_0201e7e0(void);
extern void func_0201ef90(int *,int *,int *,int,int,int,Req *,int,int,Out *);
extern int func_0202c0c0(int);
extern u64 func_02052ecc(Object *);
extern int func_0208df0c(void);
extern int func_0208df60(void);
extern int func_0208e1cc(void);
extern void func_02094504(int,int,int);
extern void func_02094550(int *,int *,u32);
extern u64 func_020b3808(u64,u64);
extern u64 func_020b3814(u64,u64);
extern state_t data_02102c90[];
struct Mode { u32 pad; u32 mode:3; u32 other:29; };
extern struct Mode data_02104f4c;
extern Object data_02105b70;
extern Req data_ov016_021b8e14;
extern char data_ov016_021b921c[],data_ov016_021b9238[],data_ov016_021b9258[],data_ov016_021b927c[],data_ov016_021b9298[],data_ov016_021babec[];
int func_ov016_021b3b14(char *p) {
 Obj o;
 u16 palette[16];
 Req req;
 u16 *dst;
 int str,base,width;
 u16 tile;
 int i,j;
 int row,col;
 u16 *second;
 u64 value;
 func_02094504(0,(int)data_ov016_021babec,0x40);
 *(int *)(p+0x1c)=3;
 *(volatile u16 *)0x0400000c=(*(volatile u16 *)0x0400000c & 0x43)|0x4384;
 func_0201d47c(&o);
 o.task=func_02006c0c(data_ov016_021b921c,4,0);
 o.mode=2; o.x=0; o.w=0x20; o.flag=1; o.bank=2; o.h=9; o.pos=4; o.y=0; o.dest=0x1ec0; o.size=0x200; o.f30=1;
 func_0201e5b8(&o); Task_Invoke(o.task);
 func_0201d47c(&o);
 o.task=func_02006c0c(data_ov016_021b9238,4,0);
 o.mode=2; o.dest=0x4580; o.flag=1; o.bank=2; o.x=0; o.w=0x20; o.size=0x400; o.y=0; o.h=8; o.f30=1; o.pos=13;
 func_0201e5b8(&o); Task_Invoke(o.task);
 func_02094504(0,func_0208df60()+0x40,0x580);
 func_02001d0c(data_02102c90,0x16,2);
 str=func_0202c0c0(0x6ba); base=func_0208df60();
 width=(0xb0-func_020054a4(func_0202c0c0(0x6ba),12))/2+1; func_02005088((unsigned long)data_02102c90,str,base+0x40,width,2,12);
 func_02094504(0,func_0208df0c()+0x6f40,0x780);
 func_02001d0c(data_02102c90,0x14,3);
 str=func_0202c0c0(0x6b6); base=func_0208df0c();
 func_02004f58((u32)data_02102c90,str,base+0x6f40,2,6,12);
 dst=(u16 *)(func_0208e1cc()+0x148); tile=0x37a;
 for(i=0;i<3;i++) { for(j=0;j<20;j++) { dst[j]=tile|0x4000; tile++; } dst+=32; }
 func_02094504(0,func_0208df0c()+0x76c0,0x6c0);
 func_02001d0c(data_02102c90,0x1b,2);
 if(data_02104f4c.mode<4) { str=func_0202c0c0(0x6b7); base=func_0208df0c(); func_02004f58((int)data_02102c90,str,base+0x76c0,2,4,12); }
 else { str=func_0202c0c0(0x6b7); base=func_0208df0c(); func_02004f58((int)data_02102c90,str,base+0x76c0,2,5,10); }
 second=(u16 *)(func_0208e1cc()+0x388); tile=0x3b6;
 for(row=0;row<2;row++) { for(col=0;col<27;col++) { second[col]=tile|0x5000; tile++; } second+=32; }
 func_02001bc8(palette,0x7fff,0x50e3); func_02094550((int *)palette,(int *)0x05000080,0x20);
 func_02001bc8(palette,0x7fff,0x1438); func_02094550((int *)palette,(int *)0x050000a0,0x20);
 *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & 0x43)|0x504;
 func_0201d47c(&o); o.task=func_02006c0c(data_ov016_021b9258,4,0); o.mode=7; o.dest=0x5700; o.size=0x20;
 func_0201e5b8(&o); Task_Invoke(o.task);
 req=data_ov016_021b8e14; func_0201e7e0();
 func_0201ef90((int *)(p+0x24),(int *)(p+0x28),(int *)(p+0x2c),0,0,1,&req,1,0x200,(Out *)(p+0x38));
 func_0201d47c(&o); o.task=func_02006c0c(data_ov016_021b927c,4,0); o.mode=4; o.dest=0x4000; o.size=0;
 func_0201e5b8(&o); Task_Invoke(o.task);
 func_0201d47c(&o); o.task=func_02006c0c(data_ov016_021b9298,4,0); o.dest=0x15400; o.mode=9; o.flag=0; o.size=0x80;
 func_0201e5b8(&o); Task_Invoke(o.task);
 value=func_02052ecc(&data_02105b70);
 if(value) {
 int lo,hi;
 for(lo=0;lo<8;lo++) { *(u32 *)(p+4)|=(u32)func_020b3814(value,10)<<(lo*4); value=func_020b3808(value,10); }
 for(hi=0;hi<4;hi++) { *(u32 *)(p+8)|=(u32)func_020b3814(value,10)<<(hi*4); value=func_020b3808(value,10); }
 *(u32 *)(p+8)|=0xffff0000;
 } else { *(u32 *)(p+4)=-1; *(u32 *)(p+8)=-1; }
 *(u32 *)(p+12)=-1; *(u32 *)(p+16)=-1;
 { u32 layers=(*(volatile u32 *)0x04000000 & 0x1f00)>>8; *(volatile u32 *)0x04000000=(*(volatile u32 *)0x04000000 & ~0x1f00)|((layers|2)<<8); }
 return 1;
}
