typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02001e74(Dims02001e94 *p, unsigned short *dst, int val, int shift);
extern void func_0200506c(int a0, char *a1, int a2, int a3, int a4, int a5);
extern char *func_0202c418(int idx);
extern int func_0208ddac(void);
extern int func_0208e038(void);
extern void func_02094410(int, void *, int);
extern int *data_ov008_021b25ec;
void func_ov008_021b19b4(int arg) {
    signed char *text;
    int base;
    base = func_0208ddac() + 0x24e0;
    func_02094410(0, (void *)base, 0x2d20);
    if (arg != 0 && *(text = (signed char *)data_ov008_021b25ec[20]) != 0) {
        data_ov008_021b25ec[13] = 4;
        func_02001cec((state_t *)((char *)data_ov008_021b25ec + 0x28), 0x13, 0x13);
        func_0200506c((int)data_ov008_021b25ec + 0x28, text, base, 6, 4, 12);
        data_ov008_021b25ec[26] = 1;
    } else {
        func_02001cec((state_t *)((char *)data_ov008_021b25ec + 0x28), 0x13, 0x13);
        data_ov008_021b25ec[13] = 4;
        data_ov008_021b25ec[18] |= 0x800000;
        data_ov008_021b25ec[20] = (int)func_0202c418(data_ov008_021b25ec[4]);
        data_ov008_021b25ec[26] = 1;
        data_ov008_021b25ec[23] = arg;
    }
    func_02001e74((Dims02001e94 *)((char *)data_ov008_021b25ec + 0x28), (unsigned short *)(func_0208e038() + 0xd8), 0x127, 1);
}
