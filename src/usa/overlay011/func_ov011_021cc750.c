extern int func_ov011_021cc718(void);
extern unsigned int func_020190f0(void);
extern int func_ov011_021cefe0(void);
extern unsigned func_ov011_021cdab8(void);
extern void func_ov011_021cc5a0(int a, int b);
typedef struct {
    char pad0[0x218];
    int factor;
    char pad1[0x48];
    int mode;
    unsigned int unused : 5;
    unsigned int first : 4;
    unsigned int second : 4;
} State;
extern State data_ov011_021d3f5c;
void func_ov011_021cc750(void) {
    State *s = &data_ov011_021d3f5c;
    int bonus = func_ov011_021cc718();
    int start = func_020190f0();
    int end = start + bonus;
    if (end > 255) end = 255;
    if (func_ov011_021cefe0() == 0) {
        func_ov011_021cc5a0(start + (s->factor * (end - start)) / 4096, end);
        return;
    }
    switch (s->mode) {
    case 0:
        if (s->first == s->second) end = start;
        break;
    case 1:
        if (func_ov011_021cdab8() == 0) end = start;
        break;
    }
    func_ov011_021cc5a0(start, end);
}


