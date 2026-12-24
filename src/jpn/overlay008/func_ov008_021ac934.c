extern char gOv008_Shop[];
extern char data_ov008_021b2b60[];
extern void Ov008_AddSprites(int x, int y, int row, int col, int cell, int scale, int priority, int mode);
void Ov008_DrawListScrollBar(int value, int max) {
    int x = 40;
    Ov008_AddSprites(27,126,0,0,21,2,1024,0);
    Ov008_AddSprites(19,126,0,0,(*(unsigned int *)(gOv008_Shop + 0x634) & 16) ? 10 : 9,2,1024,0);
    Ov008_AddSprites(211,126,0,0,(*(unsigned int *)(gOv008_Shop + 0x634) & 32) ? 12 : 11,2,1024,0);
    if (*(unsigned short *)(data_ov008_021b2b60 + 90) <= 6) return;
    if (value == 0) x = 40;
    else if (value == max) x = 190;
    else {
        x += 150 * value / max;
        if (x < 40) x = 40;
        else if (x > 190) x = 190;
    }
    Ov008_AddSprites(x,126,0,0,(*(unsigned int *)(gOv008_Shop + 0x634) & 256) ? 18 : 17,2,1024,0);
}
