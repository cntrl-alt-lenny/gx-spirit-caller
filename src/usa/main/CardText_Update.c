typedef struct {
    int w0;
    char pad4[4];
    int w8;
    char padc[4];
    int w10;
    char pad14[0x10];
    int w24;
    char pad28[0x3c];
    int w64;
} State;

extern State gCardText;

int CardText_Update(void) {
    if (gCardText.w0 == 0) {
        return 0;
    }
    gCardText.w64++;
    if (gCardText.w24 != 0) {
        gCardText.w10++;
        if (gCardText.w10 >= gCardText.w8 + 0x60) {
            gCardText.w10 = 0;
        }
    }
    return 1;
}
