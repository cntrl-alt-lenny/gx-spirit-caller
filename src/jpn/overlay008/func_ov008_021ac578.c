#include <nitro/mi.h>

typedef struct {
    unsigned int tag;
    unsigned short param;
} Packed;
extern int func_02005d90(int a, int b);
void func_ov008_021ac578(int x, int y, int value) {
    Packed p;
    int digit;


    do {
        p.tag = (((unsigned int)x << 23) >> 7) | (y & 0xff);
        p.param = value % 10 + 0x260;
        MIi_CpuCopy16(&p, func_02005d90(2, 0), 8);
        if (value % 10 == 4) x--;
        value = value / 10;
        x -= 6;
        if (value % 10 == 4) x--;
        else if (value % 10 == 1) x++;
    } while (value > 0);
}









