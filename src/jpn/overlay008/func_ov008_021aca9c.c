typedef struct {
    unsigned short pad[2];
    unsigned short value : 8;
    unsigned short upper : 8;
} State;
extern State gOv008_PackList;
extern char data_02103fcc[];
extern char gOv008_Shop[];
extern unsigned short data_ov008_021b2b60[];
extern void Ov008_AddSprites(int x, int y, int row, int col, int cell, int scale, int priority, int mode);
extern void Ov008_DrawPacks(void);
extern void Ov008_DrawFrame(void);
extern void Ov008_DrawListScrollBar(int value, int max);
extern void Ov008_DrawListCursor(int a0);
void Ov008_DrawPackList(void) {
    int blink = (*(int *)(data_02103fcc + 0x38) >> 4) & 1;
    Ov008_DrawPacks();
    if (gOv008_PackList.value) {
        Ov008_AddSprites(1 - blink, 62, 0, 0, 31, 2, 1024, 0);
    }
    if (data_ov008_021b2b60[45] > 6 && data_ov008_021b2b60[45] - 6 > gOv008_PackList.value) {
        Ov008_AddSprites(blink + 239, 62, 0, 0, 32, 2, 1024, 0);
    }
    Ov008_AddSprites(46, 164, 0, 0, (*(unsigned int *)(gOv008_Shop + 0x634) & 4) ? 3 : 2, 2, 1024, 0);
    Ov008_AddSprites(74, 164, 0, 0, (*(unsigned int *)(gOv008_Shop + 0x634) & 8) ? 5 : 4, 2, 1024, 0);
    Ov008_DrawListScrollBar(gOv008_PackList.value, data_ov008_021b2b60[45] - 6);
    Ov008_DrawListCursor(gOv008_PackList.upper);
    Ov008_DrawFrame();
}
