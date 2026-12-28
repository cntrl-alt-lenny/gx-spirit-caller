#include "../game/ov002_chain.h"
#include "../game/ov002_effects.h"

extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Destroys the other player's face-up Swords of Revealing Light. If any went, the player gets a
 * countdown effect: 0 in its own turn, 1 in the other turn, 2 in its own Main Phase 2. */
int Ov002_ResolveDestroySwordsAndGrantEffect(Ov002Effect *effect) {
    u32 side = 1 - effect->player;
    u32 mask = 0;
    int i;
    char *row = ROW_BYTES(side);
    Ov002Slot *slot = &((Ov002Player *)row)->slots[FIRST_BACK_ROW];
    char *cursor = row + SLOT_OFFSET(FIRST_BACK_ROW);

    for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++, slot++, cursor += sizeof(Ov002Slot)) {
        u32 id = slot->card.id;
        if (CURSOR_SLOT(cursor).faceUp != 0 && id == SWORDS_OF_REVEALING_LIGHT) {
            mask |= 1 << (i + (side << 4));
        }
    }
    if (Ov002_DestroySlots(effect, mask)) {
        int player = effect->player;
        u32 countdown = DUEL.turnPlayer != player;
        if (DUEL.turnPlayer == player && DUEL.phase == MAIN_PHASE_2) {
            countdown = 2;
        }
        {
            u8 parameter = countdown & 15;
            u32 kind = (parameter << 4) | 1;
            Ov002_AddPlayerEffect(player, effect->id, (u16)kind, 0);
        }
    }
    return 0;
}
