/* func_ov002_021dec10: `b & Ov002_MoveSlotsByEffect(a, b, 0xe, 0x1000)`. */

extern int Ov002_MoveSlotsByEffect(int a, int b, int c, int d);

int func_ov002_021dec10(int a, int b) {
    int r = Ov002_MoveSlotsByEffect(a, b, 0xe, 0x1000);
    return b & r;
}
