#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int func_020307b4(int a);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_IsToon(int id);
extern int Ov002_HasFaceUpToonWorld(int arg);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int func_ov002_021bcd4c(int self, int key);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021ca310(int arg0, int arg1);
int func_ov002_021c3304(int player, int gravePlayer, int graveIndex) {
    Ov002CardWord *p = data_ov002_022cf08c.players[gravePlayer & 1].grave;
    int id = p[graveIndex].id;
    if (func_020307b4(id) == 0) return 0;
    if (Card_IsSpecialSummonOnly(id) != 0) {
        if (p[graveIndex].marked == 0) return 0;
        if (Card_IsToon(id) != 0) {
            if (Ov002_HasFaceUpToonWorld(player) == 0) return 0;
        }
        switch (id) {
        case 0x14fc:
            if (Ov002_CountFaceUpCardsOf(player, 0x1414) == 0) return 0;
            break;
        case 0x1578:
            if ((data_ov002_022cf08c.players[player & 1].slots[PLAYER_EFFECTS].flags >> 17) & 1)
                    return 0;
            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x12f3) != 0) return 0;
            break;
        }
    } else {
        if (func_ov002_021ca360(player, id) == 0) return 0;
    }
    switch (id) {
    case 0x14b5:
    case 0x1571:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x17c7:
    case 0x17c8:
    case 0x1820:
        return 0;
    case 0x14d5:
        if (func_ov002_021bcd4c(player, 1) == 0) return 0;
        break;
    }
    if (func_ov002_021ca310(player, id) == 0) return 0;
    return 1;
}
