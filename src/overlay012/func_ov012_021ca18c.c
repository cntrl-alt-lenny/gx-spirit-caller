extern char data_ov012_021cc6dc[];
extern char data_ov012_021cc0a4[];
extern char data_ov012_021cc06c[];
extern char data_ov012_021cc6a0[];
extern void func_ov012_021caea8(int idx, int a1, int a2, int a3, void *a4, int a5);
struct Pair { unsigned char x, y; };
struct Positions { struct Pair p[6]; };
struct Indices { unsigned char p[6]; };
struct Nibble { unsigned value:4; };
struct Counter { unsigned value:8; unsigned rest:24; };
void func_ov012_021ca18c(void) {
    char *base = data_ov012_021cc6dc;
    struct Positions positions = *(struct Positions *)data_ov012_021cc0a4;
    struct Indices indices = *(struct Indices *)(data_ov012_021cc06c + 0x24);
    int coords[2];
    int slot = ((struct Nibble *)(data_ov012_021cc6a0 + 0x19c))->value;
    int index = slot - 1;
    if (slot == 0) return;

    if (((struct Counter *)(base + 0x164))->value == 0) return;
    if (((struct Counter *)(base + 0x164))->value < 255)
        ((struct Counter *)(base + 0x164))->value++;
    coords[0] = positions.p[index].x << 12;
    coords[1] = positions.p[index].y << 12;
    func_ov012_021caea8(indices.p[index], -1, 0, 16, coords, 0);
}
