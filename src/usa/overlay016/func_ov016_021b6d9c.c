extern int func_020371b8(int a0, int r1, int r2, int r3);
extern char *func_0202c06c(int id);
extern void func_ov016_021b53f0(void *a, int b, char *c);
extern struct StateA { char pad[152]; unsigned short flags; } data_ov016_021ba9e4;
extern char data_ov016_021baad8[];
extern struct StateB { char pad[476]; int position, x, unused, y, unused2, active; } data_ov016_021bb164;
extern struct StateC { char pad[216]; unsigned short active; } data_ov016_021bb264;
int func_ov016_021b6d9c(int *p, int state) {
    unsigned int field;
    switch (state) {
    case 0:
        field = (*(volatile unsigned int *)0x04001000 & 0x1f00) >> 8;
        *(volatile unsigned int *)0x04001000 = (*(volatile unsigned int *)0x04001000 & ~0x1f00) | ((field & ~0x10) << 8);
        func_020371b8(0x42, -1, 0, 1);
        p[0] = 2;
        data_ov016_021bb164.active = 1;
        break;
    case 1:
        data_ov016_021ba9e4.flags |= 2;
        func_ov016_021b53f0(data_ov016_021baad8, 0x12, func_0202c06c(0x6b4));
        func_020371b8(0x43, -1, 0, 1);
        break;
    case 2:
        data_ov016_021bb164.position = p[3] + p[4];
        data_ov016_021bb264.active = 1;
        data_ov016_021bb164.x = -128;
        data_ov016_021bb164.y = -184;
        break;
    }
    return 0;
}



