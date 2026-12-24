#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int Ov002_CountActiveCards(int id);
void func_ov002_02271804(int player, int index, int mode, int count) {
    data_ov002_022cd220.player = player;
    data_ov002_022cd220.card = data_ov002_022cf08c.records[index].id;
    data_ov002_022cd220.index = index;
    data_ov002_022cd220.savedCard = 0;
    data_ov002_022cd220.flag2 = (unsigned short)(count > 0);
    data_ov002_022cd220.option = (unsigned short)(count > 1 ? count - 1 : 0);
    data_ov002_022cd220.active = 1;
    data_ov002_022cd220.mode = 2;
    data_ov002_022cd220.flag1 = 0;
    data_ov002_022cd220.flag3 = 0;
    switch(mode) {
    case 0:
        data_ov002_022cd220.mode = 1;
        data_ov002_022cd220.active = Ov002_CountActiveCards(0x135d) > 0;
        break;
    case 1:
        data_ov002_022cd220.mode = 0;
        break;
    case 2:
        data_ov002_022cd220.flag1 = 1;
        break;
    }
    data_ov002_022cd220.flag0 = 1;
    data_ov002_022cd220.count = 0;
    data_ov002_022cd220.phase = 0;
    data_ov002_022cd220.part1 = 0;
    data_ov002_022cd220.part2 = 0;
    data_ov002_022cd220.part3 = 0;
}
