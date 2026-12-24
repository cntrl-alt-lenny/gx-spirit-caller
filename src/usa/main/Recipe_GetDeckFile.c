/* Recipe_GetDeckFile: u16-table lookup + tail-call. */

extern unsigned short Deck_GetFile(unsigned short v);
extern unsigned short data_020b4938[];

unsigned short Recipe_GetDeckFile(int i) {
    return Deck_GetFile(data_020b4938[i]);
}
