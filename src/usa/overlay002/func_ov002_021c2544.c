typedef unsigned short u16;
typedef unsigned int u32;
struct Entry { u16 active; char pad[18]; };
struct Player { struct Entry slots[11]; char tail[1932]; };
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern unsigned int func_0202b86c(int id);
extern int func_0202e1e0(int x);
int func_ov002_021c2544(int player, int slot, int id) {
    if (id == 0) return 0;
    if (slot >= 5 && slot < 10) {
        if (func_0202e1e0(id)) return 1;
    }
    if (func_0202b86c(id) == 3) {
        if (slot <= 4) return 0;
        if (slot > 10) return 1;
        return ((struct Player *)data_ov002_022cf0c4)[player & 1].slots[slot].active != 0;
    }
    switch (id) {
    case 0x1231: case 0x1238: case 0x13ea: case 0x1514:
    case 0x1980: case 0x1a18: case 0x1a69:
        if (slot >= 5 && slot < 10) {
            u32 off = (player & 1) * 0x868U;
            int pos = slot * 20;
            if (*(u16 *)(data_ov002_022cf0c4 + off + pos)) {
                u32 flags = *(u32 *)(data_ov002_022cf0cc + (player & 1) * 0x868 + pos);
                if (!(((flags >> 1) | (flags >> 2)) & 1)) return 1;
            }
        }
        break;
    }
    return 0;
}
