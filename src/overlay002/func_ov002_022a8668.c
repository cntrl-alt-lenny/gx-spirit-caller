/* func_ov002_022a8668: put the menu into state 4 with two values and play sound 0x31. */
typedef struct {
    char pad0[0x620];
    int state;
    char pad624[0xc];
    int unk630, unk634;
} Menu;

extern int func_02037208(int id, int b, int c, int d);

void func_ov002_022a8668(Menu *menu, int a, int b) {
    menu->state = 4;
    menu->unk630 = a;
    menu->unk634 = b;
    func_02037208(0x31, -1, 0, 1);
}
