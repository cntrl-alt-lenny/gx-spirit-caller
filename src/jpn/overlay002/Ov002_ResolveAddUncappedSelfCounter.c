#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern void func_ov002_021d92f0(int player, int, int flag);

int Ov002_ResolveAddUncappedSelfCounter(Ov002Effect *effect) {
    u16 location = effect->locationFlags;
    int player = (unsigned)(location << 31) >> 31;
    int slot = (unsigned)(location << 26) >> 27;
    Ov002CardWord *card = (Ov002CardWord *)((char *)DUEL.players + PLAYER_OFFSET(player) + 0x30 +
            SLOT_OFFSET(slot));
    int copy = card->player + (card->index << 1);

    if (effect->copy != copy) {
        return 0;
    }
    if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
        return 0;
    }
    func_ov002_021d92f0(player, slot, 1);
    return 0;
}
