typedef struct { int active; int id; } Pair;
extern Pair data_ov002_022d281c[];
extern int data_ov002_022d1a18[];
extern int data_ov002_022d0e4c[];
extern char data_ov002_022ccee4[];
extern char data_ov002_022ccef8[];
extern int func_020221e0(unsigned int idx, unsigned int v);
extern int func_02036540(unsigned int id, int arg);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern int func_02037d70(int modeArg, int arg1, int arg2);
extern int func_020a9698(char *dest, const char *format, ...);
extern int func_ov002_022bc1a4(int value);
extern int func_ov002_022bda78(Pair *array, int id, int flags, void *position, void *end);
extern char *func_ov002_022bde20(int arg0);
int func_ov002_022bc3ec(char *self) {
    switch (*(int *)(self + 0xc60)) {
    case 0:
        data_ov002_022d1a18[1] = 0;
        *(int *)(self + 0xc48) = 0;
        *(int *)(self + 0xc60) = 1;
        *(int *)(self + 0xc64) = 0;
        break;
    case 1: {
        int id;
        char *entry;
        int sound;
        if (*(int *)(self + 0xc64) == 1 && *(int *)(self + 0xc5c) == 0)
            func_020371b8(0x8f, -1, 0, 1);
        if (*(int *)(self + 0xc64) < 30) break;
        if (*(int *)(self + 0xc5c) == 0) id = 0;
        else {
            func_ov002_022bda78(data_ov002_022d281c, 0x3c, 0, 0, 0);
            id = *(int *)(self + 0xc5c);
            func_020a9698(self + 0x99c, data_ov002_022ccee4, id);
            func_020a9698(self + 0x9c4, data_ov002_022ccef8);
        }
        entry = func_ov002_022bde20(id);
        if (entry == 0) entry = func_ov002_022bde20(0);
        sound = *(short *)(entry + 2);
        *(int *)(self + 0xca4) = sound;
        func_020221e0(8, sound);
        sound = func_ov002_022bc1a4(*(int *)(self + 0xc4c));
        if (sound != 0) {
            func_02036540(sound, 15);
            if (*(int *)(self + 0xc50) == 0) {
                if (func_ov002_022bc1a4(*(int *)(self + 0xc5c)) != 0)
                    func_02037d70(data_ov002_022d0e4c[0x36], 0, 15);
            }
            *(int *)(self + 0xc50) = 0;
        } else func_02037d70(data_ov002_022d0e4c[0x36], 0, 15);
        if (*(int *)(self + 0xc5c) != 0) func_020371b8(0x8f, -1, 0, 1);
        *(int *)(self + 0xc60) = 2;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 2: {
        int delay = *(int *)(self + 0xc5c) == 0 ? 30 : 90;
        int sound;
        if (*(int *)(self + 0xc5c) != 0 && *(int *)(self + 0xc64) == 45)
            func_020371b8(0x90, -1, 0, 1);
        if (*(int *)(self + 0xc64) < delay) break;
        *(int *)(self + 0xc4c) = *(int *)(self + 0xc5c);
        sound = func_ov002_022bc1a4(*(int *)(self + 0xc4c));
        if (sound != 0) {
            func_020371b8(sound, -1, 30, 1);
            *(int *)(self + 0xc50) = 0xf0;
        } else func_02037d70(data_ov002_022d0e4c[0x36], 0x7f, 15);
        *(int *)(self + 0xc60) = 3;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 3:
        if (*(int *)(self + 0xc64) < 30) break;
        *(int *)(self + 0xc60) = 4;
        *(int *)(self + 0xc64) = 0;
        break;
    case 4:
        data_ov002_022d1a18[1] = 1;
        *(int *)(self + 0xc48) = 1;
        *(int *)(self + 0xcc8) = 12;
        *(int *)(self + 0xc54) = 0;
        return 0;
    }
    *(int *)(self + 0xc64) += 1;
    return 1;
}

