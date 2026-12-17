typedef struct {
    char pad0[0x48];
    int mode;
    char pad1[0x28];
    int a74;
    int a78;
    int a7c;
    char pad2[8];
    int selected;
} State;
extern State data_ov004_0220b500;
typedef struct { char pad[0x60]; unsigned short value; } Save;
extern Save data_02104dac;
typedef struct { char pad[0xd54]; int count; } Counter;
extern Counter data_021040ac;
/* Thunk to func_ov004_021d38c4, which takes the row and fills the output row. */
extern void func_ov004_021dabc0(int index, unsigned int *out);
/* Its definition leaves the card id in r0 for func_0202b0b4(id). */
extern unsigned char func_0202b9ec(int id);
extern int func_02037208(int a0, int r1, int r2, int r3);
void func_ov004_021dabcc(int index) {
    State *s = &data_ov004_0220b500;
    unsigned int out[8];
    func_ov004_021dabc0(index, out);
    if (out[0] >= 0xfa0) {
        if ((int)func_0202b9ec(out[0]) < 3) {
            data_02104dac.value = out[0];
            data_021040ac.count = 3 - func_0202b9ec(out[0]);
            s->mode = 4;
        } else {
            func_02037208(0x43, -1, 0, 1);
            return;
        }
    } else {
        s->selected = index;
        s->a74 = 0;
        s->a7c = 0;
        s->a78 = 0;
    }
    func_02037208(0x3a, -1, 0, 1);
}
