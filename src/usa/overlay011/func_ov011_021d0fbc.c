extern unsigned int func_ov011_021d0f38(int arg0);
extern char data_ov011_021d4580[];
extern char data_ov011_021d3f5c[];
extern char data_ov011_021d325a[];
typedef struct { int x, y; char pad[0x20]; } Entry;
void func_ov011_021d0fbc(int id, int *outX, int *outY) {
    char *table = data_ov011_021d4580;
    char *state = data_ov011_021d3f5c;
    if (func_ov011_021d0f38(id) == 1) {
        int mode = *(int *)(state + 0x268);
        int idx = (int)((unsigned)(mode << 23) >> 28) - 1;
        char *base = data_ov011_021d325a + idx * 0x72;
        char *p = base + (id - 0x11) * 4;
        *outX = *(unsigned short *)(p + 0x2a) << 12;
        *outY = *(unsigned short *)(p + 0x2c) << 12;
    } else {
        Entry *e = (Entry *)table;
        *outX = e[id].x;
        *outY = e[id].y;
    }
}
