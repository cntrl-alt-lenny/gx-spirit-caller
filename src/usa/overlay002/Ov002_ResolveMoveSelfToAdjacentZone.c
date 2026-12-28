#include "../game/ov002_effect_steps.h"

extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* The target is the zone, with the slot in the high byte. */
int Ov002_ResolveMoveSelfToAdjacentZone(Ov002Effect *effect) {
    Ov002CardWord *own = &SLOT(effect->player, effect->slot).card;
    int zone;

    if (effect->copy != COPY_AT(own)) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    if (effect->choiceCount != 0) {
        zone = (effect->targets[0] >> 8) & 0xff;
        if (Ov002_IsZoneFreeIncludingBattle(effect->player, zone) != 0) {
            Ov002_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_MOVE_SLOT), (u16)((u8)effect->player | ((u8)effect->slot << 8)),
                    (u16)((u8)effect->player | ((u8)zone << 8)), 0);
        }
    }
    return 0;
}
