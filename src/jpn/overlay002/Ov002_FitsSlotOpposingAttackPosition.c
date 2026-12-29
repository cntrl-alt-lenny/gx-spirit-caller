#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

/* An opposing monster in Attack Position. */
int Ov002_FitsSlotOpposingAttackPosition(Ov002Effect *effect, int player, int slot) {
    int side;
    char *row;
    Ov002CardWord *card;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    side = player & 1;
    row = (char *)&DUEL + side * (int)sizeof(Ov002Player);
    row = row + slot * (int)sizeof(Ov002Slot);
    card = (Ov002CardWord *)(row + 0x30);

    if (card->id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    /* Keep the byte offsets for battlePosition to match the indexed loads. */
    return *(u16 *)((char *)gOv002_Duel_BattlePosition + side * (int)sizeof(Ov002Player) +
            slot * (int)sizeof(Ov002Slot)) == 0;
}
