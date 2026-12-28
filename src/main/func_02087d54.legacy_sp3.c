extern void func_02095108(int playerNumber, int trackMask, int value);

/* Gives `value` to func_02095108 for the tracks in `trackMask` of the player behind `handle`, if
 * it has one. */
void func_02087d54(unsigned char **handle, unsigned int trackMask, int value) {
    unsigned char *player = *handle;

    if (player == 0) return;
    func_02095108(player[0x3c], trackMask, value); /* 0x3c: the player's number */
}
