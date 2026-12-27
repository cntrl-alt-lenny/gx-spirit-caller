/* Add 0x8ca to the name index in the 12-byte deck record. */

extern char data_020b51e2[];
extern int  GameText_Get(int x);

int Deck_GetName(int i) {
    unsigned short *p = (unsigned short *)(data_020b51e2 + i * 12);
    return GameText_Get(*p + 0x8ca);
}
