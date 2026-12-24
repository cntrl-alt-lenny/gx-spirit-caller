extern unsigned short data_02104acc[];

/* Bit 0 of the half-word at 0x54 is the A button, just pressed (Ov003_ChooseHand confirms with it).
 * EUR tests another variable instead. */
void func_ov004_021d570c(int *self) {
    if (self[14] != 0) {
        self[14] = 0;
    }
    if (!(data_02104acc[42] & 1)) {
        return;
    }
    self[12] = 24;
    self[14] = 1;
    self[15] = 0;
}
