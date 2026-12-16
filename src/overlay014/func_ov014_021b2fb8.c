typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { void *task; int f4; int f8; int fc; short f10; short f12; unsigned short mode:4; unsigned short flag:1; unsigned short rest:11; char pad16[6]; unsigned int a:8; unsigned int b:8; char end[8]; } Obj;
typedef struct { unsigned int a,b; unsigned char pad8[20]; struct { unsigned int low8:8; unsigned int :24; }; unsigned char pad20[4]; struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; }; } state_t;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
extern int func_0201d47c(Obj *o);
extern void *func_02006c0c(void *,int,int);
extern int func_0201e5b8(Obj *);
extern void Task_Invoke(void *);
extern int func_0208e0a0(void);
extern int func_0208de4c(void);
extern void func_02094504(int,int,int);
extern void func_02001d0c(state_t *p,int a,int b);
extern int func_0202c0c0(int);
extern void func_02004f58(int a,int b,int c,int d,int e,int f);
extern int func_020054a4(char *,int);
extern void func_02094550(int *src,int *dst,unsigned int count);
extern void func_0201e7e0(void);
extern void func_0201ef90(int *a0,int *a1,int *a2,int a3,int s0,int s1,Req *r,int s3,int s4,Out *out);
extern void func_ov014_021b3938(void *,int);
extern char data_ov014_021b4d90[],data_ov014_021b4da4[],data_ov014_021b4dc0[],data_ov014_021b4de0[],data_ov014_021b4dfc[],data_ov014_021b4e18[];
extern state_t data_02102c90[];
extern int data_020b4728[];
extern Req data_ov014_021b4c08;
int func_ov014_021b2fb8(char *self) {
    Obj obj;
    Req req;

    int base; int text;
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov014_021b4d90,4,0);
    obj.mode=8; obj.fc=0; obj.flag=0; obj.f10=0x20; obj.f8=0;
    func_0201e5b8(&obj); Task_Invoke(obj.task);
    { int p, n, i, j;
    p=func_0208e0a0()+0x42; n=20;
    for(i=0;i<5;i++){ for(j=0;j<20;j++){ ((u16 *)p)[j]=n; n=(u16)(n+1); } p+=64; } }
    base=func_0208de4c();
    func_02094504(0,base+0x280,0xc80);
    func_02001d0c(data_02102c90,20,5);
    text=func_0202c0c0(0x6a5);
    func_02004f58((unsigned int)data_02102c90,text,base+0x280,4,4,12);
    if(*(signed char *)(self+12)!=0){
        int x=func_020054a4(self+12,12);
        func_02004f58((int)data_02102c90,(int)(self+12),base+0x280,(160-x)/2,20,12);
    }
    { u16 n; int i,j; int p;
    p=func_0208e0a0()+0x1c2; n=120;
    for(i=0;i<5;i++){ for(j=0;j<20;j++){ ((u16 *)p)[j]=n++; } p+=64; } }
    func_ov014_021b3938(self,0);
    { u16 n; int i,j; int p;
    p=func_0208e0a0()+0x342; n=220;
    for(i=0;i<5;i++){ for(j=0;j<20;j++){ ((u16 *)p)[j]=n++; } p+=64; } }
    func_ov014_021b3938(self,1);
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov014_021b4da4,4,0);
    obj.mode=6; obj.fc=0x2800; obj.flag=0; obj.f10=0x40; obj.f8=-1;
    func_0201e5b8(&obj); Task_Invoke(obj.task);
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov014_021b4dc0,4,0);
    obj.mode=9; obj.flag=0; obj.fc=0x3000; obj.f10=0x20;
    func_0201e5b8(&obj); Task_Invoke(obj.task);
    func_02094550(data_020b4728,(int *)0x05000460,0x20);
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov014_021b4de0,4,0);
    obj.fc=0; obj.mode=9; obj.flag=0; obj.f10=0;
    func_0201e5b8(&obj); Task_Invoke(obj.task);
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov014_021b4dfc,4,0);
    obj.mode=9; obj.flag=0; obj.fc=0x1000; obj.f10=-1;
    func_0201e5b8(&obj); Task_Invoke(obj.task);
    func_0201d47c(&obj);
    obj.task=func_02006c0c(data_ov014_021b4e18,4,0);
    obj.mode=9; obj.flag=0; obj.fc=0x1800; obj.f10=-1;
    func_0201e5b8(&obj); Task_Invoke(obj.task);
    req=data_ov014_021b4c08;
    func_0201e7e0();
    func_0201ef90((int *)(self+0x38),(int *)(self+0x3c),(int *)(self+0x40),0x3c00,0,2,&req,1,0x200,(Out *)(self+0x44));
    { u32 planes=(*(volatile u32 *)0x04000000 & 0x1f00)>>8;
      *(volatile u32 *)0x04000000=(*(volatile u32 *)0x04000000 & ~0x1f00)|((planes|16)<<8);
      *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00)|0x1c00; }
    return 1;
}
