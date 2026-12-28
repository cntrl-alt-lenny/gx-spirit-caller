#include "../game/ov002_battle.h"

extern char gOv002_Duel_BattlePosition[];

extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

int Ov002_ResolveBlockAttack(Ov002Effect *effect) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }

    if (Ov002_IsTargetStillThere(effect, 0, &location)) {
        int player = location & 0xff;
        int side = player & 1;
        int slot = ((int)(unsigned short)location >> 8) & 0xff;
        int row = side * (int)sizeof(Ov002Player);
        unsigned short position = *(unsigned short *)(gOv002_Duel_BattlePosition + row +
                SLOT_OFFSET(slot));
        if (position == 0) {
            Ov002_TryChangePosition(effect, player, slot, 0, 0);
        }
    }
    return 0;
}
