struct Control {
    char pad[0xd00];
    int mode;
    char pad1[8];
    int enabled;
    char pad2[8];
    int step;
    int other;
    int timer;
};
struct State {
    int unused;
    int side;
    char pad[0x21c];
    int mode;
    int value;
};
struct Entry { int value; char pad[0x864]; };
typedef int (*Fn)(void);
extern struct Control data_ov002_022d008c;
extern struct State data_ov002_022cd65c;
extern struct Entry data_ov002_022cf0b8[];
extern Fn data_ov002_022ca888[];
extern int func_ov002_021b150c(void);
extern int func_ov002_021d4e28(void);

int func_ov002_021b0950(void) {
    if (data_ov002_022ca888[data_ov002_022d008c.step] != 0) {
        if (data_ov002_022d008c.enabled != 0) {
            if (func_ov002_021b150c() == 0) return 1;
        }
        if (func_ov002_021d4e28() == 0) {
            if (data_ov002_022ca888[data_ov002_022d008c.step]() != 0) {
                data_ov002_022d008c.step++;
                data_ov002_022d008c.timer = 0;
            }
        }
        return 0;
    }
    data_ov002_022cd65c.mode = data_ov002_022d008c.mode;
    if (data_ov002_022d008c.mode == 2) {
        data_ov002_022cd65c.value = data_ov002_022cf0b8[(data_ov002_022cd65c.side ^ 1) & 1].value;
    } else {
        data_ov002_022cd65c.value = data_ov002_022cf0b8[data_ov002_022cd65c.side & 1].value;
    }
    return 1;
}



