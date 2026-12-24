#include "../game/ov002_duel.h"

extern int Card_HasSameName(int id, int arg);
extern int func_ov002_021ca310(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int index);
void func_ov002_0224a2e8(int player, int card, int index) {
    int replacement;
    int id = data_ov002_022cf08c.players[player & 1].hand[index].id;
    switch (card) {
    case 0x1476: replacement = 0x1121; break;
    case 0x15d0: replacement = 0x15d1; break;
    case 0x15d4: replacement = 0x15d5; break;
    case 0x165b: replacement = 0x1645; break;
    case 0x16fd: replacement = card; break;
    case 0x17dd: replacement = 0xff8; break;
    case 0x1821: replacement = 0x1820; break;
    case 0x189a: replacement = 0xfa7; break;
    }
    if (Card_HasSameName(id, replacement) == 0) return;
    if (func_ov002_021ca310(player, replacement) == 0) return;
    Ov002_AddToCardList(player, 11, index);
}
