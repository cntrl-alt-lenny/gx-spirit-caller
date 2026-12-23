extern char gOv020_Allocator[];
extern unsigned short data_ov020_021ae894[];
extern char gOv020_Quiz[];

extern int Ov020_IsTouchInRect(int a, int b, int c, int d);

int Ov020_GetTouchedAnswer(void) {
    char *p0 = gOv020_Allocator;
    unsigned short *p1 = data_ov020_021ae894;
    char *p2 = gOv020_Quiz;

    if (p1[*(int *)(p0 + 0x910) - 1] == 4) {
        int i, b;
        for (i = 0, b = 0x1c; i < 4; i++, b += 0x28) {
            if (Ov020_IsTouchInRect(8, b, 0xf0, 0x24) == 1) {
                return i;
            }
        }
        goto end;
    }

    if (*(unsigned short *)(p2 + 0x8cc
            + (*(int *)(p2 + 0x8c8) - 1) * 2) == 3) {
        int b, i;
        for (i = 0, b = 0x1c; i < 3; i++, b += 0x28) {
            if (Ov020_IsTouchInRect(8, b, 0xf0, 0x24) == 1) {
                return i;
            }
        }
    }

end:
    return -1;
}
