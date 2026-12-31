#include "game/card_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

extern int Card_GetCardNeededForSummon(int x);
extern int Card_IsArchfiend(int id);
int Ov002_CanFlipSummon(int a, int b)
{
    if (gOv002_Duel.players[a & 1].slots[b].active != 0) {
        return 0;
    }
    if (Ov002_CanChangeBattlePosition(a,b) == 0) {
        return 0;
    }
    if (Ov002_CanPlayerFlipSummon(a) == 0) {
        return 0;
    }
    { u32 id = gOv002_Duel.players[a & 1].slots[b].card.id;
    switch (id) {
    case 0x158b:
    case AMAZONESS_TIGER:
        if (Ov002_CountFaceUpCardsOf(a, id) != 0) {
            return 0;
        }
        break;
    case 0x164a: case 0x164b: case 0x164c: case 0x164d: case 0x164e: case 0x164f:
        if (Ov002_CountFaceUpCardsOf(a, Card_GetCardNeededForSummon(id)) == 0) {
            return 0;
        }
        break;
    case 0x1691:
        if (Ov002_CountFaceUpMonstersWhere(a,Card_IsArchfiend) == 0) {
            return 0;
        }
        break;
    }
    }
    return 1;
}
