/* Return 2 if the other hand card can be listed, or 0 if activation fails. */
extern char data_ov002_022d016c[];
extern int Ov002_CanActivateWithListableOtherHandCard(void *effect, int x);

int Ov002_CanActivateDoubleAttack(void *self, int x) {
    unsigned short v = *(unsigned short *)((char *)self + 2);
    if (((unsigned)(v << 0x14) >> 0x1a) == 0x23) return 0;
    if (*(int *)(data_ov002_022d016c + 0xcf8) != 2) return 0;
    return Ov002_CanActivateWithListableOtherHandCard(self, x) ? 2 : 0;
}
