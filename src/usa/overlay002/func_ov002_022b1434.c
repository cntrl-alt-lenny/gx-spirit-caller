#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { void *task; char pad4[8]; int dest; u16 size; short unk12; u16 flags:4; u16 rest:12; char tail[18]; } Obj;
typedef struct { char pad[0x5c]; int value; } State;
typedef struct { u8 a,b,c; } Coord;
typedef struct { u32 pad; u32 mode:3; u32 rest:29; char pad8[0xa5c]; u32 options; } Flags;
extern int func_0201d428(Obj *);
extern void *func_02006bf0(void *, int, int);
extern int func_0201e564(Obj *);
extern void Task_Invoke(void *);
extern void func_02001ba8(unsigned short *, unsigned short, unsigned short);
extern void func_02001d48(int);
extern void func_02001cec(void *, int, int);
extern void func_0200506c(void *, char *, void *, int, int, int);
extern void func_02001a14(int);
extern char *func_0202c06c(int id);
extern int func_ov002_022b1358(char *, char *, int);
extern int func_02005488(char *, int);
extern int func_02034734(void);
extern char data_ov002_022cc7b4[], data_ov002_022cc7d0[];
extern int data_020b4634[];
extern Coord data_ov002_022ca418[];
extern char data_02102bb0[];
extern Flags data_02104e6c;
extern int data_02103fcc[];
void func_ov002_022b1434(State *p) {
    Obj obj;
    u16 palette[16];
    char *base;
    char *dst;
    int i;
    int flag;
    func_0201d428(&obj);
    obj.task = func_02006bf0(data_ov002_022cc7b4,4,0);
    obj.flags = 9;
    obj.dest = 0xf980;
    obj.size = 0x140;
    func_0201e564(&obj);
    Task_Invoke(obj.task);
    func_0201d428(&obj);
    obj.task = func_02006bf0(data_ov002_022cc7d0,4,0);
    obj.flags = 9;
    obj.dest = 0x10300;
    obj.size = 0x160;
    func_0201e564(&obj);
    Task_Invoke(obj.task);
    MIi_CpuCopyFast(data_020b4634,(int *)0x050006e0,0x20);
    func_02001ba8(palette,0x3ff,0);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000700,0x20);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000420,0x20);
    func_02001ba8(palette,0x27e0,0);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000720,0x20);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000440,0x20);
    func_02001ba8(palette,0,0x3ff);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000460,0x20);
    func_02001ba8(palette,0,0x27e0);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000480,0x20);
    base = (char *)0x06600000;
    dst = base + 0x10900;
    MIi_CpuClearFast(0,dst,0x500);
    func_02001d48(0);
    {
        Coord pos;
        Coord origin;
        i = 0;
        origin = data_ov002_022ca418[1];
        for (; i<10; i++) {
            pos = origin;
            pos.b += i;
            func_02001cec(data_02102bb0,2,2);
            func_0200506c(data_02102bb0,(char *)&pos,dst+i*0x80,1,2,12);
        }
    }
    func_02001a14(0x26);
    func_02001d48(data_02104e6c.mode);
    func_ov002_022b1358(func_0202c06c(0x835),(char *)0x10500,12);
    p->value = func_02005488(func_0202c06c(0x835),12);
    if (func_02034734()==2 && data_02103fcc[0x2eb]<0) flag=1;
    else flag=0;
    func_ov002_022b1358(func_0202c06c(flag+0x6c6),(char *)0x10e00,10);
    if ((data_02104e6c.options&0x1f00000)>>20)
        func_ov002_022b1358(func_0202c06c(0x8b6),(char *)0x11600,10);
    func_ov002_022b1358(func_0202c06c(0x836),(char *)0x11200,12);
}
