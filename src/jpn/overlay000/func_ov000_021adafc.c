/* Ov000_ClearText: clear a 5376-byte VRAM region at a base chosen by a
 * mode flag. */
extern int  Layer_GetTiles(int a);
extern int  MIi_CpuClearFast(int a, void *b, int c);
extern char gOv000_Story[];
extern char data_ov000_021c74e4[];
int Ov000_ClearText(void) {
    char *m = data_ov000_021c74e4;
    int base = *(int *)(gOv000_Story + 668) ? *(int *)(m + 612) : 1184;
    return MIi_CpuClearFast(0, (char *)base + Layer_GetTiles(8), 5376);
}
