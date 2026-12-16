typedef unsigned int u32;
typedef struct { u32 id:13; u32 rest:19; } Card;
typedef struct { u32 count; char rest[0x864]; } CountRow;
extern char data_ov002_022cf16c[];
extern CountRow data_ov002_022cf180[];
extern CountRow data_ov002_022cf184[];
extern int func_0202eac8(int id);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_021ca698(int arg0, int arg1);
extern int func_ov002_0223c72c(int player, int kind, int idx);
extern int func_ov002_0223c918(int a, int b);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224fb58(int player, int unused, int mode)
{
    if (mode == 0) {
        u32 i = 0;
        if (i < data_ov002_022cf184[player & 1].count) {
            Card *row = (Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x3a0);
            char *base = data_ov002_022cf16c + (player & 1) * 0x868;
            do {
                int id = row->id;
                if (func_0202eac8(id) != 0 && func_ov002_021ca3f0(player, id) != 0 && func_ov002_0223c918(player, id) != 0) {
                    func_ov002_02253458(player, 12, i);
                }
                i++;
                row++;
            } while (i < *(u32 *)(base + 0x18));
        }
    } else {
        int k;
        for (k = 0; k <= 4; k++) {
            if (func_ov002_0223c72c(player, k, 0) != 0)
                func_ov002_02253458(player, k, 0);
        }
        if (func_ov002_021ca698(player, player) != 0) {
            u32 j = 0;
            if (j < data_ov002_022cf180[player & 1].count) {
                char *base = data_ov002_022cf16c + (player & 1) * 0x868;
                do {
                    if (func_ov002_0223c72c(player, 14, j) != 0)
                        func_ov002_02253458(player, 14, j);
                    j++;
                } while (j < *(u32 *)(base + 0x14));
            }
        }
    }
}
