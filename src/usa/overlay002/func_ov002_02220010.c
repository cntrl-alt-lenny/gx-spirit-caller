typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u16 id; u16 side:1; u16 idx:5; u16 pad:10; } S;
typedef struct { char pad[0x5a8]; int state; } State;
extern State data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a,int b);
extern void func_ov002_021af8f0(int a,int b,int c,int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bc538(int a);
extern int func_ov002_021bcca0(int a,int b);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_022535a4(int a,int b,int c);
extern void func_ov002_0226af00(int arg0, unsigned short arg1, int arg2);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02220010(S *p) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021ca1d8(p->side)==0) return 0;
        if (func_ov002_022535a4(p->side,p->id,0)==0) return 0;
        if (p->id==0x1481) {
            if (func_ov002_021bcca0(p->side,(u16)((u8)p->side | ((u8)p->idx<<8)))==0) return 0;
            func_ov002_0226af00(p->side,(u16)((u8)p->side | ((u8)p->idx<<8)),1);
        }
        return 0x7f;
    case 0x7f:
        if (func_ov002_021bc538(p->side)==0) return 0;
        func_ov002_021ae320(p->side,0x1a);
        return 0x7e;
    case 0x7e:
        func_ov002_021af8f0(p->side,6,p->id,0);
        return 0x7d;
    case 0x7d:
        {
            int *q=func_ov002_021afa94();
            func_ov002_0227acc8(p->side,q,1,p->id<<16);
            return 0;
        }
    }
    return 0;
}

