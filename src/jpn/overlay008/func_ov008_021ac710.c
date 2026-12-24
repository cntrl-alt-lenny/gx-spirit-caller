#include <nitro/mi.h>
#include <nnsys/g2d.h>

typedef struct { unsigned int tag; unsigned short param; } Packed;
typedef struct { char pad[0x1a]; unsigned short mode, value; unsigned int a, b; char tail[0xc]; } Entry;
typedef struct { unsigned int unused; unsigned int index:3; unsigned int rest:29; } State;
extern State data_02104e6c;
extern char data_ov008_021b2b60[];
typedef struct { int pad; unsigned short index:8; unsigned short rest:8; } Selection;
extern Selection gOv008_PackList;
extern char gOv008_Shop[];
extern int func_02005d90(int, int);
extern void Ov008_DrawNewSign(int x,int y,int mode);
extern void Ov008_DrawOrderedCount(int x,int y,int value);
extern void Ov008_DrawStock(int x,int y,int value,int variant);
extern unsigned int Ov008_CountBits(unsigned int x);
/* This caller supplies an additional scale argument beyond the C definition. */
void Ov008_DrawPacks(void) {
    int x, i, step, n;
    Packed p;
    n = *(unsigned short *)(data_ov008_021b2b60 + 0x5a);
    if ((unsigned int)n > 6) n = 6;
    x = 240 / (n * 2);
    i=0;
    if (n > 0) {
    step = x * 2;
    do {
        int tile = (int)gOv008_PackList.index % 8 + i;
        int variant, count;
        if (tile > 7) tile -= 8;
        p.param = (tile * 16 + 0x293) | 0x400;
        p.tag = (((unsigned int)(x-8) << 23) >> 7) | 0xc000a024;
        MIi_CpuCopy16((int)&p, func_02005d90(2,0),8);
        if (((Entry *)gOv008_Shop)[gOv008_PackList.index+i].value == 0) {
            p.tag = (((unsigned int)(x-8) << 23) >> 7) | 0xc000a824;
            p.param = 0x693;
            MIi_CpuCopy16((int)&p,func_02005d90(2,0),8);
        }
        Ov008_DrawNewSign(x-8,21,((Entry *)gOv008_Shop)[gOv008_PackList.index+i].mode);
        {
            unsigned int value = ((Entry *)gOv008_Shop)[gOv008_PackList.index+i].value;
            if (value > 15) variant = 0;
            else if (value != 0) variant = 1;
            else variant = 2;
            Ov008_DrawStock(x-7,104,value,variant);
        }
        count = Ov008_CountBits(((Entry *)gOv008_Shop)[gOv008_PackList.index+i].a);
        count += Ov008_CountBits(((Entry *)gOv008_Shop)[gOv008_PackList.index+i].b);
        if (count > 0) Ov008_DrawOrderedCount(x+14,90,count);
        x += step;
        i++;
    } while(i<n);
    }
    {
        int idx = data_02104e6c.index;
        void **items;
        if (idx != 0) idx--;


        for (i=0;i<2;i++) NNS_G2dTickCellAnimation(((void **)gOv008_Shop)[idx*2+i+0x171], 0x1000);
    }
}



