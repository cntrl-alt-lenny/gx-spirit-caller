extern unsigned short gKeys[];

/* Bit 0 of the half-word at 0x54 is the A button, just pressed (Ov003_ChooseHand confirms with it).
 * EUR tests another variable instead. */
void Ov004_WaitThenGoToMenu(int *self) {
    if (self[14] != 0) {
        self[14] = 0;
    }
    if (!(gKeys[42] & 1)) {
        return;
    }
    self[12] = 24;
    self[14] = 1;
    self[15] = 0;
}
