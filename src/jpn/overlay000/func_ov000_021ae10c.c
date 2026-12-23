typedef struct {
    char _pad_0x00[0x20];
    unsigned int _pad_lo22 : 22;
    unsigned int bit_22 : 1;
    unsigned int _pad_hi : 9;
} state_t;
typedef union {
    unsigned int value;
    struct {
        unsigned int low : 9;
        unsigned int bit9 : 1;
        unsigned int bit10 : 1;
        unsigned int bit11 : 1;
        unsigned int high : 20;
    } bits;
} Flags;
typedef struct {
    char pad0[0x1ac];
    state_t sub;
    char pad1[0xa0];
    Flags flags;
} State;
extern unsigned short data_02104acc[];
extern State data_ov000_021c74e4;
extern unsigned int func_02001e64(state_t *p);
extern int func_02001e3c(void *p);
extern unsigned int func_02006148(void);
extern int func_020371b8(int a0, int r1, int r2, int r3);
void func_ov000_021ae10c(void) {
    State *s = &data_ov000_021c74e4;
    if (!(data_02104acc[0x2a] & 1) && !func_02006148())
        return;
    if (s->flags.bits.bit11 && !s->flags.bits.bit9) {
        if (func_02001e64(&s->sub) || func_02001e3c(&s->sub)) {
            if (!s->flags.bits.bit10)
                func_020371b8(0x9b, -1, 0, 1);
        }
    }
    s->flags.value |= 0x200;
    if (func_02001e3c(&s->sub))
        s->flags.value &= ~0x800;
}
