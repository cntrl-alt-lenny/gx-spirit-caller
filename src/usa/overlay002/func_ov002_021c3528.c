#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int func_020307b4(int a);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_IsToon(int id);
extern int Ov002_HasFaceUpToonWorld(int arg);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021ca310(int arg0, int arg1);
int func_ov002_021c3528(int a, int b, int c) {
    Ov002CardWord *p = data_ov002_022cf08c.players[b & 1].removed;
    u32 id = p[c].id;
    if (func_020307b4(id) == 0) return 0;
    if (Card_IsSpecialSummonOnly(id) != 0) {
        if (p[c].marked == 0) return 0;
        if (Card_IsToon(id) != 0) {
            if (Ov002_HasFaceUpToonWorld(a) == 0) return 0;
        }
        switch (id) {
        case 0x14fc:
            if (Ov002_CountFaceUpCardsOf(a, 0x1414) == 0) return 0;
            break;
        case 0x1578:
            if ((data_ov002_022cf08c.players[a & 1].slots[PLAYER_EFFECTS].flags >> 17) & 1) return
                    0;
            if (Ov002_SlotHasEffect(a, PLAYER_EFFECTS, 0x12f3) != 0) return 0;
            break;
        }
    } else {
        if (func_ov002_021ca360(a, id) == 0) return 0;
    }
    return func_ov002_021ca310(a, id) != 0;
}
