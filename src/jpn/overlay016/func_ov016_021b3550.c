#include <nitro/mi.h>
#include <nitro/g2.h>

typedef struct { unsigned int a,b; unsigned char pad[0x14]; struct {unsigned int low8:8; unsigned int:24;}; unsigned char pad20[4]; struct {unsigned int:17; unsigned int mid4:4; unsigned int:11;}; } state_t;
typedef struct {
    void *task;
    int unk4, unk8;
    unsigned int addr;
    unsigned short size, unk12;
    unsigned short mode:4, flag:1, rest:11;
    unsigned short unk16;
    unsigned int :14;
    unsigned int bank:3;
    unsigned int :15;
    unsigned int a:8, b:8;
    int tail[2];
} Obj;
typedef struct { int a,b,c,d; } Params;
extern state_t data_02102bb0;
extern int data_020b4634[];
extern char data_ov016_021b8f04[],data_ov016_021b8f24[];
extern Params data_ov016_021b8c7c;
extern void func_02001cec(state_t *,int,int);
extern void func_02001ba8(unsigned short *,unsigned short,unsigned short);
extern void func_0200506c(int,char *,int,int,int,int);
extern int func_02005488(char *,int);
extern void *func_02006bf0(char *,int,int);
extern void Task_Invoke(void *);
extern int func_0201d428(Obj *);
extern int func_0201e564(Obj *);
extern char *func_0202c06c(int id);
extern void func_ov016_021b38e4(void *);
extern void func_ov016_021b388c(void *,void *);
extern void func_ov016_021b286c(int,char *,char *,int);
int func_ov016_021b3550(void *arg) {
    char buffer[0x800];
    Obj obj;
    unsigned short palette[16];
    Params params;
    int base;
    char *text;
    unsigned short *tiles;
    int tile;
    int y,x;
    unsigned int enabled;
    MIi_CpuClearFast(0,(void *)(G2_GetBG0CharPtr()+0x40),0x580);
    func_02001cec(&data_02102bb0,0x16,2);
    text=func_0202c06c(0x6b8);
    base=G2_GetBG0CharPtr();
    func_0200506c((int)&data_02102bb0,text,base+0x40,(0xb0-func_02005488(func_0202c06c(0x6b8),12))/2+1,2,12);
    *(volatile unsigned short *)0x0400000c=(*(volatile unsigned short *)0x0400000c & 0x43)|0x4304;
    func_0201d428(&obj);
    obj.task=func_02006bf0(data_ov016_021b8f04,4,0);
    obj.mode=2;
    obj.addr=0x1ec0;
    obj.size=0x60;
    func_0201e564(&obj);
    Task_Invoke(obj.task);
    tiles=(unsigned short *)((char *)G2_GetBG1ScrPtr()+0x182);
    tile=0x106;
    MIi_CpuCopyFast(data_020b4634,(int *)0x5000000,0x20);
    for (y = 0; y < 14; y++) {
        for (x = 0; x < 30; x++) {
            tiles[x] = tile;
            tile = (unsigned short)(tile + 1);
        }
        tiles += 32;
    }
    ((int *)arg)[4]=-1;
    func_ov016_021b38e4(arg);
    *(volatile unsigned short *)0x0400100c=(*(volatile unsigned short *)0x0400100c & 0x43)|0x584;
    func_0201d428(&obj);
    obj.task=func_02006bf0(data_ov016_021b8f24,4,0);
    obj.mode=7;
    obj.addr=0x5700;
    obj.flag=1;
    obj.size=0x200;
    obj.bank=2;
    func_0201e564(&obj);
    Task_Invoke(obj.task);
    params=data_ov016_021b8c7c;
    func_ov016_021b388c(arg,&params);
    func_ov016_021b286c(0x288,buffer,func_0202c06c(0x6b0),0x800);
    func_ov016_021b286c(0x298,buffer,func_0202c06c(0x6af),0x800);
    func_ov016_021b286c(0x27c,buffer,func_0202c06c(0x6b8),0x600);
    func_02001ba8(palette,0x44e1,0x76f4);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000620,0x20);
    func_02001ba8(palette,0x44e1,0x7f2a);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000640,0x20);
    func_02001ba8(palette,0x44e1,0x7a8e);
    MIi_CpuCopyFast((int *)palette,(int *)0x05000660,0x20);
    enabled=(*(volatile unsigned int *)0x04000000 & 0x1f00)>>8;
    *(volatile unsigned int *)0x04000000=(*(volatile unsigned int *)0x04000000 & ~0x1f00)|((enabled|7)<<8);
    enabled=(*(volatile unsigned int *)0x04001000 & 0x1f00)>>8;
    *(volatile unsigned int *)0x04001000=(*(volatile unsigned int *)0x04001000 & ~0x1f00)|((enabled|0x14)<<8);
    return 1;
}
