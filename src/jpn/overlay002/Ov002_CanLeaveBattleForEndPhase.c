#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_slot_stats.h"

/* Category 3, an effect that its player starts, in bits 21 and 22 of a trigger word. */
enum { PLAYER_STARTED_EFFECT = 3 << 21 };

extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 copy, int value);

/* No while a face-up card 0x1954 can still use its effect. */
int Ov002_CanLeaveBattleForEndPhase(int player) {
    int slot;
    char *cursor = ROW_BYTES(player);
    Ov002Slot *entry = &CURSOR_SLOT(cursor);

    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, cursor += sizeof(Ov002Slot), entry++) {
        int id = Ov002_GetSlotCardId(player, slot);

        if (id == 0x1954 && CURSOR_SLOT(cursor).faceUp != 0) {
            if (Ov002_CheckPackedEffectActivation(
                        CARD_TRIGGER(PLAYER_STARTED_EFFECT, player, slot, id),
                        (u16)COPY(entry->card), 0)) {
                return 0;
            }
        }
    }
    return 1;
}
