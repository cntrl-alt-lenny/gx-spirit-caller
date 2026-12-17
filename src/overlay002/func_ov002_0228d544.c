typedef unsigned int u32;
typedef unsigned short u16;
struct Card { u32 id : 13; u32 rest : 19; };
struct Player { char pad[0xc]; u32 count; char pad10[0x110]; struct Card cards[0x1d2]; };
struct Count { u32 count; char pad[0x864]; };
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf178[];
extern char data_ov002_022d016c[];
extern unsigned int func_0202b8a8(int id);
/* No parameter list: this caller passes the int id without narrowing it to the
 * definition's unsigned short. */
extern unsigned short func_0202b9b0();
extern int func_0203058c(int a);
extern unsigned int func_ov002_021b00d0(unsigned int x);
extern int func_ov002_021c2f24(int player, int id);
extern int func_ov002_021c3b60(int player, int arg1);
extern int func_ov002_0227c678(int player, int level, int id);
extern int func_ov002_0227db10(int id, int flag, int enabled);
extern int func_ov002_0228c3d4(int player, int target);

int func_ov002_0228d544(int player, int (*check)(int, int, int), int flag, int last) {
    int i;
    int best = -1;
    int special2 = -1;
    int special1 = -1;
    int normal = -1;
    int other = -1;
    int id;

    i = 0;
    if (i < data_ov002_022cf178[player & 1].count) {
        do {
            if (!check(player, 11, i))
                continue;
            id = data_ov002_022cf16c[player & 1].cards[i].id;
            if ((int)func_0202b8a8(id) > 4 && func_0203058c(id) == 0) {
                if (best < 0 ||
                    (int)func_0202b8a8(id) > (int)func_0202b8a8(data_ov002_022cf16c[player & 1].cards[best].id))
                    best = i;
            }
            switch (id) {
            case 0x1181:
                special1 = i;
                break;
            case 0x179a:
                special2 = i;
                break;
            case 0x197f:
            case 0x19fe:
            case 0x1aaa:
            case 0x1b2a:
                return i;
            default:
                if (func_ov002_0227db10(id, flag, 1))
                    return i;
                break;
            }
            if (func_ov002_0227c678(player, 1, (u16)id) == 0 && func_0202b9b0(id) == 3) {
                if (normal < 0 || func_ov002_021b00d0(2))
                    normal = i;
            } else {
                if (other < 0 || func_ov002_021b00d0(2))
                    other = i;
            }
        } while (++i < data_ov002_022cf16c[player & 1].count);
    }
    if (func_ov002_021c3b60(player, 0x12ea) > -1 || func_ov002_021c3b60(player, 0x1366) > -1 ||
        func_ov002_021c3b60(player, 0x1a12) > -1 || func_ov002_0228c3d4(player, 0x137d)) {
        if (best >= 0)
            return best;
    }
    if (func_ov002_021c2f24(player, 0x179a) && *(int *)(data_ov002_022d016c + 0xcf8) != 5) {
        if (special2 >= 0)
            return special2;
    }
    if (special1 >= 0)
        return special1;
    if (normal >= 0)
        return normal;
    if (last)
        other = -1;
    return other;
}
