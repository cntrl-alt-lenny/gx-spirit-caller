typedef unsigned short u16;
typedef unsigned int u32;

struct Obj_02293c68 {
    char pad0[0x58];
    u32 seed;
};

extern struct Obj_02293c68 *data_ov004_02293c68;

short func_ov004_021fbeac(u16 mask) {
    short i;
    short last = 0;
    u16 count = 0;
    u16 n;

    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            last = i + 1;
            count++;
        }
    }
    if (count <= 1) {
        return last;
    }
    data_ov004_02293c68->seed = data_ov004_02293c68->seed * 0x10dcd + 0x3039;
    n = (count * (data_ov004_02293c68->seed & 0xff)) >> 8;
    for (i = 0; i < 16; i++) {
        if (mask & 1) {
            if (n == 0) {
                return i + 1;
            }
            n--;
        }
        mask >>= 1;
    }
    return 0;
}
