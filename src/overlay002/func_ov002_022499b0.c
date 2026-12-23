typedef unsigned int u32;
typedef struct { u32 id : 13; u32 rest : 19; } Card;
typedef struct { char pad0[0x10]; u32 count; char pad14[0x24c]; Card cards[386]; } Player;
typedef struct { u32 count; char rest[0x864]; } CountRow;

extern Player data_ov002_022cf16c[];
extern CountRow data_ov002_022cf17c[];
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_022499b0(int player, int id)
{
    u32 i;

    if (id == 0x15b6)
        id = 0x15b7;
    i = 0;
    if (data_ov002_022cf17c[player & 1].count > i) {
        do {
            if (id == data_ov002_022cf16c[player & 1].cards[i].id && func_ov002_021ca3f0(player, id))
                func_ov002_02253458(player, 13, i);
            i++;
        } while (i < data_ov002_022cf16c[player & 1].count);
    }
}
