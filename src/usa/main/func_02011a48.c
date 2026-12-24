/* Deck_GetLevel: lookup u16 at `data[idx*12]`. */

extern char data_020b51e4[];
unsigned int Deck_GetLevel(int idx) {
    return *(unsigned short *)(data_020b51e4 + idx * 12);
}
