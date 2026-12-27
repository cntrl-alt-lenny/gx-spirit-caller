#include "../game/ov002_ai.h"

extern int Ov002_CountMonstersWithFilters(int side, int, int);
extern int Ov002_CountMonsters(int);
extern int Ov002_IsBattlePhaseAllowed(int player);
extern int func_ov002_022812e8(int cardId);
extern int Ov002_PassesAttackRestrictions(int player, int index, int mode);
extern int Ov002_GetSlotAttack(int, int);

int func_ov002_0228c350(int player) {
    int monsterGap;
    int i;
    char *own;
    char *opposing;
    char *opponentRow;

    monsterGap = Ov002_CountMonstersWithFilters((1 - player), 1, 1);
    monsterGap = monsterGap + 1 - Ov002_CountMonsters(player);
    if (Ov002_IsBattlePhaseAllowed((1 - player)) == 0) {
        return 0;
    }
    if (monsterGap <= 0) {
        return 0;
    }
    own = (char *)&DUEL + (player & 1) * (int)sizeof(Ov002Player) + 0x30;
    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (func_ov002_022812e8(((Ov002Slot *)own)->card.id) != 0) {
            return 0;
        }
        own += (int)sizeof(Ov002Slot);
    }
    opponentRow = (char *)&DUEL + ((1 - player) & 1) * (int)sizeof(Ov002Player);
    opposing = opponentRow + 0x30;
    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (((Ov002Slot *)opposing)->card.id != 0 && *(unsigned short *)(opponentRow + 0x36) == 0) {
            if (Ov002_PassesAttackRestrictions((1 - player), i, 1) != 0) {
                if (*(int *)((char *)&DUEL + (player & 1) *
                        (int)sizeof(Ov002Player)) <= Ov002_GetSlotAttack((1 - player), i)) {
                    return 1;
                }
            }
        }
        opposing += (int)sizeof(Ov002Slot);
        opponentRow += (int)sizeof(Ov002Slot);
    }
    return 0;
}
