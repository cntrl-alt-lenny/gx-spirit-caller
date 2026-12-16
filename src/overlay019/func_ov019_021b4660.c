typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char _pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { int unused; unsigned int mode:3; unsigned int:29; } System;
extern System data_02104f4c;
extern char data_020b4728[],data_02102c90[];
extern void func_02001bc8(unsigned short *out,unsigned short c1,unsigned short c2);
extern void func_02001d0c(state_t *p,int a,int b);
extern void func_02005088(int a,int b,int c,int d,int e,int f);
extern int func_020054a4(int text,int size);
extern void func_02005800(int value);
extern int func_0202c0c0(int id);
extern int func_0208df0c(void);
extern int func_0208df60(void);
extern unsigned short *func_0208e1cc(void);
extern unsigned short *func_0208e220(void);
extern void func_02094504(int value,int dest,int size);
extern void func_02094550(int *src,int *dst,unsigned int count);
extern void func_ov019_021b4560(void);
extern void func_ov019_021b45fc(unsigned short *dst,unsigned short tile,int width,int height,int palette);
extern void func_ov019_021b4c74(int *p);
extern void func_ov019_021b4fdc(char *self);
int func_ov019_021b4660(char *self) {
    unsigned short tmp[16];
    unsigned short *map;

    func_02094550((int *)data_020b4728,(int *)0x05000000,32);
    func_02001bc8(tmp,0x3ff,0);
    func_02094550((int *)tmp,(int *)0x05000020,32);
    func_02001bc8(tmp,0,0x7fff);
    func_02094550((int *)tmp,(int *)0x05000040,32);
    map=func_0208e220();
    func_02001d0c((state_t *)data_02102c90,22,2);
    func_02094504(0,func_0208df60()+0x1340,0x580);
    func_02005088((int)data_02102c90,func_0202c0c0(0x6cf),func_0208df60()+0x1340,
                  0xa8-func_020054a4(func_0202c0c0(0x6cf),12),1,12);
    func_ov019_021b45fc(map+10,0x9a,22,2,2);
    if (*(int *)(self+0xc0)>0) {
        unsigned short *map2=func_0208e1cc();
        func_02001d0c((state_t *)data_02102c90,6,2);
        func_02094504(0,func_0208df0c()+0x40,0x180);
        func_02005088((unsigned int)data_02102c90,func_0202c0c0(0x6cc),func_0208df0c()+0x40,2,3,10);
        func_ov019_021b45fc(map2+0x6f,2,6,2,1);
        { unsigned short *part=func_0208e1cc()+0x10f;
        func_02001d0c((state_t *)data_02102c90,6,2);
        func_02094504(0,func_0208df0c()+0x1c0,0x180);
        func_02005088((int)&((state_t *)data_02102c90)->a,func_0202c0c0(0x6cd),func_0208df0c()+0x1c0,2,3,10);
        func_ov019_021b45fc(part,14,6,2,1);
        }
        { unsigned short *map; int x=2;
        map=func_0208e1cc();
        func_02001d0c((state_t *)data_02102c90,6,3);
        func_02094504(0,func_0208df0c()+0x340,0x240);
        if(data_02104f4c.mode==0) x+=8;
        func_02005088((long long)data_02102c90,func_0202c0c0(0x6d0),func_0208df0c()+0x340,x,10,10);
        func_ov019_021b45fc(map+0x1ae,26,6,3,1);
        map=func_0208e1cc()+0x2d;
        func_ov019_021b45fc(map+0x80,44,20,2,0);
        map=func_0208e1cc()+0x4d;
        func_ov019_021b45fc(map+0x100,84,20,2,0);
        map=func_0208e1cc()+0x35;
        func_ov019_021b45fc(map+0x180,124,10,3,0);
        }
        func_ov019_021b4c74((int *)self);
        func_ov019_021b4fdc(self);
        { unsigned int planes=(*(volatile unsigned int *)0x04000000 & 0x1f00)>>8; *(volatile unsigned int *)0x04000000=(*(volatile unsigned int *)0x04000000 & ~0x1f00) | ((planes | 0x13)<<8); }
        func_02005800((int)func_ov019_021b4560);
    }
    return 1;
}
