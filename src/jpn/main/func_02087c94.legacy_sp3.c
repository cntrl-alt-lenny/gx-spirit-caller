extern void func_0209503c(int playerNumber, int trackMask, int value);

/* Gives `value` to func_0209503c for the tracks in `trackMask` of the player behind `handle`, if
 * it has one. */
void func_02087c94(unsigned char **handle, unsigned int trackMask, int value) {
    unsigned char *player = *handle;

    if (player == 0) return;
    func_0209503c(player[0x3c], trackMask, value); /* 0x3c: the player's number */
}
