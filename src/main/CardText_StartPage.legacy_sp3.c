typedef struct {
    char pad0[0x14];
    int f_14;
    int f_18;
    char pad1[0x6c - 0x18 - 4];
    int f_6c;
} state_0202d194_t;

extern state_0202d194_t gCardText;
extern int Layer_GetTiles(int);
extern void MIi_CpuClearFast(int, int, int);

void CardText_StartPage(int a) {
    int r = Layer_GetTiles(gCardText.f_6c) + 0x4e0;
    MIi_CpuClearFast(0, r + 0x2000, 0x2d20);
    gCardText.f_18 = a;
    gCardText.f_14 = 1;
}
