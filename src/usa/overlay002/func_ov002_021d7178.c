extern int func_ov002_021b98d4(int player, int id);
extern int func_0202e274(int unused0);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_02244efc(int a, unsigned int b);
typedef struct { unsigned short id:13; unsigned short rest:3; unsigned short other; } Card;
extern Card data_ov002_022d0170[];

int func_ov002_021d7178(int player, int id, int flag) {
    int type;
    if (func_ov002_021b98d4(player, id) >= 0) {
        type = func_0202e274(data_ov002_022d0170[id].id) ? 12 : 13;
        func_ov002_021d46ac(0x3f,
            ((id & 0x3ff) << 6) | ((player & 1) | 0x1c),
            (player & 1) | ((type & 0x1f) << 1) | ((flag == 0) << 6), 0);
        func_ov002_02244efc(0x24, 0);
        return 1;
    }
    return 0;
}


