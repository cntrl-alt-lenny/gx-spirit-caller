/* Ov018_AddNewGameSprites: draw the active gauge row and return its cell count. The
 * row layout flips on the highlight bit (bit 0 of data_ae160+0xfc): highlighted
 * rows force mode 1 with sub-glyph 0x58, otherwise mode tracks whether the
 * counter at st+0x4 equals 1 and the sub-glyph is 0x88. After drawing via
 * Ov018_AddCellSprites, mode-1 rows fan out by the kind at st+0 (0xc/0xe ->
 * Ov018_PulseColours, 0xf -> Ov018_BlinkColours) while other rows blit the
 * default palette; kind 0xc additionally blits the alternate palette.
 */

typedef struct {
    unsigned short b0 : 1;
} OamCtl;

extern char data_ov018_021ae080[];
extern char gOv018_Title[];
extern int Ov018_AddCellSprites(int a0, int *a1, int a2, int a3, int a4);
extern void Ov018_PulseColours(int a);
extern void Ov018_BlinkColours(int a);
extern void MIi_CpuCopy16(void *dst, int src, int len);

int Ov018_AddNewGameSprites(int a0, int *a1) {
    char *st = gOv018_Title;
    int mode;
    int sub;
    int ret;

    if (!((OamCtl *)(data_ov018_021ae080 + 0xfc))->b0) {
        sub = 0x88;
        mode = (*(int *)(st + 0x4) == 1) ? 1 : 0;
    } else {
        sub = 0x58;
        mode = 1;
    }
    ret = Ov018_AddCellSprites(a0, a1, *(int *)(st + mode * 4 + 0x8e0), 0x80, sub);
    if (mode == 1) {
        switch (*(int *)(st + 0x0)) {
        case 0xc:
        case 0xe:
            Ov018_PulseColours(0x5000602);
            break;
        case 0xf:
            Ov018_BlinkColours(0x5000602);
            break;
        }
    } else {
        MIi_CpuCopy16(st + 0x964, 0x5000600, 0x20);
    }
    if (*(int *)(st + 0x0) == 0xc) {
        MIi_CpuCopy16(st + 0x964, 0x5000620, 0x20);
    }
    return ret;
}
