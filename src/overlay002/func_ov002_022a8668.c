/* func_ov002_022a8668: put the menu into state 4 with two values and play sound 0x31. */
typedef struct {
    char pad0[0x620];
    int state;
    char pad624[0xc];
    int unk630, unk634;
} Menu;

extern int Sound_PlayEffect(int id, int b, int c, int d);

void func_ov002_022a8668(Menu *menu, int a, int b) {
    menu->state = 4;
    menu->unk630 = a;
    menu->unk634 = b;
    Sound_PlayEffect(0x31, -1, 0, 1);
}
