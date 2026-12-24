extern char data_ov008_021b2c14[];
extern void *SpriteList_AddCell(int, void *, int *, int, int, int, int, int, int, int, int, int);

void Ov008_AddSprites(int x, int y, int row, int col, int cell, int scale, int priority, int mode) {
    int pos[2];
    pos[0] = x << 12;
    pos[1] = y << 12;
    SpriteList_AddCell(2, *(char **)(*(char **)(data_ov008_021b2c14 + row * 64 + col * 4 + 8) + 0x2c) + cell * 8,
        pos, 0, 0, 0, 0, mode, scale << 7, priority, 0, 0);
}
