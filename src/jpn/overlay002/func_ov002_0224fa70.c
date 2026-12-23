typedef unsigned int u32;
typedef struct { u32 id:13; u32 rest:19; } Card;
typedef struct { u32 count; char rest[0x864]; } CountRow;
extern char data_ov002_022cf08c[];
extern CountRow data_ov002_022cf0a0[];
extern CountRow data_ov002_022cf0a4[];
extern int func_0202ea74(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_021ca5b8(int arg0, int arg1);
extern int func_ov002_0223c63c(int player, int kind, int idx);
extern int func_ov002_0223c828(int a, int b);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224fa70(int player, int unused, int mode)
{
    if (mode == 0) {
        u32 i = 0;
        if (i < data_ov002_022cf0a4[player & 1].count) {
            Card *row = (Card *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x3a0);
            char *base = data_ov002_022cf08c + (player & 1) * 0x868;
            do {
                int id = row->id;
                if (func_0202ea74(id) != 0 && func_ov002_021ca310(player, id) != 0 && func_ov002_0223c828(player, id) != 0) {
                    func_ov002_02253370(player, 12, i);
                }
                i++;
                row++;
            } while (i < *(u32 *)(base + 0x18));
        }
    } else {
        int k;
        for (k = 0; k <= 4; k++) {
            if (func_ov002_0223c63c(player, k, 0) != 0)
                func_ov002_02253370(player, k, 0);
        }
        if (func_ov002_021ca5b8(player, player) != 0) {
            u32 j = 0;
            if (j < data_ov002_022cf0a0[player & 1].count) {
                char *base = data_ov002_022cf08c + (player & 1) * 0x868;
                do {
                    if (func_ov002_0223c63c(player, 14, j) != 0)
                        func_ov002_02253370(player, 14, j);
                    j++;
                } while (j < *(u32 *)(base + 0x14));
            }
        }
    }
}
