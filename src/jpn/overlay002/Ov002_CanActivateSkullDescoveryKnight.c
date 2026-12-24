/* Ov002_CanActivateSkullDescoveryKnight: helper-call + bool-inverse. */

extern int Ov002_CountActiveCards(int magic);

int Ov002_CanActivateSkullDescoveryKnight(void) {
    return Ov002_CountActiveCards(0x13f2) == 0;
}
