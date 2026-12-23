extern int func_ov002_021b3dec(int, int, int);
extern int func_ov002_021b3ef8(int, int, int, int);
extern int func_ov002_021b3fb8(int, int, int);
extern int func_ov002_021bad9c(int, int, int);
extern int func_ov002_021baf88(int);
extern int func_ov002_021c9d34(int);

int func_ov002_021c9bb4(int arg0) {
    if ((func_ov002_021baf88(0x135D) != 0) &&
        (func_ov002_021c9d34(arg0) == 0)) {
        return 0;
    }
    if (func_ov002_021b3fb8(arg0, 0xB, 0x15AD) != 0) {
        return 0;
    }
    if (func_ov002_021b3ef8(arg0, 0xB, 0x1679, 1) != 0) {
        return 0;
    }
    if (func_ov002_021b3dec(arg0, 0xB, 0x1578) != 0) {
        return 0;
    }
    if (func_ov002_021b3dec(arg0, 0xB, 0x1A92) != 0) {
        return 0;
    }
    if (func_ov002_021b3dec(arg0, 0xB, 0x1A1B) != 0) {
        return 0;
    }
    if (func_ov002_021b3dec(arg0, 0xB, 0x1436) != 0) {
        return 0;
    }
    if (func_ov002_021bad9c(arg0, 0x1972, -1) == 0) {
        return 1;
    }
    return 0;
}
