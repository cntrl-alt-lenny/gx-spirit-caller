/* func_ov004_021da91c: toggle the e500.C90 page flag (mirrored to b500.3C90);
 * on enable also clear the b500.74/7C/78 cursors. Tail-calls the 02037208 toast. */
extern void func_02037208(int a, int b, int c, int d);
typedef struct {
    char pad0[0x74];
    int unk74;
    int unk78;
    int unk7c;
    char pad80[0x3c10];
    int unk3c90;
} State;
extern State data_ov004_0220b500;

void func_ov004_021da91c(void) {
    State *b = &data_ov004_0220b500;
    if (data_ov004_0220b500.unk3c90 != 0) {
        b->unk3c90 = 0;
    } else {
        b->unk3c90 = 1;
        b->unk74 = 0;
        b->unk7c = 0;
        b->unk78 = 0;
    }
    func_02037208(58, -1, 0, 1);
}
